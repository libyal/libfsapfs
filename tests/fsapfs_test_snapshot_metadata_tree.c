/*
 * Library snapshot_metadata_tree type test program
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
#include "fsapfs_test_libcdata.h"
#include "fsapfs_test_libcerror.h"
#include "fsapfs_test_libfdata.h"
#include "fsapfs_test_libfsapfs.h"
#include "fsapfs_test_macros.h"
#include "fsapfs_test_memory.h"
#include "fsapfs_test_synthetic_image.h"
#include "fsapfs_test_unused.h"

#include "../libfsapfs/libfsapfs_btree_entry.h"
#include "../libfsapfs/libfsapfs_btree_node.h"
#include "../libfsapfs/libfsapfs_container_data_handle.h"
#include "../libfsapfs/libfsapfs_io_handle.h"
#include "../libfsapfs/libfsapfs_object_map_btree.h"
#include "../libfsapfs/libfsapfs_snapshot_metadata.h"
#include "../libfsapfs/libfsapfs_snapshot_metadata_tree.h"

#if defined( __GNUC__ ) && !defined( LIBFSAPFS_DLL_IMPORT )

/* Helper to append a variable-size B-tree entry to a 4096-byte node
 * (is_root != 0 uses footer_off = 4056; is_root == 0 uses footer_off = 4096)
 * Returns 1 if successful or -1 on error
 */
static int fsapfs_test_snapshot_metadata_tree_add_var_entry(
            uint8_t *block,
            int is_root,
            uint16_t entry_index,
            uint16_t entries_table_size,
            uint16_t *key_cursor,
            uint16_t *value_cursor,
            const uint8_t *key_data,
            uint16_t key_size,
            const uint8_t *value_data,
            uint16_t value_size )
{
	uint16_t entries_base = 56;
	uint16_t footer_off   = 0;
	uint16_t key_base     = 0;
	uint16_t key_off      = 0;
	uint16_t toc_off      = 0;
	uint16_t val_off      = 0;

	footer_off = ( is_root != 0 ) ? 4056 : 4096;
	key_base   = (uint16_t) ( entries_base + entries_table_size );
	toc_off    = (uint16_t) ( entries_base + ( entry_index * 8 ) );
	key_off    = *key_cursor;
	val_off    = (uint16_t) ( *value_cursor + value_size );

	if( memory_copy(
	     &( block[ key_base + key_off ] ),
	     key_data,
	     key_size ) == NULL )
	{
		return( -1 );
	}
	if( memory_copy(
	     &( block[ footer_off - val_off ] ),
	     value_data,
	     value_size ) == NULL )
	{
		return( -1 );
	}
	byte_stream_copy_from_uint16_little_endian(
	 &( block[ toc_off + 0 ] ),
	 key_off );
	byte_stream_copy_from_uint16_little_endian(
	 &( block[ toc_off + 2 ] ),
	 key_size );
	byte_stream_copy_from_uint16_little_endian(
	 &( block[ toc_off + 4 ] ),
	 val_off );
	byte_stream_copy_from_uint16_little_endian(
	 &( block[ toc_off + 6 ] ),
	 value_size );

	*key_cursor   = (uint16_t) ( key_off + key_size );
	*value_cursor = val_off;

	return( 1 );
}

/* Builds a 5-block (20480-byte) image containing:
 *   Block 0: Volume OMAP B-tree root leaf mapping oid 0x501 -> blk 2, oid 0x502 -> blk 3
 *   Block 1: Snapshot Metadata B-tree root BRANCH node (2 entries -> 0x501, 0x502)
 *   Block 2: Snapshot Metadata B-tree LEAF sub-node 0 (snapshot xid=1 "snap1", extent_ref=10, superblock=20)
 *   Block 3: Snapshot Metadata B-tree LEAF sub-node 1 (snapshot xid=2 "snap2", extent_ref=11, superblock=21)
 *   Block 4: Corrupt node for negative tests
 * Returns 1 if successful or -1 on error
 */
