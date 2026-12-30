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

#if !defined( _FSAPFS_TEST_SYNTHETIC_IMAGE_H )
#define _FSAPFS_TEST_SYNTHETIC_IMAGE_H

#include <common.h>
#include <types.h>

#include "fsapfs_test_libcerror.h"

#if defined( __cplusplus )
extern "C" {
#endif

#define FSAPFS_TEST_SYNTHETIC_IMAGE_BLOCK_SIZE		4096
#define FSAPFS_TEST_SYNTHETIC_IMAGE_NUMBER_OF_BLOCKS	16
#define FSAPFS_TEST_SYNTHETIC_IMAGE_SIZE		( 16 * 4096 )

void fsapfs_test_synthetic_image_set_block_checksum(
      uint8_t *block );

int fsapfs_test_synthetic_image_btree_add_var_entry(
     uint8_t *block,
     uint16_t entry_index,
     uint16_t entries_table_size,
     uint16_t *key_cursor,
     uint16_t *value_cursor,
     const uint8_t *key_data,
     uint16_t key_size,
     const uint8_t *value_data,
     uint16_t value_size );

int fsapfs_test_synthetic_image_build(
     uint8_t *image,
     size_t image_size );

int fsapfs_test_synthetic_image_write_file(
     const system_character_t *filename,
     const uint8_t *image,
     size_t image_size,
     libcerror_error_t **error );

#if defined( __cplusplus )
}
#endif

#endif /* !defined( _FSAPFS_TEST_SYNTHETIC_IMAGE_H ) */
