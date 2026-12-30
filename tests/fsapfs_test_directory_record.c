/*
 * Library directory_record type test program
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
#include <file_stream.h>
#include <memory.h>
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "fsapfs_test_libcerror.h"
#include "fsapfs_test_libfsapfs.h"
#include "fsapfs_test_libuna.h"
#include "fsapfs_test_macros.h"
#include "fsapfs_test_memory.h"
#include "fsapfs_test_unused.h"

#include "../libfsapfs/libfsapfs_directory_record.h"

uint8_t fsapfs_test_directory_record_key_data1[ 23 ] = {
	0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x90, 0x0b, 0x14, 0xbe, 0x9c, 0x2e, 0x66, 0x73, 0x65,
	0x76, 0x65, 0x6e, 0x74, 0x73, 0x64, 0x00 };

uint8_t fsapfs_test_directory_record_value_data1[ 18 ] = {
	0x10, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x43, 0xe3, 0x85, 0x4a, 0x54, 0x55, 0x52, 0x15,
	0x04, 0x00 };

#if defined( __GNUC__ ) && !defined( LIBFSAPFS_DLL_IMPORT )

/* Tests the libfsapfs_directory_record_initialize function
 * Returns 1 if successful or 0 if not
 */
int fsapfs_test_directory_record_initialize(
     void )
{
	libcerror_error_t *error                       = NULL;
	libfsapfs_directory_record_t *directory_record = NULL;
	int result                                     = 0;

#if defined( HAVE_FSAPFS_TEST_MEMORY )
	int number_of_malloc_fail_tests                = 1;
	int number_of_memset_fail_tests                = 1;
	int test_number                                = 0;
#endif

	/* Test regular cases
	 */
	result = libfsapfs_directory_record_initialize(
	          &directory_record,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NOT_NULL(
	 "directory_record",
	 directory_record );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsapfs_directory_record_free(
	          &directory_record,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "directory_record",
	 directory_record );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsapfs_directory_record_initialize(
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

	directory_record = (libfsapfs_directory_record_t *) 0x12345678UL;

	result = libfsapfs_directory_record_initialize(
	          &directory_record,
	          &error );

	directory_record = NULL;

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
		/* Test libfsapfs_directory_record_initialize with malloc failing
		 */
		fsapfs_test_malloc_attempts_before_fail = test_number;

		result = libfsapfs_directory_record_initialize(
		          &directory_record,
		          &error );

		if( fsapfs_test_malloc_attempts_before_fail != -1 )
		{
			fsapfs_test_malloc_attempts_before_fail = -1;

			if( directory_record != NULL )
			{
				libfsapfs_directory_record_free(
				 &directory_record,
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
			 "directory_record",
			 directory_record );

			FSAPFS_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
#if defined( OPTIMIZATION_DISABLED )
	for( test_number = 0;
	     test_number < number_of_memset_fail_tests;
	     test_number++ )
	{
		/* Test libfsapfs_directory_record_initialize with memset failing
		 */
		fsapfs_test_memset_attempts_before_fail = test_number;

		result = libfsapfs_directory_record_initialize(
		          &directory_record,
		          &error );

		if( fsapfs_test_memset_attempts_before_fail != -1 )
		{
			fsapfs_test_memset_attempts_before_fail = -1;

			if( directory_record != NULL )
			{
				libfsapfs_directory_record_free(
				 &directory_record,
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
			 "directory_record",
			 directory_record );

			FSAPFS_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( OPTIMIZATION_DISABLED ) */
#endif /* defined( HAVE_FSAPFS_TEST_MEMORY ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( directory_record != NULL )
	{
		libfsapfs_directory_record_free(
		 &directory_record,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfsapfs_directory_record_free function
 * Returns 1 if successful or 0 if not
 */
int fsapfs_test_directory_record_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libfsapfs_directory_record_free(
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

/* Tests the libfsapfs_directory_record_read_key_data function
 * Returns 1 if successful or 0 if not
 */
int fsapfs_test_directory_record_read_key_data(
     void )
{
	libcerror_error_t *error                       = NULL;
	libfsapfs_directory_record_t *directory_record = NULL;
	int result                                     = 0;

	/* Initialize test
	 */
	result = libfsapfs_directory_record_initialize(
	          &directory_record,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NOT_NULL(
	 "directory_record",
	 directory_record );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libfsapfs_directory_record_read_key_data(
	          directory_record,
	          fsapfs_test_directory_record_key_data1,
	          23,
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
	result = libfsapfs_directory_record_read_key_data(
	          NULL,
	          fsapfs_test_directory_record_key_data1,
	          23,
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

	result = libfsapfs_directory_record_read_key_data(
	          directory_record,
	          NULL,
	          23,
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

	result = libfsapfs_directory_record_read_key_data(
	          directory_record,
	          fsapfs_test_directory_record_key_data1,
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

	result = libfsapfs_directory_record_read_key_data(
	          directory_record,
	          fsapfs_test_directory_record_key_data1,
	          0,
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
	result = libfsapfs_directory_record_free(
	          &directory_record,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "directory_record",
	 directory_record );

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
	if( directory_record != NULL )
	{
		libfsapfs_directory_record_free(
		 &directory_record,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfsapfs_directory_record_read_value_data function
 * Returns 1 if successful or 0 if not
 */
int fsapfs_test_directory_record_read_value_data(
     void )
{
	libcerror_error_t *error                       = NULL;
	libfsapfs_directory_record_t *directory_record = NULL;
	int result                                     = 0;

	/* Initialize test
	 */
	result = libfsapfs_directory_record_initialize(
	          &directory_record,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NOT_NULL(
	 "directory_record",
	 directory_record );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libfsapfs_directory_record_read_value_data(
	          directory_record,
	          fsapfs_test_directory_record_value_data1,
	          18,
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
	result = libfsapfs_directory_record_read_value_data(
	          NULL,
	          fsapfs_test_directory_record_value_data1,
	          18,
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

	result = libfsapfs_directory_record_read_value_data(
	          directory_record,
	          NULL,
	          18,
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

	result = libfsapfs_directory_record_read_value_data(
	          directory_record,
	          fsapfs_test_directory_record_value_data1,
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

	result = libfsapfs_directory_record_read_value_data(
	          directory_record,
	          fsapfs_test_directory_record_value_data1,
	          0,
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
	result = libfsapfs_directory_record_free(
	          &directory_record,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "directory_record",
	 directory_record );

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
	if( directory_record != NULL )
	{
		libfsapfs_directory_record_free(
		 &directory_record,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfsapfs_directory_record_clone function
 * Returns 1 if successful or 0 if not
 */
int fsapfs_test_directory_record_clone(
     void )
{
	libcerror_error_t *error                                   = NULL;
	libfsapfs_directory_record_t *destination_directory_record = NULL;
	libfsapfs_directory_record_t *source_directory_record      = NULL;
	int result                                                 = 0;

#if defined( HAVE_FSAPFS_TEST_MEMORY )
	int number_of_malloc_fail_tests                            = 2;
	int number_of_memcpy_fail_tests                            = 2;
	int test_number                                            = 0;
#endif

	/* Initialize test
	 */
	result = libfsapfs_directory_record_initialize(
	          &source_directory_record,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NOT_NULL(
	 "source_directory_record",
	 source_directory_record );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsapfs_directory_record_read_key_data(
	          source_directory_record,
	          fsapfs_test_directory_record_key_data1,
	          23,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libfsapfs_directory_record_clone(
	          &destination_directory_record,
	          source_directory_record,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NOT_NULL(
	 "destination_directory_record",
	 destination_directory_record );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsapfs_directory_record_free(
	          &destination_directory_record,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "destination_directory_record",
	 destination_directory_record );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsapfs_directory_record_clone(
	          &destination_directory_record,
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "destination_directory_record",
	 destination_directory_record );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsapfs_directory_record_clone(
	          NULL,
	          source_directory_record,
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

	destination_directory_record = (libfsapfs_directory_record_t *) 0x12345678UL;

	result = libfsapfs_directory_record_clone(
	          &destination_directory_record,
	          source_directory_record,
	          &error );

	destination_directory_record = NULL;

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
		/* Test libfsapfs_directory_record_clone with malloc failing
		 */
		fsapfs_test_malloc_attempts_before_fail = test_number;

		result = libfsapfs_directory_record_clone(
		          &destination_directory_record,
		          source_directory_record,
		          &error );

		if( fsapfs_test_malloc_attempts_before_fail != -1 )
		{
			fsapfs_test_malloc_attempts_before_fail = -1;

			if( destination_directory_record != NULL )
			{
				libfsapfs_directory_record_free(
				 &destination_directory_record,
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
			 "destination_directory_record",
			 destination_directory_record );

			FSAPFS_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
#if defined( OPTIMIZATION_DISABLED )
	for( test_number = 0;
	     test_number < number_of_memcpy_fail_tests;
	     test_number++ )
	{
		/* Test libfsapfs_directory_record_clone with memcpy failing
		 */
		fsapfs_test_memcpy_attempts_before_fail = test_number;

		result = libfsapfs_directory_record_clone(
		          &destination_directory_record,
		          source_directory_record,
		          &error );

		if( fsapfs_test_memcpy_attempts_before_fail != -1 )
		{
			fsapfs_test_memcpy_attempts_before_fail = -1;

			if( destination_directory_record != NULL )
			{
				libfsapfs_directory_record_free(
				 &destination_directory_record,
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
			 "destination_directory_record",
			 destination_directory_record );

			FSAPFS_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( OPTIMIZATION_DISABLED ) */
#endif /* defined( HAVE_FSAPFS_TEST_MEMORY ) */

	/* Clean up
	 */
	result = libfsapfs_directory_record_free(
	          &source_directory_record,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "source_directory_record",
	 source_directory_record );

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
	if( destination_directory_record != NULL )
	{
		libfsapfs_directory_record_free(
		 &destination_directory_record,
		 NULL );
	}
	if( source_directory_record != NULL )
	{
		libfsapfs_directory_record_free(
		 &source_directory_record,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfsapfs_directory_record getter and compare functions
 * Returns 1 if successful or 0 if not
 */
int fsapfs_test_directory_record_getters(
     void )
{
	uint8_t utf8_name[ 16 ];
	uint16_t utf16_name[ 16 ];
	uint8_t utf8_equal[ 10 ]   = { '.', 'f', 's', 'e', 'v', 'e', 'n', 't', 's', 'd' };
	uint8_t utf8_less[ 4 ]     = { 'a', 'a', 'a', 'a' };
	uint16_t utf16_equal[ 10 ] = { '.', 'f', 's', 'e', 'v', 'e', 'n', 't', 's', 'd' };
	uint16_t utf16_less[ 4 ]   = { 'a', 'a', 'a', 'a' };
	uint8_t value_with_ext[ 32 ] = {
		0x10, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
		0x43, 0xe3, 0x85, 0x4a, 0x54, 0x55, 0x52, 0x15,
		0x04, 0x00,
		0x01, 0x00, 0x04, 0x00,
		0x01, 0x00, 0x04, 0x00,
		0x01, 0x02, 0x03, 0x04, 0x00, 0x00 };
	uint8_t value_bad_ext[ 32 ] = {
		0x10, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
		0x43, 0xe3, 0x85, 0x4a, 0x54, 0x55, 0x52, 0x15,
		0x04, 0x00,
		0x01, 0x00, 0x04, 0x00,
		0x7f, 0x00, 0x04, 0x00,
		0x01, 0x02, 0x03, 0x04, 0x00, 0x00 };

	libcerror_error_t *error                       = NULL;
	libfsapfs_directory_record_t *directory_record = NULL;
	size_t string_size                             = 0;
	uint64_t identifier                            = 0;
	int64_t added_time                             = 0;
	int result                                     = 0;

	/* Initialize test
	 */
	result = libfsapfs_directory_record_initialize(
	          &directory_record,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsapfs_directory_record_read_key_data(
	          directory_record,
	          fsapfs_test_directory_record_key_data1,
	          23,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsapfs_directory_record_read_value_data(
	          directory_record,
	          value_with_ext,
	          32,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsapfs_directory_record_read_value_data(
	          directory_record,
	          value_bad_ext,
	          32,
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

	/* Test get_identifier
	 */
	result = libfsapfs_directory_record_get_identifier(
	          directory_record,
	          &identifier,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_EQUAL_UINT64(
	 "identifier",
	 identifier,
	 (uint64_t) 16 );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsapfs_directory_record_get_identifier(
	          NULL,
	          &identifier,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_directory_record_get_identifier(
	          directory_record,
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test get_utf8_name_size and get_utf8_name
	 */
	result = libfsapfs_directory_record_get_utf8_name_size(
	          directory_record,
	          &string_size,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_EQUAL_SIZE(
	 "string_size",
	 string_size,
	 (size_t) 11 );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsapfs_directory_record_get_utf8_name(
	          directory_record,
	          utf8_name,
	          16,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          utf8_name,
	          ".fseventsd",
	          11 );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libfsapfs_directory_record_get_utf8_name_size(
	          NULL,
	          &string_size,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_directory_record_get_utf8_name(
	          NULL,
	          utf8_name,
	          16,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test compare_name_with_utf8_string
	 */
	result = libfsapfs_directory_record_compare_name_with_utf8_string(
	          directory_record,
	          utf8_equal,
	          10,
	          directory_record->name_hash,
	          0,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_EQUAL );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsapfs_directory_record_compare_name_with_utf8_string(
	          directory_record,
	          utf8_less,
	          4,
	          1,
	          0,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_LESS );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsapfs_directory_record_compare_name_with_utf8_string(
	          directory_record,
	          utf8_less,
	          4,
	          0,
	          0,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_GREATER );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsapfs_directory_record_compare_name_with_utf8_string(
	          directory_record,
	          utf8_less,
	          4,
	          0xffffffffUL,
	          0,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_GREATER );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsapfs_directory_record_compare_name_with_utf8_string(
	          NULL,
	          utf8_equal,
	          10,
	          0,
	          0,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test get_utf16_name_size and get_utf16_name
	 */
	result = libfsapfs_directory_record_get_utf16_name_size(
	          directory_record,
	          &string_size,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_EQUAL_SIZE(
	 "string_size",
	 string_size,
	 (size_t) 11 );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsapfs_directory_record_get_utf16_name(
	          directory_record,
	          utf16_name,
	          16,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsapfs_directory_record_get_utf16_name_size(
	          NULL,
	          &string_size,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_directory_record_get_utf16_name(
	          NULL,
	          utf16_name,
	          16,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test compare_name_with_utf16_string
	 */
	result = libfsapfs_directory_record_compare_name_with_utf16_string(
	          directory_record,
	          utf16_equal,
	          10,
	          directory_record->name_hash,
	          0,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_EQUAL );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsapfs_directory_record_compare_name_with_utf16_string(
	          directory_record,
	          utf16_less,
	          4,
	          1,
	          0,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_LESS );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsapfs_directory_record_compare_name_with_utf16_string(
	          directory_record,
	          utf16_less,
	          4,
	          0,
	          0,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_GREATER );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsapfs_directory_record_compare_name_with_utf16_string(
	          directory_record,
	          utf16_less,
	          4,
	          0xffffffffUL,
	          0,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_GREATER );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsapfs_directory_record_compare_name_with_utf16_string(
	          NULL,
	          utf16_equal,
	          10,
	          0,
	          0,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test get_added_time
	 */
	result = libfsapfs_directory_record_get_added_time(
	          directory_record,
	          &added_time,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsapfs_directory_record_get_added_time(
	          NULL,
	          &added_time,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_directory_record_get_added_time(
	          directory_record,
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = libfsapfs_directory_record_free(
	          &directory_record,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "directory_record",
	 directory_record );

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
	if( directory_record != NULL )
	{
		libfsapfs_directory_record_free(
		 &directory_record,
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
	 "libfsapfs_directory_record_initialize",
	 fsapfs_test_directory_record_initialize );

	FSAPFS_TEST_RUN(
	 "libfsapfs_directory_record_free",
	 fsapfs_test_directory_record_free );

	FSAPFS_TEST_RUN(
	 "libfsapfs_directory_record_clone",
	 fsapfs_test_directory_record_clone );

	FSAPFS_TEST_RUN(
	 "libfsapfs_directory_record_read_key_data",
	 fsapfs_test_directory_record_read_key_data );

	FSAPFS_TEST_RUN(
	 "libfsapfs_directory_record_read_value_data",
	 fsapfs_test_directory_record_read_value_data );

	FSAPFS_TEST_RUN(
	 "libfsapfs_directory_record_getters",
	 fsapfs_test_directory_record_getters );

#endif /* defined( __GNUC__ ) && !defined( LIBFSAPFS_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBFSAPFS_DLL_IMPORT )

on_error:
	return( EXIT_FAILURE );

#endif
}

