/*
 * Library debug functions test program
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
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "fsapfs_test_functions.h"
#include "fsapfs_test_libbfio.h"
#include "fsapfs_test_libcerror.h"
#include "fsapfs_test_libfsapfs.h"
#include "fsapfs_test_macros.h"
#include "fsapfs_test_unused.h"

#include "../libfsapfs/libfsapfs_debug.h"
#include "../libfsapfs/libfsapfs_definitions.h"
#include "../libfsapfs/libfsapfs_libfdatetime.h"
#include "../libfsapfs/libfsapfs_libfguid.h"

#if defined( __GNUC__ ) && !defined( LIBFSAPFS_DLL_IMPORT )

#if defined( HAVE_DEBUG_OUTPUT )

/* Tests the libfsapfs_debug_print_btree_flags function
 * Returns 1 if successful or 0 if not
 */
int fsapfs_test_debug_print_btree_flags(
     void )
{
	/* Test regular cases
	 */
	libfsapfs_debug_print_btree_flags(
	 0xffffffffUL );

	libfsapfs_debug_print_btree_flags(
	 0 );

	return( 1 );
}

/* Tests the libfsapfs_debug_print_btree_node_flags function
 * Returns 1 if successful or 0 if not
 */
int fsapfs_test_debug_print_btree_node_flags(
     void )
{
	/* Test regular cases
	 */
	libfsapfs_debug_print_btree_node_flags(
	 0xffff );

	libfsapfs_debug_print_btree_node_flags(
	 0 );

	return( 1 );
}

/* Tests the libfsapfs_debug_print_checkpoint_flags function
 * Returns 1 if successful or 0 if not
 */
int fsapfs_test_debug_print_checkpoint_flags(
     void )
{
	/* Test regular cases
	 */
	libfsapfs_debug_print_checkpoint_flags(
	 0xffffffffUL );

	libfsapfs_debug_print_checkpoint_flags(
	 0 );

	return( 1 );
}

/* Tests the libfsapfs_debug_print_container_compatible_features_flags function
 * Returns 1 if successful or 0 if not
 */
int fsapfs_test_debug_print_container_compatible_features_flags(
     void )
{
	/* Test regular cases
	 */
	libfsapfs_debug_print_container_compatible_features_flags(
	 0xffffffffffffffffULL );

	libfsapfs_debug_print_container_compatible_features_flags(
	 0 );

	return( 1 );
}

/* Tests the libfsapfs_debug_print_container_incompatible_features_flags function
 * Returns 1 if successful or 0 if not
 */
int fsapfs_test_debug_print_container_incompatible_features_flags(
     void )
{
	/* Test regular cases
	 */
	libfsapfs_debug_print_container_incompatible_features_flags(
	 0xffffffffffffffffULL );

	libfsapfs_debug_print_container_incompatible_features_flags(
	 0 );

	return( 1 );
}

/* Tests the libfsapfs_debug_print_container_read_only_compatible_features_flags function
 * Returns 1 if successful or 0 if not
 */
int fsapfs_test_debug_print_container_read_only_compatible_features_flags(
     void )
{
	/* Test regular cases
	 */
	libfsapfs_debug_print_container_read_only_compatible_features_flags(
	 0xffffffffffffffffULL );

	libfsapfs_debug_print_container_read_only_compatible_features_flags(
	 0 );

	return( 1 );
}

/* Tests the libfsapfs_debug_print_directory_entry_flags function
 * Returns 1 if successful or 0 if not
 */
int fsapfs_test_debug_print_directory_entry_flags(
     void )
{
	/* Test regular cases
	 */
	libfsapfs_debug_print_directory_entry_flags(
	 0xffff );

	libfsapfs_debug_print_directory_entry_flags(
	 0 );

	return( 1 );
}

/* Tests the libfsapfs_debug_print_extended_attribute_flags function
 * Returns 1 if successful or 0 if not
 */
