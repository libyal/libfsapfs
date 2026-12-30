/*
 * Library container_key_bag type test program
 *
 * Copyright (C) 2018-2026, Joachim Metz <joachim.metz@gmail.com>
 *
 * Refer to AUTHORS for acknowledgements.
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU Lesser General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU Lesser General Public License
 * along with this program.  If not, see <https://www.gnu.org/licenses/>.
 */

#include <common.h>
#include <byte_stream.h>
#include <file_stream.h>
#include <memory.h>
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "fsapfs_test_functions.h"
#include "fsapfs_test_libbfio.h"
#include "fsapfs_test_libcerror.h"
#include "fsapfs_test_libfsapfs.h"
#include "fsapfs_test_macros.h"
#include "fsapfs_test_memory.h"
#include "fsapfs_test_unused.h"

#include "../libfsapfs/libfsapfs_checksum.h"
#include "../libfsapfs/libfsapfs_container_key_bag.h"
#include "../libfsapfs/libfsapfs_definitions.h"
#include "../libfsapfs/libfsapfs_encryption_context.h"
#include "../libfsapfs/libfsapfs_io_handle.h"
#include "../libfsapfs/libfsapfs_libcaes.h"

#if defined( __GNUC__ ) && !defined( LIBFSAPFS_DLL_IMPORT )

/* Encrypts a 512-byte sector using AES-128-XTS with key == tweak_key
 * Returns 1 if successful or -1 on error
 */
int fsapfs_test_container_key_bag_encrypt_xts(
     const uint8_t *key,
     const uint8_t *input_data,
     uint8_t *output_data,
     size_t data_size,
     libcerror_error_t **error )
{
	uint8_t block[ 16 ];
	uint8_t tweak[ 16 ];

	libcaes_context_t *caes_context = NULL;
	size_t block_offset             = 0;
	size_t byte_index               = 0;
	uint8_t carry                   = 0;
	uint8_t next_carry              = 0;

	if( memory_set(
	     tweak,
	     0,
	     16 ) == NULL )
	{
		return( -1 );
	}

	if( libcaes_context_initialize(
	     &caes_context,
	     error ) != 1 )
	{
		return( -1 );
	}
	if( libcaes_context_set_key(
	     caes_context,
	     LIBCAES_CRYPT_MODE_ENCRYPT,
	     key,
	     128,
	     error ) != 1 )
	{
		goto on_error;
	}
	if( libcaes_crypt_ecb(
	     caes_context,
	     LIBCAES_CRYPT_MODE_ENCRYPT,
	     tweak,
	     16,
	     tweak,
	     16,
	     error ) != 1 )
	{
		goto on_error;
	}
	for( block_offset = 0;
	     block_offset < data_size;
	     block_offset += 16 )
	{
		for( byte_index = 0;
		     byte_index < 16;
		     byte_index++ )
		{
			block[ byte_index ] = input_data[ block_offset + byte_index ] ^ tweak[ byte_index ];
		}
		if( libcaes_crypt_ecb(
		     caes_context,
		     LIBCAES_CRYPT_MODE_ENCRYPT,
		     block,
		     16,
		     block,
		     16,
		     error ) != 1 )
		{
			goto on_error;
		}
		for( byte_index = 0;
		     byte_index < 16;
		     byte_index++ )
		{
			output_data[ block_offset + byte_index ] = block[ byte_index ] ^ tweak[ byte_index ];
		}
		carry = 0;

		for( byte_index = 0;
		     byte_index < 16;
		     byte_index++ )
		{
			next_carry          = ( tweak[ byte_index ] & 0x80 ) ? 1 : 0;
			tweak[ byte_index ] = (uint8_t) ( ( tweak[ byte_index ] << 1 ) | carry );
			carry               = next_carry;
		}
		if( carry != 0 )
		{
			tweak[ 0 ] ^= 0x87;
		}
	}
	if( libcaes_context_free(
	     &caes_context,
	     error ) != 1 )
	{
		return( -1 );
	}
	return( 1 );

on_error:
	if( caes_context != NULL )
	{
		libcaes_context_free(
		 &caes_context,
		 NULL );
	}
	return( -1 );
}

