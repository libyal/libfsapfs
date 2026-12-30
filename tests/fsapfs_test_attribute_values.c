/*
 * Library attribute_values type test program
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

#include "../libfsapfs/libfsapfs_attribute_values.h"

/* fsapfs_file_system_btree_key_extended_attribute
 * File system identifier 0x1122334455667788
 * Name "test" of 4 bytes
 */
uint8_t fsapfs_test_attribute_values_key1[ 14 ] = {
	/* fsapfs_file_system_btree_key_extended_attribute
	 */
	0x88, 0x77, 0x66, 0x55, 0x44, 0x33, 0x22, 0x11,
	/* Name size
	 */
	0x04, 0x00
	/* Name
	 */
	/* 't', 'e', 's', 't'
	 */
};

/* fsapfs_file_system_btree_key_extended_attribute
 * With an out-of-bounds name size
 */
uint8_t fsapfs_test_attribute_values_key2[ 12 ] = {
	/* fsapfs_file_system_btree_key_extended_attribute
	 */
	0x88, 0x77, 0x66, 0x55, 0x44, 0x33, 0x22, 0x11,
	/* Name size
	 */
	0x00, 0x10
	/* Name
	 */
	/* 0x00, 0x00
	 */
};

/* fsapfs_file_system_btree_value_extended_attribute
 * Value is stored inline (flags 0x0002) and consists of 8 bytes
 */
uint8_t fsapfs_test_attribute_values_value1[ 12 ] = {
	/* fsapfs_file_system_btree_value_extended_attribute
	 */
	0x02, 0x00,
	0x08, 0x00,
	/* Data
	 */
	0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08
};

/* fsapfs_file_system_btree_value_extended_attribute
 * Value is a data stream (flags 0x0001)
 * Data stream identifier 0x1234567890abcdef
 * Used size 0x1000 (4096 bytes)
 * Allocated size 0x1100 (4352 bytes)
 * Encryption identifier 4
 */
uint8_t fsapfs_test_attribute_values_value2[ 52 ] = {
	/* fsapfs_file_system_btree_value_extended_attribute
	 */
	0x01, 0x00,
	0x30, 0x00,
	/* fsapfs_file_system_extended_attribute_data_stream
	 */
	0xef, 0xcd, 0xab, 0x90, 0x78, 0x56, 0x34, 0x12,
	0x00, 0x10, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x11, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x04, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
};

/* fsapfs_file_system_btree_value_extended_attribute
 * With an out-of-bounds data size
 */
uint8_t fsapfs_test_attribute_values_value3[ 6 ] = {
	0x02, 0x00,
	0x00, 0x10,
	0x00, 0x00
};

/* The test value data
 */
uint8_t fsapfs_test_attribute_values_name_data[ 4 ] = {
	't', 'e', 's', 't' };

#if defined( __GNUC__ ) && !defined( LIBFSAPFS_DLL_IMPORT )

/* Tests the libfsapfs_attribute_values_initialize function
 * Returns 1 if successful or 0 if not
 */
