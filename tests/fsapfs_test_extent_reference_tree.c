/*
 * Library extent_reference_tree type test program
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

#include "../libfsapfs/libfsapfs_extent_reference_tree.h"

#if defined( __GNUC__ ) && !defined( LIBFSAPFS_DLL_IMPORT )

/* Tests the libfsapfs_extent_reference_tree_initialize function
 * Returns 1 if successful or 0 if not
 */
int fsapfs_test_extent_reference_tree_initialize(
     void )
{
	libcerror_error_t *error                                 = NULL;
	libfsapfs_extent_reference_tree_t *extent_reference_tree = NULL;
	int result                                               = 0;

#if defined( HAVE_FSAPFS_TEST_MEMORY )
	int number_of_malloc_fail_tests                          = 1;
	int number_of_memset_fail_tests                          = 1;
	int test_number                                          = 0;
#endif

	/* Test regular cases
	 */
	result = libfsapfs_extent_reference_tree_initialize(
	          &extent_reference_tree,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NOT_NULL(
	 "extent_reference_tree",
	 extent_reference_tree );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsapfs_extent_reference_tree_free(
	          &extent_reference_tree,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "extent_reference_tree",
	 extent_reference_tree );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsapfs_extent_reference_tree_initialize(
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

	extent_reference_tree = (libfsapfs_extent_reference_tree_t *) 0x12345678UL;

	result = libfsapfs_extent_reference_tree_initialize(
	          &extent_reference_tree,
	          &error );

	extent_reference_tree = NULL;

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
		/* Test libfsapfs_extent_reference_tree_initialize with malloc failing
		 */
		fsapfs_test_malloc_attempts_before_fail = test_number;

		result = libfsapfs_extent_reference_tree_initialize(
		          &extent_reference_tree,
		          &error );

		if( fsapfs_test_malloc_attempts_before_fail != -1 )
		{
			fsapfs_test_malloc_attempts_before_fail = -1;

			if( extent_reference_tree != NULL )
			{
				libfsapfs_extent_reference_tree_free(
				 &extent_reference_tree,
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
			 "extent_reference_tree",
			 extent_reference_tree );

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
		/* Test libfsapfs_extent_reference_tree_initialize with memset failing
		 */
		fsapfs_test_memset_attempts_before_fail = test_number;

		result = libfsapfs_extent_reference_tree_initialize(
		          &extent_reference_tree,
		          &error );

		if( fsapfs_test_memset_attempts_before_fail != -1 )
		{
			fsapfs_test_memset_attempts_before_fail = -1;

			if( extent_reference_tree != NULL )
			{
				libfsapfs_extent_reference_tree_free(
				 &extent_reference_tree,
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
			 "extent_reference_tree",
			 extent_reference_tree );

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
	if( extent_reference_tree != NULL )
	{
		libfsapfs_extent_reference_tree_free(
		 &extent_reference_tree,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfsapfs_extent_reference_tree_free function
 * Returns 1 if successful or 0 if not
 */
int fsapfs_test_extent_reference_tree_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libfsapfs_extent_reference_tree_free(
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

/* Tests the libfsapfs_extent_reference_tree_read_data function
 * Returns 1 if successful or 0 if not
 */
int fsapfs_test_extent_reference_tree_read_data(
     void )
{
	uint8_t data[ 4096 ];

	libcerror_error_t *error                                 = NULL;
	libfsapfs_extent_reference_tree_t *extent_reference_tree = NULL;
	void *memset_result                                      = NULL;
	int result                                               = 0;

	memset_result = memory_set(
	                 data,
	                 0,
	                 4096 );

	FSAPFS_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 24 ] ),
	 (uint32_t) 0x40000002UL );
	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 28 ] ),
	 (uint32_t) 0x0000000fUL );

	result = libfsapfs_extent_reference_tree_initialize(
	          &extent_reference_tree,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test regular cases
	 */
	result = libfsapfs_extent_reference_tree_read_data(
	          extent_reference_tree,
	          data,
	          4096,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test error cases
	 */
	result = libfsapfs_extent_reference_tree_read_data(
	          NULL,
	          data,
	          4096,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_extent_reference_tree_read_data(
	          extent_reference_tree,
	          NULL,
	          4096,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_extent_reference_tree_read_data(
	          extent_reference_tree,
	          data,
	          16,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_extent_reference_tree_read_data(
	          extent_reference_tree,
	          data,
	          (size_t) SSIZE_MAX + 1,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	data[ 28 ] = 0;

	result = libfsapfs_extent_reference_tree_read_data(
	          extent_reference_tree,
	          data,
	          4096,
	          &error );

	data[ 28 ] = 0x0f;

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	data[ 24 ] = 0;

	result = libfsapfs_extent_reference_tree_read_data(
	          extent_reference_tree,
	          data,
	          4096,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = libfsapfs_extent_reference_tree_free(
	          &extent_reference_tree,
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
	if( extent_reference_tree != NULL )
	{
		libfsapfs_extent_reference_tree_free(
		 &extent_reference_tree,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfsapfs_extent_reference_tree_read_file_io_handle function
 * Returns 1 if successful or 0 if not
 */
int fsapfs_test_extent_reference_tree_read_file_io_handle(
     void )
{
	uint8_t data[ 4096 ];

	libbfio_handle_t *file_io_handle                         = NULL;
	libcerror_error_t *error                                 = NULL;
	libfsapfs_extent_reference_tree_t *extent_reference_tree = NULL;
	void *memset_result                                      = NULL;
	int result                                               = 0;

	memset_result = memory_set(
	                 data,
	                 0,
	                 4096 );

	FSAPFS_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 24 ] ),
	 (uint32_t) 0x40000002UL );
	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 28 ] ),
	 (uint32_t) 0x0000000fUL );

	result = libfsapfs_extent_reference_tree_initialize(
	          &extent_reference_tree,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = fsapfs_test_open_file_io_handle(
	          &file_io_handle,
	          data,
	          4096,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test regular cases
	 */
	result = libfsapfs_extent_reference_tree_read_file_io_handle(
	          extent_reference_tree,
	          file_io_handle,
	          0,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test error cases
	 */
	result = libfsapfs_extent_reference_tree_read_file_io_handle(
	          NULL,
	          file_io_handle,
	          0,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_extent_reference_tree_read_file_io_handle(
	          extent_reference_tree,
	          NULL,
	          0,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_extent_reference_tree_read_file_io_handle(
	          extent_reference_tree,
	          file_io_handle,
	          -1,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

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

	result = libfsapfs_extent_reference_tree_free(
	          &extent_reference_tree,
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
	if( extent_reference_tree != NULL )
	{
		libfsapfs_extent_reference_tree_free(
		 &extent_reference_tree,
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
	 "libfsapfs_extent_reference_tree_initialize",
	 fsapfs_test_extent_reference_tree_initialize );

	FSAPFS_TEST_RUN(
	 "libfsapfs_extent_reference_tree_free",
	 fsapfs_test_extent_reference_tree_free );

	FSAPFS_TEST_RUN(
	 "libfsapfs_extent_reference_tree_read_data",
	 fsapfs_test_extent_reference_tree_read_data );

	FSAPFS_TEST_RUN(
	 "libfsapfs_extent_reference_tree_read_file_io_handle",
	 fsapfs_test_extent_reference_tree_read_file_io_handle );

#endif /* defined( __GNUC__ ) && !defined( LIBFSAPFS_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBFSAPFS_DLL_IMPORT )

on_error:
	return( EXIT_FAILURE );

#endif
}