/* Builds a valid 512-byte unencrypted container key bag buffer
 * Returns 1 if successful or -1 on error
 */
int fsapfs_test_container_key_bag_build_data(
     uint8_t *data,
     size_t data_size,
     const uint8_t *volume_identifier,
     libcerror_error_t **error )
{
	uint8_t container_kek[ 124 ] = {
		0x30, 0x7a, 0x80, 0x01, 0x00, 0x81, 0x20, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
		0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
		0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x82, 0x08, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
		0x00, 0xa3, 0x49, 0x80, 0x01, 0x00, 0x81, 0x10, 0xa0, 0xa1, 0xa2, 0xa3, 0xa4, 0xa5, 0xa6, 0xa7,
		0xa8, 0xa9, 0xaa, 0xab, 0xac, 0xad, 0xae, 0xaf, 0x82, 0x08, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
		0x00, 0x00, 0x83, 0x28, 0x04, 0xf8, 0xa3, 0xc3, 0xc3, 0x02, 0xd3, 0xb0, 0xb7, 0xe9, 0x4b, 0x14,
		0xdc, 0xf8, 0x5a, 0xd1, 0xda, 0x69, 0xcd, 0x74, 0x05, 0x6e, 0xd7, 0x90, 0x7d, 0x3c, 0xb4, 0x9f,
		0xb2, 0x77, 0x99, 0xa4, 0x10, 0x4d, 0xb0, 0x58, 0xf2, 0x90, 0x1a, 0xdb };
	uint64_t checksum            = 0;

	if( data_size < 512 )
	{
		return( -1 );
	}
	if( memory_set(
	     data,
	     0,
	     data_size ) == NULL )
	{
		return( -1 );
	}

	/* Object header: type = 0x6b657973 ('syek' -> LE "keys"), subtype = 0
	 */
	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 24 ] ),
	 0x6b657973UL );

	/* Key bag header at offset 32: version = 2, number_of_entries = 2, data_size = 208
	 */
	byte_stream_copy_from_uint16_little_endian(
	 &( data[ 32 ] ),
	 2 );
	byte_stream_copy_from_uint16_little_endian(
	 &( data[ 34 ] ),
	 2 );
	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 36 ] ),
	 208 );

	/* Entry 0 at offset 48 (24-byte header + 16-byte extent = 40 bytes, padded to 48 -> next offset 96)
	 */
	if( memory_copy(
	     &( data[ 48 ] ),
	     volume_identifier,
	     16 ) == NULL )
	{
		return( -1 );
	}
	byte_stream_copy_from_uint16_little_endian(
	 &( data[ 64 ] ),
	 3 );
	byte_stream_copy_from_uint16_little_endian(
	 &( data[ 66 ] ),
	 16 );
	byte_stream_copy_from_uint64_little_endian(
	 &( data[ 72 ] ),
	 (uint64_t) 42 );
	byte_stream_copy_from_uint64_little_endian(
	 &( data[ 80 ] ),
	 (uint64_t) 1 );

	/* Entry 1 at offset 96 (24-byte header + 124-byte DER KEK = 148 bytes, padded to 160)
	 */
	if( memory_copy(
	     &( data[ 96 ] ),
	     volume_identifier,
	     16 ) == NULL )
	{
		return( -1 );
	}
	byte_stream_copy_from_uint16_little_endian(
	 &( data[ 112 ] ),
	 2 );
	byte_stream_copy_from_uint16_little_endian(
	 &( data[ 114 ] ),
	 124 );
	if( memory_copy(
	     &( data[ 120 ] ),
	     container_kek,
	     124 ) == NULL )
	{
		return( -1 );
	}

	if( libfsapfs_checksum_calculate_fletcher64(
	     &checksum,
	     &( data[ 8 ] ),
	     data_size - 8,
	     0,
	     error ) != 1 )
	{
		return( -1 );
	}
	byte_stream_copy_from_uint64_little_endian(
	 &( data[ 0 ] ),
	 checksum );

	return( 1 );
}

