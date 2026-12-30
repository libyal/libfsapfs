/*
 * Synthetic APFS container image generator functions for testing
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
#include <system_string.h>
#include <types.h>

#include "fsapfs_test_libcerror.h"
#include "fsapfs_test_synthetic_image.h"

/* Computes and writes the APFS Fletcher-64 checksum for a 4096-byte block
 */
void fsapfs_test_synthetic_image_set_block_checksum(
      uint8_t *block )
{
	size_t offset        = 0;
	uint64_t checksum    = 0;
	uint64_t lower_32bit = 0;
	uint64_t upper_32bit = 0;
	uint32_t value_32bit = 0;

	for( offset = 8;
	     offset < 4096;
	     offset += 4 )
	{
		byte_stream_copy_to_uint32_little_endian(
		 &( block[ offset ] ),
		 value_32bit );

		lower_32bit += value_32bit;
		upper_32bit += lower_32bit;
	}
	lower_32bit %= 0xffffffffUL;
	upper_32bit %= 0xffffffffUL;

	value_32bit = (uint32_t) ( 0xffffffffUL - ( ( lower_32bit + upper_32bit ) % 0xffffffffUL ) );
	upper_32bit = 0xffffffffUL - ( ( lower_32bit + value_32bit ) % 0xffffffffUL );
	checksum    = ( upper_32bit << 32 ) | value_32bit;

	byte_stream_copy_from_uint64_little_endian(
	 &( block[ 0 ] ),
	 checksum );
}

/* Appends a variable-size B-tree entry to a 4096-byte root leaf node
 * Returns 1 if successful or -1 on error
 */
