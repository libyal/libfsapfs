/*
 * Library file_system_data_handle type test program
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

#include "fsapfs_test_functions.h"
#include "fsapfs_test_libbfio.h"
#include "fsapfs_test_libcdata.h"
#include "fsapfs_test_libcerror.h"
#include "fsapfs_test_libfdata.h"
#include "fsapfs_test_libfsapfs.h"
#include "fsapfs_test_macros.h"
#include "fsapfs_test_memory.h"
#include "fsapfs_test_unused.h"

#include "../libfsapfs/libfsapfs_data_block.h"
#include "../libfsapfs/libfsapfs_file_extent.h"
#include "../libfsapfs/libfsapfs_file_system_data_handle.h"
#include "../libfsapfs/libfsapfs_io_handle.h"

#if defined( __GNUC__ ) && !defined( LIBFSAPFS_DLL_IMPORT )

/* Tests the libfsapfs_file_system_data_handle_initialize function
 * Returns 1 if successful or 0 if not
 */
int fsapfs_test_file_system_data_handle_initialize(
     void )
{
	libcdata_array_t *file_extents                               = NULL;
	libcerror_error_t *error                                     = NULL;
	libfsapfs_file_extent_t *file_extent                         = NULL;
	libfsapfs_file_system_data_handle_t *file_system_data_handle = NULL;
	libfsapfs_io_handle_t *io_handle                             = NULL;
	int element_index                                            = 0;
	int result                                                   = 0;

#if defined( HAVE_FSAPFS_TEST_MEMORY )
	int number_of_malloc_fail_tests                              = 1;
	int number_of_memset_fail_tests                              = 1;
	int test_number                                              = 0;
#endif

	result = libfsapfs_io_handle_initialize(
	          &io_handle,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libcdata_array_initialize(
	          &file_extents,
	          0,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_file_extent_initialize(
	          &file_extent,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libcdata_array_append_entry(
	          file_extents,
	          &element_index,
	          (intptr_t *) file_extent,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	file_extent = NULL;

	/* Test regular cases
	 */
	result = libfsapfs_file_system_data_handle_initialize(
	          &file_system_data_handle,
	          io_handle,
	          NULL,
	          file_extents,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NOT_NULL(
	 "file_system_data_handle",
	 file_system_data_handle );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsapfs_file_system_data_handle_free(
	          &file_system_data_handle,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "file_system_data_handle",
	 file_system_data_handle );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsapfs_file_system_data_handle_initialize(
	          NULL,
	          io_handle,
	          NULL,
	          file_extents,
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

	file_system_data_handle = (libfsapfs_file_system_data_handle_t *) 0x12345678UL;

	result = libfsapfs_file_system_data_handle_initialize(
	          &file_system_data_handle,
	          io_handle,
	          NULL,
	          file_extents,
	          &error );

	file_system_data_handle = NULL;

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSAPFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_system_data_handle_initialize(
	          &file_system_data_handle,
	          NULL,
	          NULL,
	          file_extents,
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
		fsapfs_test_malloc_attempts_before_fail = test_number;

		result = libfsapfs_file_system_data_handle_initialize(
		          &file_system_data_handle,
		          io_handle,
		          NULL,
		          file_extents,
		          &error );

		if( fsapfs_test_malloc_attempts_before_fail != -1 )
		{
			fsapfs_test_malloc_attempts_before_fail = -1;

			if( file_system_data_handle != NULL )
			{
				libfsapfs_file_system_data_handle_free(
				 &file_system_data_handle,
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
			 "file_system_data_handle",
			 file_system_data_handle );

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
		fsapfs_test_memset_attempts_before_fail = test_number;

		result = libfsapfs_file_system_data_handle_initialize(
		          &file_system_data_handle,
		          io_handle,
		          NULL,
		          file_extents,
		          &error );

		if( fsapfs_test_memset_attempts_before_fail != -1 )
		{
			fsapfs_test_memset_attempts_before_fail = -1;

			if( file_system_data_handle != NULL )
			{
				libfsapfs_file_system_data_handle_free(
				 &file_system_data_handle,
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
			 "file_system_data_handle",
			 file_system_data_handle );

			FSAPFS_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( HAVE_FSAPFS_TEST_MEMORY ) */

	result = libcdata_array_free(
	          &file_extents,
	          (int (*)(intptr_t **, libcerror_error_t **)) &libfsapfs_file_extent_free,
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
	if( file_system_data_handle != NULL )
	{
		libfsapfs_file_system_data_handle_free(
		 &file_system_data_handle,
		 NULL );
	}
	if( file_extents != NULL )
	{
		libcdata_array_free(
		 &file_extents,
		 NULL,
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

/* Tests the libfsapfs_file_system_data_handle_free function
 * Returns 1 if successful or 0 if not
 */
int fsapfs_test_file_system_data_handle_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libfsapfs_file_system_data_handle_free(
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

/* Tests the libfsapfs_file_system_data_handle_read_data_block function
 * Returns 1 if successful or 0 if not
 */
int fsapfs_test_file_system_data_handle_read_data_block(
     void )
{
	uint8_t data[ 4096 ];

	libbfio_handle_t *file_io_handle                             = NULL;
	libcdata_array_t *file_extents                               = NULL;
	libcerror_error_t *error                                     = NULL;
	libfcache_cache_t *cache                                     = NULL;
	libfdata_vector_t *vector                                    = NULL;
	libfsapfs_file_extent_t *file_extent                         = NULL;
	libfsapfs_file_system_data_handle_t *file_system_data_handle = NULL;
	libfsapfs_io_handle_t *io_handle                             = NULL;
	void *memset_result                                          = NULL;
	int element_index                                            = 0;
	int result                                                   = 0;

	memset_result = memory_set(
	                 data,
	                 0x41,
	                 4096 );

	FSAPFS_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	result = fsapfs_test_open_file_io_handle(
	          &file_io_handle,
	          data,
	          4096,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_io_handle_initialize(
	          &io_handle,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	io_handle->block_size = 4096;

	result = libcdata_array_initialize(
	          &file_extents,
	          0,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_file_extent_initialize(
	          &file_extent,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libcdata_array_append_entry(
	          file_extents,
	          &element_index,
	          (intptr_t *) file_extent,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	file_extent = NULL;

	result = libfsapfs_file_system_data_handle_initialize(
	          &file_system_data_handle,
	          io_handle,
	          NULL,
	          file_extents,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfcache_cache_initialize(
	          &cache,
	          1,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfdata_vector_initialize(
	          &vector,
	          4096,
	          (intptr_t *) file_system_data_handle,
	          NULL,
	          NULL,
	          (int (*)(intptr_t *, intptr_t *, libfdata_vector_t *, libfdata_cache_t *, int, int, off64_t, size64_t, uint32_t, uint8_t, libcerror_error_t **)) &libfsapfs_file_system_data_handle_read_data_block,
	          NULL,
	          0,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfdata_vector_append_segment(
	          vector,
	          &element_index,
	          0,
	          0,
	          4096,
	          0,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test regular read (unencrypted)
	 */
	result = libfsapfs_file_system_data_handle_read_data_block(
	          file_system_data_handle,
	          file_io_handle,
	          vector,
	          cache,
	          0,
	          0,
	          0,
	          4096,
	          0,
	          0,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test sparse block read
	 */
	result = libfsapfs_file_system_data_handle_read_data_block(
	          file_system_data_handle,
	          file_io_handle,
	          vector,
	          cache,
	          0,
	          0,
	          0,
	          4096,
	          LIBFDATA_RANGE_FLAG_IS_SPARSE,
	          0,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test error cases
	 */
	result = libfsapfs_file_system_data_handle_read_data_block(
	          NULL,
	          file_io_handle,
	          vector,
	          cache,
	          0,
	          0,
	          0,
	          4096,
	          0,
	          0,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_system_data_handle_read_data_block(
	          file_system_data_handle,
	          file_io_handle,
	          vector,
	          cache,
	          0,
	          0,
	          -1,
	          4096,
	          0,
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

	result = libfsapfs_file_system_data_handle_read_data_block(
	          file_system_data_handle,
	          file_io_handle,
	          vector,
	          cache,
	          0,
	          0,
	          0,
	          0,
	          0,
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

	result = libfsapfs_file_system_data_handle_read_data_block(
	          file_system_data_handle,
	          file_io_handle,
	          vector,
	          cache,
	          0,
	          0,
	          0,
	          (size64_t) SSIZE_MAX + 1,
	          0,
	          0,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libcdata_array_get_entry_by_index(
	          file_extents,
	          0,
	          (intptr_t **) &file_extent,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	file_extent->physical_block_number = 0x8000000000000063ULL;
	file_extent                        = NULL;

	result = libfsapfs_file_system_data_handle_read_data_block(
	          file_system_data_handle,
	          file_io_handle,
	          vector,
	          cache,
	          0,
	          0,
	          99 * 4096,
	          4096,
	          0,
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

	result = libcdata_array_get_entry_by_index(
	          file_extents,
	          0,
	          (intptr_t **) &file_extent,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	file_extent->physical_block_number = 0;
	file_extent                        = NULL;

	result = libfsapfs_file_system_data_handle_read_data_block(
	          file_system_data_handle,
	          file_io_handle,
	          vector,
	          cache,
	          0,
	          0,
	          8192,
	          4096,
	          0,
	          0,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = libfdata_vector_free(
	          &vector,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfcache_cache_free(
	          &cache,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_file_system_data_handle_free(
	          &file_system_data_handle,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libcdata_array_free(
	          &file_extents,
	          (int (*)(intptr_t **, libcerror_error_t **)) &libfsapfs_file_extent_free,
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

	result = fsapfs_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( vector != NULL )
	{
		libfdata_vector_free(
		 &vector,
		 NULL );
	}
	if( cache != NULL )
	{
		libfcache_cache_free(
		 &cache,
		 NULL );
	}
	if( file_system_data_handle != NULL )
	{
		libfsapfs_file_system_data_handle_free(
		 &file_system_data_handle,
		 NULL );
	}
	if( file_extents != NULL )
	{
		libcdata_array_free(
		 &file_extents,
		 NULL,
		 NULL );
	}
	if( io_handle != NULL )
	{
		libfsapfs_io_handle_free(
		 &io_handle,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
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
	 "libfsapfs_file_system_data_handle_initialize",
	 fsapfs_test_file_system_data_handle_initialize );

	FSAPFS_TEST_RUN(
	 "libfsapfs_file_system_data_handle_free",
	 fsapfs_test_file_system_data_handle_free );

	FSAPFS_TEST_RUN(
	 "libfsapfs_file_system_data_handle_read_data_block",
	 fsapfs_test_file_system_data_handle_read_data_block );

#endif /* defined( __GNUC__ ) && !defined( LIBFSAPFS_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBFSAPFS_DLL_IMPORT )

on_error:
	return( EXIT_FAILURE );

#endif
}
