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
#include <memory.h>
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "fsapfs_test_extern.h"
#include "fsapfs_test_functions.h"
#include "fsapfs_test_libbfio.h"
#include "fsapfs_test_libcerror.h"
#include "fsapfs_test_libfsapfs.h"
#include "fsapfs_test_macros.h"
#include "fsapfs_test_memory.h"
#include "fsapfs_test_rwlock.h"
#include "fsapfs_test_synthetic_image.h"
#include "fsapfs_test_unused.h"

#include "../libfsapfs/libfsapfs_file_entry.h"

#if !defined( LIBFSAPFS_HAVE_BFIO )

LIBFSAPFS_EXTERN \
int libfsapfs_container_open_file_io_handle(
     libfsapfs_container_t *container,
     libbfio_handle_t *file_io_handle,
     int access_flags,
     libfsapfs_error_t **error );

#endif /* !defined( LIBFSAPFS_HAVE_BFIO ) */

#if defined( __GNUC__ ) && !defined( LIBFSAPFS_DLL_IMPORT )

#endif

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

/* Tests file entry and extended attribute getters, streams, compression,
 * device numbers, symlinks, subdirectories, and error cases on synthetic APFS image
 * Returns 1 if successful or 0 if not
 */
int fsapfs_test_file_entry_synthetic(
     void )
{
	uint16_t utf16_attr_name[ 13 ]   = { 'c', 'o', 'm', '.', 't', 'e', 's', 't', '.', 'a', 't', 't', 'r' };
	uint16_t utf16_stream_name[ 15 ] = { 'c', 'o', 'm', '.', 't', 'e', 's', 't', '.', 's', 't', 'r', 'e', 'a', 'm' };
	uint16_t utf16_hello[ 9 ]        = { 'h', 'e', 'l', 'l', 'o', '.', 't', 'x', 't' };
	uint16_t utf16_missing[ 7 ]      = { 'm', 'i', 's', 's', 'i', 'n', 'g' };
	uint16_t utf16_buf[ 64 ];
	uint8_t data_buf[ 64 ];
	uint8_t utf8_buf[ 64 ];

	libbfio_handle_t *file_io_handle                   = NULL;
	libcerror_error_t *error                           = NULL;
	libfsapfs_container_t *container                   = NULL;
	libfsapfs_extended_attribute_t *extended_attribute = NULL;
	libfsapfs_file_entry_t *file_entry                 = NULL;
	libfsapfs_file_entry_t *parent_entry               = NULL;
	libfsapfs_file_entry_t *root_entry                 = NULL;
	libfsapfs_file_entry_t *sub_entry                  = NULL;
	libfsapfs_volume_t *volume                         = NULL;
	uint8_t *image                                     = NULL;
	size64_t extent_size                               = 0;
	size64_t size_64bit                                = 0;
	off64_t extent_offset                              = 0;
	off64_t offset                                     = 0;
	ssize_t read_count                                 = 0;
	size_t string_size                                 = 0;
	uint64_t identifier                                = 0;
	int64_t posix_time                                 = 0;
	uint32_t extent_flags                              = 0;
	uint32_t major_dev                                 = 0;
	uint32_t minor_dev                                 = 0;
	uint32_t value_32bit                               = 0;
	uint16_t file_mode                                 = 0;
	int count                                          = 0;
	int index                                          = 0;
	int result                                         = 0;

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

	result = fsapfs_test_open_file_io_handle(
	          &file_io_handle,
	          image,
	          FSAPFS_TEST_SYNTHETIC_IMAGE_SIZE,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_container_initialize(
	          &container,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_container_open_file_io_handle(
	          container,
	          file_io_handle,
	          LIBFSAPFS_OPEN_READ,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_container_get_volume_by_index(
	          container,
	          0,
	          &volume,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* 1. Root directory: sub-entries, lookups, error cases
	 */
	result = libfsapfs_volume_get_root_directory(
	          volume,
	          &root_entry,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_file_entry_get_number_of_sub_file_entries(
	          root_entry,
	          &count,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "count",
	 count,
	 6 );

	for( index = 0;
	     index < count;
	     index++ )
	{
		result = libfsapfs_file_entry_get_sub_file_entry_by_index(
		          root_entry,
		          index,
		          &sub_entry,
		          &error );

		FSAPFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libfsapfs_file_entry_free(
		          &sub_entry,
		          &error );

		FSAPFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );
	}
	/* Out-of-bounds and NULL error cases on root_entry
	 */
	result = libfsapfs_file_entry_get_number_of_sub_file_entries(
	          root_entry,
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_entry_get_sub_file_entry_by_index(
	          root_entry,
	          -1,
	          &sub_entry,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_entry_get_sub_file_entry_by_index(
	          root_entry,
	          99,
	          &sub_entry,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_entry_get_sub_file_entry_by_index(
	          root_entry,
	          0,
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_entry_get_sub_file_entry_by_utf8_name(
	          root_entry,
	          (uint8_t *) "hello.txt",
	          9,
	          &file_entry,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_file_entry_get_sub_file_entry_by_utf8_name(
	          root_entry,
	          (uint8_t *) "missing",
	          7,
	          &sub_entry,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libfsapfs_file_entry_get_sub_file_entry_by_utf8_name(
	          root_entry,
	          NULL,
	          9,
	          &sub_entry,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_entry_get_sub_file_entry_by_utf8_name(
	          root_entry,
	          (uint8_t *) "hello.txt",
	          9,
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_entry_get_sub_file_entry_by_utf16_name(
	          root_entry,
	          utf16_hello,
	          9,
	          &sub_entry,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_file_entry_free(
	          &sub_entry,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_file_entry_get_sub_file_entry_by_utf16_name(
	          root_entry,
	          utf16_missing,
	          7,
	          &sub_entry,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libfsapfs_file_entry_get_sub_file_entry_by_utf16_name(
	          root_entry,
	          NULL,
	          9,
	          &sub_entry,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_entry_get_sub_file_entry_by_utf16_name(
	          root_entry,
	          utf16_hello,
	          9,
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* 2. Regular file "hello.txt": metadata, read/seek, extents, inline + stream xattrs, error cases
	 */
	result = libfsapfs_file_entry_get_parent_file_entry(
	          file_entry,
	          &parent_entry,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_file_entry_free(
	          &parent_entry,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_file_entry_get_parent_file_entry(
	          file_entry,
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_entry_get_identifier(
	          file_entry,
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_entry_get_parent_identifier(
	          file_entry,
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_entry_get_creation_time(
	          file_entry,
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_entry_get_modification_time(
	          file_entry,
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_entry_get_access_time(
	          file_entry,
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_entry_get_inode_change_time(
	          file_entry,
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_entry_get_added_time(
	          file_entry,
	          &posix_time,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_file_entry_get_added_time(
	          file_entry,
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_entry_get_owner_identifier(
	          file_entry,
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_entry_get_group_identifier(
	          file_entry,
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_entry_get_file_mode(
	          file_entry,
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_entry_get_number_of_links(
	          file_entry,
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_entry_get_utf8_name_size(
	          file_entry,
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_entry_get_utf8_name(
	          file_entry,
	          utf8_buf,
	          2,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_entry_get_utf16_name_size(
	          file_entry,
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_entry_get_utf16_name(
	          file_entry,
	          utf16_buf,
	          2,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Read/seek/extents + error cases on hello.txt
	 */
	read_count = libfsapfs_file_entry_read_buffer(
	              file_entry,
	              NULL,
	              13,
	              &error );

	FSAPFS_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	libcerror_error_free(
	 &error );

	read_count = libfsapfs_file_entry_read_buffer_at_offset(
	              file_entry,
	              data_buf,
	              13,
	              0,
	              &error );

	FSAPFS_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 13 );

	read_count = libfsapfs_file_entry_read_buffer_at_offset(
	              file_entry,
	              NULL,
	              13,
	              0,
	              &error );

	FSAPFS_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	libcerror_error_free(
	 &error );

	offset = libfsapfs_file_entry_seek_offset(
	          file_entry,
	          0,
	          SEEK_END,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 (int64_t) offset,
	 (int64_t) 13 );

	offset = libfsapfs_file_entry_seek_offset(
	          file_entry,
	          -1,
	          SEEK_SET,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 (int64_t) offset,
	 (int64_t) -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_entry_get_offset(
	          file_entry,
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_entry_get_size(
	          file_entry,
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_entry_get_number_of_extents(
	          file_entry,
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_entry_get_extent_by_index(
	          file_entry,
	          -1,
	          &extent_offset,
	          &extent_size,
	          &extent_flags,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_entry_get_extent_by_index(
	          file_entry,
	          0,
	          NULL,
	          &extent_size,
	          &extent_flags,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_entry_get_extent_by_index(
	          file_entry,
	          0,
	          &extent_offset,
	          NULL,
	          &extent_flags,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_entry_get_extent_by_index(
	          file_entry,
	          0,
	          &extent_offset,
	          &extent_size,
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Extended attributes on hello.txt: both inline ("com.test.attr") and data stream ("com.test.stream")
	 */
	result = libfsapfs_file_entry_get_number_of_extended_attributes(
	          file_entry,
	          &count,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "count",
	 count,
	 2 );

	result = libfsapfs_file_entry_get_number_of_extended_attributes(
	          file_entry,
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_entry_get_extended_attribute_by_index(
	          file_entry,
	          -1,
	          &extended_attribute,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_entry_get_extended_attribute_by_index(
	          file_entry,
	          0,
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_entry_has_extended_attribute_by_utf8_name(
	          file_entry,
	          (uint8_t *) "com.test.stream",
	          15,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_file_entry_has_extended_attribute_by_utf8_name(
	          file_entry,
	          NULL,
	          15,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_entry_has_extended_attribute_by_utf16_name(
	          file_entry,
	          utf16_stream_name,
	          15,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_file_entry_has_extended_attribute_by_utf16_name(
	          file_entry,
	          utf16_missing,
	          7,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libfsapfs_file_entry_has_extended_attribute_by_utf16_name(
	          file_entry,
	          NULL,
	          15,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Exercise data-stream extended attribute "com.test.stream" thoroughly!
	 */
	result = libfsapfs_file_entry_get_extended_attribute_by_utf8_name(
	          file_entry,
	          (uint8_t *) "com.test.stream",
	          15,
	          &extended_attribute,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_extended_attribute_get_size(
	          extended_attribute,
	          &size_64bit,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_EQUAL_UINT64(
	 "size_64bit",
	 size_64bit,
	 (uint64_t) 16 );

	read_count = libfsapfs_extended_attribute_read_buffer_at_offset(
	              extended_attribute,
	              data_buf,
	              16,
	              0,
	              &error );

	FSAPFS_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 16 );

	result = memory_compare(
	          data_buf,
	          "StreamXattrData!",
	          16 );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libfsapfs_extended_attribute_get_number_of_extents(
	          extended_attribute,
	          &count,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "count",
	 count,
	 1 );

	result = libfsapfs_extended_attribute_get_extent_by_index(
	          extended_attribute,
	          0,
	          &extent_offset,
	          &extent_size,
	          &extent_flags,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Error cases on extended_attribute
	 */
	result = libfsapfs_extended_attribute_get_utf8_name_size(
	          extended_attribute,
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_extended_attribute_get_utf8_name(
	          extended_attribute,
	          utf8_buf,
	          2,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_extended_attribute_get_utf16_name_size(
	          extended_attribute,
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_extended_attribute_get_utf16_name(
	          extended_attribute,
	          utf16_buf,
	          2,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_extended_attribute_get_size(
	          extended_attribute,
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_extended_attribute_get_offset(
	          extended_attribute,
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_extended_attribute_get_number_of_extents(
	          extended_attribute,
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_extended_attribute_get_extent_by_index(
	          extended_attribute,
	          -1,
	          &extent_offset,
	          &extent_size,
	          &extent_flags,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_extended_attribute_get_extent_by_index(
	          extended_attribute,
	          0,
	          NULL,
	          &extent_size,
	          &extent_flags,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_extended_attribute_get_extent_by_index(
	          extended_attribute,
	          0,
	          &extent_offset,
	          NULL,
	          &extent_flags,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_extended_attribute_get_extent_by_index(
	          extended_attribute,
	          0,
	          &extent_offset,
	          &extent_size,
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_extended_attribute_free(
	          &extended_attribute,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_file_entry_get_extended_attribute_by_utf16_name(
	          file_entry,
	          utf16_attr_name,
	          13,
	          &extended_attribute,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_extended_attribute_free(
	          &extended_attribute,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_file_entry_free(
	          &file_entry,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* 3. Compressed file "compressed.txt"
	 */
	result = libfsapfs_volume_get_file_entry_by_utf8_path(
	          volume,
	          (uint8_t *) "/compressed.txt",
	          15,
	          &file_entry,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_file_entry_get_size(
	          file_entry,
	          &size_64bit,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_EQUAL_UINT64(
	 "size_64bit",
	 size_64bit,
	 (uint64_t) 20 );

	read_count = libfsapfs_file_entry_read_buffer_at_offset(
	              file_entry,
	              data_buf,
	              20,
	              0,
	              &error );

	FSAPFS_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 20 );

	result = memory_compare(
	          data_buf,
	          "Compressed content!\n",
	          20 );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libfsapfs_file_entry_free(
	          &file_entry,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* 4. Character device "devnode"
	 */
	result = libfsapfs_volume_get_file_entry_by_utf8_path(
	          volume,
	          (uint8_t *) "/devnode",
	          8,
	          &file_entry,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_file_entry_get_device_number(
	          file_entry,
	          &major_dev,
	          &minor_dev,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_EQUAL_UINT32(
	 "major_dev",
	 major_dev,
	 (uint32_t) 3 );

	FSAPFS_TEST_ASSERT_EQUAL_UINT32(
	 "minor_dev",
	 minor_dev,
	 (uint32_t) 5 );

	result = libfsapfs_file_entry_get_device_number(
	          file_entry,
	          NULL,
	          &minor_dev,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_entry_get_device_number(
	          file_entry,
	          &major_dev,
	          NULL,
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

	/* 5. Empty file "empty.txt"
	 */
	result = libfsapfs_volume_get_file_entry_by_utf8_path(
	          volume,
	          (uint8_t *) "/empty.txt",
	          10,
	          &file_entry,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_file_entry_get_size(
	          file_entry,
	          &size_64bit,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_EQUAL_UINT64(
	 "size_64bit",
	 size_64bit,
	 (uint64_t) 0 );

	read_count = libfsapfs_file_entry_read_buffer(
	              file_entry,
	              data_buf,
	              16,
	              &error );

	FSAPFS_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 0 );

	result = libfsapfs_file_entry_get_number_of_extents(
	          file_entry,
	          &count,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "count",
	 count,
	 0 );

	result = libfsapfs_file_entry_free(
	          &file_entry,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* 6. Symlink "link.txt": valid + error cases
	 */
	result = libfsapfs_volume_get_file_entry_by_utf8_path(
	          volume,
	          (uint8_t *) "/link.txt",
	          9,
	          &file_entry,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_file_entry_get_utf8_symbolic_link_target_size(
	          file_entry,
	          &string_size,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_file_entry_get_utf8_symbolic_link_target(
	          file_entry,
	          utf8_buf,
	          64,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_file_entry_get_utf8_symbolic_link_target(
	          file_entry,
	          utf8_buf,
	          2,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_entry_get_utf16_symbolic_link_target_size(
	          file_entry,
	          &string_size,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_file_entry_get_utf16_symbolic_link_target(
	          file_entry,
	          utf16_buf,
	          64,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_file_entry_get_utf16_symbolic_link_target(
	          file_entry,
	          utf16_buf,
	          2,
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

	/* Suppress unused warnings on helper locals
	 */
	(void) identifier;
	(void) value_32bit;
	(void) file_mode;

	/* Clean up
	 */
	result = libfsapfs_file_entry_free(
	          &root_entry,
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

	result = libfsapfs_container_close(
	          container,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libfsapfs_container_free(
	          &container,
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

	memory_free(
	 image );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( extended_attribute != NULL )
	{
		libfsapfs_extended_attribute_free(
		 &extended_attribute,
		 NULL );
	}
	if( parent_entry != NULL )
	{
		libfsapfs_file_entry_free(
		 &parent_entry,
		 NULL );
	}
	if( sub_entry != NULL )
	{
		libfsapfs_file_entry_free(
		 &sub_entry,
		 NULL );
	}
	if( file_entry != NULL )
	{
		libfsapfs_file_entry_free(
		 &file_entry,
		 NULL );
	}
	if( root_entry != NULL )
	{
		libfsapfs_file_entry_free(
		 &root_entry,
		 NULL );
	}
	if( volume != NULL )
	{
		libfsapfs_volume_free(
		 &volume,
		 NULL );
	}
	if( container != NULL )
	{
		libfsapfs_container_free(
		 &container,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	if( image != NULL )
	{
		memory_free(
		 image );
	}
	return( 0 );
}

/* Tests rwlock and memory failure error paths on file_entry and extended_attribute
 * Returns 1 if successful or 0 if not
 */
int fsapfs_test_file_entry_fault_injection(
     void )
{
#if defined( HAVE_FSAPFS_TEST_RWLOCK_HOOK )
	uint16_t utf16_attr[ 13 ] = { 'c', 'o', 'm', '.', 't', 'e', 's', 't', '.', 'a', 't', 't', 'r' };
	uint16_t utf16_buf[ 64 ];
	uint8_t data_buf[ 64 ];
	uint8_t utf8_buf[ 64 ];
#endif
#if defined( HAVE_FSAPFS_TEST_RWLOCK_HOOK ) || defined( HAVE_FSAPFS_TEST_MEMORY )
	uint16_t utf16_hello[ 9 ] = { 'h', 'e', 'l', 'l', 'o', '.', 't', 'x', 't' };
#endif

	libbfio_handle_t *file_io_handle                   = NULL;
	libcerror_error_t *error                           = NULL;
	libfsapfs_container_t *container                   = NULL;
	libfsapfs_extended_attribute_t *extended_attribute = NULL;
	libfsapfs_file_entry_t *file_entry                 = NULL;
	libfsapfs_file_entry_t *link_entry                 = NULL;
	libfsapfs_file_entry_t *root_entry                 = NULL;
	libfsapfs_file_entry_t *sub_entry                  = NULL;
	libfsapfs_volume_t *volume                         = NULL;
	uint8_t *image                                     = NULL;
	int result                                         = 0;

#if defined( HAVE_FSAPFS_TEST_RWLOCK_HOOK )
	size64_t size_64bit                                = 0;
	off64_t offset                                     = 0;
	size_t string_size                                 = 0;
	uint64_t identifier                                = 0;
	int64_t timestamp                                  = 0;
	uint32_t value_32bit                               = 0;
	uint32_t value_32bit_2                             = 0;
	uint16_t file_mode                                 = 0;
	int count                                          = 0;
	int mode                                           = 0;
#endif

#if defined( HAVE_FSAPFS_TEST_RWLOCK_HOOK ) || defined( HAVE_FSAPFS_TEST_MEMORY )
	int test_number                                    = 0;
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

	result = fsapfs_test_open_file_io_handle(
	          &file_io_handle,
	          image,
	          FSAPFS_TEST_SYNTHETIC_IMAGE_SIZE,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_container_initialize(
	          &container,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_container_open_file_io_handle(
	          container,
	          file_io_handle,
	          LIBFSAPFS_OPEN_READ,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_container_get_volume_by_index(
	          container,
	          0,
	          &volume,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_volume_get_root_directory(
	          volume,
	          &root_entry,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_volume_get_file_entry_by_utf8_path(
	          volume,
	          (uint8_t *) "/hello.txt",
	          10,
	          &file_entry,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_volume_get_file_entry_by_utf8_path(
	          volume,
	          (uint8_t *) "/link.txt",
	          9,
	          &link_entry,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_file_entry_get_extended_attribute_by_utf8_name(
	          file_entry,
	          (uint8_t *) "com.test.attr",
	          13,
	          &extended_attribute,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

#if defined( HAVE_FSAPFS_TEST_RWLOCK_HOOK )
	/* Test rdlock (mode=0), wrlock (mode=1), and unlock (mode=2) failure paths
	 */
	for( mode = 0;
	     mode < 3;
	     mode++ )
	{
		for( test_number = 0;
		     test_number < 42;
		     test_number++ )
		{
			if( mode == 0 )
			{
				fsapfs_test_pthread_rwlock_rdlock_attempts_before_fail = 0;
			}
			else if( mode == 1 )
			{
				fsapfs_test_pthread_rwlock_wrlock_attempts_before_fail = 0;
			}
#if defined( HAVE_PTHREAD_RWLOCK_UNLOCK_HOOK )
			else
			{
				fsapfs_test_pthread_rwlock_unlock_attempts_before_fail = 0;
			}
#endif
			switch( test_number )
			{
				case 0:
					libfsapfs_file_entry_get_identifier( file_entry, &identifier, &error );
					break;
				case 1:
					libfsapfs_file_entry_get_parent_identifier( file_entry, &identifier, &error );
					break;
				case 2:
					libfsapfs_file_entry_get_parent_file_entry( file_entry, &sub_entry, &error );
					break;
				case 3:
					libfsapfs_file_entry_get_creation_time( file_entry, &timestamp, &error );
					break;
				case 4:
					libfsapfs_file_entry_get_modification_time( file_entry, &timestamp, &error );
					break;
				case 5:
					libfsapfs_file_entry_get_access_time( file_entry, &timestamp, &error );
					break;
				case 6:
					libfsapfs_file_entry_get_inode_change_time( file_entry, &timestamp, &error );
					break;
				case 7:
					libfsapfs_file_entry_get_added_time( file_entry, &timestamp, &error );
					break;
				case 8:
					libfsapfs_file_entry_get_owner_identifier( file_entry, &value_32bit, &error );
					break;
				case 9:
					libfsapfs_file_entry_get_group_identifier( file_entry, &value_32bit, &error );
					break;
				case 10:
					libfsapfs_file_entry_get_file_mode( file_entry, &file_mode, &error );
					break;
				case 11:
					libfsapfs_file_entry_get_number_of_links( file_entry, &value_32bit, &error );
					break;
				case 12:
					libfsapfs_file_entry_get_device_number( file_entry, &value_32bit, &value_32bit_2, &error );
					break;
				case 13:
					libfsapfs_file_entry_get_utf8_name_size( file_entry, &string_size, &error );
					break;
				case 14:
					libfsapfs_file_entry_get_utf8_name( file_entry, utf8_buf, 64, &error );
					break;
				case 15:
					libfsapfs_file_entry_get_utf16_name_size( file_entry, &string_size, &error );
					break;
				case 16:
					libfsapfs_file_entry_get_utf16_name( file_entry, utf16_buf, 64, &error );
					break;
				case 17:
					libfsapfs_file_entry_get_utf8_symbolic_link_target_size( link_entry, &string_size, &error );
					break;
				case 18:
					libfsapfs_file_entry_get_utf8_symbolic_link_target( link_entry, utf8_buf, 64, &error );
					break;
				case 19:
					libfsapfs_file_entry_get_utf16_symbolic_link_target_size( link_entry, &string_size, &error );
					break;
				case 20:
					libfsapfs_file_entry_get_utf16_symbolic_link_target( link_entry, utf16_buf, 64, &error );
					break;
				case 21:
					libfsapfs_file_entry_get_number_of_extended_attributes( file_entry, &count, &error );
					break;
				case 22:
					libfsapfs_file_entry_get_extended_attribute_by_index( file_entry, 0, &extended_attribute, &error );
					break;
				case 23:
					libfsapfs_file_entry_has_extended_attribute_by_utf8_name( file_entry, (uint8_t *) "com.test.attr", 13, &error );
					break;
				case 24:
					libfsapfs_file_entry_has_extended_attribute_by_utf16_name( file_entry, utf16_attr, 13, &error );
					break;
				case 25:
					libfsapfs_file_entry_get_extended_attribute_by_utf8_name( file_entry, (uint8_t *) "com.test.attr", 13, &extended_attribute, &error );
					break;
				case 26:
					libfsapfs_file_entry_get_extended_attribute_by_utf16_name( file_entry, utf16_attr, 13, &extended_attribute, &error );
					break;
				case 27:
					libfsapfs_file_entry_get_number_of_sub_file_entries( root_entry, &count, &error );
					break;
				case 28:
					libfsapfs_file_entry_get_sub_file_entry_by_index( root_entry, 0, &sub_entry, &error );
					break;
				case 29:
					libfsapfs_file_entry_get_sub_file_entry_by_utf8_name( root_entry, (uint8_t *) "hello.txt", 9, &sub_entry, &error );
					break;
				case 30:
					libfsapfs_file_entry_get_sub_file_entry_by_utf16_name( root_entry, utf16_hello, 9, &sub_entry, &error );
					break;
				case 31:
					libfsapfs_file_entry_read_buffer( file_entry, data_buf, 13, &error );
					break;
				case 32:
					libfsapfs_file_entry_read_buffer_at_offset( file_entry, data_buf, 13, 0, &error );
					break;
				case 33:
					libfsapfs_file_entry_seek_offset( file_entry, 0, SEEK_SET, &error );
					break;
				case 34:
					libfsapfs_file_entry_get_offset( file_entry, &offset, &error );
					break;
				case 35:
					libfsapfs_file_entry_get_size( file_entry, &size_64bit, &error );
					break;
				case 36:
					libfsapfs_file_entry_get_number_of_extents( file_entry, &count, &error );
					break;
				case 37:
					libfsapfs_file_entry_get_extent_by_index( file_entry, 0, &offset, &size_64bit, &value_32bit, &error );
					break;
				case 38:
					libfsapfs_extended_attribute_get_utf8_name_size( extended_attribute, &string_size, &error );
					break;
				case 39:
					libfsapfs_extended_attribute_get_utf8_name( extended_attribute, utf8_buf, 64, &error );
					break;
				case 40:
					libfsapfs_extended_attribute_get_utf16_name_size( extended_attribute, &string_size, &error );
					break;
				case 41:
					libfsapfs_extended_attribute_get_utf16_name( extended_attribute, utf16_buf, 64, &error );
					break;
			}
			fsapfs_test_pthread_rwlock_rdlock_attempts_before_fail = -1;
			fsapfs_test_pthread_rwlock_wrlock_attempts_before_fail = -1;
#if defined( HAVE_PTHREAD_RWLOCK_UNLOCK_HOOK )
			fsapfs_test_pthread_rwlock_unlock_attempts_before_fail = -1;
#endif
			if( error != NULL )
			{
				libcerror_error_free(
				 &error );
			}
			if( sub_entry != NULL )
			{
				libfsapfs_file_entry_free(
				 &sub_entry,
				 NULL );
			}
		}
		/* Also test extended_attribute stream rwlock failure paths
		 */
		for( test_number = 0;
		     test_number < 7;
		     test_number++ )
		{
			if( mode == 0 )
			{
				fsapfs_test_pthread_rwlock_rdlock_attempts_before_fail = 0;
			}
			else if( mode == 1 )
			{
				fsapfs_test_pthread_rwlock_wrlock_attempts_before_fail = 0;
			}
#if defined( HAVE_PTHREAD_RWLOCK_UNLOCK_HOOK )
			else
			{
				fsapfs_test_pthread_rwlock_unlock_attempts_before_fail = 0;
			}
#endif
			switch( test_number )
			{
				case 0:
					libfsapfs_extended_attribute_read_buffer( extended_attribute, data_buf, 5, &error );
					break;
				case 1:
					libfsapfs_extended_attribute_read_buffer_at_offset( extended_attribute, data_buf, 5, 0, &error );
					break;
				case 2:
					libfsapfs_extended_attribute_seek_offset( extended_attribute, 0, SEEK_SET, &error );
					break;
				case 3:
					libfsapfs_extended_attribute_get_offset( extended_attribute, &offset, &error );
					break;
				case 4:
					libfsapfs_extended_attribute_get_size( extended_attribute, &size_64bit, &error );
					break;
				case 5:
					libfsapfs_extended_attribute_get_number_of_extents( extended_attribute, &count, &error );
					break;
				case 6:
					libfsapfs_extended_attribute_get_extent_by_index( extended_attribute, 0, &offset, &size_64bit, &value_32bit, &error );
					break;
			}
			fsapfs_test_pthread_rwlock_rdlock_attempts_before_fail = -1;
			fsapfs_test_pthread_rwlock_wrlock_attempts_before_fail = -1;
#if defined( HAVE_PTHREAD_RWLOCK_UNLOCK_HOOK )
			fsapfs_test_pthread_rwlock_unlock_attempts_before_fail = -1;
#endif
			if( error != NULL )
			{
				libcerror_error_free(
				 &error );
			}
		}
	}
#endif /* defined( HAVE_FSAPFS_TEST_RWLOCK_HOOK ) */

#if defined( HAVE_FSAPFS_TEST_MEMORY )
	/* Test malloc failure loops on key file_entry operations
	 */
	for( test_number = 0;
	     test_number < 12;
	     test_number++ )
	{
		fsapfs_test_malloc_attempts_before_fail = test_number;
		libfsapfs_file_entry_get_sub_file_entry_by_index(
		 root_entry,
		 0,
		 &sub_entry,
		 &error );
		fsapfs_test_malloc_attempts_before_fail = -1;

		if( sub_entry != NULL )
		{
			libfsapfs_file_entry_free(
			 &sub_entry,
			 NULL );
		}
		if( error != NULL )
		{
			libcerror_error_free(
			 &error );
		}
		fsapfs_test_malloc_attempts_before_fail = test_number;
		libfsapfs_file_entry_get_parent_file_entry(
		 file_entry,
		 &sub_entry,
		 &error );
		fsapfs_test_malloc_attempts_before_fail = -1;

		if( sub_entry != NULL )
		{
			libfsapfs_file_entry_free(
			 &sub_entry,
			 NULL );
		}
		if( error != NULL )
		{
			libcerror_error_free(
			 &error );
		}
		fsapfs_test_malloc_attempts_before_fail = test_number;
		libfsapfs_file_entry_get_sub_file_entry_by_utf8_name(
		 root_entry,
		 (uint8_t *) "hello.txt",
		 9,
		 &sub_entry,
		 &error );
		fsapfs_test_malloc_attempts_before_fail = -1;

		if( sub_entry != NULL )
		{
			libfsapfs_file_entry_free(
			 &sub_entry,
			 NULL );
		}
		if( error != NULL )
		{
			libcerror_error_free(
			 &error );
		}
		fsapfs_test_malloc_attempts_before_fail = test_number;
		libfsapfs_file_entry_get_sub_file_entry_by_utf16_name(
		 root_entry,
		 utf16_hello,
		 9,
		 &sub_entry,
		 &error );
		fsapfs_test_malloc_attempts_before_fail = -1;

		if( sub_entry != NULL )
		{
			libfsapfs_file_entry_free(
			 &sub_entry,
			 NULL );
		}
		if( error != NULL )
		{
			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( HAVE_FSAPFS_TEST_MEMORY ) */

	/* Clean up
	 */
	result = libfsapfs_extended_attribute_free(
	          &extended_attribute,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_file_entry_free(
	          &link_entry,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_file_entry_free(
	          &file_entry,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_file_entry_free(
	          &root_entry,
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

	result = libfsapfs_container_close(
	          container,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libfsapfs_container_free(
	          &container,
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

	memory_free(
	 image );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( extended_attribute != NULL )
	{
		libfsapfs_extended_attribute_free(
		 &extended_attribute,
		 NULL );
	}
	if( sub_entry != NULL )
	{
		libfsapfs_file_entry_free(
		 &sub_entry,
		 NULL );
	}
	if( link_entry != NULL )
	{
		libfsapfs_file_entry_free(
		 &link_entry,
		 NULL );
	}
	if( file_entry != NULL )
	{
		libfsapfs_file_entry_free(
		 &file_entry,
		 NULL );
	}
	if( root_entry != NULL )
	{
		libfsapfs_file_entry_free(
		 &root_entry,
		 NULL );
	}
	if( volume != NULL )
	{
		libfsapfs_volume_free(
		 &volume,
		 NULL );
	}
	if( container != NULL )
	{
		libfsapfs_container_free(
		 &container,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	if( image != NULL )
	{
		memory_free(
		 image );
	}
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

#if defined( __GNUC__ ) && !defined( LIBFSAPFS_DLL_IMPORT )

	/* TODO: add tests for libfsapfs_file_entry_initialize
	 */

#endif

	FSAPFS_TEST_RUN(
	 "libfsapfs_file_entry_free",
	 fsapfs_test_file_entry_free );

	FSAPFS_TEST_RUN(
	 "libfsapfs_file_entry_null_arguments",
	 fsapfs_test_file_entry_null_arguments );

	FSAPFS_TEST_RUN(
	 "libfsapfs_file_entry_synthetic",
	 fsapfs_test_file_entry_synthetic );

	FSAPFS_TEST_RUN(
	 "libfsapfs_file_entry_fault_injection",
	 fsapfs_test_file_entry_fault_injection );

	/* TODO: add tests for libfsapfs_file_entry_get_creation_time
	 */

	/* TODO: add tests for libfsapfs_file_entry_get_modification_time
	 */

	/* TODO: add tests for libfsapfs_file_entry_get_access_time
	 */

	/* TODO: add tests for libfsapfs_file_entry_get_inode_change_time
	 */

	/* TODO: add tests for libfsapfs_file_entry_get_owner_identifier
	 */

	/* TODO: add tests for libfsapfs_file_entry_get_group_identifier
	 */

	/* TODO: add tests for libfsapfs_file_entry_get_file_mode
	 */

	/* TODO: add tests for libfsapfs_file_entry_get_utf8_name_size
	 */

	/* TODO: add tests for libfsapfs_file_entry_get_utf8_name
	 */

	/* TODO: add tests for libfsapfs_file_entry_get_utf16_name_size
	 */

	/* TODO: add tests for libfsapfs_file_entry_get_utf16_name
	 */

	/* TODO: add tests for libfsapfs_file_entry_get_number_of_sub_file_entries
	 */

	/* TODO: add tests for libfsapfs_file_entry_get_sub_file_entry_by_index
	 */

	/* TODO: add tests for libfsapfs_file_entry_read_buffer
	 */

	/* TODO: add tests for libfsapfs_file_entry_read_buffer_at_offset
	 */

	/* TODO: add tests for libfsapfs_file_entry_seek_offset
	 */

	/* TODO: add tests for libfsapfs_file_entry_get_offset
	 */

	/* TODO: add tests for libfsapfs_file_entry_get_size
	 */

	/* TODO: add tests for libfsapfs_file_entry_get_number_of_extents
	 */

	/* TODO: add tests for libfsapfs_file_entry_get_extent_by_index
	 */

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}