/* Tests the libfsapfs_container_key_bag_initialize function
 * Returns 1 if successful or 0 if not
 */
int fsapfs_test_container_key_bag_initialize(
     void )
{
	libcerror_error_t *error                         = NULL;
	libfsapfs_container_key_bag_t *container_key_bag = NULL;
	int result                                       = 0;

#if defined( HAVE_FSAPFS_TEST_MEMORY )
	int number_of_malloc_fail_tests                  = 1;
	int number_of_memset_fail_tests                  = 1;
	int test_number                                  = 0;
#endif

	/* Test regular cases
	 */
	result = libfsapfs_container_key_bag_initialize(
	          &container_key_bag,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NOT_NULL(
	 "container_key_bag",
	 container_key_bag );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsapfs_container_key_bag_free(
	          &container_key_bag,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "container_key_bag",
	 container_key_bag );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsapfs_container_key_bag_initialize(
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSAPFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	container_key_bag = (libfsapfs_container_key_bag_t *) 0x12345678UL;

	result = libfsapfs_container_key_bag_initialize(
	          &container_key_bag,
	          &error );

	container_key_bag = NULL;

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSAPFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if defined( HAVE_FSAPFS_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test libfsapfs_container_key_bag_initialize with malloc failing
		 */
		fsapfs_test_malloc_attempts_before_fail = test_number;

		result = libfsapfs_container_key_bag_initialize(
		          &container_key_bag,
		          &error );

		if( fsapfs_test_malloc_attempts_before_fail != -1 )
		{
			fsapfs_test_malloc_attempts_before_fail = -1;

			if( container_key_bag != NULL )
			{
				libfsapfs_container_key_bag_free(
				 &container_key_bag,
				 NULL );
			}
		}
		else
		{
			FSAPFS_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			FSAPFS_TEST_ASSERT_IS_NULL(
			 "container_key_bag",
			 container_key_bag );

			FSAPFS_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
	for( test_number = 0;
	     test_number < number_of_memset_fail_tests;
	     test_number++ )
	{
		/* Test libfsapfs_container_key_bag_initialize with memset failing
		 */
		fsapfs_test_memset_attempts_before_fail = test_number;

		result = libfsapfs_container_key_bag_initialize(
		          &container_key_bag,
		          &error );

		if( fsapfs_test_memset_attempts_before_fail != -1 )
		{
			fsapfs_test_memset_attempts_before_fail = -1;

			if( container_key_bag != NULL )
			{
				libfsapfs_container_key_bag_free(
				 &container_key_bag,
				 NULL );
			}
		}
		else
		{
			FSAPFS_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			FSAPFS_TEST_ASSERT_IS_NULL(
			 "container_key_bag",
			 container_key_bag );

			FSAPFS_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( HAVE_FSAPFS_TEST_MEMORY ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( container_key_bag != NULL )
	{
		libfsapfs_container_key_bag_free(
		 &container_key_bag,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfsapfs_container_key_bag_free function
 * Returns 1 if successful or 0 if not
 */
int fsapfs_test_container_key_bag_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libfsapfs_container_key_bag_free(
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSAPFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libfsapfs_container_key_bag_read_data function
 * Returns 1 if successful or 0 if not
 */
int fsapfs_test_container_key_bag_read_data(
     void )
{
	uint8_t volume_identifier[ 16 ] = {
		0xa0, 0xa1, 0xa2, 0xa3, 0xa4, 0xa5, 0xa6, 0xa7, 0xa8, 0xa9, 0xaa, 0xab, 0xac, 0xad, 0xae, 0xaf };
	uint8_t data[ 512 ];

	libcerror_error_t *error                         = NULL;
	libfsapfs_container_key_bag_t *container_key_bag = NULL;
	int result                                       = 0;

	/* Initialize test
	 */
	result = fsapfs_test_container_key_bag_build_data(
	          data,
	          512,
	          volume_identifier,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsapfs_container_key_bag_initialize(
	          &container_key_bag,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NOT_NULL(
	 "container_key_bag",
	 container_key_bag );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libfsapfs_container_key_bag_read_data(
	          container_key_bag,
	          data,
	          512,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsapfs_container_key_bag_read_data(
	          NULL,
	          data,
	          512,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSAPFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsapfs_container_key_bag_read_data(
	          container_key_bag,
	          NULL,
	          512,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSAPFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsapfs_container_key_bag_read_data(
	          container_key_bag,
	          data,
	          16,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSAPFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsapfs_container_key_bag_read_data(
	          container_key_bag,
	          data,
	          (size_t) SSIZE_MAX + 1,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSAPFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test checksum mismatch
	 */
	data[ 0 ] ^= 0xff;

	result = libfsapfs_container_key_bag_read_data(
	          container_key_bag,
	          data,
	          512,
	          &error );

	data[ 0 ] ^= 0xff;

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSAPFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test unsupported subtype
	 */
	data[ 28 ] = 1;

	result = libfsapfs_container_key_bag_read_data(
	          container_key_bag,
	          data,
	          512,
	          &error );

	data[ 28 ] = 0;

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSAPFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test non-matching object type returns 0
	 */
	data[ 24 ] = 0;

	result = libfsapfs_container_key_bag_read_data(
	          container_key_bag,
	          data,
	          512,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Clean up
	 */
	result = libfsapfs_container_key_bag_free(
	          &container_key_bag,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "container_key_bag",
	 container_key_bag );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( container_key_bag != NULL )
	{
		libfsapfs_container_key_bag_free(
		 &container_key_bag,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfsapfs_container_key_bag_read_file_io_handle function
 * Returns 1 if successful or 0 if not
 */
int fsapfs_test_container_key_bag_read_file_io_handle(
     void )
{
	uint8_t container_identifier[ 16 ] = {
		0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77, 0x88, 0x99, 0xaa, 0xbb, 0xcc, 0xdd, 0xee, 0xff, 0x01 };
	uint8_t volume_identifier[ 16 ]    = {
		0xa0, 0xa1, 0xa2, 0xa3, 0xa4, 0xa5, 0xa6, 0xa7, 0xa8, 0xa9, 0xaa, 0xab, 0xac, 0xad, 0xae, 0xaf };
	uint8_t encrypted_data[ 512 ];
	uint8_t plaintext_data[ 512 ];

	libbfio_handle_t *file_io_handle                 = NULL;
	libcerror_error_t *error                         = NULL;
	libfsapfs_container_key_bag_t *container_key_bag = NULL;
	libfsapfs_io_handle_t *io_handle                 = NULL;
	int result                                       = 0;

	/* Initialize test
	 */
	result = fsapfs_test_container_key_bag_build_data(
	          plaintext_data,
	          512,
	          volume_identifier,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsapfs_io_handle_initialize(
	          &io_handle,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	io_handle->bytes_per_sector = 512;

	result = libfsapfs_container_key_bag_initialize(
	          &container_key_bag,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test unencrypted container key bag
	 */
	result = fsapfs_test_open_file_io_handle(
	          &file_io_handle,
	          plaintext_data,
	          512,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsapfs_container_key_bag_read_file_io_handle(
	          container_key_bag,
	          io_handle,
	          file_io_handle,
	          0,
	          512,
	          container_identifier,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = fsapfs_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libfsapfs_container_key_bag_free(
	          &container_key_bag,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test encrypted container key bag
	 */
	result = fsapfs_test_container_key_bag_encrypt_xts(
	          container_identifier,
	          plaintext_data,
	          encrypted_data,
	          512,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_container_key_bag_initialize(
	          &container_key_bag,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = fsapfs_test_open_file_io_handle(
	          &file_io_handle,
	          encrypted_data,
	          512,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_container_key_bag_read_file_io_handle(
	          container_key_bag,
	          io_handle,
	          file_io_handle,
	          0,
	          512,
	          container_identifier,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsapfs_container_key_bag_read_file_io_handle(
	          NULL,
	          io_handle,
	          file_io_handle,
	          0,
	          512,
	          container_identifier,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSAPFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsapfs_container_key_bag_read_file_io_handle(
	          container_key_bag,
	          NULL,
	          file_io_handle,
	          0,
	          512,
	          container_identifier,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSAPFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	io_handle->bytes_per_sector = 0;

	result = libfsapfs_container_key_bag_read_file_io_handle(
	          container_key_bag,
	          io_handle,
	          file_io_handle,
	          0,
	          512,
	          container_identifier,
	          &error );

	io_handle->bytes_per_sector = 512;

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSAPFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsapfs_container_key_bag_read_file_io_handle(
	          container_key_bag,
	          io_handle,
	          file_io_handle,
	          0,
	          16,
	          container_identifier,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSAPFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsapfs_container_key_bag_read_file_io_handle(
	          container_key_bag,
	          io_handle,
	          NULL,
	          0,
	          512,
	          container_identifier,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSAPFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = fsapfs_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libfsapfs_container_key_bag_free(
	          &container_key_bag,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_io_handle_free(
	          &io_handle,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	if( container_key_bag != NULL )
	{
		libfsapfs_container_key_bag_free(
		 &container_key_bag,
		 NULL );
	}
	if( io_handle != NULL )
	{
		libfsapfs_io_handle_free(
		 &io_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfsapfs_container_key_bag_get_volume_key_bag_extent_by_identifier and
 * libfsapfs_container_key_bag_get_volume_master_key_by_identifier functions
 * Returns 1 if successful or 0 if not
 */
int fsapfs_test_container_key_bag_get_volume_keys(
     void )
{
	uint8_t expected_master_key[ 32 ] = {
		0x20, 0x21, 0x22, 0x23, 0x24, 0x25, 0x26, 0x27, 0x28, 0x29, 0x2a, 0x2b, 0x2c, 0x2d, 0x2e, 0x2f,
		0x30, 0x31, 0x32, 0x33, 0x34, 0x35, 0x36, 0x37, 0x38, 0x39, 0x3a, 0x3b, 0x3c, 0x3d, 0x3e, 0x3f };
	uint8_t other_identifier[ 16 ]    = {
		0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0a, 0x0b, 0x0c, 0x0d, 0x0e, 0x0f };
	uint8_t volume_identifier[ 16 ]   = {
		0xa0, 0xa1, 0xa2, 0xa3, 0xa4, 0xa5, 0xa6, 0xa7, 0xa8, 0xa9, 0xaa, 0xab, 0xac, 0xad, 0xae, 0xaf };
	uint8_t volume_key[ 32 ]          = {
		0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0a, 0x0b, 0x0c, 0x0d, 0x0e, 0x0f,
		0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17, 0x18, 0x19, 0x1a, 0x1b, 0x1c, 0x1d, 0x1e, 0x1f };
	uint8_t data[ 512 ];
	uint8_t master_key[ 32 ];

	libcerror_error_t *error                         = NULL;
	libfsapfs_container_key_bag_t *container_key_bag = NULL;
	uint64_t block_number                            = 0;
	uint64_t number_of_blocks                        = 0;
	int result                                       = 0;

	/* Initialize test
	 */
	result = fsapfs_test_container_key_bag_build_data(
	          data,
	          512,
	          volume_identifier,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_container_key_bag_initialize(
	          &container_key_bag,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_container_key_bag_read_data(
	          container_key_bag,
	          data,
	          512,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test get_volume_key_bag_extent_by_identifier regular cases
	 */
	result = libfsapfs_container_key_bag_get_volume_key_bag_extent_by_identifier(
	          container_key_bag,
	          volume_identifier,
	          &block_number,
	          &number_of_blocks,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_EQUAL_UINT64(
	 "block_number",
	 block_number,
	 (uint64_t) 42 );

	FSAPFS_TEST_ASSERT_EQUAL_UINT64(
	 "number_of_blocks",
	 number_of_blocks,
	 (uint64_t) 1 );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsapfs_container_key_bag_get_volume_key_bag_extent_by_identifier(
	          container_key_bag,
	          other_identifier,
	          &block_number,
	          &number_of_blocks,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test get_volume_key_bag_extent_by_identifier error cases
	 */
	result = libfsapfs_container_key_bag_get_volume_key_bag_extent_by_identifier(
	          NULL,
	          volume_identifier,
	          &block_number,
	          &number_of_blocks,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_container_key_bag_get_volume_key_bag_extent_by_identifier(
	          container_key_bag,
	          NULL,
	          &block_number,
	          &number_of_blocks,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_container_key_bag_get_volume_key_bag_extent_by_identifier(
	          container_key_bag,
	          volume_identifier,
	          NULL,
	          &number_of_blocks,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_container_key_bag_get_volume_key_bag_extent_by_identifier(
	          container_key_bag,
	          volume_identifier,
	          &block_number,
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test get_volume_master_key_by_identifier regular cases
	 */
	result = libfsapfs_container_key_bag_get_volume_master_key_by_identifier(
	          container_key_bag,
	          volume_identifier,
	          volume_key,
	          256,
	          master_key,
	          256,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          master_key,
	          expected_master_key,
	          32 );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libfsapfs_container_key_bag_get_volume_master_key_by_identifier(
	          container_key_bag,
	          other_identifier,
	          volume_key,
	          256,
	          master_key,
	          256,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test get_volume_master_key_by_identifier error cases
	 */
	result = libfsapfs_container_key_bag_get_volume_master_key_by_identifier(
	          NULL,
	          volume_identifier,
	          volume_key,
	          256,
	          master_key,
	          256,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_container_key_bag_get_volume_master_key_by_identifier(
	          container_key_bag,
	          NULL,
	          volume_key,
	          256,
	          master_key,
	          256,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_container_key_bag_get_volume_master_key_by_identifier(
	          container_key_bag,
	          volume_identifier,
	          NULL,
	          256,
	          master_key,
	          256,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = libfsapfs_container_key_bag_free(
	          &container_key_bag,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "container_key_bag",
	 container_key_bag );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( container_key_bag != NULL )
	{
		libfsapfs_container_key_bag_free(
		 &container_key_bag,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( __GNUC__ ) && !defined( LIBFSAPFS_DLL_IMPORT ) */

/* The main program
 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
int wmain(
     int argc FSAPFS_TEST_ATTRIBUTE_UNUSED,
     wchar_t * const argv[] FSAPFS_TEST_ATTRIBUTE_UNUSED )
#else
int main(
     int argc FSAPFS_TEST_ATTRIBUTE_UNUSED,
     char * const argv[] FSAPFS_TEST_ATTRIBUTE_UNUSED )
#endif
{
	FSAPFS_TEST_UNREFERENCED_PARAMETER( argc )
	FSAPFS_TEST_UNREFERENCED_PARAMETER( argv )

#if defined( __GNUC__ ) && !defined( LIBFSAPFS_DLL_IMPORT )

	FSAPFS_TEST_RUN(
	 "libfsapfs_container_key_bag_initialize",
	 fsapfs_test_container_key_bag_initialize );

	FSAPFS_TEST_RUN(
	 "libfsapfs_container_key_bag_free",
	 fsapfs_test_container_key_bag_free );

	FSAPFS_TEST_RUN(
	 "libfsapfs_container_key_bag_read_data",
	 fsapfs_test_container_key_bag_read_data );

	FSAPFS_TEST_RUN(
	 "libfsapfs_container_key_bag_read_file_io_handle",
	 fsapfs_test_container_key_bag_read_file_io_handle );

	FSAPFS_TEST_RUN(
	 "libfsapfs_container_key_bag_get_volume_keys",
	 fsapfs_test_container_key_bag_get_volume_keys );

#endif /* defined( __GNUC__ ) && !defined( LIBFSAPFS_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBFSAPFS_DLL_IMPORT )

on_error:
	return( EXIT_FAILURE );

#endif
}