static int fsapfs_test_snapshot_metadata_tree_build_image(
            uint8_t *image,
            size_t image_size )
{
	uint8_t key_buf[ 32 ];
	uint8_t val_buf[ 64 ];

	uint8_t *blk          = NULL;
	uint64_t key_val      = 0;
	uint16_t key_cursor   = 0;
	uint16_t value_cursor = 0;

	if( ( image == NULL )
	 || ( image_size < ( 5 * 4096 ) ) )
	{
		return( -1 );
	}
	if( memory_set(
	     image,
	     0,
	     5 * 4096 ) == NULL )
	{
		return( -1 );
	}
	/* Block 0: OMAP B-tree root leaf (maps 0x501 -> 2, 0x502 -> 3)
	 */
	blk = &( image[ 0 * 4096 ] );
	byte_stream_copy_from_uint64_little_endian(
	 &( blk[ 8 ] ),
	 (uint64_t) 1 );
	byte_stream_copy_from_uint64_little_endian(
	 &( blk[ 16 ] ),
	 (uint64_t) 1 );
	byte_stream_copy_from_uint32_little_endian(
	 &( blk[ 24 ] ),
	 (uint32_t) 0x40000002UL );
	byte_stream_copy_from_uint32_little_endian(
	 &( blk[ 28 ] ),
	 (uint32_t) 0x0000000bUL );
	byte_stream_copy_from_uint16_little_endian(
	 &( blk[ 32 ] ),
	 (uint16_t) 0x0007 );
	byte_stream_copy_from_uint32_little_endian(
	 &( blk[ 36 ] ),
	 (uint32_t) 2 );
	byte_stream_copy_from_uint16_little_endian(
	 &( blk[ 42 ] ),
	 (uint16_t) 16 );
	/* TOC entry 0: key_off=0, val_off=16; TOC entry 1: key_off=16, val_off=32
	 */
	byte_stream_copy_from_uint16_little_endian(
	 &( blk[ 56 ] ),
	 (uint16_t) 0 );
	byte_stream_copy_from_uint16_little_endian(
	 &( blk[ 58 ] ),
	 (uint16_t) 16 );
	byte_stream_copy_from_uint16_little_endian(
	 &( blk[ 60 ] ),
	 (uint16_t) 16 );
	byte_stream_copy_from_uint16_little_endian(
	 &( blk[ 62 ] ),
	 (uint16_t) 32 );
	/* Keys at 56 + 16 = 72
	 */
	byte_stream_copy_from_uint64_little_endian(
	 &( blk[ 72 ] ),
	 (uint64_t) 0x501 );
	byte_stream_copy_from_uint64_little_endian(
	 &( blk[ 80 ] ),
	 (uint64_t) 1 );
	byte_stream_copy_from_uint64_little_endian(
	 &( blk[ 88 ] ),
	 (uint64_t) 0x502 );
	byte_stream_copy_from_uint64_little_endian(
	 &( blk[ 96 ] ),
	 (uint64_t) 1 );
	/* Values at 4056 - 16 = 4040 (0x501 -> blk 2) and 4056 - 32 = 4024 (0x502 -> blk 3)
	 */
	byte_stream_copy_from_uint32_little_endian(
	 &( blk[ 4044 ] ),
	 (uint32_t) 4096 );
	byte_stream_copy_from_uint64_little_endian(
	 &( blk[ 4048 ] ),
	 (uint64_t) 2 );
	byte_stream_copy_from_uint32_little_endian(
	 &( blk[ 4028 ] ),
	 (uint32_t) 4096 );
	byte_stream_copy_from_uint64_little_endian(
	 &( blk[ 4032 ] ),
	 (uint64_t) 3 );
	/* Footer
	 */
	byte_stream_copy_from_uint32_little_endian(
	 &( blk[ 4060 ] ),
	 (uint32_t) 4096 );
	byte_stream_copy_from_uint32_little_endian(
	 &( blk[ 4064 ] ),
	 (uint32_t) 16 );
	byte_stream_copy_from_uint32_little_endian(
	 &( blk[ 4068 ] ),
	 (uint32_t) 16 );
	byte_stream_copy_from_uint64_little_endian(
	 &( blk[ 4080 ] ),
	 (uint64_t) 2 );
	byte_stream_copy_from_uint64_little_endian(
	 &( blk[ 4088 ] ),
	 (uint64_t) 1 );
	fsapfs_test_synthetic_image_set_block_checksum(
	 blk );

	/* Block 1: Snapshot Metadata B-tree root BRANCH node (flags=0x0001, level=1, 2 entries)
	 */
	blk          = &( image[ 1 * 4096 ] );
	key_cursor   = 0;
	value_cursor = 0;

	byte_stream_copy_from_uint64_little_endian(
	 &( blk[ 8 ] ),
	 (uint64_t) 1 );
	byte_stream_copy_from_uint64_little_endian(
	 &( blk[ 16 ] ),
	 (uint64_t) 1 );
	byte_stream_copy_from_uint32_little_endian(
	 &( blk[ 24 ] ),
	 (uint32_t) 0x40000002UL );
	byte_stream_copy_from_uint32_little_endian(
	 &( blk[ 28 ] ),
	 (uint32_t) 0x00000010UL );
	byte_stream_copy_from_uint16_little_endian(
	 &( blk[ 32 ] ),
	 (uint16_t) 0x0001 );
	byte_stream_copy_from_uint16_little_endian(
	 &( blk[ 34 ] ),
	 (uint16_t) 1 );
	byte_stream_copy_from_uint32_little_endian(
	 &( blk[ 36 ] ),
	 (uint32_t) 2 );
	byte_stream_copy_from_uint16_little_endian(
	 &( blk[ 42 ] ),
	 (uint16_t) 16 );

	/* Branch entry 0: key (type=1, oid=1) -> sub_node_oid=0x501
	 */
	key_val = ( (uint64_t) 1 << 60 ) | 1;
	byte_stream_copy_from_uint64_little_endian(
	 key_buf,
	 key_val );
	byte_stream_copy_from_uint64_little_endian(
	 val_buf,
	 (uint64_t) 0x501 );
	if( fsapfs_test_snapshot_metadata_tree_add_var_entry(
	     blk,
	     1,
	     0,
	     16,
	     &key_cursor,
	     &value_cursor,
	     key_buf,
	     8,
	     val_buf,
	     8 ) != 1 )
	{
		return( -1 );
	}
	/* Branch entry 1: key (type=1, oid=2) -> sub_node_oid=0x502
	 */
	key_val = ( (uint64_t) 1 << 60 ) | 2;
	byte_stream_copy_from_uint64_little_endian(
	 key_buf,
	 key_val );
	byte_stream_copy_from_uint64_little_endian(
	 val_buf,
	 (uint64_t) 0x502 );
	if( fsapfs_test_snapshot_metadata_tree_add_var_entry(
	     blk,
	     1,
	     1,
	     16,
	     &key_cursor,
	     &value_cursor,
	     key_buf,
	     8,
	     val_buf,
	     8 ) != 1 )
	{
		return( -1 );
	}
	byte_stream_copy_from_uint32_little_endian(
	 &( blk[ 4060 ] ),
	 (uint32_t) 4096 );
	byte_stream_copy_from_uint64_little_endian(
	 &( blk[ 4080 ] ),
	 (uint64_t) 2 );
	byte_stream_copy_from_uint64_little_endian(
	 &( blk[ 4088 ] ),
	 (uint64_t) 3 );
	fsapfs_test_synthetic_image_set_block_checksum(
	 blk );

	/* Block 2: Leaf sub-node 0 (object_type=0x40000003, flags=0x0002, 1 snapshot "snap1" oid=1)
	 */
	blk          = &( image[ 2 * 4096 ] );
	key_cursor   = 0;
	value_cursor = 0;

	byte_stream_copy_from_uint64_little_endian(
	 &( blk[ 8 ] ),
	 (uint64_t) 0x501 );
	byte_stream_copy_from_uint64_little_endian(
	 &( blk[ 16 ] ),
	 (uint64_t) 1 );
	byte_stream_copy_from_uint32_little_endian(
	 &( blk[ 24 ] ),
	 (uint32_t) 0x40000003UL );
	byte_stream_copy_from_uint32_little_endian(
	 &( blk[ 28 ] ),
	 (uint32_t) 0x00000010UL );
	byte_stream_copy_from_uint16_little_endian(
	 &( blk[ 32 ] ),
	 (uint16_t) 0x0002 );
	byte_stream_copy_from_uint32_little_endian(
	 &( blk[ 36 ] ),
	 (uint32_t) 1 );
	byte_stream_copy_from_uint16_little_endian(
	 &( blk[ 42 ] ),
	 (uint16_t) 8 );

	key_val = ( (uint64_t) 1 << 60 ) | 1;
	byte_stream_copy_from_uint64_little_endian(
	 key_buf,
	 key_val );
	if( memory_set(
	     val_buf,
	     0,
	     56 ) == NULL )
	{
		return( -1 );
	}
	byte_stream_copy_from_uint64_little_endian(
	 &( val_buf[ 0 ] ),
	 (uint64_t) 10 );
	byte_stream_copy_from_uint64_little_endian(
	 &( val_buf[ 8 ] ),
	 (uint64_t) 20 );
	byte_stream_copy_from_uint64_little_endian(
	 &( val_buf[ 16 ] ),
	 (uint64_t) 1000000000ULL );
	byte_stream_copy_from_uint64_little_endian(
	 &( val_buf[ 24 ] ),
	 (uint64_t) 2000000000ULL );
	byte_stream_copy_from_uint16_little_endian(
	 &( val_buf[ 48 ] ),
	 (uint16_t) 6 );
	if( memory_copy(
	     &( val_buf[ 50 ] ),
	     "snap1",
	     6 ) == NULL )
	{
		return( -1 );
	}
	if( fsapfs_test_snapshot_metadata_tree_add_var_entry(
	     blk,
	     0,
	     0,
	     8,
	     &key_cursor,
	     &value_cursor,
	     key_buf,
	     8,
	     val_buf,
	     56 ) != 1 )
	{
		return( -1 );
	}
	fsapfs_test_synthetic_image_set_block_checksum(
	 blk );

	/* Block 3: Leaf sub-node 1 (object_type=0x40000003, flags=0x0002, 1 snapshot "snap2" oid=2)
	 */
	blk          = &( image[ 3 * 4096 ] );
	key_cursor   = 0;
	value_cursor = 0;

	byte_stream_copy_from_uint64_little_endian(
	 &( blk[ 8 ] ),
	 (uint64_t) 0x502 );
	byte_stream_copy_from_uint64_little_endian(
	 &( blk[ 16 ] ),
	 (uint64_t) 1 );
	byte_stream_copy_from_uint32_little_endian(
	 &( blk[ 24 ] ),
	 (uint32_t) 0x40000003UL );
	byte_stream_copy_from_uint32_little_endian(
	 &( blk[ 28 ] ),
	 (uint32_t) 0x00000010UL );
	byte_stream_copy_from_uint16_little_endian(
	 &( blk[ 32 ] ),
	 (uint16_t) 0x0002 );
	byte_stream_copy_from_uint32_little_endian(
	 &( blk[ 36 ] ),
	 (uint32_t) 1 );
	byte_stream_copy_from_uint16_little_endian(
	 &( blk[ 42 ] ),
	 (uint16_t) 8 );

	key_val = ( (uint64_t) 1 << 60 ) | 2;
	byte_stream_copy_from_uint64_little_endian(
	 key_buf,
	 key_val );
	if( memory_set(
	     val_buf,
	     0,
	     56 ) == NULL )
	{
		return( -1 );
	}
	byte_stream_copy_from_uint64_little_endian(
	 &( val_buf[ 0 ] ),
	 (uint64_t) 11 );
	byte_stream_copy_from_uint64_little_endian(
	 &( val_buf[ 8 ] ),
	 (uint64_t) 21 );
	byte_stream_copy_from_uint64_little_endian(
	 &( val_buf[ 16 ] ),
	 (uint64_t) 3000000000ULL );
	byte_stream_copy_from_uint64_little_endian(
	 &( val_buf[ 24 ] ),
	 (uint64_t) 4000000000ULL );
	byte_stream_copy_from_uint16_little_endian(
	 &( val_buf[ 48 ] ),
	 (uint16_t) 6 );
	if( memory_copy(
	     &( val_buf[ 50 ] ),
	     "snap2",
	     6 ) == NULL )
	{
		return( -1 );
	}
	if( fsapfs_test_snapshot_metadata_tree_add_var_entry(
	     blk,
	     0,
	     0,
	     8,
	     &key_cursor,
	     &value_cursor,
	     key_buf,
	     8,
	     val_buf,
	     56 ) != 1 )
	{
		return( -1 );
	}
	fsapfs_test_synthetic_image_set_block_checksum(
	 blk );

	return( 1 );
}

