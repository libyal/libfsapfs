/*
 * Library file_entry type test program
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
#include "fsapfs_test_macros.h"
#include "fsapfs_test_memory.h"
#include "fsapfs_test_unused.h"

#include "../libfsapfs/libfsapfs_file_entry.h"

#if defined( __GNUC__ ) && !defined( LIBFSAPFS_DLL_IMPORT )

#endif /* defined( __GNUC__ ) && !defined( LIBFSAPFS_DLL_IMPORT ) */

/* Tests the libfsapfs_file_entry_free function
 * Returns 1 if successful or 0 if not
 */
int fsapfs_test_file_entry_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libfsapfs_file_entry_free(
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

/* Tests error cases for libfsapfs_file_entry_* functions with NULL file_entry
 * Returns 1 if successful or 0 if not
 */
int fsapfs_test_file_entry_null_arguments(
     void )
{
	uint16_t utf16_buf[ 8 ];
	uint8_t utf8_buf[ 8 ];

	libcerror_error_t *error                           = NULL;
	libfsapfs_extended_attribute_t *extended_attribute = NULL;
	libfsapfs_file_entry_t *sub_file_entry             = NULL;
	size64_t size_64bit                                = 0;
	off64_t offset                                     = 0;
	ssize_t read_count                                 = 0;
	size_t string_size                                 = 0;
	uint64_t identifier                                = 0;
	int64_t posix_time                                 = 0;
	uint32_t value_32bit                               = 0;
	uint32_t value_32bit_2                             = 0;
	uint16_t file_mode                                 = 0;
	int count                                          = 0;
	int result                                         = 0;

	result = libfsapfs_file_entry_get_identifier(
	          NULL,
	          &identifier,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );
	result = libfsapfs_file_entry_get_parent_identifier(
	          NULL,
	          &identifier,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );
	result = libfsapfs_file_entry_get_parent_file_entry(
	          NULL,
	          &sub_file_entry,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );
	result = libfsapfs_file_entry_get_creation_time(
	          NULL,
	          &posix_time,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );
	result = libfsapfs_file_entry_get_modification_time(
	          NULL,
	          &posix_time,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );
	result = libfsapfs_file_entry_get_access_time(
	          NULL,
	          &posix_time,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );
	result = libfsapfs_file_entry_get_inode_change_time(
	          NULL,
	          &posix_time,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );
	result = libfsapfs_file_entry_get_added_time(
	          NULL,
	          &posix_time,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );
	result = libfsapfs_file_entry_get_file_mode(
	          NULL,
	          &file_mode,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );
	result = libfsapfs_file_entry_get_number_of_links(
	          NULL,
	          &value_32bit,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );
	result = libfsapfs_file_entry_get_owner_identifier(
	          NULL,
	          &value_32bit,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );
	result = libfsapfs_file_entry_get_group_identifier(
	          NULL,
	          &value_32bit,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );
	result = libfsapfs_file_entry_get_device_identifier(
	          NULL,
	          &value_32bit,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );
	result = libfsapfs_file_entry_get_device_number(
	          NULL,
	          &value_32bit,
	          &value_32bit_2,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );
	result = libfsapfs_file_entry_get_utf8_name_size(
	          NULL,
	          &string_size,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );
	result = libfsapfs_file_entry_get_utf8_name(
	          NULL,
	          utf8_buf,
	          8,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );
	result = libfsapfs_file_entry_get_utf16_name_size(
	          NULL,
	          &string_size,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );
	result = libfsapfs_file_entry_get_utf16_name(
	          NULL,
	          utf16_buf,
	          8,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );
	result = libfsapfs_file_entry_get_utf8_symbolic_link_target_size(
	          NULL,
	          &string_size,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );
	result = libfsapfs_file_entry_get_utf8_symbolic_link_target(
	          NULL,
	          utf8_buf,
	          8,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );
	result = libfsapfs_file_entry_get_utf16_symbolic_link_target_size(
	          NULL,
	          &string_size,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );
	result = libfsapfs_file_entry_get_utf16_symbolic_link_target(
	          NULL,
	          utf16_buf,
	          8,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );
	result = libfsapfs_file_entry_get_number_of_extended_attributes(
	          NULL,
	          &count,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );
	result = libfsapfs_file_entry_get_extended_attribute_by_index(
	          NULL,
	          0,
	          &extended_attribute,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );
	result = libfsapfs_file_entry_has_extended_attribute_by_utf8_name(
	          NULL,
	          (uint8_t *) "a",
	          1,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );
	result = libfsapfs_file_entry_has_extended_attribute_by_utf16_name(
	          NULL,
	          utf16_buf,
	          1,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );
	result = libfsapfs_file_entry_get_extended_attribute_by_utf8_name(
	          NULL,
	          (uint8_t *) "a",
	          1,
	          &extended_attribute,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );
	result = libfsapfs_file_entry_get_extended_attribute_by_utf16_name(
	          NULL,
	          utf16_buf,
	          1,
	          &extended_attribute,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );
	result = libfsapfs_file_entry_get_number_of_sub_file_entries(
	          NULL,
	          &count,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );
	result = libfsapfs_file_entry_get_sub_file_entry_by_index(
	          NULL,
	          0,
	          &sub_file_entry,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );
	result = libfsapfs_file_entry_get_sub_file_entry_by_utf8_name(
	          NULL,
	          (uint8_t *) "a",
	          1,
	          &sub_file_entry,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );
	result = libfsapfs_file_entry_get_sub_file_entry_by_utf16_name(
	          NULL,
	          utf16_buf,
	          1,
	          &sub_file_entry,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );
	read_count = libfsapfs_file_entry_read_buffer(
	              NULL,
	              utf8_buf,
	              8,
	              &error );

	FSAPFS_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );
	libcerror_error_free(
	 &error );
	read_count = libfsapfs_file_entry_read_buffer_at_offset(
	              NULL,
	              utf8_buf,
	              8,
	              0,
	              &error );

	FSAPFS_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );
	libcerror_error_free(
	 &error );
	offset = libfsapfs_file_entry_seek_offset(
	          NULL,
	          0,
	          SEEK_SET,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) -1 );
	libcerror_error_free(
	 &error );
	result = libfsapfs_file_entry_get_offset(
	          NULL,
	          &offset,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );
	result = libfsapfs_file_entry_get_size(
	          NULL,
	          &size_64bit,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );
	result = libfsapfs_file_entry_get_number_of_extents(
	          NULL,
	          &count,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );
	result = libfsapfs_file_entry_get_extent_by_index(
	          NULL,
	          0,
	          &offset,
	          &size_64bit,
	          &value_32bit,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );

	return(
	 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return(
	 0 );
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

#if defined( __GNUC__ ) && !defined( LIBFSAPFS_DLL_IMPORT )

	/* TODO: add tests for libfsapfs_file_entry_initialize */

#endif /* defined( __GNUC__ ) && !defined( LIBFSAPFS_DLL_IMPORT ) */

	FSAPFS_TEST_RUN(
	 "libfsapfs_file_entry_free",
	 fsapfs_test_file_entry_free );

	FSAPFS_TEST_RUN(
	 "libfsapfs_file_entry_null_arguments",
	 fsapfs_test_file_entry_null_arguments );

	/* TODO: add tests for libfsapfs_file_entry_get_creation_time */

	/* TODO: add tests for libfsapfs_file_entry_get_modification_time */

	/* TODO: add tests for libfsapfs_file_entry_get_access_time */

	/* TODO: add tests for libfsapfs_file_entry_get_inode_change_time */

	/* TODO: add tests for libfsapfs_file_entry_get_owner_identifier */

	/* TODO: add tests for libfsapfs_file_entry_get_group_identifier */

	/* TODO: add tests for libfsapfs_file_entry_get_file_mode */

	/* TODO: add tests for libfsapfs_file_entry_get_utf8_name_size */

	/* TODO: add tests for libfsapfs_file_entry_get_utf8_name */

	/* TODO: add tests for libfsapfs_file_entry_get_utf16_name_size */

	/* TODO: add tests for libfsapfs_file_entry_get_utf16_name */

	/* TODO: add tests for libfsapfs_file_entry_get_number_of_sub_file_entries */

	/* TODO: add tests for libfsapfs_file_entry_get_sub_file_entry_by_index */

	/* TODO: add tests for libfsapfs_file_entry_read_buffer */

	/* TODO: add tests for libfsapfs_file_entry_read_buffer_at_offset */

	/* TODO: add tests for libfsapfs_file_entry_seek_offset */

	/* TODO: add tests for libfsapfs_file_entry_get_offset */

	/* TODO: add tests for libfsapfs_file_entry_get_size */

	/* TODO: add tests for libfsapfs_file_entry_get_number_of_extents */

	/* TODO: add tests for libfsapfs_file_entry_get_extent_by_index */

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}