int fsapfs_test_synthetic_image_btree_add_var_entry(
     uint8_t *block,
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
	uint16_t footer_off   = 4056;
	uint16_t key_base     = 0;
	uint16_t key_off      = 0;
	uint16_t toc_off      = 0;
	uint16_t val_off      = 0;

	if( ( block == NULL )
	 || ( key_cursor == NULL )
	 || ( value_cursor == NULL )
	 || ( key_data == NULL )
	 || ( value_data == NULL ) )
	{
		return( -1 );
	}
	key_base = (uint16_t) ( entries_base + entries_table_size );
	toc_off  = (uint16_t) ( entries_base + ( entry_index * 8 ) );
	key_off  = *key_cursor;
	val_off  = (uint16_t) ( *value_cursor + value_size );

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

/* Builds a valid 16-block (65536-byte) synthetic APFS container image in memory
 * Contains:
 *   - Container superblock (NXSB), checkpoint map, object map & B-tree
 *   - Volume "TestVolume" (APSB), object map & B-tree, snapshot "snap1"
 *   - Root directory (inode 2) with:
 *       * "compressed.txt" (inode 19, inline decmpfs uncompressed payload)
 *       * "devnode" (inode 20, character device major=3 minor=5)
 *       * "empty.txt" (inode 21, 0-byte regular file)
 *       * "hello.txt" (inode 16, 13-byte regular file + inline & stream xattrs)
 *       * "link.txt" (inode 17, symlink -> "hello.txt")
 *       * "subdir" (inode 18, directory containing "nested.txt" -> inode 16)
 * Returns 1 if successful or -1 on error
 */
int fsapfs_test_synthetic_image_build(
     uint8_t *image,
     size_t image_size )
{
	uint8_t container_uuid[ 16 ] = {
		0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08,
		0x09, 0x0a, 0x0b, 0x0c, 0x0d, 0x0e, 0x0f, 0x10 };
	uint8_t volume_uuid[ 16 ]    = {
		0xa0, 0xa1, 0xa2, 0xa3, 0xa4, 0xa5, 0xa6, 0xa7,
		0xa8, 0xa9, 0xaa, 0xab, 0xac, 0xad, 0xae, 0xaf };
	uint8_t key_buf[ 64 ];
	uint8_t val_buf[ 256 ];

	uint8_t *blk          = NULL;
	uint64_t fsid_key     = 0;
	uint16_t entry_idx    = 0;
	uint16_t key_cursor   = 0;
	uint16_t toc_size     = 0;
	uint16_t value_cursor = 0;

	if( ( image == NULL )
	 || ( image_size < FSAPFS_TEST_SYNTHETIC_IMAGE_SIZE ) )
	{
		return( -1 );
	}
	if( memory_set(
	     image,
	     0,
	     FSAPFS_TEST_SYNTHETIC_IMAGE_SIZE ) == NULL )
	{
		return( -1 );
	}
	/* Block 0: NXSB Container Superblock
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
	 (uint32_t) 0x80000001UL );
	if( memory_copy(
	     &( blk[ 32 ] ),
	     "NXSB",
	     4 ) == NULL )
	{
		return( -1 );
	}
	byte_stream_copy_from_uint32_little_endian(
	 &( blk[ 36 ] ),
	 (uint32_t) 4096 );
	byte_stream_copy_from_uint64_little_endian(
	 &( blk[ 40 ] ),
	 (uint64_t) FSAPFS_TEST_SYNTHETIC_IMAGE_NUMBER_OF_BLOCKS );
	/* Compatible, read-only compatible, and incompatible feature flags
	 */
	byte_stream_copy_from_uint64_little_endian(
	 &( blk[ 48 ] ),
	 (uint64_t) 0x0000000000000001ULL );
	if( memory_copy(
	     &( blk[ 72 ] ),
	     container_uuid,
	     16 ) == NULL )
	{
		return( -1 );
	}
	byte_stream_copy_from_uint64_little_endian(
	 &( blk[ 88 ] ),
	 (uint64_t) 0x500 );
	byte_stream_copy_from_uint64_little_endian(
	 &( blk[ 96 ] ),
	 (uint64_t) 2 );
	byte_stream_copy_from_uint32_little_endian(
	 &( blk[ 104 ] ),
	 (uint32_t) 1 );
	byte_stream_copy_from_uint64_little_endian(
	 &( blk[ 112 ] ),
	 (uint64_t) 1 );
	byte_stream_copy_from_uint64_little_endian(
	 &( blk[ 160 ] ),
	 (uint64_t) 2 );
	byte_stream_copy_from_uint32_little_endian(
	 &( blk[ 180 ] ),
	 (uint32_t) 1 );
	byte_stream_copy_from_uint64_little_endian(
	 &( blk[ 184 ] ),
	 (uint64_t) 0x402 );
	fsapfs_test_synthetic_image_set_block_checksum(
	 blk );

	/* Block 1: Checkpoint Map (CPM)
	 */
	blk = &( image[ 1 * 4096 ] );
	byte_stream_copy_from_uint64_little_endian(
	 &( blk[ 8 ] ),
	 (uint64_t) 2 );
	byte_stream_copy_from_uint64_little_endian(
	 &( blk[ 16 ] ),
	 (uint64_t) 1 );
	byte_stream_copy_from_uint32_little_endian(
	 &( blk[ 24 ] ),
	 (uint32_t) 0x4000000cUL );
	byte_stream_copy_from_uint32_little_endian(
	 &( blk[ 32 ] ),
	 (uint32_t) 1 );
	fsapfs_test_synthetic_image_set_block_checksum(
	 blk );

	/* Block 2: Container Object Map (OMAP)
	 */
	blk = &( image[ 2 * 4096 ] );
	byte_stream_copy_from_uint64_little_endian(
	 &( blk[ 8 ] ),
	 (uint64_t) 3 );
	byte_stream_copy_from_uint64_little_endian(
	 &( blk[ 16 ] ),
	 (uint64_t) 1 );
	byte_stream_copy_from_uint32_little_endian(
	 &( blk[ 24 ] ),
	 (uint32_t) 0x4000000bUL );
	byte_stream_copy_from_uint32_little_endian(
	 &( blk[ 40 ] ),
	 (uint32_t) 0x40000002UL );
	byte_stream_copy_from_uint64_little_endian(
	 &( blk[ 48 ] ),
	 (uint64_t) 3 );
	fsapfs_test_synthetic_image_set_block_checksum(
	 blk );

	/* Block 3: Container OMAP B-tree root leaf (maps 0x402 -> block 4)
	 */
	blk = &( image[ 3 * 4096 ] );
	byte_stream_copy_from_uint64_little_endian(
	 &( blk[ 8 ] ),
	 (uint64_t) 4 );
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
	 (uint32_t) 1 );
	byte_stream_copy_from_uint16_little_endian(
	 &( blk[ 42 ] ),
	 (uint16_t) 16 );
	byte_stream_copy_from_uint16_little_endian(
	 &( blk[ 56 ] ),
	 (uint16_t) 0 );
	byte_stream_copy_from_uint16_little_endian(
	 &( blk[ 58 ] ),
	 (uint16_t) 16 );
	byte_stream_copy_from_uint64_little_endian(
	 &( blk[ 72 ] ),
	 (uint64_t) 0x402 );
	byte_stream_copy_from_uint64_little_endian(
	 &( blk[ 80 ] ),
	 (uint64_t) 1 );
	byte_stream_copy_from_uint32_little_endian(
	 &( blk[ 4044 ] ),
	 (uint32_t) 4096 );
	byte_stream_copy_from_uint64_little_endian(
	 &( blk[ 4048 ] ),
	 (uint64_t) 4 );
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
	 (uint64_t) 1 );
	byte_stream_copy_from_uint64_little_endian(
	 &( blk[ 4088 ] ),
	 (uint64_t) 1 );
	fsapfs_test_synthetic_image_set_block_checksum(
	 blk );

	/* Block 4: APSB Volume Superblock
	 */
	blk = &( image[ 4 * 4096 ] );
	byte_stream_copy_from_uint64_little_endian(
	 &( blk[ 8 ] ),
	 (uint64_t) 0x402 );
	byte_stream_copy_from_uint64_little_endian(
	 &( blk[ 16 ] ),
	 (uint64_t) 1 );
	byte_stream_copy_from_uint32_little_endian(
	 &( blk[ 24 ] ),
	 (uint32_t) 0x0000000dUL );
	if( memory_copy(
	     &( blk[ 32 ] ),
	     "APSB",
	     4 ) == NULL )
	{
		return( -1 );
	}
	/* Features: defrag (0x01)
	 */
	byte_stream_copy_from_uint64_little_endian(
	 &( blk[ 40 ] ),
	 (uint64_t) 0x0000000000000001ULL );
	/* Incompatible features: case-sensitive (0x08)
	 */
	byte_stream_copy_from_uint64_little_endian(
	 &( blk[ 56 ] ),
	 (uint64_t) 0x0000000000000008ULL );
	/* Unmount time
	 */
	byte_stream_copy_from_uint64_little_endian(
	 &( blk[ 64 ] ),
	 (uint64_t) 1700000000000000000ULL );
	byte_stream_copy_from_uint64_little_endian(
	 &( blk[ 88 ] ),
	 (uint64_t) 16 );
	byte_stream_copy_from_uint32_little_endian(
	 &( blk[ 116 ] ),
	 (uint32_t) 0x00000002UL );
	byte_stream_copy_from_uint32_little_endian(
	 &( blk[ 124 ] ),
	 (uint32_t) 0x40000002UL );
	byte_stream_copy_from_uint64_little_endian(
	 &( blk[ 128 ] ),
	 (uint64_t) 5 );
	byte_stream_copy_from_uint64_little_endian(
	 &( blk[ 136 ] ),
	 (uint64_t) 0x404 );
	byte_stream_copy_from_uint64_little_endian(
	 &( blk[ 144 ] ),
	 (uint64_t) 12 );
	byte_stream_copy_from_uint64_little_endian(
	 &( blk[ 152 ] ),
	 (uint64_t) 8 );
	byte_stream_copy_from_uint64_little_endian(
	 &( blk[ 176 ] ),
	 (uint64_t) 30 );
	byte_stream_copy_from_uint64_little_endian(
	 &( blk[ 184 ] ),
	 (uint64_t) 4 );
	byte_stream_copy_from_uint64_little_endian(
	 &( blk[ 192 ] ),
	 (uint64_t) 2 );
	byte_stream_copy_from_uint64_little_endian(
	 &( blk[ 200 ] ),
	 (uint64_t) 1 );
	byte_stream_copy_from_uint64_little_endian(
	 &( blk[ 208 ] ),
	 (uint64_t) 1 );
	byte_stream_copy_from_uint64_little_endian(
	 &( blk[ 216 ] ),
	 (uint64_t) 1 );
	if( memory_copy(
	     &( blk[ 240 ] ),
	     volume_uuid,
	     16 ) == NULL )
	{
		return( -1 );
	}
	/* Last modification time
	 */
	byte_stream_copy_from_uint64_little_endian(
	 &( blk[ 256 ] ),
	 (uint64_t) 1700000001000000000ULL );
	byte_stream_copy_from_uint64_little_endian(
	 &( blk[ 264 ] ),
	 (uint64_t) 1 );
	/* Formatted by
	 */
	if( memory_copy(
	     &( blk[ 272 ] ),
	     "newfs_apfs",
	     11 ) == NULL )
	{
		return( -1 );
	}
	byte_stream_copy_from_uint64_little_endian(
	 &( blk[ 304 ] ),
	 (uint64_t) 1699999999000000000ULL );
	/* Volume name at offset 704
	 */
	if( memory_copy(
	     &( blk[ 704 ] ),
	     "TestVolume",
	     11 ) == NULL )
	{
		return( -1 );
	}
	fsapfs_test_synthetic_image_set_block_checksum(
	 blk );

	/* Block 5: Volume Object Map (OMAP)
	 */
	blk = &( image[ 5 * 4096 ] );
	byte_stream_copy_from_uint64_little_endian(
	 &( blk[ 8 ] ),
	 (uint64_t) 5 );
	byte_stream_copy_from_uint64_little_endian(
	 &( blk[ 16 ] ),
	 (uint64_t) 1 );
	byte_stream_copy_from_uint32_little_endian(
	 &( blk[ 24 ] ),
	 (uint32_t) 0x4000000bUL );
	byte_stream_copy_from_uint32_little_endian(
	 &( blk[ 40 ] ),
	 (uint32_t) 0x40000002UL );
	byte_stream_copy_from_uint64_little_endian(
	 &( blk[ 48 ] ),
	 (uint64_t) 6 );
	fsapfs_test_synthetic_image_set_block_checksum(
	 blk );

	/* Block 6: Volume OMAP B-tree root leaf (maps 0x404 -> block 7)
	 */
	blk = &( image[ 6 * 4096 ] );
	byte_stream_copy_from_uint64_little_endian(
	 &( blk[ 8 ] ),
	 (uint64_t) 6 );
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
	 (uint32_t) 1 );
	byte_stream_copy_from_uint16_little_endian(
	 &( blk[ 42 ] ),
	 (uint16_t) 16 );
	byte_stream_copy_from_uint16_little_endian(
	 &( blk[ 56 ] ),
	 (uint16_t) 0 );
	byte_stream_copy_from_uint16_little_endian(
	 &( blk[ 58 ] ),
	 (uint16_t) 16 );
	byte_stream_copy_from_uint64_little_endian(
	 &( blk[ 72 ] ),
	 (uint64_t) 0x404 );
	byte_stream_copy_from_uint64_little_endian(
	 &( blk[ 80 ] ),
	 (uint64_t) 1 );
	byte_stream_copy_from_uint32_little_endian(
	 &( blk[ 4044 ] ),
	 (uint32_t) 4096 );
	byte_stream_copy_from_uint64_little_endian(
	 &( blk[ 4048 ] ),
	 (uint64_t) 7 );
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
	 (uint64_t) 1 );
	byte_stream_copy_from_uint64_little_endian(
	 &( blk[ 4088 ] ),
	 (uint64_t) 1 );
	fsapfs_test_synthetic_image_set_block_checksum(
	 blk );

	/* Block 7: File System B-tree root leaf (20 variable-size entries, sorted by (object_id, type, ...))
	 */
	blk          = &( image[ 7 * 4096 ] );
	toc_size     = 20 * 8;
	entry_idx    = 0;
	key_cursor   = 0;
	value_cursor = 0;

	byte_stream_copy_from_uint64_little_endian(
	 &( blk[ 8 ] ),
	 (uint64_t) 0x404 );
	byte_stream_copy_from_uint64_little_endian(
	 &( blk[ 16 ] ),
	 (uint64_t) 1 );
	byte_stream_copy_from_uint32_little_endian(
	 &( blk[ 24 ] ),
	 (uint32_t) 0x00000002UL );
	byte_stream_copy_from_uint32_little_endian(
	 &( blk[ 28 ] ),
	 (uint32_t) 0x0000000eUL );
	byte_stream_copy_from_uint16_little_endian(
	 &( blk[ 32 ] ),
	 (uint16_t) 0x0003 );
	byte_stream_copy_from_uint32_little_endian(
	 &( blk[ 36 ] ),
	 (uint32_t) 20 );
	byte_stream_copy_from_uint16_little_endian(
	 &( blk[ 42 ] ),
	 toc_size );

	/* Entry 0: INODE 2 (root directory)
	 */
	fsid_key = ( (uint64_t) 3 << 60 ) | 2;
	byte_stream_copy_from_uint64_little_endian(
	 key_buf,
	 fsid_key );
	if( memory_set(
	     val_buf,
	     0,
	     112 ) == NULL )
	{
		return( -1 );
	}
	byte_stream_copy_from_uint64_little_endian(
	 &( val_buf[ 0 ] ),
	 (uint64_t) 1 );
	byte_stream_copy_from_uint64_little_endian(
	 &( val_buf[ 16 ] ),
	 (uint64_t) 1000000000ULL );
	byte_stream_copy_from_uint64_little_endian(
	 &( val_buf[ 24 ] ),
	 (uint64_t) 2000000000ULL );
	byte_stream_copy_from_uint64_little_endian(
	 &( val_buf[ 32 ] ),
	 (uint64_t) 3000000000ULL );
	byte_stream_copy_from_uint64_little_endian(
	 &( val_buf[ 40 ] ),
	 (uint64_t) 4000000000ULL );
	byte_stream_copy_from_uint32_little_endian(
	 &( val_buf[ 56 ] ),
	 (uint32_t) 6 );
	byte_stream_copy_from_uint16_little_endian(
	 &( val_buf[ 80 ] ),
	 (uint16_t) 0x41ed );
	byte_stream_copy_from_uint16_little_endian(
	 &( val_buf[ 92 ] ),
	 (uint16_t) 1 );
	byte_stream_copy_from_uint16_little_endian(
	 &( val_buf[ 94 ] ),
	 (uint16_t) 8 );
	val_buf[ 96 ] = 4;
	byte_stream_copy_from_uint16_little_endian(
	 &( val_buf[ 98 ] ),
	 (uint16_t) 5 );
	if( memory_copy(
	     &( val_buf[ 100 ] ),
	     "root",
	     5 ) == NULL )
	{
		return( -1 );
	}
	if( fsapfs_test_synthetic_image_btree_add_var_entry(
	     blk,
	     entry_idx++,
	     toc_size,
	     &key_cursor,
	     &value_cursor,
	     key_buf,
	     8,
	     val_buf,
	     108 ) != 1 )
	{
		return( -1 );
	}
	/* Entry 1: DENTRY parent=2, "compressed.txt" -> 19
	 */
	fsid_key = ( (uint64_t) 9 << 60 ) | 2;
	byte_stream_copy_from_uint64_little_endian(
	 key_buf,
	 fsid_key );
	byte_stream_copy_from_uint16_little_endian(
	 &( key_buf[ 8 ] ),
	 (uint16_t) 15 );
	if( memory_copy(
	     &( key_buf[ 10 ] ),
	     "compressed.txt",
	     15 ) == NULL )
	{
		return( -1 );
	}
	if( memory_set(
	     val_buf,
	     0,
	     18 ) == NULL )
	{
		return( -1 );
	}
	byte_stream_copy_from_uint64_little_endian(
	 &( val_buf[ 0 ] ),
	 (uint64_t) 19 );
	byte_stream_copy_from_uint64_little_endian(
	 &( val_buf[ 8 ] ),
	 (uint64_t) 5000000000ULL );
	byte_stream_copy_from_uint16_little_endian(
	 &( val_buf[ 16 ] ),
	 (uint16_t) 8 );
	if( fsapfs_test_synthetic_image_btree_add_var_entry(
	     blk,
	     entry_idx++,
	     toc_size,
	     &key_cursor,
	     &value_cursor,
	     key_buf,
	     25,
	     val_buf,
	     18 ) != 1 )
	{
		return( -1 );
	}
	/* Entry 2: DENTRY parent=2, "devnode" -> 20
	 */
	fsid_key = ( (uint64_t) 9 << 60 ) | 2;
	byte_stream_copy_from_uint64_little_endian(
	 key_buf,
	 fsid_key );
	byte_stream_copy_from_uint16_little_endian(
	 &( key_buf[ 8 ] ),
	 (uint16_t) 8 );
	if( memory_copy(
	     &( key_buf[ 10 ] ),
	     "devnode",
	     8 ) == NULL )
	{
		return( -1 );
	}
	if( memory_set(
	     val_buf,
	     0,
	     18 ) == NULL )
	{
		return( -1 );
	}
	byte_stream_copy_from_uint64_little_endian(
	 &( val_buf[ 0 ] ),
	 (uint64_t) 20 );
	byte_stream_copy_from_uint64_little_endian(
	 &( val_buf[ 8 ] ),
	 (uint64_t) 5000000000ULL );
	byte_stream_copy_from_uint16_little_endian(
	 &( val_buf[ 16 ] ),
	 (uint16_t) 2 );
	if( fsapfs_test_synthetic_image_btree_add_var_entry(
	     blk,
	     entry_idx++,
	     toc_size,
	     &key_cursor,
	     &value_cursor,
	     key_buf,
	     18,
	     val_buf,
	     18 ) != 1 )
	{
		return( -1 );
	}
	/* Entry 3: DENTRY parent=2, "empty.txt" -> 21
	 */
	fsid_key = ( (uint64_t) 9 << 60 ) | 2;
	byte_stream_copy_from_uint64_little_endian(
	 key_buf,
	 fsid_key );
	byte_stream_copy_from_uint16_little_endian(
	 &( key_buf[ 8 ] ),
	 (uint16_t) 10 );
	if( memory_copy(
	     &( key_buf[ 10 ] ),
	     "empty.txt",
	     10 ) == NULL )
	{
		return( -1 );
	}
	if( memory_set(
	     val_buf,
	     0,
	     18 ) == NULL )
	{
		return( -1 );
	}
	byte_stream_copy_from_uint64_little_endian(
	 &( val_buf[ 0 ] ),
	 (uint64_t) 21 );
	byte_stream_copy_from_uint64_little_endian(
	 &( val_buf[ 8 ] ),
	 (uint64_t) 5000000000ULL );
	byte_stream_copy_from_uint16_little_endian(
	 &( val_buf[ 16 ] ),
	 (uint16_t) 8 );
	if( fsapfs_test_synthetic_image_btree_add_var_entry(
	     blk,
	     entry_idx++,
	     toc_size,
	     &key_cursor,
	     &value_cursor,
	     key_buf,
	     20,
	     val_buf,
	     18 ) != 1 )
	{
		return( -1 );
	}
	/* Entry 4: DENTRY parent=2, "hello.txt" -> 16
	 */
	fsid_key = ( (uint64_t) 9 << 60 ) | 2;
	byte_stream_copy_from_uint64_little_endian(
	 key_buf,
	 fsid_key );
	byte_stream_copy_from_uint16_little_endian(
	 &( key_buf[ 8 ] ),
	 (uint16_t) 10 );
	if( memory_copy(
	     &( key_buf[ 10 ] ),
	     "hello.txt",
	     10 ) == NULL )
	{
		return( -1 );
	}
	if( memory_set(
	     val_buf,
	     0,
	     18 ) == NULL )
	{
		return( -1 );
	}
	byte_stream_copy_from_uint64_little_endian(
	 &( val_buf[ 0 ] ),
	 (uint64_t) 16 );
	byte_stream_copy_from_uint64_little_endian(
	 &( val_buf[ 8 ] ),
	 (uint64_t) 5000000000ULL );
	byte_stream_copy_from_uint16_little_endian(
	 &( val_buf[ 16 ] ),
	 (uint16_t) 8 );
	if( fsapfs_test_synthetic_image_btree_add_var_entry(
	     blk,
	     entry_idx++,
	     toc_size,
	     &key_cursor,
	     &value_cursor,
	     key_buf,
	     20,
	     val_buf,
	     18 ) != 1 )
	{
		return( -1 );
	}
	/* Entry 5: DENTRY parent=2, "link.txt" -> 17
	 */
	fsid_key = ( (uint64_t) 9 << 60 ) | 2;
	byte_stream_copy_from_uint64_little_endian(
	 key_buf,
	 fsid_key );
	byte_stream_copy_from_uint16_little_endian(
	 &( key_buf[ 8 ] ),
	 (uint16_t) 9 );
	if( memory_copy(
	     &( key_buf[ 10 ] ),
	     "link.txt",
	     9 ) == NULL )
	{
		return( -1 );
	}
	if( memory_set(
	     val_buf,
	     0,
	     18 ) == NULL )
	{
		return( -1 );
	}
	byte_stream_copy_from_uint64_little_endian(
	 &( val_buf[ 0 ] ),
	 (uint64_t) 17 );
	byte_stream_copy_from_uint64_little_endian(
	 &( val_buf[ 8 ] ),
	 (uint64_t) 5000000000ULL );
	byte_stream_copy_from_uint16_little_endian(
	 &( val_buf[ 16 ] ),
	 (uint16_t) 10 );
	if( fsapfs_test_synthetic_image_btree_add_var_entry(
	     blk,
	     entry_idx++,
	     toc_size,
	     &key_cursor,
	     &value_cursor,
	     key_buf,
	     19,
	     val_buf,
	     18 ) != 1 )
	{
		return( -1 );
	}
	/* Entry 6: DENTRY parent=2, "subdir" -> 18
	 */
	fsid_key = ( (uint64_t) 9 << 60 ) | 2;
	byte_stream_copy_from_uint64_little_endian(
	 key_buf,
	 fsid_key );
	byte_stream_copy_from_uint16_little_endian(
	 &( key_buf[ 8 ] ),
	 (uint16_t) 7 );
	if( memory_copy(
	     &( key_buf[ 10 ] ),
	     "subdir",
	     7 ) == NULL )
	{
		return( -1 );
	}
	if( memory_set(
	     val_buf,
	     0,
	     18 ) == NULL )
	{
		return( -1 );
	}
	byte_stream_copy_from_uint64_little_endian(
	 &( val_buf[ 0 ] ),
	 (uint64_t) 18 );
	byte_stream_copy_from_uint64_little_endian(
	 &( val_buf[ 8 ] ),
	 (uint64_t) 5000000000ULL );
	byte_stream_copy_from_uint16_little_endian(
	 &( val_buf[ 16 ] ),
	 (uint16_t) 4 );
	if( fsapfs_test_synthetic_image_btree_add_var_entry(
	     blk,
	     entry_idx++,
	     toc_size,
	     &key_cursor,
	     &value_cursor,
	     key_buf,
	     17,
	     val_buf,
	     18 ) != 1 )
	{
		return( -1 );
	}
	/* Entry 7: INODE 16 ("hello.txt", regular file, 13 bytes)
	 */
	fsid_key = ( (uint64_t) 3 << 60 ) | 16;
	byte_stream_copy_from_uint64_little_endian(
	 key_buf,
	 fsid_key );
	if( memory_set(
	     val_buf,
	     0,
	     168 ) == NULL )
	{
		return( -1 );
	}
	byte_stream_copy_from_uint64_little_endian(
	 &( val_buf[ 0 ] ),
	 (uint64_t) 2 );
	byte_stream_copy_from_uint64_little_endian(
	 &( val_buf[ 8 ] ),
	 (uint64_t) 16 );
	byte_stream_copy_from_uint64_little_endian(
	 &( val_buf[ 16 ] ),
	 (uint64_t) 1000000000ULL );
	byte_stream_copy_from_uint64_little_endian(
	 &( val_buf[ 24 ] ),
	 (uint64_t) 2000000000ULL );
	byte_stream_copy_from_uint64_little_endian(
	 &( val_buf[ 32 ] ),
	 (uint64_t) 3000000000ULL );
	byte_stream_copy_from_uint64_little_endian(
	 &( val_buf[ 40 ] ),
	 (uint64_t) 4000000000ULL );
	byte_stream_copy_from_uint32_little_endian(
	 &( val_buf[ 56 ] ),
	 (uint32_t) 2 );
	byte_stream_copy_from_uint32_little_endian(
	 &( val_buf[ 72 ] ),
	 (uint32_t) 501 );
	byte_stream_copy_from_uint32_little_endian(
	 &( val_buf[ 76 ] ),
	 (uint32_t) 20 );
	byte_stream_copy_from_uint16_little_endian(
	 &( val_buf[ 80 ] ),
	 (uint16_t) 0x81a4 );
	byte_stream_copy_from_uint16_little_endian(
	 &( val_buf[ 92 ] ),
	 (uint16_t) 2 );
	byte_stream_copy_from_uint16_little_endian(
	 &( val_buf[ 94 ] ),
	 (uint16_t) 56 );
	val_buf[ 96 ] = 4;
	byte_stream_copy_from_uint16_little_endian(
	 &( val_buf[ 98 ] ),
	 (uint16_t) 10 );
	val_buf[ 100 ] = 8;
	byte_stream_copy_from_uint16_little_endian(
	 &( val_buf[ 102 ] ),
	 (uint16_t) 40 );
	if( memory_copy(
	     &( val_buf[ 104 ] ),
	     "hello.txt",
	     10 ) == NULL )
	{
		return( -1 );
	}
	byte_stream_copy_from_uint64_little_endian(
	 &( val_buf[ 120 ] ),
	 (uint64_t) 13 );
	byte_stream_copy_from_uint64_little_endian(
	 &( val_buf[ 128 ] ),
	 (uint64_t) 4096 );
	if( fsapfs_test_synthetic_image_btree_add_var_entry(
	     blk,
	     entry_idx++,
	     toc_size,
	     &key_cursor,
	     &value_cursor,
	     key_buf,
	     8,
	     val_buf,
	     160 ) != 1 )
	{
		return( -1 );
	}
	/* Entry 8: XATTR on inode 16: "com.test.attr" = "val12" (inline, flags=2)
	 */
	fsid_key = ( (uint64_t) 4 << 60 ) | 16;
	byte_stream_copy_from_uint64_little_endian(
	 key_buf,
	 fsid_key );
	byte_stream_copy_from_uint16_little_endian(
	 &( key_buf[ 8 ] ),
	 (uint16_t) 14 );
	if( memory_copy(
	     &( key_buf[ 10 ] ),
	     "com.test.attr",
	     14 ) == NULL )
	{
		return( -1 );
	}
	byte_stream_copy_from_uint16_little_endian(
	 &( val_buf[ 0 ] ),
	 (uint16_t) 2 );
	byte_stream_copy_from_uint16_little_endian(
	 &( val_buf[ 2 ] ),
	 (uint16_t) 5 );
	if( memory_copy(
	     &( val_buf[ 4 ] ),
	     "val12",
	     5 ) == NULL )
	{
		return( -1 );
	}
	if( fsapfs_test_synthetic_image_btree_add_var_entry(
	     blk,
	     entry_idx++,
	     toc_size,
	     &key_cursor,
	     &value_cursor,
	     key_buf,
	     24,
	     val_buf,
	     9 ) != 1 )
	{
		return( -1 );
	}
	/* Entry 9: XATTR on inode 16: "com.test.stream" (data stream, flags=1, dstream id=22)
	 */
	fsid_key = ( (uint64_t) 4 << 60 ) | 16;
	byte_stream_copy_from_uint64_little_endian(
	 key_buf,
	 fsid_key );
	byte_stream_copy_from_uint16_little_endian(
	 &( key_buf[ 8 ] ),
	 (uint16_t) 16 );
	if( memory_copy(
	     &( key_buf[ 10 ] ),
	     "com.test.stream",
	     16 ) == NULL )
	{
		return( -1 );
	}
	if( memory_set(
	     val_buf,
	     0,
	     52 ) == NULL )
	{
		return( -1 );
	}
	byte_stream_copy_from_uint16_little_endian(
	 &( val_buf[ 0 ] ),
	 (uint16_t) 1 );
	byte_stream_copy_from_uint16_little_endian(
	 &( val_buf[ 2 ] ),
	 (uint16_t) 48 );
	byte_stream_copy_from_uint64_little_endian(
	 &( val_buf[ 4 ] ),
	 (uint64_t) 22 );
	byte_stream_copy_from_uint64_little_endian(
	 &( val_buf[ 12 ] ),
	 (uint64_t) 16 );
	byte_stream_copy_from_uint64_little_endian(
	 &( val_buf[ 20 ] ),
	 (uint64_t) 4096 );
	if( fsapfs_test_synthetic_image_btree_add_var_entry(
	     blk,
	     entry_idx++,
	     toc_size,
	     &key_cursor,
	     &value_cursor,
	     key_buf,
	     26,
	     val_buf,
	     52 ) != 1 )
	{
		return( -1 );
	}
	/* Entry 10: FILE_EXTENT on inode 16: logical=0, size=4096, paddr=9
	 */
	fsid_key = ( (uint64_t) 8 << 60 ) | 16;
	byte_stream_copy_from_uint64_little_endian(
	 key_buf,
	 fsid_key );
	byte_stream_copy_from_uint64_little_endian(
	 &( key_buf[ 8 ] ),
	 (uint64_t) 0 );
	if( memory_set(
	     val_buf,
	     0,
	     24 ) == NULL )
	{
		return( -1 );
	}
	byte_stream_copy_from_uint64_little_endian(
	 &( val_buf[ 0 ] ),
	 (uint64_t) 4096 );
	byte_stream_copy_from_uint64_little_endian(
	 &( val_buf[ 8 ] ),
	 (uint64_t) 9 );
	if( fsapfs_test_synthetic_image_btree_add_var_entry(
	     blk,
	     entry_idx++,
	     toc_size,
	     &key_cursor,
	     &value_cursor,
	     key_buf,
	     16,
	     val_buf,
	     24 ) != 1 )
	{
		return( -1 );
	}
	/* Entry 11: INODE 17 ("link.txt", symlink)
	 */
	fsid_key = ( (uint64_t) 3 << 60 ) | 17;
	byte_stream_copy_from_uint64_little_endian(
	 key_buf,
	 fsid_key );
	if( memory_set(
	     val_buf,
	     0,
	     120 ) == NULL )
	{
		return( -1 );
	}
	byte_stream_copy_from_uint64_little_endian(
	 &( val_buf[ 0 ] ),
	 (uint64_t) 2 );
	byte_stream_copy_from_uint32_little_endian(
	 &( val_buf[ 56 ] ),
	 (uint32_t) 1 );
	byte_stream_copy_from_uint32_little_endian(
	 &( val_buf[ 72 ] ),
	 (uint32_t) 501 );
	byte_stream_copy_from_uint32_little_endian(
	 &( val_buf[ 76 ] ),
	 (uint32_t) 20 );
	byte_stream_copy_from_uint16_little_endian(
	 &( val_buf[ 80 ] ),
	 (uint16_t) 0xa1ff );
	byte_stream_copy_from_uint16_little_endian(
	 &( val_buf[ 92 ] ),
	 (uint16_t) 1 );
	byte_stream_copy_from_uint16_little_endian(
	 &( val_buf[ 94 ] ),
	 (uint16_t) 16 );
	val_buf[ 96 ] = 4;
	byte_stream_copy_from_uint16_little_endian(
	 &( val_buf[ 98 ] ),
	 (uint16_t) 9 );
	if( memory_copy(
	     &( val_buf[ 100 ] ),
	     "link.txt",
	     9 ) == NULL )
	{
		return( -1 );
	}
	if( fsapfs_test_synthetic_image_btree_add_var_entry(
	     blk,
	     entry_idx++,
	     toc_size,
	     &key_cursor,
	     &value_cursor,
	     key_buf,
	     8,
	     val_buf,
	     116 ) != 1 )
	{
		return( -1 );
	}
	/* Entry 12: XATTR on inode 17: "com.apple.fs.symlink" = "hello.txt\0"
	 */
	fsid_key = ( (uint64_t) 4 << 60 ) | 17;
	byte_stream_copy_from_uint64_little_endian(
	 key_buf,
	 fsid_key );
	byte_stream_copy_from_uint16_little_endian(
	 &( key_buf[ 8 ] ),
	 (uint16_t) 21 );
	if( memory_copy(
	     &( key_buf[ 10 ] ),
	     "com.apple.fs.symlink",
	     21 ) == NULL )
	{
		return( -1 );
	}
	byte_stream_copy_from_uint16_little_endian(
	 &( val_buf[ 0 ] ),
	 (uint16_t) 2 );
	byte_stream_copy_from_uint16_little_endian(
	 &( val_buf[ 2 ] ),
	 (uint16_t) 10 );
	if( memory_copy(
	     &( val_buf[ 4 ] ),
	     "hello.txt",
	     10 ) == NULL )
	{
		return( -1 );
	}
	if( fsapfs_test_synthetic_image_btree_add_var_entry(
	     blk,
	     entry_idx++,
	     toc_size,
	     &key_cursor,
	     &value_cursor,
	     key_buf,
	     31,
	     val_buf,
	     14 ) != 1 )
	{
		return( -1 );
	}
	/* Entry 13: INODE 18 ("subdir", directory)
	 */
	fsid_key = ( (uint64_t) 3 << 60 ) | 18;
	byte_stream_copy_from_uint64_little_endian(
	 key_buf,
	 fsid_key );
	if( memory_set(
	     val_buf,
	     0,
	     112 ) == NULL )
	{
		return( -1 );
	}
	byte_stream_copy_from_uint64_little_endian(
	 &( val_buf[ 0 ] ),
	 (uint64_t) 2 );
	byte_stream_copy_from_uint32_little_endian(
	 &( val_buf[ 56 ] ),
	 (uint32_t) 1 );
	byte_stream_copy_from_uint32_little_endian(
	 &( val_buf[ 72 ] ),
	 (uint32_t) 501 );
	byte_stream_copy_from_uint32_little_endian(
	 &( val_buf[ 76 ] ),
	 (uint32_t) 20 );
	byte_stream_copy_from_uint16_little_endian(
	 &( val_buf[ 80 ] ),
	 (uint16_t) 0x41ed );
	byte_stream_copy_from_uint16_little_endian(
	 &( val_buf[ 92 ] ),
	 (uint16_t) 1 );
	byte_stream_copy_from_uint16_little_endian(
	 &( val_buf[ 94 ] ),
	 (uint16_t) 8 );
	val_buf[ 96 ] = 4;
	byte_stream_copy_from_uint16_little_endian(
	 &( val_buf[ 98 ] ),
	 (uint16_t) 7 );
	if( memory_copy(
	     &( val_buf[ 100 ] ),
	     "subdir",
	     7 ) == NULL )
	{
		return( -1 );
	}
	if( fsapfs_test_synthetic_image_btree_add_var_entry(
	     blk,
	     entry_idx++,
	     toc_size,
	     &key_cursor,
	     &value_cursor,
	     key_buf,
	     8,
	     val_buf,
	     108 ) != 1 )
	{
		return( -1 );
	}
	/* Entry 14: DENTRY parent=18, "nested.txt" -> 16
	 */
	fsid_key = ( (uint64_t) 9 << 60 ) | 18;
	byte_stream_copy_from_uint64_little_endian(
	 key_buf,
	 fsid_key );
	byte_stream_copy_from_uint16_little_endian(
	 &( key_buf[ 8 ] ),
	 (uint16_t) 11 );
	if( memory_copy(
	     &( key_buf[ 10 ] ),
	     "nested.txt",
	     11 ) == NULL )
	{
		return( -1 );
	}
	if( memory_set(
	     val_buf,
	     0,
	     18 ) == NULL )
	{
		return( -1 );
	}
	byte_stream_copy_from_uint64_little_endian(
	 &( val_buf[ 0 ] ),
	 (uint64_t) 16 );
	byte_stream_copy_from_uint64_little_endian(
	 &( val_buf[ 8 ] ),
	 (uint64_t) 5000000000ULL );
	byte_stream_copy_from_uint16_little_endian(
	 &( val_buf[ 16 ] ),
	 (uint16_t) 8 );
	if( fsapfs_test_synthetic_image_btree_add_var_entry(
	     blk,
	     entry_idx++,
	     toc_size,
	     &key_cursor,
	     &value_cursor,
	     key_buf,
	     21,
	     val_buf,
	     18 ) != 1 )
	{
		return( -1 );
	}
	/* Entry 15: INODE 19 ("compressed.txt", compressed regular file)
	 */
	fsid_key = ( (uint64_t) 3 << 60 ) | 19;
	byte_stream_copy_from_uint64_little_endian(
	 key_buf,
	 fsid_key );
	if( memory_set(
	     val_buf,
	     0,
	     120 ) == NULL )
	{
		return( -1 );
	}
	byte_stream_copy_from_uint64_little_endian(
	 &( val_buf[ 0 ] ),
	 (uint64_t) 2 );
	byte_stream_copy_from_uint64_little_endian(
	 &( val_buf[ 8 ] ),
	 (uint64_t) 19 );
	byte_stream_copy_from_uint64_little_endian(
	 &( val_buf[ 16 ] ),
	 (uint64_t) 1000000000ULL );
	byte_stream_copy_from_uint64_little_endian(
	 &( val_buf[ 24 ] ),
	 (uint64_t) 2000000000ULL );
	byte_stream_copy_from_uint64_little_endian(
	 &( val_buf[ 32 ] ),
	 (uint64_t) 3000000000ULL );
	byte_stream_copy_from_uint64_little_endian(
	 &( val_buf[ 40 ] ),
	 (uint64_t) 4000000000ULL );
	/* internal_flags = 0x00000020 (IS_COMPRESSED)
	 */
	byte_stream_copy_from_uint64_little_endian(
	 &( val_buf[ 48 ] ),
	 (uint64_t) 0x00000020ULL );
	byte_stream_copy_from_uint32_little_endian(
	 &( val_buf[ 56 ] ),
	 (uint32_t) 1 );
	byte_stream_copy_from_uint32_little_endian(
	 &( val_buf[ 72 ] ),
	 (uint32_t) 501 );
	byte_stream_copy_from_uint32_little_endian(
	 &( val_buf[ 76 ] ),
	 (uint32_t) 20 );
	byte_stream_copy_from_uint16_little_endian(
	 &( val_buf[ 80 ] ),
	 (uint16_t) 0x81a4 );
	byte_stream_copy_from_uint16_little_endian(
	 &( val_buf[ 92 ] ),
	 (uint16_t) 1 );
	byte_stream_copy_from_uint16_little_endian(
	 &( val_buf[ 94 ] ),
	 (uint16_t) 16 );
	val_buf[ 96 ] = 4;
	byte_stream_copy_from_uint16_little_endian(
	 &( val_buf[ 98 ] ),
	 (uint16_t) 15 );
	if( memory_copy(
	     &( val_buf[ 100 ] ),
	     "compressed.txt",
	     15 ) == NULL )
	{
		return( -1 );
	}
	if( fsapfs_test_synthetic_image_btree_add_var_entry(
	     blk,
	     entry_idx++,
	     toc_size,
	     &key_cursor,
	     &value_cursor,
	     key_buf,
	     8,
	     val_buf,
	     116 ) != 1 )
	{
		return( -1 );
	}
	/* Entry 16: XATTR on inode 19: "com.apple.decmpfs" (method 3 inline uncompressed: 0xff + "Compressed content!\n")
	 */
	fsid_key = ( (uint64_t) 4 << 60 ) | 19;
	byte_stream_copy_from_uint64_little_endian(
	 key_buf,
	 fsid_key );
	byte_stream_copy_from_uint16_little_endian(
	 &( key_buf[ 8 ] ),
	 (uint16_t) 18 );
	if( memory_copy(
	     &( key_buf[ 10 ] ),
	     "com.apple.decmpfs",
	     18 ) == NULL )
	{
		return( -1 );
	}
	if( memory_set(
	     val_buf,
	     0,
	     48 ) == NULL )
	{
		return( -1 );
	}
	byte_stream_copy_from_uint16_little_endian(
	 &( val_buf[ 0 ] ),
	 (uint16_t) 2 );
	byte_stream_copy_from_uint16_little_endian(
	 &( val_buf[ 2 ] ),
	 (uint16_t) 37 );
	if( memory_copy(
	     &( val_buf[ 4 ] ),
	     "fpmc",
	     4 ) == NULL )
	{
		return( -1 );
	}
	byte_stream_copy_from_uint32_little_endian(
	 &( val_buf[ 8 ] ),
	 (uint32_t) 3 );
	byte_stream_copy_from_uint64_little_endian(
	 &( val_buf[ 12 ] ),
	 (uint64_t) 20 );
	val_buf[ 20 ] = 0xff;
	if( memory_copy(
	     &( val_buf[ 21 ] ),
	     "Compressed content!\n",
	     20 ) == NULL )
	{
		return( -1 );
	}
	if( fsapfs_test_synthetic_image_btree_add_var_entry(
	     blk,
	     entry_idx++,
	     toc_size,
	     &key_cursor,
	     &value_cursor,
	     key_buf,
	     28,
	     val_buf,
	     41 ) != 1 )
	{
		return( -1 );
	}
	/* Entry 17: INODE 20 ("devnode", character device major=3 minor=5)
	 */
	fsid_key = ( (uint64_t) 3 << 60 ) | 20;
	byte_stream_copy_from_uint64_little_endian(
	 key_buf,
	 fsid_key );
	if( memory_set(
	     val_buf,
	     0,
	     128 ) == NULL )
	{
		return( -1 );
	}
	byte_stream_copy_from_uint64_little_endian(
	 &( val_buf[ 0 ] ),
	 (uint64_t) 2 );
	byte_stream_copy_from_uint32_little_endian(
	 &( val_buf[ 56 ] ),
	 (uint32_t) 1 );
	byte_stream_copy_from_uint32_little_endian(
	 &( val_buf[ 72 ] ),
	 (uint32_t) 0 );
	byte_stream_copy_from_uint32_little_endian(
	 &( val_buf[ 76 ] ),
	 (uint32_t) 0 );
	byte_stream_copy_from_uint16_little_endian(
	 &( val_buf[ 80 ] ),
	 (uint16_t) 0x21b6 );
	/* 2 xfields: name "devnode\0" (8 bytes -> 8) + rdev (4 bytes -> 8)
	 */
	byte_stream_copy_from_uint16_little_endian(
	 &( val_buf[ 92 ] ),
	 (uint16_t) 2 );
	byte_stream_copy_from_uint16_little_endian(
	 &( val_buf[ 94 ] ),
	 (uint16_t) 16 );
	val_buf[ 96 ] = 4;
	byte_stream_copy_from_uint16_little_endian(
	 &( val_buf[ 98 ] ),
	 (uint16_t) 8 );
	val_buf[ 100 ] = 14;
	byte_stream_copy_from_uint16_little_endian(
	 &( val_buf[ 102 ] ),
	 (uint16_t) 4 );
	if( memory_copy(
	     &( val_buf[ 104 ] ),
	     "devnode",
	     8 ) == NULL )
	{
		return( -1 );
	}
	byte_stream_copy_from_uint32_little_endian(
	 &( val_buf[ 112 ] ),
	 (uint32_t) 0x03000005UL );
	if( fsapfs_test_synthetic_image_btree_add_var_entry(
	     blk,
	     entry_idx++,
	     toc_size,
	     &key_cursor,
	     &value_cursor,
	     key_buf,
	     8,
	     val_buf,
	     120 ) != 1 )
	{
		return( -1 );
	}
	/* Entry 18: INODE 21 ("empty.txt", 0-byte regular file)
	 */
	fsid_key = ( (uint64_t) 3 << 60 ) | 21;
	byte_stream_copy_from_uint64_little_endian(
	 key_buf,
	 fsid_key );
	if( memory_set(
	     val_buf,
	     0,
	     120 ) == NULL )
	{
		return( -1 );
	}
	byte_stream_copy_from_uint64_little_endian(
	 &( val_buf[ 0 ] ),
	 (uint64_t) 2 );
	byte_stream_copy_from_uint32_little_endian(
	 &( val_buf[ 56 ] ),
	 (uint32_t) 1 );
	byte_stream_copy_from_uint32_little_endian(
	 &( val_buf[ 72 ] ),
	 (uint32_t) 501 );
	byte_stream_copy_from_uint32_little_endian(
	 &( val_buf[ 76 ] ),
	 (uint32_t) 20 );
	byte_stream_copy_from_uint16_little_endian(
	 &( val_buf[ 80 ] ),
	 (uint16_t) 0x81a4 );
	byte_stream_copy_from_uint16_little_endian(
	 &( val_buf[ 92 ] ),
	 (uint16_t) 1 );
	byte_stream_copy_from_uint16_little_endian(
	 &( val_buf[ 94 ] ),
	 (uint16_t) 16 );
	val_buf[ 96 ] = 4;
	byte_stream_copy_from_uint16_little_endian(
	 &( val_buf[ 98 ] ),
	 (uint16_t) 10 );
	if( memory_copy(
	     &( val_buf[ 100 ] ),
	     "empty.txt",
	     10 ) == NULL )
	{
		return( -1 );
	}
	if( fsapfs_test_synthetic_image_btree_add_var_entry(
	     blk,
	     entry_idx++,
	     toc_size,
	     &key_cursor,
	     &value_cursor,
	     key_buf,
	     8,
	     val_buf,
	     116 ) != 1 )
	{
		return( -1 );
	}
	/* Entry 19: FILE_EXTENT on data stream 22 ("com.test.stream"): logical=0, size=4096, paddr=13
	 */
	fsid_key = ( (uint64_t) 8 << 60 ) | 22;
	byte_stream_copy_from_uint64_little_endian(
	 key_buf,
	 fsid_key );
	byte_stream_copy_from_uint64_little_endian(
	 &( key_buf[ 8 ] ),
	 (uint64_t) 0 );
	if( memory_set(
	     val_buf,
	     0,
	     24 ) == NULL )
	{
		return( -1 );
	}
	byte_stream_copy_from_uint64_little_endian(
	 &( val_buf[ 0 ] ),
	 (uint64_t) 4096 );
	byte_stream_copy_from_uint64_little_endian(
	 &( val_buf[ 8 ] ),
	 (uint64_t) 13 );
	if( fsapfs_test_synthetic_image_btree_add_var_entry(
	     blk,
	     entry_idx++,
	     toc_size,
	     &key_cursor,
	     &value_cursor,
	     key_buf,
	     16,
	     val_buf,
	     24 ) != 1 )
	{
		return( -1 );
	}
	/* Block 7 Footer
	 */
	byte_stream_copy_from_uint32_little_endian(
	 &( blk[ 4060 ] ),
	 (uint32_t) 4096 );
	byte_stream_copy_from_uint64_little_endian(
	 &( blk[ 4080 ] ),
	 (uint64_t) 20 );
	byte_stream_copy_from_uint64_little_endian(
	 &( blk[ 4088 ] ),
	 (uint64_t) 1 );
	fsapfs_test_synthetic_image_set_block_checksum(
	 blk );

	/* Block 8: Snapshot Metadata B-tree root leaf (1 snapshot: "snap1")
	 */
	blk          = &( image[ 8 * 4096 ] );
	toc_size     = 8;
	entry_idx    = 0;
	key_cursor   = 0;
	value_cursor = 0;

	byte_stream_copy_from_uint64_little_endian(
	 &( blk[ 8 ] ),
	 (uint64_t) 8 );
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
	 (uint16_t) 0x0003 );
	byte_stream_copy_from_uint32_little_endian(
	 &( blk[ 36 ] ),
	 (uint32_t) 1 );
	byte_stream_copy_from_uint16_little_endian(
	 &( blk[ 42 ] ),
	 toc_size );

	fsid_key = ( (uint64_t) 1 << 60 ) | 1;
	byte_stream_copy_from_uint64_little_endian(
	 key_buf,
	 fsid_key );
	if( memory_set(
	     val_buf,
	     0,
	     56 ) == NULL )
	{
		return( -1 );
	}
	byte_stream_copy_from_uint64_little_endian(
	 &( val_buf[ 8 ] ),
	 (uint64_t) 10 );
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
	if( fsapfs_test_synthetic_image_btree_add_var_entry(
	     blk,
	     entry_idx++,
	     toc_size,
	     &key_cursor,
	     &value_cursor,
	     key_buf,
	     8,
	     val_buf,
	     56 ) != 1 )
	{
		return( -1 );
	}
	byte_stream_copy_from_uint32_little_endian(
	 &( blk[ 4060 ] ),
	 (uint32_t) 4096 );
	byte_stream_copy_from_uint64_little_endian(
	 &( blk[ 4080 ] ),
	 (uint64_t) 1 );
	byte_stream_copy_from_uint64_little_endian(
	 &( blk[ 4088 ] ),
	 (uint64_t) 1 );
	fsapfs_test_synthetic_image_set_block_checksum(
	 blk );

	/* Block 9: Data block for "hello.txt"
	 */
	if( memory_copy(
	     &( image[ 9 * 4096 ] ),
	     "Hello, APFS!\n",
	     13 ) == NULL )
	{
		return( -1 );
	}
	/* Block 10: Snapshot APSB Volume Superblock (object_type = 0x4000000d)
	 */
	blk = &( image[ 10 * 4096 ] );
	if( memory_copy(
	     blk,
	     &( image[ 4 * 4096 ] ),
	     4096 ) == NULL )
	{
		return( -1 );
	}
	byte_stream_copy_from_uint32_little_endian(
	 &( blk[ 24 ] ),
	 (uint32_t) 0x4000000dUL );
	fsapfs_test_synthetic_image_set_block_checksum(
	 blk );

	/* Block 12: Extent Reference Tree root leaf (empty valid B-tree)
	 */
	blk = &( image[ 12 * 4096 ] );
	byte_stream_copy_from_uint64_little_endian(
	 &( blk[ 8 ] ),
	 (uint64_t) 12 );
	byte_stream_copy_from_uint64_little_endian(
	 &( blk[ 16 ] ),
	 (uint64_t) 1 );
	byte_stream_copy_from_uint32_little_endian(
	 &( blk[ 24 ] ),
	 (uint32_t) 0x40000002UL );
	byte_stream_copy_from_uint32_little_endian(
	 &( blk[ 28 ] ),
	 (uint32_t) 0x0000000fUL );
	byte_stream_copy_from_uint16_little_endian(
	 &( blk[ 32 ] ),
	 (uint16_t) 0x0003 );
	byte_stream_copy_from_uint32_little_endian(
	 &( blk[ 4060 ] ),
	 (uint32_t) 4096 );
	byte_stream_copy_from_uint64_little_endian(
	 &( blk[ 4088 ] ),
	 (uint64_t) 1 );
	fsapfs_test_synthetic_image_set_block_checksum(
	 blk );

	/* Block 13: Data block for "com.test.stream" extended attribute
	 */
	if( memory_copy(
	     &( image[ 13 * 4096 ] ),
	     "StreamXattrData!",
	     16 ) == NULL )
	{
		return( -1 );
	}
	return( 1 );
}