int fsapfs_test_debug_print_extended_attribute_flags(
     void )
{
	/* Test regular cases
	 */
	libfsapfs_debug_print_extended_attribute_flags(
	 0xffff );

	libfsapfs_debug_print_extended_attribute_flags(
	 0 );

	return( 1 );
}

/* Tests the libfsapfs_debug_print_extended_field_flags function
 * Returns 1 if successful or 0 if not
 */
int fsapfs_test_debug_print_extended_field_flags(
     void )
{
	/* Test regular cases
	 */
	libfsapfs_debug_print_extended_field_flags(
	 0xff );

	libfsapfs_debug_print_extended_field_flags(
	 0 );

	return( 1 );
}

/* Tests the libfsapfs_debug_print_inode_flags function
 * Returns 1 if successful or 0 if not
 */
int fsapfs_test_debug_print_inode_flags(
     void )
{
	/* Test regular cases
	 */
	libfsapfs_debug_print_inode_flags(
	 0xffffffffffffffffULL );

	libfsapfs_debug_print_inode_flags(
	 0 );

	return( 1 );
}

/* Tests the libfsapfs_debug_print_volume_compatible_features_flags function
 * Returns 1 if successful or 0 if not
 */
int fsapfs_test_debug_print_volume_compatible_features_flags(
     void )
{
	/* Test regular cases
	 */
	libfsapfs_debug_print_volume_compatible_features_flags(
	 0xffffffffffffffffULL );

	libfsapfs_debug_print_volume_compatible_features_flags(
	 0 );

	return( 1 );
}

/* Tests the libfsapfs_debug_print_volume_flags function
 * Returns 1 if successful or 0 if not
 */
int fsapfs_test_debug_print_volume_flags(
     void )
{
	/* Test regular cases
	 */
	libfsapfs_debug_print_volume_flags(
	 0xffffffffffffffffULL );

	libfsapfs_debug_print_volume_flags(
	 0 );

	return( 1 );
}

/* Tests the libfsapfs_debug_print_volume_incompatible_features_flags function
 * Returns 1 if successful or 0 if not
 */
int fsapfs_test_debug_print_volume_incompatible_features_flags(
     void )
{
	/* Test regular cases
	 */
	libfsapfs_debug_print_volume_incompatible_features_flags(
	 0xffffffffffffffffULL );

	libfsapfs_debug_print_volume_incompatible_features_flags(
	 0 );

	return( 1 );
}

/* Tests the libfsapfs_debug_print_volume_read_only_compatible_features_flags function
 * Returns 1 if successful or 0 if not
 */
int fsapfs_test_debug_print_volume_read_only_compatible_features_flags(
     void )
{
	/* Test regular cases
	 */
	libfsapfs_debug_print_volume_read_only_compatible_features_flags(
	 0xffffffffffffffffULL );

	libfsapfs_debug_print_volume_read_only_compatible_features_flags(
	 0 );

	return( 1 );
}

/* Tests the libfsapfs_debug_print_file_system_data_type function
 * Returns 1 if successful or 0 if not
 */
int fsapfs_test_debug_print_file_system_data_type(
     void )
{
	const char *string = NULL;
	uint8_t value      = 0;

	for( value = 0;
	     value < 16;
	     value++ )
	{
		string = libfsapfs_debug_print_file_system_data_type(
		          value );

		FSAPFS_TEST_ASSERT_IS_NOT_NULL(
		 "string",
		 string );
	}
	return( 1 );

on_error:
	return( 0 );
}

/* Tests the libfsapfs_debug_print_directory_record_extended_field_type function
 * Returns 1 if successful or 0 if not
 */
int fsapfs_test_debug_print_directory_record_extended_field_type(
     void )
{
	const char *string = NULL;
	uint8_t value      = 0;

	for( value = 0;
	     value < 8;
	     value++ )
	{
		string = libfsapfs_debug_print_directory_record_extended_field_type(
		          value );

		FSAPFS_TEST_ASSERT_IS_NOT_NULL(
		 "string",
		 string );
	}
	return( 1 );

on_error:
	return( 0 );
}

