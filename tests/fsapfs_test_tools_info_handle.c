/*
 * Tools info_handle type test program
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

#include "fsapfs_test_function_hooks.h"
#include "fsapfs_test_libcerror.h"
#include "fsapfs_test_libfsapfs.h"
#include "fsapfs_test_macros.h"
#include "fsapfs_test_memory.h"
#include "fsapfs_test_rwlock.h"
#include "fsapfs_test_synthetic_image.h"
#include "fsapfs_test_unused.h"

#include "../fsapfstools/info_handle.h"

/* Tests the info_handle_system_string_copy_from_64_bit_in_decimal function
 * Returns 1 if successful or 0 if not
 */
int fsapfs_test_tools_info_handle_system_string_copy_from_64_bit_in_decimal(
     void )
{
	libcerror_error_t *error = NULL;
	uint64_t value_64bit     = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = info_handle_system_string_copy_from_64_bit_in_decimal(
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

	result = info_handle_system_string_copy_from_64_bit_in_decimal(
	          _SYSTEM_STRING( "+99" ),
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
	 (uint64_t) 99 );

	result = info_handle_system_string_copy_from_64_bit_in_decimal(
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
	result = info_handle_system_string_copy_from_64_bit_in_decimal(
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

	result = info_handle_system_string_copy_from_64_bit_in_decimal(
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

	result = info_handle_system_string_copy_from_64_bit_in_decimal(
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

	result = info_handle_system_string_copy_from_64_bit_in_decimal(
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

	result = info_handle_system_string_copy_from_64_bit_in_decimal(
	          _SYSTEM_STRING( "12x4" ),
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

/* Tests the info_handle_initialize function
 * Returns 1 if successful or 0 if not
 */
int fsapfs_test_tools_info_handle_initialize(
     void )
{
	info_handle_t *info_handle      = NULL;
	libcerror_error_t *error        = NULL;
	int result                      = 0;

#if defined( HAVE_FSAPFS_TEST_MEMORY )
	int number_of_malloc_fail_tests = 8;
	int number_of_memset_fail_tests = 1;
	int test_number                 = 0;
#endif

	/* Test regular cases
	 */
	result = info_handle_initialize(
	          &info_handle,
	          0,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NOT_NULL(
	 "info_handle",
	 info_handle );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = info_handle_free(
	          &info_handle,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "info_handle",
	 info_handle );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = info_handle_initialize(
	          NULL,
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

	info_handle = (info_handle_t *) 0x12345678UL;

	result = info_handle_initialize(
	          &info_handle,
	          0,
	          &error );

	info_handle = NULL;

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
		/* Test info_handle_initialize with malloc failing
		 */
		fsapfs_test_malloc_attempts_before_fail = test_number;

		result = info_handle_initialize(
		          &info_handle,
		          0,
		          &error );

		if( fsapfs_test_malloc_attempts_before_fail != -1 )
		{
			fsapfs_test_malloc_attempts_before_fail = -1;

			if( info_handle != NULL )
			{
				info_handle_free(
				 &info_handle,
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
			 "info_handle",
			 info_handle );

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
		/* Test info_handle_initialize with memset failing
		 */
		fsapfs_test_memset_attempts_before_fail = test_number;

		result = info_handle_initialize(
		          &info_handle,
		          0,
		          &error );

		if( fsapfs_test_memset_attempts_before_fail != -1 )
		{
			fsapfs_test_memset_attempts_before_fail = -1;

			if( info_handle != NULL )
			{
				info_handle_free(
				 &info_handle,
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
			 "info_handle",
			 info_handle );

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
	if( info_handle != NULL )
	{
		info_handle_free(
		 &info_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the info_handle_free function
 * Returns 1 if successful or 0 if not
 */
int fsapfs_test_tools_info_handle_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = info_handle_free(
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

/* Tests info_handle setters, formatting helpers, and full printing on synthetic APFS image
 * Returns 1 if successful or 0 if not
 */
int fsapfs_test_tools_info_handle_operations(
     void )
{
	uint8_t uuid_data[ 16 ] = {
		0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08,
		0x09, 0x0a, 0x0b, 0x0c, 0x0d, 0x0e, 0x0f, 0x10 };
#if defined( HAVE_FSAPFS_TEST_MEMORY )
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	system_character_t invalid_utf[ 2 ] = { 0xd800, 0 };
#else
	system_character_t invalid_utf[ 2 ] = { (char) 0xff, 0 };
#endif
#endif /* defined( HAVE_FSAPFS_TEST_MEMORY ) */

	char md5_string[ 33 ];

	FILE *notify_stream                 = NULL;
	info_handle_t *info_handle          = NULL;
	info_handle_t *info_handle2         = NULL;
	libcerror_error_t *error            = NULL;
	libfsapfs_file_entry_t *file_entry  = NULL;
	libfsapfs_volume_t *volume          = NULL;
	uint8_t *image                      = NULL;
	int result                          = 0;

#if defined( HAVE_FSAPFS_TEST_MEMORY )
	FILE *saved_bodyfile                = NULL;
	libfsapfs_file_entry_t *link_entry  = NULL;
	int test_number                     = 0;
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
	          _SYSTEM_STRING( "fsapfs_test_tools_info_handle.tmp" ),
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

	notify_stream = file_stream_open(
	                 _SYSTEM_STRING( "fsapfs_test_tools_info_handle.log" ),
	                 FILE_STREAM_OPEN_WRITE );

	FSAPFS_TEST_ASSERT_IS_NOT_NULL(
	 "notify_stream",
	 notify_stream );

	result = info_handle_initialize(
	          &info_handle,
	          0,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	info_handle->notify_stream = notify_stream;

	/* Test signal_abort
	 */
	result = info_handle_signal_abort(
	          info_handle,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	info_handle->abort = 0;

	result = info_handle_signal_abort(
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
	result = info_handle_set_file_system_index(
	          info_handle,
	          _SYSTEM_STRING( "1" ),
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_set_file_system_index(
	          NULL,
	          _SYSTEM_STRING( "1" ),
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_set_file_system_index(
	          info_handle,
	          _SYSTEM_STRING( "abc" ),
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_set_file_system_index(
	          info_handle,
	          _SYSTEM_STRING( "0" ),
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_set_file_system_index(
	          info_handle,
	          _SYSTEM_STRING( "101" ),
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test set_volume_offset
	 */
	result = info_handle_set_volume_offset(
	          info_handle,
	          _SYSTEM_STRING( "0" ),
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_set_volume_offset(
	          NULL,
	          _SYSTEM_STRING( "0" ),
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_set_volume_offset(
	          info_handle,
	          _SYSTEM_STRING( "xyz" ),
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test set_password and set_recovery_password (error + malloc/memcpy fail + regular + already set)
	 */
	result = info_handle_set_password(
	          NULL,
	          _SYSTEM_STRING( "pass" ),
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_set_password(
	          info_handle,
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

#if defined( HAVE_FSAPFS_TEST_MEMORY )
	fsapfs_test_malloc_attempts_before_fail = 0;

	result = info_handle_set_password(
	          info_handle,
	          _SYSTEM_STRING( "pass" ),
	          &error );

	fsapfs_test_malloc_attempts_before_fail = -1;

	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	fsapfs_test_memcpy_attempts_before_fail = 0;

	result = info_handle_set_password(
	          info_handle,
	          _SYSTEM_STRING( "pass" ),
	          &error );

	fsapfs_test_memcpy_attempts_before_fail = -1;

	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
#endif /* defined( HAVE_FSAPFS_TEST_MEMORY ) */

	result = info_handle_set_password(
	          info_handle,
	          _SYSTEM_STRING( "password123" ),
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_set_password(
	          info_handle,
	          _SYSTEM_STRING( "second" ),
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_set_recovery_password(
	          NULL,
	          _SYSTEM_STRING( "AAAA-BBBB" ),
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_set_recovery_password(
	          info_handle,
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

#if defined( HAVE_FSAPFS_TEST_MEMORY )
	fsapfs_test_malloc_attempts_before_fail = 0;

	result = info_handle_set_recovery_password(
	          info_handle,
	          _SYSTEM_STRING( "AAAA-BBBB" ),
	          &error );

	fsapfs_test_malloc_attempts_before_fail = -1;

	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	fsapfs_test_memcpy_attempts_before_fail = 0;

	result = info_handle_set_recovery_password(
	          info_handle,
	          _SYSTEM_STRING( "AAAA-BBBB" ),
	          &error );

	fsapfs_test_memcpy_attempts_before_fail = -1;

	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
#endif /* defined( HAVE_FSAPFS_TEST_MEMORY ) */

	result = info_handle_set_recovery_password(
	          info_handle,
	          _SYSTEM_STRING( "AAAA-BBBB-CCCC-DDDD" ),
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_set_recovery_password(
	          info_handle,
	          _SYSTEM_STRING( "XXXX" ),
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test feature flags and value print helpers
	 */
	info_handle_volume_compatible_features_flags_fprint(
	 0x000000000000001fULL,
	 notify_stream );

	info_handle_volume_incompatible_features_flags_fprint(
	 0x000000000000003fULL,
	 notify_stream );

	info_handle_volume_read_only_compatible_features_flags_fprint(
	 0,
	 notify_stream );

	result = info_handle_posix_time_in_nano_seconds_value_fprint(
	          info_handle,
	          "Zero time",
	          0,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_posix_time_in_nano_seconds_value_fprint(
	          info_handle,
	          "Test time",
	          1700000000123456789LL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_posix_time_in_nano_seconds_value_fprint(
	          NULL,
	          "Test time",
	          1700000000123456789LL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_uuid_value_fprint(
	          info_handle,
	          "Test UUID",
	          uuid_data,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_uuid_value_fprint(
	          NULL,
	          "Test UUID",
	          uuid_data,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_uuid_value_fprint(
	          info_handle,
	          "Test UUID",
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_name_value_fprint(
	          info_handle,
	          _SYSTEM_STRING( "hello.txt" ),
	          9,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_name_value_fprint(
	          NULL,
	          _SYSTEM_STRING( "hello.txt" ),
	          9,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_name_value_fprint(
	          info_handle,
	          NULL,
	          9,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test open_input error cases & regular case
	 */
	result = info_handle_open_input(
	          NULL,
	          _SYSTEM_STRING( "fsapfs_test_tools_info_handle.tmp" ),
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_open_input(
	          info_handle,
	          _SYSTEM_STRING( "nonexistent_fsapfs_info_image.tmp" ),
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_open_input(
	          info_handle,
	          _SYSTEM_STRING( "fsapfs_test_tools_info_handle.tmp" ),
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test get_volume_by_index error cases
	 */
	result = info_handle_get_volume_by_index(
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

	result = info_handle_get_volume_by_index(
	          info_handle,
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

	result = info_handle_get_volume_by_index(
	          info_handle,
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

	result = info_handle_get_volume_by_index(
	          info_handle,
	          99,
	          &volume,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test info_handle_container_fprint (exercises volume_fprint + snapshots + features!)
	 */
	result = info_handle_container_fprint(
	          info_handle,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_container_fprint(
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_volume_fprint(
	          NULL,
	          0,
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test info_handle_file_system_hierarchy_fprint (notify_stream mode)
	 */
	info_handle->file_system_index = 0;

	result = info_handle_file_system_hierarchy_fprint(
	          info_handle,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_file_system_hierarchy_fprint(
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	info_handle->file_system_index = 5;

	result = info_handle_file_system_hierarchy_fprint(
	          info_handle,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	info_handle->file_system_index = 0;

	/* Test info_handle_file_entry_fprint_by_identifier (hello.txt, link.txt, devnode, subdir, missing)
	 */
	result = info_handle_file_entry_fprint_by_identifier(
	          info_handle,
	          16,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_file_entry_fprint_by_identifier(
	          info_handle,
	          17,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_file_entry_fprint_by_identifier(
	          info_handle,
	          20,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_file_entry_fprint_by_identifier(
	          info_handle,
	          99,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = info_handle_file_entry_fprint_by_identifier(
	          NULL,
	          16,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	info_handle->file_system_index = 5;

	result = info_handle_file_entry_fprint_by_identifier(
	          info_handle,
	          16,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	info_handle->file_system_index = 0;

	/* Test info_handle_file_entry_fprint_by_path
	 */
	result = info_handle_file_entry_fprint_by_path(
	          info_handle,
	          _SYSTEM_STRING( "/hello.txt" ),
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_file_entry_fprint_by_path(
	          info_handle,
	          _SYSTEM_STRING( "/link.txt" ),
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_file_entry_fprint_by_path(
	          info_handle,
	          _SYSTEM_STRING( "/devnode" ),
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_file_entry_fprint_by_path(
	          info_handle,
	          _SYSTEM_STRING( "/missing.txt" ),
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_file_entry_fprint_by_path(
	          NULL,
	          _SYSTEM_STRING( "/hello.txt" ),
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_file_entry_fprint_by_path(
	          info_handle,
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	info_handle->file_system_index = 5;

	result = info_handle_file_entry_fprint_by_path(
	          info_handle,
	          _SYSTEM_STRING( "/hello.txt" ),
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	info_handle->file_system_index = 0;

	/* Test info_handle_file_entries_fprint
	 */
	result = info_handle_file_entries_fprint(
	          info_handle,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_file_entries_fprint(
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	info_handle->file_system_index = 5;

	result = info_handle_file_entries_fprint(
	          info_handle,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	info_handle->file_system_index = 0;

	/* Test file_entry_calculate_md5 directly (regular + error cases)
	 */
	result = info_handle_get_volume_by_index(
	          info_handle,
	          0,
	          &volume,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_volume_get_file_entry_by_identifier(
	          volume,
	          16,
	          &file_entry,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_file_entry_calculate_md5(
	          info_handle,
	          file_entry,
	          md5_string,
	          33,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_file_entry_calculate_md5(
	          NULL,
	          file_entry,
	          md5_string,
	          33,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_file_entry_calculate_md5(
	          info_handle,
	          NULL,
	          md5_string,
	          33,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_file_entry_calculate_md5(
	          info_handle,
	          file_entry,
	          md5_string,
	          4,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test direct NULL error cases on value / hierarchy fprint functions
	 */
	result = info_handle_file_entry_value_fprint(
	          NULL,
	          file_entry,
	          NULL,
	          0,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_file_entry_value_fprint(
	          info_handle,
	          NULL,
	          NULL,
	          0,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_file_entry_value_with_name_fprint(
	          NULL,
	          file_entry,
	          NULL,
	          0,
	          NULL,
	          0,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_file_entry_value_with_name_fprint(
	          info_handle,
	          NULL,
	          NULL,
	          0,
	          NULL,
	          0,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_file_system_hierarchy_fprint_file_entry(
	          NULL,
	          file_entry,
	          _SYSTEM_STRING( "/" ),
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_file_system_hierarchy_fprint_file_entry(
	          info_handle,
	          file_entry,
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_file_system_hierarchy_fprint_file_entry(
	          info_handle,
	          NULL,
	          _SYSTEM_STRING( "/" ),
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_entry_free(
	          &file_entry,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_volume_free(
	          &volume,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test bodyfile mode (set_bodyfile error cases + calculate_md5 = 0 and 1!)
	 */
	result = info_handle_set_bodyfile(
	          NULL,
	          _SYSTEM_STRING( "fsapfs_test_tools_info_handle_bodyfile.log" ),
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_set_bodyfile(
	          info_handle,
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_set_bodyfile(
	          info_handle,
	          _SYSTEM_STRING( "/nonexistent_dir_fsapfs/bodyfile.log" ),
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_set_bodyfile(
	          info_handle,
	          _SYSTEM_STRING( "fsapfs_test_tools_info_handle_bodyfile.log" ),
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_set_bodyfile(
	          info_handle,
	          _SYSTEM_STRING( "fsapfs_test_tools_info_handle_bodyfile.log" ),
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_bodyfile_name_value_fprint(
	          NULL,
	          _SYSTEM_STRING( "hello.txt" ),
	          9,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_bodyfile_name_value_fprint(
	          info_handle,
	          NULL,
	          9,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Hierarchy + entries in bodyfile mode with calculate_md5 = 0
	 */
	info_handle->calculate_md5 = 0;

	result = info_handle_file_system_hierarchy_fprint(
	          info_handle,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Hierarchy + entries in bodyfile mode with calculate_md5 = 1
	 */
	info_handle->calculate_md5 = 1;

	result = info_handle_file_system_hierarchy_fprint(
	          info_handle,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_file_entry_fprint_by_identifier(
	          info_handle,
	          16,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_file_entry_fprint_by_path(
	          info_handle,
	          _SYSTEM_STRING( "/hello.txt" ),
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_file_entries_fprint(
	          info_handle,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

#if defined( HAVE_FSAPFS_TEST_MEMORY )
	/* Direct malloc failure loops on already-opened volume and file_entry
	 */
	result = info_handle_get_volume_by_index(
	          info_handle,
	          0,
	          &volume,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_volume_get_file_entry_by_identifier(
	          volume,
	          16,
	          &file_entry,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	for( test_number = 0;
	     test_number < 12;
	     test_number++ )
	{
		fsapfs_test_malloc_attempts_before_fail = test_number;
		info_handle_volume_fprint(
		 info_handle,
		 0,
		 volume,
		 &error );
		fsapfs_test_malloc_attempts_before_fail = -1;

		if( error != NULL )
		{
			libcerror_error_free(
			 &error );
		}
		fsapfs_test_malloc_attempts_before_fail = test_number;
		info_handle_file_entry_calculate_md5(
		 info_handle,
		 file_entry,
		 md5_string,
		 33,
		 &error );
		fsapfs_test_malloc_attempts_before_fail = -1;

		if( error != NULL )
		{
			libcerror_error_free(
			 &error );
		}
		fsapfs_test_malloc_attempts_before_fail = test_number;
		info_handle_posix_time_in_nano_seconds_value_fprint(
		 info_handle,
		 "Test",
		 1700000000123456789LL,
		 &error );
		fsapfs_test_malloc_attempts_before_fail = -1;

		if( error != NULL )
		{
			libcerror_error_free(
			 &error );
		}
		fsapfs_test_malloc_attempts_before_fail = test_number;
		info_handle_uuid_value_fprint(
		 info_handle,
		 "Test",
		 uuid_data,
		 &error );
		fsapfs_test_malloc_attempts_before_fail = -1;

		if( error != NULL )
		{
			libcerror_error_free(
			 &error );
		}
		/* Bodyfile mode malloc fails
		 */
		fsapfs_test_malloc_attempts_before_fail = test_number;
		info_handle_file_entry_value_with_name_fprint(
		 info_handle,
		 file_entry,
		 _SYSTEM_STRING( "/" ),
		 1,
		 _SYSTEM_STRING( "hello.txt" ),
		 9,
		 &error );
		fsapfs_test_malloc_attempts_before_fail = -1;

		if( error != NULL )
		{
			libcerror_error_free(
			 &error );
		}
		fsapfs_test_malloc_attempts_before_fail = test_number;
		info_handle_file_system_hierarchy_fprint_file_entry(
		 info_handle,
		 file_entry,
		 _SYSTEM_STRING( "/" ),
		 &error );
		fsapfs_test_malloc_attempts_before_fail = -1;

		if( error != NULL )
		{
			libcerror_error_free(
			 &error );
		}
	}
	/* Invalid UTF path/name error cases in bodyfile mode
	 */
	result = info_handle_file_entry_value_with_name_fprint(
	          info_handle,
	          file_entry,
	          invalid_utf,
	          1,
	          _SYSTEM_STRING( "hello.txt" ),
	          9,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_file_entry_value_with_name_fprint(
	          info_handle,
	          file_entry,
	          _SYSTEM_STRING( "/" ),
	          1,
	          invalid_utf,
	          1,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Symlink malloc failure in info_handle_file_entry_value_with_name_fprint
	 */
	result = libfsapfs_volume_get_file_entry_by_identifier(
	          volume,
	          17,
	          &link_entry,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Warm up link_entry cache, then fail malloc on symbolic_link_target allocation
	 */
	info_handle_file_entry_value_with_name_fprint(
	 info_handle,
	 link_entry,
	 _SYSTEM_STRING( "/" ),
	 1,
	 _SYSTEM_STRING( "link.txt" ),
	 8,
	 &error );

	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	for( test_number = 0;
	     test_number < 4;
	     test_number++ )
	{
		fsapfs_test_malloc_attempts_before_fail = test_number;
		info_handle_file_entry_value_with_name_fprint(
		 info_handle,
		 link_entry,
		 _SYSTEM_STRING( "/" ),
		 1,
		 _SYSTEM_STRING( "link.txt" ),
		 8,
		 &error );
		fsapfs_test_malloc_attempts_before_fail = -1;

		if( error != NULL )
		{
			libcerror_error_free(
			 &error );
		}
	}
	result = libfsapfs_file_entry_free(
	          &link_entry,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Also test direct malloc fails and invalid UTF in notify_stream mode (bodyfile_stream temporarily NULL)
	 */
	saved_bodyfile               = info_handle->bodyfile_stream;
	info_handle->bodyfile_stream = NULL;

#if defined( HAVE_FSAPFS_TEST_RWLOCK_HOOK )
	/* Sweep pthread_rwlock_rdlock failures across value_with_name_fprint, volume_fprint, and container_fprint
	 */
	for( test_number = 0;
	     test_number < 25;
	     test_number++ )
	{
		fsapfs_test_pthread_rwlock_rdlock_attempts_before_fail = test_number;
		info_handle_file_entry_value_with_name_fprint(
		 info_handle,
		 file_entry,
		 _SYSTEM_STRING( "/" ),
		 1,
		 _SYSTEM_STRING( "hello.txt" ),
		 9,
		 &error );
		fsapfs_test_pthread_rwlock_rdlock_attempts_before_fail = -1;

		if( error != NULL )
		{
			libcerror_error_free(
			 &error );
		}
		fsapfs_test_pthread_rwlock_rdlock_attempts_before_fail = test_number;
		info_handle_volume_fprint(
		 info_handle,
		 0,
		 volume,
		 &error );
		fsapfs_test_pthread_rwlock_rdlock_attempts_before_fail = -1;

		if( error != NULL )
		{
			libcerror_error_free(
			 &error );
		}
		fsapfs_test_pthread_rwlock_rdlock_attempts_before_fail = test_number;
		info_handle_container_fprint(
		 info_handle,
		 &error );
		fsapfs_test_pthread_rwlock_rdlock_attempts_before_fail = -1;

		if( error != NULL )
		{
			libcerror_error_free(
			 &error );
		}
		fsapfs_test_pthread_rwlock_rdlock_attempts_before_fail = test_number;
		info_handle_file_entry_calculate_md5(
		 info_handle,
		 file_entry,
		 md5_string,
		 33,
		 &error );
		fsapfs_test_pthread_rwlock_rdlock_attempts_before_fail = -1;

		if( error != NULL )
		{
			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( HAVE_FSAPFS_TEST_RWLOCK_HOOK ) */

	result = info_handle_file_entry_value_with_name_fprint(
	          info_handle,
	          file_entry,
	          invalid_utf,
	          1,
	          _SYSTEM_STRING( "hello.txt" ),
	          9,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_file_entry_value_with_name_fprint(
	          info_handle,
	          file_entry,
	          _SYSTEM_STRING( "/" ),
	          1,
	          invalid_utf,
	          1,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_file_system_hierarchy_fprint_file_entry(
	          info_handle,
	          file_entry,
	          invalid_utf,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_file_entry_fprint_by_path(
	          info_handle,
	          _SYSTEM_STRING( "" ),
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	for( test_number = 0;
	     test_number < 12;
	     test_number++ )
	{
		fsapfs_test_malloc_attempts_before_fail = test_number;
		info_handle_file_entry_value_fprint(
		 info_handle,
		 file_entry,
		 _SYSTEM_STRING( "/" ),
		 1,
		 &error );
		fsapfs_test_malloc_attempts_before_fail = -1;

		if( error != NULL )
		{
			libcerror_error_free(
			 &error );
		}
		fsapfs_test_malloc_attempts_before_fail = test_number;
		info_handle_file_entry_value_with_name_fprint(
		 info_handle,
		 file_entry,
		 _SYSTEM_STRING( "/" ),
		 1,
		 _SYSTEM_STRING( "hello.txt" ),
		 9,
		 &error );
		fsapfs_test_malloc_attempts_before_fail = -1;

		if( error != NULL )
		{
			libcerror_error_free(
			 &error );
		}
		fsapfs_test_malloc_attempts_before_fail = test_number;
		info_handle_file_system_hierarchy_fprint_file_entry(
		 info_handle,
		 file_entry,
		 _SYSTEM_STRING( "/" ),
		 &error );
		fsapfs_test_malloc_attempts_before_fail = -1;

		if( error != NULL )
		{
			libcerror_error_free(
			 &error );
		}
	}
	info_handle->bodyfile_stream = saved_bodyfile;
	result = libfsapfs_file_entry_free(
	          &file_entry,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test root directory hierarchy malloc fail (sub_path allocation & recursion)
	 */
	result = libfsapfs_volume_get_root_directory(
	          volume,
	          &file_entry,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	for( test_number = 0;
	     test_number < 10;
	     test_number++ )
	{
		fsapfs_test_malloc_attempts_before_fail = test_number;
		info_handle_file_system_hierarchy_fprint_file_entry(
		 info_handle,
		 file_entry,
		 _SYSTEM_STRING( "/" ),
		 &error );
		fsapfs_test_malloc_attempts_before_fail = -1;

		if( error != NULL )
		{
			libcerror_error_free(
			 &error );
		}
	}
	result = libfsapfs_file_entry_free(
	          &file_entry,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_volume_free(
	          &volume,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test malloc failures across container_fprint, hierarchy_fprint, by_identifier, by_path, file_entries_fprint
	 */
	saved_bodyfile               = info_handle->bodyfile_stream;
	info_handle->bodyfile_stream = NULL;

	for( test_number = 0;
	     test_number < 70;
	     test_number++ )
	{
		fsapfs_test_malloc_attempts_before_fail = test_number;
		info_handle_container_fprint(
		 info_handle,
		 &error );
		fsapfs_test_malloc_attempts_before_fail = -1;

		if( error != NULL )
		{
			libcerror_error_free(
			 &error );
		}
		fsapfs_test_malloc_attempts_before_fail = test_number;
		info_handle_file_system_hierarchy_fprint(
		 info_handle,
		 &error );
		fsapfs_test_malloc_attempts_before_fail = -1;

		if( error != NULL )
		{
			libcerror_error_free(
			 &error );
		}
		fsapfs_test_malloc_attempts_before_fail = test_number;
		info_handle_file_entry_fprint_by_identifier(
		 info_handle,
		 16,
		 &error );
		fsapfs_test_malloc_attempts_before_fail = -1;

		if( error != NULL )
		{
			libcerror_error_free(
			 &error );
		}
		fsapfs_test_malloc_attempts_before_fail = test_number;
		info_handle_file_entry_fprint_by_path(
		 info_handle,
		 _SYSTEM_STRING( "/hello.txt" ),
		 &error );
		fsapfs_test_malloc_attempts_before_fail = -1;

		if( error != NULL )
		{
			libcerror_error_free(
			 &error );
		}
		fsapfs_test_malloc_attempts_before_fail = test_number;
		info_handle_file_entries_fprint(
		 info_handle,
		 &error );
		fsapfs_test_malloc_attempts_before_fail = -1;

		if( error != NULL )
		{
			libcerror_error_free(
			 &error );
		}
	}
	info_handle->bodyfile_stream = saved_bodyfile;
#endif /* defined( HAVE_FSAPFS_TEST_MEMORY ) */

	/* Test close_input error & regular cases
	 */
	result = info_handle_close_input(
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_close_input(
	          info_handle,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test fprint error paths on closed container
	 */
	result = info_handle_container_fprint(
	          info_handle,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_file_system_hierarchy_fprint(
	          info_handle,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_file_entry_fprint_by_identifier(
	          info_handle,
	          16,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_file_entry_fprint_by_path(
	          info_handle,
	          _SYSTEM_STRING( "/hello.txt" ),
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_file_entries_fprint(
	          info_handle,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_free(
	          &info_handle,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test info_handle_free fault paths (fclose fail + memset fail on passwords)
	 */
	result = info_handle_initialize(
	          &info_handle2,
	          0,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_set_password(
	          info_handle2,
	          _SYSTEM_STRING( "pass" ),
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_set_recovery_password(
	          info_handle2,
	          _SYSTEM_STRING( "AAAA" ),
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_set_bodyfile(
	          info_handle2,
	          _SYSTEM_STRING( "fsapfs_test_tools_info_handle_bodyfile.log" ),
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

#if defined( FSAPFS_TEST_FUNCTION_HOOKS )
	fsapfs_test_fclose_attempts_before_fail = 0;
#endif
#if defined( HAVE_FSAPFS_TEST_MEMORY )
	fsapfs_test_memset_attempts_before_fail = 0;
#endif
	info_handle_free(
	 &info_handle2,
	 &error );

#if defined( FSAPFS_TEST_FUNCTION_HOOKS )
	fsapfs_test_fclose_attempts_before_fail = -1;
#endif
#if defined( HAVE_FSAPFS_TEST_MEMORY )
	fsapfs_test_memset_attempts_before_fail = -1;
#endif
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	/* Second info_handle2 to hit user_password memset fail (attempt 1)
	 */
	result = info_handle_initialize(
	          &info_handle2,
	          0,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_set_password(
	          info_handle2,
	          _SYSTEM_STRING( "pass" ),
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

#if defined( HAVE_FSAPFS_TEST_MEMORY )
	fsapfs_test_memset_attempts_before_fail = 0;
#endif
	info_handle_free(
	 &info_handle2,
	 &error );

#if defined( HAVE_FSAPFS_TEST_MEMORY )
	fsapfs_test_memset_attempts_before_fail = -1;
#endif
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}

	result = file_stream_close(
	          notify_stream );

	notify_stream = NULL;

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	remove(
	 "fsapfs_test_tools_info_handle.tmp" );
	remove(
	 "fsapfs_test_tools_info_handle.log" );
	remove(
	 "fsapfs_test_tools_info_handle_bodyfile.log" );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
#if defined( HAVE_FSAPFS_TEST_MEMORY )
	if( link_entry != NULL )
	{
		libfsapfs_file_entry_free(
		 &link_entry,
		 NULL );
	}
#endif
	if( file_entry != NULL )
	{
		libfsapfs_file_entry_free(
		 &file_entry,
		 NULL );
	}
	if( volume != NULL )
	{
		libfsapfs_volume_free(
		 &volume,
		 NULL );
	}
	if( info_handle2 != NULL )
	{
		info_handle_free(
		 &info_handle2,
		 NULL );
	}
	if( info_handle != NULL )
	{
		info_handle_free(
		 &info_handle,
		 NULL );
	}
	if( notify_stream != NULL )
	{
		file_stream_close(
		 notify_stream );
	}
	if( image != NULL )
	{
		memory_free(
		 image );
	}
	remove(
	 "fsapfs_test_tools_info_handle.tmp" );
	remove(
	 "fsapfs_test_tools_info_handle.log" );
	remove(
	 "fsapfs_test_tools_info_handle_bodyfile.log" );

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
	 "info_handle_system_string_copy_from_64_bit_in_decimal",
	 fsapfs_test_tools_info_handle_system_string_copy_from_64_bit_in_decimal );

	FSAPFS_TEST_RUN(
	 "info_handle_initialize",
	 fsapfs_test_tools_info_handle_initialize );

	FSAPFS_TEST_RUN(
	 "info_handle_free",
	 fsapfs_test_tools_info_handle_free );

	FSAPFS_TEST_RUN(
	 "info_handle_operations",
	 fsapfs_test_tools_info_handle_operations );

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
