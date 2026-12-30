/*
 * Tools mount_handle type test program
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
#include <system_string.h>
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "fsapfs_test_libcerror.h"
#include "fsapfs_test_libcpath.h"
#include "fsapfs_test_libfsapfs.h"
#include "fsapfs_test_macros.h"
#include "fsapfs_test_memory.h"
#include "fsapfs_test_synthetic_image.h"
#include "fsapfs_test_unused.h"

#include "../fsapfstools/mount_file_entry.h"
#include "../fsapfstools/mount_handle.h"

/* Tests the mount_handle_system_string_copy_from_64_bit_in_decimal function
 * Returns 1 if successful or 0 if not
 */
int fsapfs_test_tools_mount_handle_system_string_copy_from_64_bit_in_decimal(
     void )
{
	libcerror_error_t *error = NULL;
	uint64_t value_64bit     = 0;
	int result               = 0;

	/* Test regular cases (positive, explicit '+', negative)
	 */
	result = mount_handle_system_string_copy_from_64_bit_in_decimal(
	          _SYSTEM_STRING( "12345" ),
	          6,
	          &value_64bit,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_EQUAL_UINT64(
	 "value_64bit",
	 value_64bit,
	 (uint64_t) 12345 );

	result = mount_handle_system_string_copy_from_64_bit_in_decimal(
	          _SYSTEM_STRING( "+42" ),
	          4,
	          &value_64bit,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_EQUAL_UINT64(
	 "value_64bit",
	 value_64bit,
	 (uint64_t) 42 );

	result = mount_handle_system_string_copy_from_64_bit_in_decimal(
	          _SYSTEM_STRING( "-1" ),
	          3,
	          &value_64bit,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_EQUAL_UINT64(
	 "value_64bit",
	 value_64bit,
	 (uint64_t) -1 );

	/* Test error cases
	 */
	result = mount_handle_system_string_copy_from_64_bit_in_decimal(
	          NULL,
	          6,
	          &value_64bit,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_handle_system_string_copy_from_64_bit_in_decimal(
	          _SYSTEM_STRING( "123" ),
	          (size_t) SSIZE_MAX + 1,
	          &value_64bit,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_handle_system_string_copy_from_64_bit_in_decimal(
	          _SYSTEM_STRING( "123" ),
	          4,
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_handle_system_string_copy_from_64_bit_in_decimal(
	          _SYSTEM_STRING( "1234567890123456789012" ),
	          23,
	          &value_64bit,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_handle_system_string_copy_from_64_bit_in_decimal(
	          _SYSTEM_STRING( "12a4" ),
	          5,
	          &value_64bit,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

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

/* Tests the mount_handle_initialize and mount_handle_free functions
 * Returns 1 if successful or 0 if not
 */
int fsapfs_test_tools_mount_handle_initialize(
     void )
{
	libcerror_error_t *error     = NULL;
	mount_handle_t *mount_handle = NULL;
	int result                   = 0;

#if defined( HAVE_FSAPFS_TEST_MEMORY )
	int test_number              = 0;
#endif

	/* Test regular cases
	 */
	result = mount_handle_initialize(
	          &mount_handle,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NOT_NULL(
	 "mount_handle",
	 mount_handle );

	result = mount_handle_free(
	          &mount_handle,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test error cases
	 */
	result = mount_handle_initialize(
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	mount_handle = (mount_handle_t *) 0x12345678UL;

	result = mount_handle_initialize(
	          &mount_handle,
	          &error );

	mount_handle = NULL;

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_handle_free(
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

#if defined( HAVE_FSAPFS_TEST_MEMORY )
	for( test_number = 0;
	     test_number < 2;
	     test_number++ )
	{
		fsapfs_test_malloc_attempts_before_fail = test_number;

		result = mount_handle_initialize(
		          &mount_handle,
		          &error );

		if( fsapfs_test_malloc_attempts_before_fail != -1 )
		{
			fsapfs_test_malloc_attempts_before_fail = -1;

			if( mount_handle != NULL )
			{
				mount_handle_free(
				 &mount_handle,
				 NULL );
			}
		}
		else
		{
			FSAPFS_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			libcerror_error_free(
			 &error );
		}
	}
	fsapfs_test_memset_attempts_before_fail = 0;

	result = mount_handle_initialize(
	          &mount_handle,
	          &error );

	if( fsapfs_test_memset_attempts_before_fail != -1 )
	{
		fsapfs_test_memset_attempts_before_fail = -1;

		if( mount_handle != NULL )
		{
			mount_handle_free(
			 &mount_handle,
			 NULL );
		}
	}
	else
	{
		FSAPFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		libcerror_error_free(
		 &error );
	}
#endif /* defined( HAVE_FSAPFS_TEST_MEMORY ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( mount_handle != NULL )
	{
		mount_handle_free(
		 &mount_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests mount_handle setters, open, close, and file entry retrieval on synthetic APFS image
 * Returns 1 if successful or 0 if not
 */
int fsapfs_test_tools_mount_handle_operations(
     void )
{
	system_character_t hello_path[ 11 ]   = { LIBCPATH_SEPARATOR, 'h', 'e', 'l', 'l', 'o', '.', 't', 'x', 't', 0 };
	system_character_t missing_path[ 13 ] = { LIBCPATH_SEPARATOR, 'm', 'i', 's', 's', 'i', 'n', 'g', '.', 't', 'x', 't', 0 };
	system_character_t root_path[ 2 ]     = { LIBCPATH_SEPARATOR, 0 };
	system_character_t subdir_path[ 9 ]   = { LIBCPATH_SEPARATOR, 's', 'u', 'b', 'd', 'i', 'r', LIBCPATH_SEPARATOR, 0 };

	libcerror_error_t *error         = NULL;
	libfsapfs_volume_t *volume       = NULL;
	mount_file_entry_t *file_entry   = NULL;
	mount_handle_t *mount_handle     = NULL;
	uint8_t *image                   = NULL;
	int result                       = 0;

#if defined( HAVE_FSAPFS_TEST_MEMORY )
	int test_number                  = 0;
#endif

	image = (uint8_t *) memory_allocate(
	                     FSAPFS_TEST_SYNTHETIC_IMAGE_SIZE );

	FSAPFS_TEST_ASSERT_IS_NOT_NULL(
	 "image",
	 image );

	result = fsapfs_test_synthetic_image_build(
	          image,
	          FSAPFS_TEST_SYNTHETIC_IMAGE_SIZE );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = fsapfs_test_synthetic_image_write_file(
	          _SYSTEM_STRING( "fsapfs_test_tools_mount_handle.tmp" ),
	          image,
	          FSAPFS_TEST_SYNTHETIC_IMAGE_SIZE,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	memory_free(
	 image );

	image = NULL;

	result = mount_handle_initialize(
	          &mount_handle,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test signal_abort
	 */
	result = mount_handle_signal_abort(
	          mount_handle,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_handle_signal_abort(
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test set_file_system_index
	 */
	result = mount_handle_set_file_system_index(
	          mount_handle,
	          _SYSTEM_STRING( "1" ),
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_handle_set_file_system_index(
	          NULL,
	          _SYSTEM_STRING( "1" ),
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_handle_set_file_system_index(
	          mount_handle,
	          _SYSTEM_STRING( "abc" ),
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_handle_set_file_system_index(
	          mount_handle,
	          _SYSTEM_STRING( "0" ),
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_handle_set_file_system_index(
	          mount_handle,
	          _SYSTEM_STRING( "101" ),
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test set_offset
	 */
	result = mount_handle_set_offset(
	          mount_handle,
	          _SYSTEM_STRING( "0" ),
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_handle_set_offset(
	          NULL,
	          _SYSTEM_STRING( "0" ),
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_handle_set_offset(
	          mount_handle,
	          _SYSTEM_STRING( "xyz" ),
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test set_password and set_recovery_password
	 */
	result = mount_handle_set_password(
	          mount_handle,
	          _SYSTEM_STRING( "password123" ),
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_handle_set_password(
	          NULL,
	          _SYSTEM_STRING( "password123" ),
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_handle_set_password(
	          mount_handle,
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_handle_set_recovery_password(
	          mount_handle,
	          _SYSTEM_STRING( "AAAA-BBBB-CCCC-DDDD" ),
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_handle_set_recovery_password(
	          NULL,
	          _SYSTEM_STRING( "AAAA-BBBB-CCCC-DDDD" ),
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_handle_set_recovery_password(
	          mount_handle,
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test open error cases
	 */
	result = mount_handle_open(
	          NULL,
	          _SYSTEM_STRING( "fsapfs_test_tools_mount_handle.tmp" ),
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_handle_open(
	          mount_handle,
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_handle_open(
	          mount_handle,
	          _SYSTEM_STRING( "nonexistent_fsapfs_image.tmp" ),
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test open with out-of-range file_system_index
	 */
	result = mount_handle_set_file_system_index(
	          mount_handle,
	          _SYSTEM_STRING( "5" ),
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_handle_open(
	          mount_handle,
	          _SYSTEM_STRING( "fsapfs_test_tools_mount_handle.tmp" ),
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test open with default file_system_index = 0 (auto-selects volume 1)
	 */
	mount_handle->file_system_index = 0;

	result = mount_handle_open(
	          mount_handle,
	          _SYSTEM_STRING( "fsapfs_test_tools_mount_handle.tmp" ),
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test is_locked
	 */
	result = mount_handle_is_locked(
	          mount_handle,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = mount_handle_is_locked(
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test get_volume_by_index error cases
	 */
	result = mount_handle_get_volume_by_index(
	          NULL,
	          0,
	          &volume,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_handle_get_volume_by_index(
	          mount_handle,
	          0,
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	volume = (libfsapfs_volume_t *) 0x12345678UL;

	result = mount_handle_get_volume_by_index(
	          mount_handle,
	          0,
	          &volume,
	          &error );

	volume = NULL;

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_handle_get_volume_by_index(
	          mount_handle,
	          99,
	          &volume,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test get_file_entry_by_path: /, /hello.txt, /subdir/, /missing, error cases
	 */
	result = mount_handle_get_file_entry_by_path(
	          mount_handle,
	          root_path,
	          &file_entry,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NOT_NULL(
	 "file_entry",
	 file_entry );

	result = mount_file_entry_free(
	          &file_entry,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_handle_get_file_entry_by_path(
	          mount_handle,
	          hello_path,
	          &file_entry,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_file_entry_free(
	          &file_entry,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_handle_get_file_entry_by_path(
	          mount_handle,
	          subdir_path,
	          &file_entry,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_file_entry_free(
	          &file_entry,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_handle_get_file_entry_by_path(
	          mount_handle,
	          missing_path,
	          &file_entry,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = mount_handle_get_file_entry_by_path(
	          NULL,
	          hello_path,
	          &file_entry,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_handle_get_file_entry_by_path(
	          mount_handle,
	          NULL,
	          &file_entry,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_handle_get_file_entry_by_path(
	          mount_handle,
	          _SYSTEM_STRING( "" ),
	          &file_entry,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_handle_get_file_entry_by_path(
	          mount_handle,
	          hello_path,
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test close (error + regular)
	 */
#if defined( HAVE_FSAPFS_TEST_MEMORY )
	for( test_number = 0;
	     test_number < 6;
	     test_number++ )
	{
		fsapfs_test_malloc_attempts_before_fail = test_number;
		mount_handle_get_file_entry_by_path(
		 mount_handle,
		 hello_path,
		 &file_entry,
		 &error );
		fsapfs_test_malloc_attempts_before_fail = -1;

		if( file_entry != NULL )
		{
			mount_file_entry_free(
			 &file_entry,
			 NULL );
		}
		if( error != NULL )
		{
			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( HAVE_FSAPFS_TEST_MEMORY ) */

	result = mount_handle_close(
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_handle_close(
	          mount_handle,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test close when already closed
	 */
	result = mount_handle_close(
	          mount_handle,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

#if defined( HAVE_FSAPFS_TEST_MEMORY )
	for( test_number = 0;
	     test_number < 60;
	     test_number++ )
	{
		fsapfs_test_malloc_attempts_before_fail = test_number;
		result = mount_handle_open(
		          mount_handle,
		          _SYSTEM_STRING( "fsapfs_test_tools_mount_handle.tmp" ),
		          &error );
		fsapfs_test_malloc_attempts_before_fail = -1;

		if( result == 1 )
		{
			mount_handle_close(
			 mount_handle,
			 NULL );
		}
		if( error != NULL )
		{
			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( HAVE_FSAPFS_TEST_MEMORY ) */

	result = mount_handle_free(
	          &mount_handle,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	remove(
	 "fsapfs_test_tools_mount_handle.tmp" );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( file_entry != NULL )
	{
		mount_file_entry_free(
		 &file_entry,
		 NULL );
	}
	if( volume != NULL )
	{
		libfsapfs_volume_free(
		 &volume,
		 NULL );
	}
	if( mount_handle != NULL )
	{
		mount_handle_free(
		 &mount_handle,
		 NULL );
	}
	if( image != NULL )
	{
		memory_free(
		 image );
	}
	remove(
	 "fsapfs_test_tools_mount_handle.tmp" );

	return( 0 );
}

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

	FSAPFS_TEST_RUN(
	 "mount_handle_system_string_copy_from_64_bit_in_decimal",
	 fsapfs_test_tools_mount_handle_system_string_copy_from_64_bit_in_decimal );

	FSAPFS_TEST_RUN(
	 "mount_handle_initialize",
	 fsapfs_test_tools_mount_handle_initialize );

	FSAPFS_TEST_RUN(
	 "mount_handle_operations",
	 fsapfs_test_tools_mount_handle_operations );

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