/* Tests the libfsapfs_debug_print_inode_extended_field_type function
 * Returns 1 if successful or 0 if not
 */
int fsapfs_test_debug_print_inode_extended_field_type(
     void )
{
	const char *string = NULL;
	uint8_t value      = 0;

	for( value = 0;
	     value < 20;
	     value++ )
	{
		string = libfsapfs_debug_print_inode_extended_field_type(
		          value );

		FSAPFS_TEST_ASSERT_IS_NOT_NULL(
		 "string",
		 string );
	}
	return( 1 );

on_error:
	return( 0 );
}

/* Tests the libfsapfs_debug_print_posix_time_value function
 * Returns 1 if successful or 0 if not
 */
int fsapfs_test_debug_print_posix_time_value(
     void )
{
	uint8_t byte_stream[ 8 ] = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = libfsapfs_debug_print_posix_time_value(
	          "fsapfs_test_debug_print_posix_time_value",
	          "value",
	          byte_stream,
	          8,
	          LIBFDATETIME_ENDIAN_LITTLE,
	          LIBFDATETIME_POSIX_TIME_VALUE_TYPE_NANO_SECONDS_64BIT_SIGNED,
	          LIBFDATETIME_STRING_FORMAT_TYPE_ISO8601 | LIBFDATETIME_STRING_FORMAT_FLAG_DATE_TIME_NANO_SECONDS,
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
	result = libfsapfs_debug_print_posix_time_value(
	          "fsapfs_test_debug_print_posix_time_value",
	          "value",
	          NULL,
	          8,
	          LIBFDATETIME_ENDIAN_LITTLE,
	          LIBFDATETIME_POSIX_TIME_VALUE_TYPE_NANO_SECONDS_64BIT_SIGNED,
	          LIBFDATETIME_STRING_FORMAT_TYPE_ISO8601 | LIBFDATETIME_STRING_FORMAT_FLAG_DATE_TIME_NANO_SECONDS,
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

/* Tests the libfsapfs_debug_print_guid_value function
 * Returns 1 if successful or 0 if not
 */
int fsapfs_test_debug_print_guid_value(
     void )
{
	uint8_t byte_stream[ 16 ] = {
		0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08,
		0x09, 0x0a, 0x0b, 0x0c, 0x0d, 0x0e, 0x0f, 0x10 };
	libcerror_error_t *error  = NULL;
	int result                = 0;

	/* Test regular cases
	 */
	result = libfsapfs_debug_print_guid_value(
	          "fsapfs_test_debug_print_guid_value",
	          "value",
	          byte_stream,
	          16,
	          LIBFGUID_ENDIAN_BIG,
	          LIBFGUID_STRING_FORMAT_FLAG_USE_LOWER_CASE,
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
	result = libfsapfs_debug_print_guid_value(
	          "fsapfs_test_debug_print_guid_value",
	          "value",
	          NULL,
	          16,
	          LIBFGUID_ENDIAN_BIG,
	          LIBFGUID_STRING_FORMAT_FLAG_USE_LOWER_CASE,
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

/* Tests the libfsapfs_debug_print_read_offsets function
 * Returns 1 if successful or 0 if not
 */
int fsapfs_test_debug_print_read_offsets(
     void )
{
	uint8_t buffer[ 16 ];

	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	int result                       = 0;

	/* Initialize test
	 */
	result = fsapfs_test_open_file_io_handle(
	          &file_io_handle,
	          buffer,
	          16,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NOT_NULL(
	 "file_io_handle",
	 file_io_handle );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libfsapfs_debug_print_read_offsets(
	          file_io_handle,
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
	result = libfsapfs_debug_print_read_offsets(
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

	/* Clean up
	 */
	result = fsapfs_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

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
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( HAVE_DEBUG_OUTPUT ) */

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

#if defined( HAVE_DEBUG_OUTPUT )

	FSAPFS_TEST_RUN(
	 "libfsapfs_debug_print_btree_flags",
	 fsapfs_test_debug_print_btree_flags );

	FSAPFS_TEST_RUN(
	 "libfsapfs_debug_print_btree_node_flags",
	 fsapfs_test_debug_print_btree_node_flags );

	FSAPFS_TEST_RUN(
	 "libfsapfs_debug_print_checkpoint_flags",
	 fsapfs_test_debug_print_checkpoint_flags );

	FSAPFS_TEST_RUN(
	 "libfsapfs_debug_print_container_compatible_features_flags",
	 fsapfs_test_debug_print_container_compatible_features_flags );

	FSAPFS_TEST_RUN(
	 "libfsapfs_debug_print_container_incompatible_features_flags",
	 fsapfs_test_debug_print_container_incompatible_features_flags );

	FSAPFS_TEST_RUN(
	 "libfsapfs_debug_print_container_read_only_compatible_features_flags",
	 fsapfs_test_debug_print_container_read_only_compatible_features_flags );

	FSAPFS_TEST_RUN(
	 "libfsapfs_debug_print_directory_entry_flags",
	 fsapfs_test_debug_print_directory_entry_flags );

	FSAPFS_TEST_RUN(
	 "libfsapfs_debug_print_extended_attribute_flags",
	 fsapfs_test_debug_print_extended_attribute_flags );

	FSAPFS_TEST_RUN(
	 "libfsapfs_debug_print_extended_field_flags",
	 fsapfs_test_debug_print_extended_field_flags );

	FSAPFS_TEST_RUN(
	 "libfsapfs_debug_print_inode_flags",
	 fsapfs_test_debug_print_inode_flags );

	FSAPFS_TEST_RUN(
	 "libfsapfs_debug_print_volume_compatible_features_flags",
	 fsapfs_test_debug_print_volume_compatible_features_flags );

	FSAPFS_TEST_RUN(
	 "libfsapfs_debug_print_volume_flags",
	 fsapfs_test_debug_print_volume_flags );

	FSAPFS_TEST_RUN(
	 "libfsapfs_debug_print_volume_incompatible_features_flags",
	 fsapfs_test_debug_print_volume_incompatible_features_flags );

	FSAPFS_TEST_RUN(
	 "libfsapfs_debug_print_volume_read_only_compatible_features_flags",
	 fsapfs_test_debug_print_volume_read_only_compatible_features_flags );

	FSAPFS_TEST_RUN(
	 "libfsapfs_debug_print_file_system_data_type",
	 fsapfs_test_debug_print_file_system_data_type );

	FSAPFS_TEST_RUN(
	 "libfsapfs_debug_print_directory_record_extended_field_type",
	 fsapfs_test_debug_print_directory_record_extended_field_type );

	FSAPFS_TEST_RUN(
	 "libfsapfs_debug_print_inode_extended_field_type",
	 fsapfs_test_debug_print_inode_extended_field_type );

	FSAPFS_TEST_RUN(
	 "libfsapfs_debug_print_posix_time_value",
	 fsapfs_test_debug_print_posix_time_value );

	FSAPFS_TEST_RUN(
	 "libfsapfs_debug_print_guid_value",
	 fsapfs_test_debug_print_guid_value );

	FSAPFS_TEST_RUN(
	 "libfsapfs_debug_print_read_offsets",
	 fsapfs_test_debug_print_read_offsets );

#endif /* defined( HAVE_DEBUG_OUTPUT ) */

#endif /* defined( __GNUC__ ) && !defined( LIBFSAPFS_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBFSAPFS_DLL_IMPORT )

#if defined( HAVE_DEBUG_OUTPUT )

on_error:
	return( EXIT_FAILURE );

#endif /* defined( HAVE_DEBUG_OUTPUT ) */

#endif /* defined( __GNUC__ ) && !defined( LIBFSAPFS_DLL_IMPORT ) */
}