/* Writes a synthetic image to a file on disk
 * Returns 1 if successful or -1 on error
 */
int fsapfs_test_synthetic_image_write_file(
     const system_character_t *filename,
     const uint8_t *image,
     size_t image_size,
     libcerror_error_t **error )
{
	FILE *file_stream     = NULL;
	static char *function = "fsapfs_test_synthetic_image_write_file";
	size_t write_count    = 0;

	if( filename == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid filename.",
		 function );

		return( -1 );
	}
	if( image == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid image.",
		 function );

		return( -1 );
	}
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	file_stream = file_stream_open_wide(
	               filename,
	               L"wb" );
#else
	file_stream = file_stream_open(
	               filename,
	               FILE_STREAM_BINARY_OPEN_WRITE );
#endif

	if( file_stream == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_IO,
		 LIBCERROR_IO_ERROR_OPEN_FAILED,
		 "%s: unable to open file.",
		 function );

		return( -1 );
	}
	write_count = file_stream_write(
	               file_stream,
	               image,
	               image_size );

	if( write_count != image_size )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_IO,
		 LIBCERROR_IO_ERROR_WRITE_FAILED,
		 "%s: unable to write image to file.",
		 function );

		file_stream_close(
		 file_stream );

		return( -1 );
	}
	if( file_stream_close(
	     file_stream ) != 0 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_IO,
		 LIBCERROR_IO_ERROR_CLOSE_FAILED,
		 "%s: unable to close file.",
		 function );

		return( -1 );
	}
	return( 1 );
}