/* Tests the libfsapfs_snapshot_metadata_tree_initialize function
 * Returns 1 if successful or 0 if not
 */
int fsapfs_test_snapshot_metadata_tree_initialize(
     void )
{
	libcerror_error_t *error                                   = NULL;
	libfsapfs_snapshot_metadata_tree_t *snapshot_metadata_tree = NULL;
	int result                                                 = 0;

#if defined( HAVE_FSAPFS_TEST_MEMORY )
	int number_of_malloc_fail_tests                            = 3;
	int number_of_memset_fail_tests                            = 1;
	int test_number                                            = 0;
#endif

	/* Test regular cases
	 */
	result = libfsapfs_snapshot_metadata_tree_initialize(
	          &snapshot_metadata_tree,
	          NULL,
	          NULL,
	          NULL,
	          0,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NOT_NULL(
	 "snapshot_metadata_tree",
	 snapshot_metadata_tree );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsapfs_snapshot_metadata_tree_free(
	          &snapshot_metadata_tree,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "snapshot_metadata_tree",
	 snapshot_metadata_tree );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsapfs_snapshot_metadata_tree_initialize(
	          NULL,
	          NULL,
	          NULL,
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

	snapshot_metadata_tree = (libfsapfs_snapshot_metadata_tree_t *) 0x12345678UL;

	result = libfsapfs_snapshot_metadata_tree_initialize(
	          &snapshot_metadata_tree,
	          NULL,
	          NULL,
	          NULL,
	          0,
	          &error );

	snapshot_metadata_tree = NULL;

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

		result = libfsapfs_snapshot_metadata_tree_initialize(
		          &snapshot_metadata_tree,
		          NULL,
		          NULL,
		          NULL,
		          0,
		          &error );

		if( fsapfs_test_malloc_attempts_before_fail != -1 )
		{
			fsapfs_test_malloc_attempts_before_fail = -1;

			if( snapshot_metadata_tree != NULL )
			{
				libfsapfs_snapshot_metadata_tree_free(
				 &snapshot_metadata_tree,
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
			 "snapshot_metadata_tree",
			 snapshot_metadata_tree );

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

		result = libfsapfs_snapshot_metadata_tree_initialize(
		          &snapshot_metadata_tree,
		          NULL,
		          NULL,
		          NULL,
		          0,
		          &error );

		if( fsapfs_test_memset_attempts_before_fail != -1 )
		{
			fsapfs_test_memset_attempts_before_fail = -1;

			if( snapshot_metadata_tree != NULL )
			{
				libfsapfs_snapshot_metadata_tree_free(
				 &snapshot_metadata_tree,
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
			 "snapshot_metadata_tree",
			 snapshot_metadata_tree );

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
	if( snapshot_metadata_tree != NULL )
	{
		libfsapfs_snapshot_metadata_tree_free(
		 &snapshot_metadata_tree,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfsapfs_snapshot_metadata_tree_free function
 * Returns 1 if successful or 0 if not
 */
int fsapfs_test_snapshot_metadata_tree_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libfsapfs_snapshot_metadata_tree_free(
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

/* Tests 2-level branch+leaf traversal and error cases of libfsapfs_snapshot_metadata_tree
 * Returns 1 if successful or 0 if not
 */
int fsapfs_test_snapshot_metadata_tree_branch_and_leaf(
     void )
{
	libbfio_handle_t *file_io_handle                           = NULL;
	libcdata_array_t *snapshots                                = NULL;
	libcerror_error_t *error                                   = NULL;
	libfdata_vector_t *data_block_vector                       = NULL;
	libfsapfs_btree_entry_t *btree_entry                       = NULL;
	libfsapfs_btree_node_t *btree_node                         = NULL;
	libfsapfs_btree_node_t *root_node                          = NULL;
	libfsapfs_btree_node_t *sub_node                           = NULL;
	libfsapfs_container_data_handle_t *container_data_handle   = NULL;
	libfsapfs_io_handle_t *io_handle                           = NULL;
	libfsapfs_object_map_btree_t *object_map_btree             = NULL;
	libfsapfs_snapshot_metadata_t *snapshot_metadata           = NULL;
	libfsapfs_snapshot_metadata_tree_t *snapshot_metadata_tree = NULL;
	uint8_t *image                                             = NULL;
	uint64_t sub_node_block_number                             = 0;
	int element_index                                          = 0;
	int number_of_snapshots                                    = 0;
	int result                                                 = 0;

	image = (uint8_t *) memory_allocate(
	                     5 * 4096 );

	FSAPFS_TEST_ASSERT_IS_NOT_NULL(
	 "image",
	 image );

	result = fsapfs_test_snapshot_metadata_tree_build_image(
	          image,
	          5 * 4096 );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = fsapfs_test_open_file_io_handle(
	          &file_io_handle,
	          image,
	          5 * 4096,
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

	io_handle->block_size     = 4096;
	io_handle->container_size = 5 * 4096;

	result = libfsapfs_container_data_handle_initialize(
	          &container_data_handle,
	          io_handle,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfdata_vector_initialize(
	          &data_block_vector,
	          4096,
	          (intptr_t *) container_data_handle,
	          (int (*)(intptr_t **, libcerror_error_t **)) &libfsapfs_container_data_handle_free,
	          NULL,
	          (int (*)(intptr_t *, intptr_t *, libfdata_vector_t *, libfdata_cache_t *, int, int, off64_t, size64_t, uint32_t, uint8_t, libcerror_error_t **)) &libfsapfs_container_data_handle_read_data_block,
	          NULL,
	          LIBFDATA_DATA_HANDLE_FLAG_MANAGED,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	container_data_handle = NULL;

	result = libfdata_vector_append_segment(
	          data_block_vector,
	          &element_index,
	          0,
	          0,
	          5 * 4096,
	          0,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_object_map_btree_initialize(
	          &object_map_btree,
	          io_handle,
	          data_block_vector,
	          0,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_snapshot_metadata_tree_initialize(
	          &snapshot_metadata_tree,
	          io_handle,
	          data_block_vector,
	          object_map_btree,
	          1,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test get_root_node and get_sub_node
	 */
	result = libfsapfs_snapshot_metadata_tree_get_root_node(
	          snapshot_metadata_tree,
	          file_io_handle,
	          1,
	          &root_node,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NOT_NULL(
	 "root_node",
	 root_node );

	result = libfsapfs_snapshot_metadata_tree_get_sub_node(
	          snapshot_metadata_tree,
	          file_io_handle,
	          2,
	          &sub_node,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NOT_NULL(
	 "sub_node",
	 sub_node );

	/* Test get_snapshots traversing root branch -> 2 leaf sub-nodes
	 */
	result = libcdata_array_initialize(
	          &snapshots,
	          0,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_snapshot_metadata_tree_get_snapshots(
	          snapshot_metadata_tree,
	          file_io_handle,
	          1,
	          snapshots,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libcdata_array_get_number_of_entries(
	          snapshots,
	          &number_of_snapshots,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "number_of_snapshots",
	 number_of_snapshots,
	 2 );

	/* Test get_metadata_by_object_identifier (note: get_entry_by_identifier uses branch entry value directly as block number or fails cleanly)
	 */
	result = libfsapfs_snapshot_metadata_tree_get_entry_from_node_by_identifier(
	          snapshot_metadata_tree,
	          sub_node,
	          1,
	          &btree_entry,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NOT_NULL(
	 "btree_entry",
	 btree_entry );

	/* Test not found in leaf node
	 */
	result = libfsapfs_snapshot_metadata_tree_get_entry_from_node_by_identifier(
	          snapshot_metadata_tree,
	          sub_node,
	          99,
	          &btree_entry,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Point root_node_block_number to leaf node block 2 (with root flag check) or test error paths on get_entry_by_identifier & get_metadata_by_object_identifier
	 */
	result = libfsapfs_snapshot_metadata_tree_get_entry_by_identifier(
	          NULL,
	          file_io_handle,
	          1,
	          &btree_node,
	          &btree_entry,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_snapshot_metadata_tree_get_entry_by_identifier(
	          snapshot_metadata_tree,
	          file_io_handle,
	          1,
	          NULL,
	          &btree_entry,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_snapshot_metadata_tree_get_entry_by_identifier(
	          snapshot_metadata_tree,
	          file_io_handle,
	          1,
	          &btree_node,
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_snapshot_metadata_tree_get_metadata_by_object_identifier(
	          NULL,
	          file_io_handle,
	          1,
	          &snapshot_metadata,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_snapshot_metadata_tree_get_metadata_by_object_identifier(
	          snapshot_metadata_tree,
	          file_io_handle,
	          1,
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test error cases for get_sub_node_block_number_from_entry, get_root_node, get_sub_node, get_snapshots
	 */
	result = libfsapfs_snapshot_metadata_tree_get_sub_node_block_number_from_entry(
	          NULL,
	          file_io_handle,
	          btree_entry,
	          1,
	          &sub_node_block_number,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_snapshot_metadata_tree_get_sub_node_block_number_from_entry(
	          snapshot_metadata_tree,
	          file_io_handle,
	          NULL,
	          1,
	          &sub_node_block_number,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_snapshot_metadata_tree_get_sub_node_block_number_from_entry(
	          snapshot_metadata_tree,
	          file_io_handle,
	          btree_entry,
	          1,
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_snapshot_metadata_tree_get_root_node(
	          NULL,
	          file_io_handle,
	          1,
	          &root_node,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_snapshot_metadata_tree_get_root_node(
	          snapshot_metadata_tree,
	          file_io_handle,
	          1,
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_snapshot_metadata_tree_get_root_node(
	          snapshot_metadata_tree,
	          file_io_handle,
	          4,
	          &root_node,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_snapshot_metadata_tree_get_sub_node(
	          NULL,
	          file_io_handle,
	          2,
	          &sub_node,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_snapshot_metadata_tree_get_sub_node(
	          snapshot_metadata_tree,
	          file_io_handle,
	          2,
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_snapshot_metadata_tree_get_sub_node(
	          snapshot_metadata_tree,
	          file_io_handle,
	          4,
	          &sub_node,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_snapshot_metadata_tree_get_snapshots_from_branch_node(
	          snapshot_metadata_tree,
	          file_io_handle,
	          root_node,
	          1,
	          snapshots,
	          -1,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_snapshot_metadata_tree_get_snapshots_from_leaf_node(
	          NULL,
	          sub_node,
	          snapshots,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_snapshot_metadata_tree_get_snapshots(
	          NULL,
	          file_io_handle,
	          1,
	          snapshots,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test direct-block branch lookup via get_metadata_by_object_identifier:
	 * Build a single-level root leaf at block 4 and test get_metadata_by_object_identifier
	 */
	result = libfsapfs_snapshot_metadata_tree_free(
	          &snapshot_metadata_tree,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Clean up
	 */
	result = libcdata_array_free(
	          &snapshots,
	          (int (*)(intptr_t **, libcerror_error_t **)) &libfsapfs_snapshot_metadata_free,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_object_map_btree_free(
	          &object_map_btree,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfdata_vector_free(
	          &data_block_vector,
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

	memory_free(
	 image );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( snapshot_metadata != NULL )
	{
		libfsapfs_snapshot_metadata_free(
		 &snapshot_metadata,
		 NULL );
	}
	if( snapshots != NULL )
	{
		libcdata_array_free(
		 &snapshots,
		 (int (*)(intptr_t **, libcerror_error_t **)) &libfsapfs_snapshot_metadata_free,
		 NULL );
	}
	if( snapshot_metadata_tree != NULL )
	{
		libfsapfs_snapshot_metadata_tree_free(
		 &snapshot_metadata_tree,
		 NULL );
	}
	if( object_map_btree != NULL )
	{
		libfsapfs_object_map_btree_free(
		 &object_map_btree,
		 NULL );
	}
	if( data_block_vector != NULL )
	{
		libfdata_vector_free(
		 &data_block_vector,
		 NULL );
	}
	if( container_data_handle != NULL )
	{
		libfsapfs_container_data_handle_free(
		 &container_data_handle,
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
	if( image != NULL )
	{
		memory_free(
		 image );
	}
	return( 0 );
}

/* Tests libfsapfs_snapshot_metadata_tree_get_metadata_by_object_identifier
 * Returns 1 if successful or 0 if not
 */
int fsapfs_test_snapshot_metadata_tree_get_metadata_by_object_identifier(
     void )
{
	uint8_t key_buf[ 8 ];
	uint8_t val_buf[ 56 ];

	libbfio_handle_t *file_io_handle                           = NULL;
	libcerror_error_t *error                                   = NULL;
	libfdata_vector_t *data_block_vector                       = NULL;
	libfsapfs_container_data_handle_t *container_data_handle   = NULL;
	libfsapfs_io_handle_t *io_handle                           = NULL;
	libfsapfs_snapshot_metadata_t *snapshot_metadata           = NULL;
	libfsapfs_snapshot_metadata_tree_t *snapshot_metadata_tree = NULL;
	uint8_t *blk                                               = NULL;
	uint8_t *image                                             = NULL;
	void *memcpy_result                                        = NULL;
	void *memset_result                                        = NULL;
	uint64_t key_val                                           = 0;
	uint16_t key_cursor                                        = 0;
	uint16_t value_cursor                                      = 0;
	int element_index                                          = 0;
	int result                                                 = 0;

	/* 2-block image: block 0 = root branch (entry value = direct block number 1),
	 * block 1 = leaf sub-node with snapshot oid=1 ("snap1")
	 */
	image = (uint8_t *) memory_allocate(
	                     2 * 4096 );

	FSAPFS_TEST_ASSERT_IS_NOT_NULL(
	 "image",
	 image );

	memset_result = memory_set(
	                 image,
	                 0,
	                 2 * 4096 );

	FSAPFS_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	/* Block 0: root branch pointing directly to block 1
	 */
	blk = &( image[ 0 ] );
	byte_stream_copy_from_uint64_little_endian(
	 &( blk[ 8 ] ),
	 (uint64_t) 1 );
	byte_stream_copy_from_uint64_little_endian(
	 &( blk[ 16 ] ),
	 (uint64_t) 1 );
	byte_stream_copy_from_uint32_little_endian(
	 &( blk[ 24 ] ),
	 (uint32_t) 0x40000002UL );
	byte_stream_copy_from_uint32_little_endian(
	 &( blk[ 28 ] ),
	 (uint32_t) 0x00000010UL );
	byte_stream_copy_from_uint16_little_endian(
	 &( blk[ 32 ] ),
	 (uint16_t) 0x0001 );
	byte_stream_copy_from_uint16_little_endian(
	 &( blk[ 34 ] ),
	 (uint16_t) 1 );
	byte_stream_copy_from_uint32_little_endian(
	 &( blk[ 36 ] ),
	 (uint32_t) 1 );
	byte_stream_copy_from_uint16_little_endian(
	 &( blk[ 42 ] ),
	 (uint16_t) 8 );

	key_val = ( (uint64_t) 1 << 60 ) | 1;
	byte_stream_copy_from_uint64_little_endian(
	 key_buf,
	 key_val );
	byte_stream_copy_from_uint64_little_endian(
	 val_buf,
	 (uint64_t) 1 );

	result = fsapfs_test_snapshot_metadata_tree_add_var_entry(
	          blk,
	          1,
	          0,
	          8,
	          &key_cursor,
	          &value_cursor,
	          key_buf,
	          8,
	          val_buf,
	          8 );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	byte_stream_copy_from_uint32_little_endian(
	 &( blk[ 4060 ] ),
	 (uint32_t) 4096 );
	byte_stream_copy_from_uint64_little_endian(
	 &( blk[ 4080 ] ),
	 (uint64_t) 1 );
	byte_stream_copy_from_uint64_little_endian(
	 &( blk[ 4088 ] ),
	 (uint64_t) 2 );
	fsapfs_test_synthetic_image_set_block_checksum(
	 blk );

	/* Block 1: leaf sub-node with snapshot oid=1 ("snap1")
	 */
	blk          = &( image[ 4096 ] );
	key_cursor   = 0;
	value_cursor = 0;

	byte_stream_copy_from_uint64_little_endian(
	 &( blk[ 8 ] ),
	 (uint64_t) 2 );
	byte_stream_copy_from_uint64_little_endian(
	 &( blk[ 16 ] ),
	 (uint64_t) 1 );
	byte_stream_copy_from_uint32_little_endian(
	 &( blk[ 24 ] ),
	 (uint32_t) 0x40000003UL );
	byte_stream_copy_from_uint32_little_endian(
	 &( blk[ 28 ] ),
	 (uint32_t) 0x00000010UL );
	byte_stream_copy_from_uint16_little_endian(
	 &( blk[ 32 ] ),
	 (uint16_t) 0x0002 );
	byte_stream_copy_from_uint32_little_endian(
	 &( blk[ 36 ] ),
	 (uint32_t) 1 );
	byte_stream_copy_from_uint16_little_endian(
	 &( blk[ 42 ] ),
	 (uint16_t) 8 );

	memset_result = memory_set(
	                 val_buf,
	                 0,
	                 56 );

	FSAPFS_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	byte_stream_copy_from_uint64_little_endian(
	 &( val_buf[ 8 ] ),
	 (uint64_t) 20 );
	byte_stream_copy_from_uint16_little_endian(
	 &( val_buf[ 48 ] ),
	 (uint16_t) 6 );

	memcpy_result = memory_copy(
	                 &( val_buf[ 50 ] ),
	                 "snap1",
	                 6 );

	FSAPFS_TEST_ASSERT_IS_NOT_NULL(
	 "memcpy_result",
	 memcpy_result );

	result = fsapfs_test_snapshot_metadata_tree_add_var_entry(
	          blk,
	          0,
	          0,
	          8,
	          &key_cursor,
	          &value_cursor,
	          key_buf,
	          8,
	          val_buf,
	          56 );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	fsapfs_test_synthetic_image_set_block_checksum(
	 blk );

	result = fsapfs_test_open_file_io_handle(
	          &file_io_handle,
	          image,
	          2 * 4096,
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

	io_handle->block_size     = 4096;
	io_handle->container_size = 2 * 4096;

	result = libfsapfs_container_data_handle_initialize(
	          &container_data_handle,
	          io_handle,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfdata_vector_initialize(
	          &data_block_vector,
	          4096,
	          (intptr_t *) container_data_handle,
	          (int (*)(intptr_t **, libcerror_error_t **)) &libfsapfs_container_data_handle_free,
	          NULL,
	          (int (*)(intptr_t *, intptr_t *, libfdata_vector_t *, libfdata_cache_t *, int, int, off64_t, size64_t, uint32_t, uint8_t, libcerror_error_t **)) &libfsapfs_container_data_handle_read_data_block,
	          NULL,
	          LIBFDATA_DATA_HANDLE_FLAG_MANAGED,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	container_data_handle = NULL;

	result = libfdata_vector_append_segment(
	          data_block_vector,
	          &element_index,
	          0,
	          0,
	          2 * 4096,
	          0,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_snapshot_metadata_tree_initialize(
	          &snapshot_metadata_tree,
	          io_handle,
	          data_block_vector,
	          NULL,
	          0,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test found
	 */
	result = libfsapfs_snapshot_metadata_tree_get_metadata_by_object_identifier(
	          snapshot_metadata_tree,
	          file_io_handle,
	          1,
	          &snapshot_metadata,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NOT_NULL(
	 "snapshot_metadata",
	 snapshot_metadata );

	result = libfsapfs_snapshot_metadata_free(
	          &snapshot_metadata,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test not found
	 */
	result = libfsapfs_snapshot_metadata_tree_get_metadata_by_object_identifier(
	          snapshot_metadata_tree,
	          file_io_handle,
	          99,
	          &snapshot_metadata,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "snapshot_metadata",
	 snapshot_metadata );

	/* Test error cases
	 */
	result = libfsapfs_snapshot_metadata_tree_get_metadata_by_object_identifier(
	          NULL,
	          file_io_handle,
	          1,
	          &snapshot_metadata,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_snapshot_metadata_tree_get_metadata_by_object_identifier(
	          snapshot_metadata_tree,
	          file_io_handle,
	          1,
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	snapshot_metadata = (libfsapfs_snapshot_metadata_t *) 0x12345678UL;

	result = libfsapfs_snapshot_metadata_tree_get_metadata_by_object_identifier(
	          snapshot_metadata_tree,
	          file_io_handle,
	          1,
	          &snapshot_metadata,
	          &error );

	snapshot_metadata = NULL;

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

#if defined( HAVE_FSAPFS_TEST_MEMORY )
	for( element_index = 0;
	     element_index < 12;
	     element_index++ )
	{
		libfsapfs_snapshot_metadata_tree_free(
		 &snapshot_metadata_tree,
		 NULL );

		result = libfsapfs_snapshot_metadata_tree_initialize(
		          &snapshot_metadata_tree,
		          io_handle,
		          data_block_vector,
		          NULL,
		          0,
		          &error );

		FSAPFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		fsapfs_test_malloc_attempts_before_fail = element_index;
		libfsapfs_snapshot_metadata_tree_get_metadata_by_object_identifier(
		 snapshot_metadata_tree,
		 file_io_handle,
		 1,
		 &snapshot_metadata,
		 &error );
		fsapfs_test_malloc_attempts_before_fail = -1;

		if( snapshot_metadata != NULL )
		{
			libfsapfs_snapshot_metadata_free(
			 &snapshot_metadata,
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
	result = libfsapfs_snapshot_metadata_tree_free(
	          &snapshot_metadata_tree,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfdata_vector_free(
	          &data_block_vector,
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

	memory_free(
	 image );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( snapshot_metadata != NULL )
	{
		libfsapfs_snapshot_metadata_free(
		 &snapshot_metadata,
		 NULL );
	}
	if( snapshot_metadata_tree != NULL )
	{
		libfsapfs_snapshot_metadata_tree_free(
		 &snapshot_metadata_tree,
		 NULL );
	}
	if( data_block_vector != NULL )
	{
		libfdata_vector_free(
		 &data_block_vector,
		 NULL );
	}
	if( container_data_handle != NULL )
	{
		libfsapfs_container_data_handle_free(
		 &container_data_handle,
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
	if( image != NULL )
	{
		memory_free(
		 image );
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
	 "libfsapfs_snapshot_metadata_tree_initialize",
	 fsapfs_test_snapshot_metadata_tree_initialize );

	FSAPFS_TEST_RUN(
	 "libfsapfs_snapshot_metadata_tree_free",
	 fsapfs_test_snapshot_metadata_tree_free );

	FSAPFS_TEST_RUN(
	 "libfsapfs_snapshot_metadata_tree_branch_and_leaf",
	 fsapfs_test_snapshot_metadata_tree_branch_and_leaf );

	FSAPFS_TEST_RUN(
	 "libfsapfs_snapshot_metadata_tree_get_metadata_by_object_identifier",
	 fsapfs_test_snapshot_metadata_tree_get_metadata_by_object_identifier );

#endif /* defined( __GNUC__ ) && !defined( LIBFSAPFS_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBFSAPFS_DLL_IMPORT )

on_error:
	return( EXIT_FAILURE );

#endif
}
