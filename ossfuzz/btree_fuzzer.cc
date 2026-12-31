/*
 * OSS-Fuzz target for libfsapfs B-tree functions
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

#include <stddef.h>
#include <stdint.h>

/* Note that some of the OSS-Fuzz engines use C++
 */
extern "C" {

#include "ossfuzz_libfsapfs.h"

#include "../libfsapfs/libfsapfs_attribute_values.h"
#include "../libfsapfs/libfsapfs_btree_footer.h"
#include "../libfsapfs/libfsapfs_btree_node.h"
#include "../libfsapfs/libfsapfs_btree_node_header.h"
#include "../libfsapfs/libfsapfs_checkpoint_map_entry.h"
#include "../libfsapfs/libfsapfs_directory_record.h"
#include "../libfsapfs/libfsapfs_file_extent.h"
#include "../libfsapfs/libfsapfs_inode.h"
#include "../libfsapfs/libfsapfs_object_map_descriptor.h"
#include "../libfsapfs/libfsapfs_snapshot_metadata.h"

#define LIBFSAPFS_FUZZER_MAXIMUM_NUMBER_OF_ENTRIES	16

/* Exercises the attribute values type
 */
static void btree_fuzzer_exercise_attribute_values(
             const uint8_t *data,
             size_t size )
{
	uint8_t utf8_string[ 256 ];
	uint16_t utf16_default_name[ 6 ] = { 'a', '_', 'f', 'i', 'l', 'e' };
	uint16_t utf16_string[ 256 ];

	libfsapfs_attribute_values_t *attribute_values          = NULL;
	libfsapfs_file_extent_t *file_extent                    = NULL;
	size_t utf8_string_size                                 = 0;
	size_t utf16_string_size                                = 0;
	int extent_index                                        = 0;
	int number_of_extents                                   = 0;

	if( libfsapfs_attribute_values_initialize(
	     &attribute_values,
	     NULL ) != 1 )
	{
		return;
	}
	libfsapfs_attribute_values_read_key_data(
	 attribute_values,
	 data,
	 size,
	 NULL );

	libfsapfs_attribute_values_read_value_data(
	 attribute_values,
	 data,
	 size,
	 NULL );

	libfsapfs_attribute_values_compare_name_with_utf8_string(
	 attribute_values,
	 (uint8_t *) "a_file",
	 6,
	 NULL );

	libfsapfs_attribute_values_compare_name_with_utf16_string(
	 attribute_values,
	 utf16_default_name,
	 6,
	 NULL );

	if( ( libfsapfs_attribute_values_get_utf8_name_size(
	       attribute_values,
	       &utf8_string_size,
	       NULL ) == 1 )
	 && ( utf8_string_size > 0 ) )
	{
		libfsapfs_attribute_values_get_utf8_name(
		 attribute_values,
		 utf8_string,
		 sizeof( utf8_string ),
		 NULL );
	}
	if( ( libfsapfs_attribute_values_get_utf16_name_size(
	       attribute_values,
	       &utf16_string_size,
	       NULL ) == 1 )
	 && ( utf16_string_size > 0 ) )
	{
		libfsapfs_attribute_values_get_utf16_name(
		 attribute_values,
		 utf16_string,
		 sizeof( utf16_string ) / sizeof( uint16_t ),
		 NULL );
	}
	if( libfsapfs_attribute_values_get_number_of_extents(
	     attribute_values,
	     &number_of_extents,
	     NULL ) == 1 )
	{
		for( extent_index = 0;
		     ( extent_index < number_of_extents )
		  && ( extent_index < LIBFSAPFS_FUZZER_MAXIMUM_NUMBER_OF_ENTRIES );
		     extent_index++ )
		{
			libfsapfs_attribute_values_get_extent_by_index(
			 attribute_values,
			 extent_index,
			 &file_extent,
			 NULL );

			file_extent = NULL;
		}
	}
	libfsapfs_attribute_values_free(
	 &attribute_values,
	 NULL );
}

/* Exercises the B-tree footer type
 */
static void btree_fuzzer_exercise_btree_footer(
             const uint8_t *data,
             size_t size )
{
	libfsapfs_btree_footer_t *btree_footer = NULL;

	if( libfsapfs_btree_footer_initialize(
	     &btree_footer,
	     NULL ) == 1 )
	{
		libfsapfs_btree_footer_read_data(
		 btree_footer,
		 data,
		 size,
		 NULL );

		libfsapfs_btree_footer_free(
		 &btree_footer,
		 NULL );
	}
}

/* Exercises the B-tree node type
 */
static void btree_fuzzer_exercise_btree_node(
             const uint8_t *data,
             size_t size )
{
	libfsapfs_btree_entry_t *btree_entry    = NULL;
	libfsapfs_btree_node_t *btree_node      = NULL;
	int entry_index                         = 0;
	int number_of_entries                   = 0;
	int result                              = 0;

	if( libfsapfs_btree_node_initialize(
	     &btree_node,
	     NULL ) == 1 )
	{
		if( libfsapfs_btree_node_read_data(
		     btree_node,
		     data,
		     size,
		     NULL ) == 1 )
		{
			libfsapfs_btree_node_is_leaf_node(
			 btree_node,
			 NULL );

			if( libfsapfs_btree_node_get_number_of_entries(
			     btree_node,
			     &number_of_entries,
			     NULL ) == 1 )
			{
				for( entry_index = 0;
				     ( entry_index < number_of_entries )
				  && ( entry_index < LIBFSAPFS_FUZZER_MAXIMUM_NUMBER_OF_ENTRIES );
				     entry_index++ )
				{
					result = libfsapfs_btree_node_get_entry_by_index(
					          btree_node,
					          entry_index,
					          &btree_entry,
					          NULL );

					if( result == 1 )
					{
						btree_entry = NULL;
					}
				}
			}
		}
		libfsapfs_btree_node_free(
		 &btree_node,
		 NULL );
	}
}

/* Exercises the B-tree node header type
 */
static void btree_fuzzer_exercise_btree_node_header(
             const uint8_t *data,
             size_t size )
{
	libfsapfs_btree_node_header_t *btree_node_header = NULL;

	if( libfsapfs_btree_node_header_initialize(
	     &btree_node_header,
	     NULL ) == 1 )
	{
		libfsapfs_btree_node_header_read_data(
		 btree_node_header,
		 data,
		 size,
		 NULL );

		libfsapfs_btree_node_header_free(
		 &btree_node_header,
		 NULL );
	}
}

/* Exercises the checkpoint map entry type
 */
static void btree_fuzzer_exercise_checkpoint_map_entry(
             const uint8_t *data,
             size_t size )
{
	libfsapfs_checkpoint_map_entry_t *checkpoint_map_entry = NULL;

	if( libfsapfs_checkpoint_map_entry_initialize(
	     &checkpoint_map_entry,
	     NULL ) == 1 )
	{
		libfsapfs_checkpoint_map_entry_read_data(
		 checkpoint_map_entry,
		 data,
		 size,
		 NULL );

		libfsapfs_checkpoint_map_entry_free(
		 &checkpoint_map_entry,
		 NULL );
	}
}

/* Exercises the directory record type
 */
static void btree_fuzzer_exercise_directory_record(
             const uint8_t *data,
             size_t size )
{
	libfsapfs_directory_record_t *cloned_directory_record      = NULL;
	libfsapfs_directory_record_t *directory_record             = NULL;
	int64_t posix_time                                         = 0;
	uint64_t identifier                                        = 0;

	if( libfsapfs_directory_record_initialize(
	     &directory_record,
	     NULL ) == 1 )
	{
		libfsapfs_directory_record_read_key_data(
		 directory_record,
		 data,
		 size,
		 NULL );

		libfsapfs_directory_record_read_value_data(
		 directory_record,
		 data,
		 size,
		 NULL );

		libfsapfs_directory_record_get_identifier(
		 directory_record,
		 &identifier,
		 NULL );

		libfsapfs_directory_record_get_added_time(
		 directory_record,
		 &posix_time,
		 NULL );

		if( libfsapfs_directory_record_clone(
		     &cloned_directory_record,
		     directory_record,
		     NULL ) == 1 )
		{
			libfsapfs_directory_record_free(
			 &cloned_directory_record,
			 NULL );
		}
		libfsapfs_directory_record_free(
		 &directory_record,
		 NULL );
	}
}

/* Exercises the file extent type
 */
static void btree_fuzzer_exercise_file_extent(
             const uint8_t *data,
             size_t size )
{
	libfsapfs_file_extent_t *file_extent = NULL;

	if( libfsapfs_file_extent_initialize(
	     &file_extent,
	     NULL ) == 1 )
	{
		libfsapfs_file_extent_read_key_data(
		 file_extent,
		 data,
		 size,
		 NULL );

		libfsapfs_file_extent_read_value_data(
		 file_extent,
		 data,
		 size,
		 NULL );

		libfsapfs_file_extent_free(
		 &file_extent,
		 NULL );
	}
}

/* Exercises the inode type
 */
static void btree_fuzzer_exercise_inode(
             const uint8_t *data,
             size_t size )
{
	uint8_t utf8_string[ 256 ];
	uint16_t utf16_string[ 256 ];

	libfsapfs_inode_t *inode                = NULL;
	int64_t posix_time                      = 0;
	size_t utf8_string_size                 = 0;
	size_t utf16_string_size                = 0;
	uint32_t major_device_number            = 0;
	uint32_t minor_device_number            = 0;
	uint64_t value_64bit                    = 0;
	uint32_t value_32bit                    = 0;
	uint16_t value_16bit                    = 0;

	if( libfsapfs_inode_initialize(
	     &inode,
	     NULL ) == 1 )
	{
		libfsapfs_inode_read_key_data(
		 inode,
		 data,
		 size,
		 NULL );

		libfsapfs_inode_read_value_data(
		 inode,
		 data,
		 size,
		 NULL );

		libfsapfs_inode_get_identifier(
		 inode,
		 &value_64bit,
		 NULL );

		libfsapfs_inode_get_parent_identifier(
		 inode,
		 &value_64bit,
		 NULL );

		libfsapfs_inode_get_creation_time(
		 inode,
		 &posix_time,
		 NULL );

		libfsapfs_inode_get_modification_time(
		 inode,
		 &posix_time,
		 NULL );

		libfsapfs_inode_get_inode_change_time(
		 inode,
		 &posix_time,
		 NULL );

		libfsapfs_inode_get_access_time(
		 inode,
		 &posix_time,
		 NULL );

		libfsapfs_inode_get_owner_identifier(
		 inode,
		 &value_32bit,
		 NULL );

		libfsapfs_inode_get_group_identifier(
		 inode,
		 &value_32bit,
		 NULL );

		libfsapfs_inode_get_device_identifier(
		 inode,
		 &value_32bit,
		 NULL );

		libfsapfs_inode_get_device_number(
		 inode,
		 &major_device_number,
		 &minor_device_number,
		 NULL );

		libfsapfs_inode_get_file_mode(
		 inode,
		 &value_16bit,
		 NULL );

		libfsapfs_inode_get_number_of_links(
		 inode,
		 &value_32bit,
		 NULL );

		if( ( libfsapfs_inode_get_utf8_name_size(
		       inode,
		       &utf8_string_size,
		       NULL ) == 1 )
		 && ( utf8_string_size > 0 ) )
		{
			libfsapfs_inode_get_utf8_name(
			 inode,
			 utf8_string,
			 sizeof( utf8_string ),
			 NULL );
		}
		if( ( libfsapfs_inode_get_utf16_name_size(
		       inode,
		       &utf16_string_size,
		       NULL ) == 1 )
		 && ( utf16_string_size > 0 ) )
		{
			libfsapfs_inode_get_utf16_name(
			 inode,
			 utf16_string,
			 sizeof( utf16_string ) / sizeof( uint16_t ),
			 NULL );
		}
		libfsapfs_inode_get_flags(
		 inode,
		 &value_64bit,
		 NULL );

		libfsapfs_inode_get_data_stream_identifier(
		 inode,
		 &value_64bit,
		 NULL );

		libfsapfs_inode_get_data_stream_size(
		 inode,
		 &value_64bit,
		 NULL );

		libfsapfs_inode_free(
		 &inode,
		 NULL );
	}
}

/* Exercises the object map descriptor type
 */
static void btree_fuzzer_exercise_object_map_descriptor(
             const uint8_t *data,
             size_t size )
{
	libfsapfs_object_map_descriptor_t *object_map_descriptor = NULL;

	if( libfsapfs_object_map_descriptor_initialize(
	     &object_map_descriptor,
	     NULL ) == 1 )
	{
		libfsapfs_object_map_descriptor_read_key_data(
		 object_map_descriptor,
		 data,
		 size,
		 NULL );

		libfsapfs_object_map_descriptor_read_value_data(
		 object_map_descriptor,
		 data,
		 size,
		 NULL );

		libfsapfs_object_map_descriptor_free(
		 &object_map_descriptor,
		 NULL );
	}
}

/* Exercises the snapshot metadata type
 */
static void btree_fuzzer_exercise_snapshot_metadata(
             const uint8_t *data,
             size_t size )
{
	uint8_t utf8_string[ 256 ];
	uint16_t utf16_string[ 256 ];

	libfsapfs_snapshot_metadata_t *snapshot_metadata    = NULL;
	size_t utf8_string_size                             = 0;
	size_t utf16_string_size                            = 0;

	if( libfsapfs_snapshot_metadata_initialize(
	     &snapshot_metadata,
	     NULL ) == 1 )
	{
		libfsapfs_snapshot_metadata_read_key_data(
		 snapshot_metadata,
		 data,
		 size,
		 NULL );

		libfsapfs_snapshot_metadata_read_value_data(
		 snapshot_metadata,
		 data,
		 size,
		 NULL );

		if( ( libfsapfs_snapshot_metadata_get_utf8_name_size(
		       snapshot_metadata,
		       &utf8_string_size,
		       NULL ) == 1 )
		 && ( utf8_string_size > 0 ) )
		{
			libfsapfs_snapshot_metadata_get_utf8_name(
			 snapshot_metadata,
			 utf8_string,
			 sizeof( utf8_string ),
			 NULL );
		}
		if( ( libfsapfs_snapshot_metadata_get_utf16_name_size(
		       snapshot_metadata,
		       &utf16_string_size,
		       NULL ) == 1 )
		 && ( utf16_string_size > 0 ) )
		{
			libfsapfs_snapshot_metadata_get_utf16_name(
			 snapshot_metadata,
			 utf16_string,
			 sizeof( utf16_string ) / sizeof( uint16_t ),
			 NULL );
		}
		libfsapfs_snapshot_metadata_free(
		 &snapshot_metadata,
		 NULL );
	}
}

int LLVMFuzzerTestOneInput(
     const uint8_t *data,
     size_t size )
{
	if( size == 0 )
	{
		return( 0 );
	}
	btree_fuzzer_exercise_attribute_values(
	 data,
	 size );

	btree_fuzzer_exercise_btree_footer(
	 data,
	 size );

	btree_fuzzer_exercise_btree_node(
	 data,
	 size );

	btree_fuzzer_exercise_btree_node_header(
	 data,
	 size );

	btree_fuzzer_exercise_checkpoint_map_entry(
	 data,
	 size );

	btree_fuzzer_exercise_directory_record(
	 data,
	 size );

	btree_fuzzer_exercise_file_extent(
	 data,
	 size );

	btree_fuzzer_exercise_inode(
	 data,
	 size );

	btree_fuzzer_exercise_object_map_descriptor(
	 data,
	 size );

	btree_fuzzer_exercise_snapshot_metadata(
	 data,
	 size );

	return( 0 );
}

} /* extern "C" */