int fsapfs_test_attribute_values_initialize(
     void )
{
	libcerror_error_t *error                       = NULL;
	libfsapfs_attribute_values_t *attribute_values = NULL;
	int result                                     = 0;

#if defined( HAVE_FSAPFS_TEST_MEMORY )
	int number_of_malloc_fail_tests                = 1;
	int number_of_memset_fail_tests                = 1;
	int test_number                                = 0;
#endif

	/* Test regular cases
	 */
	result                                         = libfsapfs_attribute_values_initialize(
	          &attribute_values,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NOT_NULL(
	 "attribute_values",
	 attribute_values );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsapfs_attribute_values_free(
	          &attribute_values,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "attribute_values",
	 attribute_values );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsapfs_attribute_values_initialize(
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

	attribute_values = (libfsapfs_attribute_values_t *) 0x12345678UL;

	result = libfsapfs_attribute_values_initialize(
	          &attribute_values,
	          &error );

	attribute_values = NULL;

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
		/* Test libfsapfs_attribute_values_initialize with malloc failing
		 */
		fsapfs_test_malloc_attempts_before_fail = test_number;

		result = libfsapfs_attribute_values_initialize(
		          &attribute_values,
		          &error );

		if( fsapfs_test_malloc_attempts_before_fail != -1 )
		{
			fsapfs_test_malloc_attempts_before_fail = -1;

			if( attribute_values != NULL )
			{
				libfsapfs_attribute_values_free(
				 &attribute_values,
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
			 "attribute_values",
			 attribute_values );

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
		/* Test libfsapfs_attribute_values_initialize with memset failing
		 */
		fsapfs_test_memset_attempts_before_fail = test_number;

		result = libfsapfs_attribute_values_initialize(
		          &attribute_values,
		          &error );

		if( fsapfs_test_memset_attempts_before_fail != -1 )
		{
			fsapfs_test_memset_attempts_before_fail = -1;

			if( attribute_values != NULL )
			{
				libfsapfs_attribute_values_free(
				 &attribute_values,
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
			 "attribute_values",
			 attribute_values );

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
	if( attribute_values != NULL )
	{
		libfsapfs_attribute_values_free(
		 &attribute_values,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfsapfs_attribute_values_free function
 * Returns 1 if successful or 0 if not
 */
int fsapfs_test_attribute_values_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libfsapfs_attribute_values_free(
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

/* Tests the libfsapfs_attribute_values_read_key_data function
 * Returns 1 if successful or 0 if not
 */
int fsapfs_test_attribute_values_read_key_data(
     void )
{
	libcerror_error_t *error                       = NULL;
	libfsapfs_attribute_values_t *attribute_values = NULL;
	int result                                     = 0;

#if defined( HAVE_FSAPFS_TEST_MEMORY )
	int number_of_memcpy_fail_tests                = 1;
	int number_of_malloc_fail_tests                = 1;
	int test_number                                = 0;
#endif

	/* Initialize test
	 */
	result                                         = libfsapfs_attribute_values_initialize(
	          &attribute_values,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NOT_NULL(
	 "attribute_values",
	 attribute_values );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libfsapfs_attribute_values_read_key_data(
	          attribute_values,
	          fsapfs_test_attribute_values_key1,
	          sizeof( fsapfs_test_attribute_values_key1 ),
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	FSAPFS_TEST_ASSERT_EQUAL_UINT16(
	 "attribute_values->name_size",
	 attribute_values->name_size,
	 4 );

	FSAPFS_TEST_ASSERT_IS_NOT_NULL(
	 "attribute_values->name",
	 attribute_values->name );

	/* Test error cases
	 */
	result = libfsapfs_attribute_values_read_key_data(
	          NULL,
	          fsapfs_test_attribute_values_key1,
	          sizeof( fsapfs_test_attribute_values_key1 ),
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

	result = libfsapfs_attribute_values_read_key_data(
	          attribute_values,
	          fsapfs_test_attribute_values_key1,
	          sizeof( fsapfs_test_attribute_values_key1 ),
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

	result = libfsapfs_attribute_values_free(
	          &attribute_values,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "attribute_values",
	 attribute_values );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsapfs_attribute_values_initialize(
	          &attribute_values,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NOT_NULL(
	 "attribute_values",
	 attribute_values );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsapfs_attribute_values_read_key_data(
	          attribute_values,
	          NULL,
	          sizeof( fsapfs_test_attribute_values_key1 ),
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

	result = libfsapfs_attribute_values_read_key_data(
	          attribute_values,
	          fsapfs_test_attribute_values_key1,
	          10,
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

	result = libfsapfs_attribute_values_read_key_data(
	          attribute_values,
	          fsapfs_test_attribute_values_key2,
	          sizeof( fsapfs_test_attribute_values_key2 ),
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

#if defined( HAVE_FSAPFS_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test libfsapfs_attribute_values_read_key_data with malloc failing
		 */
		fsapfs_test_malloc_attempts_before_fail = test_number;

		result = libfsapfs_attribute_values_read_key_data(
		          attribute_values,
		          fsapfs_test_attribute_values_key1,
		          sizeof( fsapfs_test_attribute_values_key1 ),
		          &error );

		if( fsapfs_test_malloc_attempts_before_fail != -1 )
		{
			fsapfs_test_malloc_attempts_before_fail = -1;
		}
		else
		{
			FSAPFS_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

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
		/* Test libfsapfs_attribute_values_read_key_data with memcpy failing
		 */
		fsapfs_test_memcpy_attempts_before_fail = test_number;

		result = libfsapfs_attribute_values_read_key_data(
		          attribute_values,
		          fsapfs_test_attribute_values_key1,
		          sizeof( fsapfs_test_attribute_values_key1 ),
		          &error );

		if( fsapfs_test_memcpy_attempts_before_fail != -1 )
		{
			fsapfs_test_memcpy_attempts_before_fail = -1;
		}
		else
		{
			FSAPFS_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			FSAPFS_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( OPTIMIZATION_DISABLED ) */
#endif /* defined( HAVE_FSAPFS_TEST_MEMORY ) */

	result = libfsapfs_attribute_values_free(
	          &attribute_values,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "attribute_values",
	 attribute_values );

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
	if( attribute_values != NULL )
	{
		libfsapfs_attribute_values_free(
		 &attribute_values,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfsapfs_attribute_values_read_value_data function
 * Returns 1 if successful or 0 if not
 */
int fsapfs_test_attribute_values_read_value_data(
     void )
{
	libcerror_error_t *error                       = NULL;
	libfsapfs_attribute_values_t *attribute_values = NULL;
	int result                                     = 0;

#if defined( HAVE_FSAPFS_TEST_MEMORY )
	int number_of_memcpy_fail_tests                = 1;
	int number_of_malloc_fail_tests                = 1;
	int test_number                                = 0;
#endif

	/* Initialize test
	 */
	result                                         = libfsapfs_attribute_values_initialize(
	          &attribute_values,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NOT_NULL(
	 "attribute_values",
	 attribute_values );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libfsapfs_attribute_values_read_value_data(
	          attribute_values,
	          fsapfs_test_attribute_values_value1,
	          sizeof( fsapfs_test_attribute_values_value1 ),
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	FSAPFS_TEST_ASSERT_EQUAL_UINT16(
	 "attribute_values->flags",
	 attribute_values->flags,
	 0x0002 );

	FSAPFS_TEST_ASSERT_EQUAL_UINT64(
	 "attribute_values->value_data_size",
	 (uint64_t) attribute_values->value_data_size,
	 (uint64_t) 8 );

	FSAPFS_TEST_ASSERT_IS_NOT_NULL(
	 "attribute_values->value_data",
	 attribute_values->value_data );

	/* Test error cases
	 */
	result = libfsapfs_attribute_values_read_value_data(
	          attribute_values,
	          fsapfs_test_attribute_values_value1,
	          sizeof( fsapfs_test_attribute_values_value1 ),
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

	result = libfsapfs_attribute_values_free(
	          &attribute_values,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "attribute_values",
	 attribute_values );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsapfs_attribute_values_initialize(
	          &attribute_values,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NOT_NULL(
	 "attribute_values",
	 attribute_values );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsapfs_attribute_values_read_value_data(
	          attribute_values,
	          fsapfs_test_attribute_values_value2,
	          sizeof( fsapfs_test_attribute_values_value2 ),
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	FSAPFS_TEST_ASSERT_EQUAL_UINT16(
	 "attribute_values->flags",
	 attribute_values->flags,
	 0x0001 );

	FSAPFS_TEST_ASSERT_EQUAL_UINT64(
	 "attribute_values->value_data_stream_identifier",
	 attribute_values->value_data_stream_identifier,
	 0x1234567890abcdefUL );

	FSAPFS_TEST_ASSERT_EQUAL_UINT64(
	 "attribute_values->value_data_size",
	 (uint64_t) attribute_values->value_data_size,
	 0x1000UL );

	/* Test error cases
	 */
	result = libfsapfs_attribute_values_read_value_data(
	          NULL,
	          fsapfs_test_attribute_values_value2,
	          sizeof( fsapfs_test_attribute_values_value2 ),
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

	result = libfsapfs_attribute_values_free(
	          &attribute_values,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "attribute_values",
	 attribute_values );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsapfs_attribute_values_initialize(
	          &attribute_values,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NOT_NULL(
	 "attribute_values",
	 attribute_values );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsapfs_attribute_values_read_value_data(
	          attribute_values,
	          NULL,
	          sizeof( fsapfs_test_attribute_values_value1 ),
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

	result = libfsapfs_attribute_values_read_value_data(
	          attribute_values,
	          fsapfs_test_attribute_values_value1,
	          10,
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

	result = libfsapfs_attribute_values_read_value_data(
	          attribute_values,
	          fsapfs_test_attribute_values_value3,
	          sizeof( fsapfs_test_attribute_values_value3 ),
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

#if defined( HAVE_FSAPFS_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test libfsapfs_attribute_values_read_value_data with malloc failing
		 */
		fsapfs_test_malloc_attempts_before_fail = test_number;

		result = libfsapfs_attribute_values_read_value_data(
		          attribute_values,
		          fsapfs_test_attribute_values_value1,
		          sizeof( fsapfs_test_attribute_values_value1 ),
		          &error );

		if( fsapfs_test_malloc_attempts_before_fail != -1 )
		{
			fsapfs_test_malloc_attempts_before_fail = -1;
		}
		else
		{
			FSAPFS_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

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
		/* Test libfsapfs_attribute_values_read_value_data with memcpy failing
		 */
		fsapfs_test_memcpy_attempts_before_fail = test_number;

		result = libfsapfs_attribute_values_read_value_data(
		          attribute_values,
		          fsapfs_test_attribute_values_value1,
		          sizeof( fsapfs_test_attribute_values_value1 ),
		          &error );

		if( fsapfs_test_memcpy_attempts_before_fail != -1 )
		{
			fsapfs_test_memcpy_attempts_before_fail = -1;
		}
		else
		{
			FSAPFS_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			FSAPFS_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( OPTIMIZATION_DISABLED ) */
#endif /* defined( HAVE_FSAPFS_TEST_MEMORY ) */

	result = libfsapfs_attribute_values_free(
	          &attribute_values,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "attribute_values",
	 attribute_values );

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
	if( attribute_values != NULL )
	{
		libfsapfs_attribute_values_free(
		 &attribute_values,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfsapfs_attribute_values_compare_name_with_utf8_string function
 * Returns 1 if successful or 0 if not
 */
int fsapfs_test_attribute_values_compare_name_with_utf8_string(
     void )
{
	const uint8_t *less_string                     = NULL;
	const uint8_t *greater_string                  = NULL;
	libcerror_error_t *error                       = NULL;
	libfsapfs_attribute_values_t *attribute_values = NULL;
	size_t string_length                           = 0;
	int result                                     = 0;
	static uint8_t equal_string[ 5 ]               = {
		't', 'e', 's', 't', 0 };

	less_string                                    = (const uint8_t *) "ab";
	greater_string                                 = (const uint8_t *) "zst";
	string_length                                  = 2;

	/* Initialize test
	 */
	result                                         = libfsapfs_attribute_values_initialize(
	          &attribute_values,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NOT_NULL(
	 "attribute_values",
	 attribute_values );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	attribute_values->name      = (uint8_t *) equal_string;
	attribute_values->name_size = 4;

	/* Test regular cases
	 */
	result = libfsapfs_attribute_values_compare_name_with_utf8_string(
	          attribute_values,
	          fsapfs_test_attribute_values_name_data,
	          sizeof( fsapfs_test_attribute_values_name_data ),
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_EQUAL );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsapfs_attribute_values_compare_name_with_utf8_string(
	          attribute_values,
	          less_string,
	          string_length,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_LESS );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsapfs_attribute_values_compare_name_with_utf8_string(
	          attribute_values,
	          greater_string,
	          3,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_GREATER );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsapfs_attribute_values_compare_name_with_utf8_string(
	          NULL,
	          fsapfs_test_attribute_values_name_data,
	          sizeof( fsapfs_test_attribute_values_name_data ),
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

	if( attribute_values != NULL )
	{
		attribute_values->name      = NULL;
		attribute_values->name_size = 0;
	}

	result = libfsapfs_attribute_values_free(
	          &attribute_values,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "attribute_values",
	 attribute_values );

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
	if( attribute_values != NULL )
	{
		attribute_values->name      = NULL;
		attribute_values->name_size = 0;

		libfsapfs_attribute_values_free(
		 &attribute_values,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfsapfs_attribute_values_get_utf8_name_size function
 * Returns 1 if successful or 0 if not
 */
int fsapfs_test_attribute_values_get_utf8_name_size(
     void )
{
	libcerror_error_t *error                       = NULL;
	libfsapfs_attribute_values_t *attribute_values = NULL;
	size_t utf8_string_size                        = 0;
	int result                                     = 0;
	static uint8_t name[ 5 ]                       = {
		't', 'e', 's', 't', 0 };

	/* Initialize test
	 */
	result                                         = libfsapfs_attribute_values_initialize(
	          &attribute_values,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NOT_NULL(
	 "attribute_values",
	 attribute_values );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	attribute_values->name      = (uint8_t *) name;
	attribute_values->name_size = 4;

	/* Test regular cases
	 */
	result = libfsapfs_attribute_values_get_utf8_name_size(
	          attribute_values,
	          &utf8_string_size,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	FSAPFS_TEST_ASSERT_EQUAL_SIZE(
	 "utf8_string_size",
	 utf8_string_size,
	 (size_t) 5 );

	/* Test error cases
	 */
	result = libfsapfs_attribute_values_get_utf8_name_size(
	          NULL,
	          &utf8_string_size,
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

	attribute_values->name      = NULL;
	attribute_values->name_size = 0;

	result = libfsapfs_attribute_values_free(
	          &attribute_values,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "attribute_values",
	 attribute_values );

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
	if( attribute_values != NULL )
	{
		attribute_values->name      = NULL;
		attribute_values->name_size = 0;

		libfsapfs_attribute_values_free(
		 &attribute_values,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfsapfs_attribute_values_get_utf8_name function
 * Returns 1 if successful or 0 if not
 */
int fsapfs_test_attribute_values_get_utf8_name(
     void )
{
	libcerror_error_t *error                       = NULL;
	libfsapfs_attribute_values_t *attribute_values = NULL;
	uint8_t utf8_string[ 6 ]                       = { 0 };
	int result                                     = 0;
	static uint8_t name[ 5 ]                       = {
		't', 'e', 's', 't', 0 };

	/* Initialize test
	 */
	result                                         = libfsapfs_attribute_values_initialize(
	          &attribute_values,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NOT_NULL(
	 "attribute_values",
	 attribute_values );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	attribute_values->name      = (uint8_t *) name;
	attribute_values->name_size = 4;

	/* Test regular cases
	 */
	result = libfsapfs_attribute_values_get_utf8_name(
	          attribute_values,
	          utf8_string,
	          sizeof( utf8_string ),
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "utf8_string[ 0 ]",
	 utf8_string[ 0 ],
	 't' );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "utf8_string[ 3 ]",
	 utf8_string[ 3 ],
	 't' );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "utf8_string[ 4 ]",
	 utf8_string[ 4 ],
	 0 );

	/* Test error cases
	 */
	result = libfsapfs_attribute_values_get_utf8_name(
	          NULL,
	          utf8_string,
	          sizeof( utf8_string ),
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

	result = libfsapfs_attribute_values_get_utf8_name(
	          attribute_values,
	          utf8_string,
	          4,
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

	attribute_values->name      = NULL;
	attribute_values->name_size = 0;

	result = libfsapfs_attribute_values_free(
	          &attribute_values,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "attribute_values",
	 attribute_values );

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
	if( attribute_values != NULL )
	{
		attribute_values->name      = NULL;
		attribute_values->name_size = 0;

		libfsapfs_attribute_values_free(
		 &attribute_values,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfsapfs_attribute_values_compare_name_with_utf16_string function
 * Returns 1 if successful or 0 if not
 */
int fsapfs_test_attribute_values_compare_name_with_utf16_string(
     void )
{
	libcerror_error_t *error                       = NULL;
	libfsapfs_attribute_values_t *attribute_values = NULL;
	int result                                     = 0;
	static uint16_t equal_string[ 5 ]              = {
		't', 'e', 's', 't', 0 };

	static uint16_t greater_string[ 4 ]            = {
		'z', 't', 't', 0 };

	static uint16_t less_string[ 3 ]               = {
		'a', 'b', 0 };

	/* Initialize test
	 */
	result                                         = libfsapfs_attribute_values_initialize(
	          &attribute_values,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NOT_NULL(
	 "attribute_values",
	 attribute_values );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	attribute_values->name      = (uint8_t *) fsapfs_test_attribute_values_name_data;
	attribute_values->name_size = 4;

	/* Test regular cases
	 */
	result = libfsapfs_attribute_values_compare_name_with_utf16_string(
	          attribute_values,
	          equal_string,
	          4,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_EQUAL );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsapfs_attribute_values_compare_name_with_utf16_string(
	          attribute_values,
	          less_string,
	          2,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_LESS );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsapfs_attribute_values_compare_name_with_utf16_string(
	          attribute_values,
	          greater_string,
	          3,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_GREATER );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsapfs_attribute_values_compare_name_with_utf16_string(
	          NULL,
	          equal_string,
	          4,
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

	attribute_values->name      = NULL;
	attribute_values->name_size = 0;

	result = libfsapfs_attribute_values_free(
	          &attribute_values,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "attribute_values",
	 attribute_values );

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
	if( attribute_values != NULL )
	{
		attribute_values->name      = NULL;
		attribute_values->name_size = 0;

		libfsapfs_attribute_values_free(
		 &attribute_values,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfsapfs_attribute_values_get_utf16_name_size function
 * Returns 1 if successful or 0 if not
 */
int fsapfs_test_attribute_values_get_utf16_name_size(
     void )
{
	libcerror_error_t *error                       = NULL;
	libfsapfs_attribute_values_t *attribute_values = NULL;
	size_t utf16_string_size                       = 0;
	int result                                     = 0;
	static uint8_t name[ 5 ]                       = {
		't', 'e', 's', 't', 0 };

	/* Initialize test
	 */
	result                                         = libfsapfs_attribute_values_initialize(
	          &attribute_values,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NOT_NULL(
	 "attribute_values",
	 attribute_values );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	attribute_values->name      = (uint8_t *) name;
	attribute_values->name_size = 4;

	/* Test regular cases
	 */
	result = libfsapfs_attribute_values_get_utf16_name_size(
	          attribute_values,
	          &utf16_string_size,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	FSAPFS_TEST_ASSERT_EQUAL_SIZE(
	 "utf16_string_size",
	 utf16_string_size,
	 (size_t) 5 );

	/* Test error cases
	 */
	result = libfsapfs_attribute_values_get_utf16_name_size(
	          NULL,
	          &utf16_string_size,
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

	attribute_values->name      = NULL;
	attribute_values->name_size = 0;

	result = libfsapfs_attribute_values_free(
	          &attribute_values,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "attribute_values",
	 attribute_values );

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
	if( attribute_values != NULL )
	{
		attribute_values->name      = NULL;
		attribute_values->name_size = 0;

		libfsapfs_attribute_values_free(
		 &attribute_values,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfsapfs_attribute_values_get_utf16_name function
 * Returns 1 if successful or 0 if not
 */
int fsapfs_test_attribute_values_get_utf16_name(
     void )
{
	libcerror_error_t *error                       = NULL;
	libfsapfs_attribute_values_t *attribute_values = NULL;
	uint16_t utf16_string[ 6 ]                     = { 0 };
	int result                                     = 0;
	static uint8_t name[ 5 ]                       = {
		't', 'e', 's', 't', 0 };

	/* Initialize test
	 */
	result                                         = libfsapfs_attribute_values_initialize(
	          &attribute_values,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NOT_NULL(
	 "attribute_values",
	 attribute_values );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	attribute_values->name      = (uint8_t *) name;
	attribute_values->name_size = 4;

	/* Test regular cases
	 */
	result = libfsapfs_attribute_values_get_utf16_name(
	          attribute_values,
	          utf16_string,
	          sizeof( utf16_string ),
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	FSAPFS_TEST_ASSERT_EQUAL_UINT16(
	 "utf16_string[ 0 ]",
	 utf16_string[ 0 ],
	 't' );

	FSAPFS_TEST_ASSERT_EQUAL_UINT16(
	 "utf16_string[ 3 ]",
	 utf16_string[ 3 ],
	 't' );

	FSAPFS_TEST_ASSERT_EQUAL_UINT16(
	 "utf16_string[ 4 ]",
	 utf16_string[ 4 ],
	 0 );

	/* Test error cases
	 */
	result = libfsapfs_attribute_values_get_utf16_name(
	          NULL,
	          utf16_string,
	          sizeof( utf16_string ),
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

	result = libfsapfs_attribute_values_get_utf16_name(
	          attribute_values,
	          utf16_string,
	          4,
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

	attribute_values->name      = NULL;
	attribute_values->name_size = 0;

	result = libfsapfs_attribute_values_free(
	          &attribute_values,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "attribute_values",
	 attribute_values );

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
	if( attribute_values != NULL )
	{
		attribute_values->name      = NULL;
		attribute_values->name_size = 0;

		libfsapfs_attribute_values_free(
		 &attribute_values,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfsapfs_attribute_values_get_number_of_extents function
 * Returns 1 if successful or 0 if not
 */
int fsapfs_test_attribute_values_get_number_of_extents(
     void )
{
	libcerror_error_t *error                       = NULL;
	libfsapfs_attribute_values_t *attribute_values = NULL;
	int number_of_extents                          = 999;
	int result                                     = 0;

	/* Initialize test
	 */
	result                                         = libfsapfs_attribute_values_initialize(
	          &attribute_values,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NOT_NULL(
	 "attribute_values",
	 attribute_values );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libfsapfs_attribute_values_get_number_of_extents(
	          attribute_values,
	          &number_of_extents,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "number_of_extents",
	 number_of_extents,
	 0 );

	/* Test error cases
	 */
	result = libfsapfs_attribute_values_get_number_of_extents(
	          NULL,
	          &number_of_extents,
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

	result = libfsapfs_attribute_values_get_number_of_extents(
	          attribute_values,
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

	result = libfsapfs_attribute_values_free(
	          &attribute_values,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "attribute_values",
	 attribute_values );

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
	if( attribute_values != NULL )
	{
		libfsapfs_attribute_values_free(
		 &attribute_values,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfsapfs_attribute_values_get_extent_by_index function
 * Returns 1 if successful or 0 if not
 */
int fsapfs_test_attribute_values_get_extent_by_index(
     void )
{
	libcerror_error_t *error                       = NULL;
	libfsapfs_attribute_values_t *attribute_values = NULL;
	int result                                     = 0;

	/* Initialize test
	 */
	result                                         = libfsapfs_attribute_values_initialize(
	          &attribute_values,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NOT_NULL(
	 "attribute_values",
	 attribute_values );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsapfs_attribute_values_get_extent_by_index(
	          NULL,
	          0,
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

	result = libfsapfs_attribute_values_get_extent_by_index(
	          attribute_values,
	          0,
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

	result = libfsapfs_attribute_values_free(
	          &attribute_values,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "attribute_values",
	 attribute_values );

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
	if( attribute_values != NULL )
	{
		libfsapfs_attribute_values_free(
		 &attribute_values,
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
	 "libfsapfs_attribute_values_initialize",
	 fsapfs_test_attribute_values_initialize );

	FSAPFS_TEST_RUN(
	 "libfsapfs_attribute_values_free",
	 fsapfs_test_attribute_values_free );

	FSAPFS_TEST_RUN(
	 "libfsapfs_attribute_values_read_key_data",
	 fsapfs_test_attribute_values_read_key_data );

	FSAPFS_TEST_RUN(
	 "libfsapfs_attribute_values_read_value_data",
	 fsapfs_test_attribute_values_read_value_data );

	FSAPFS_TEST_RUN(
	 "libfsapfs_attribute_values_compare_name_with_utf8_string",
	 fsapfs_test_attribute_values_compare_name_with_utf8_string );

	FSAPFS_TEST_RUN(
	 "libfsapfs_attribute_values_get_utf8_name_size",
	 fsapfs_test_attribute_values_get_utf8_name_size );

	FSAPFS_TEST_RUN(
	 "libfsapfs_attribute_values_get_utf8_name",
	 fsapfs_test_attribute_values_get_utf8_name );

	FSAPFS_TEST_RUN(
	 "libfsapfs_attribute_values_compare_name_with_utf16_string",
	 fsapfs_test_attribute_values_compare_name_with_utf16_string );

	FSAPFS_TEST_RUN(
	 "libfsapfs_attribute_values_get_utf16_name_size",
	 fsapfs_test_attribute_values_get_utf16_name_size );

	FSAPFS_TEST_RUN(
	 "libfsapfs_attribute_values_get_utf16_name",
	 fsapfs_test_attribute_values_get_utf16_name );

	FSAPFS_TEST_RUN(
	 "libfsapfs_attribute_values_get_number_of_extents",
	 fsapfs_test_attribute_values_get_number_of_extents );

	FSAPFS_TEST_RUN(
	 "libfsapfs_attribute_values_get_extent_by_index",
	 fsapfs_test_attribute_values_get_extent_by_index );

#endif /* defined( __GNUC__ ) && !defined( LIBFSAPFS_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBFSAPFS_DLL_IMPORT )

on_error:
	return( EXIT_FAILURE );

#endif
}
