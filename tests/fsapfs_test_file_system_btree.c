/*
 * Library file_system_btree type test program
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

#include "../libfsapfs/libfsapfs_attribute_values.h"
#include "../libfsapfs/libfsapfs_btree_entry.h"
#include "../libfsapfs/libfsapfs_btree_node.h"
#include "../libfsapfs/libfsapfs_container_data_handle.h"
#include "../libfsapfs/libfsapfs_directory_record.h"
#include "../libfsapfs/libfsapfs_file_extent.h"
#include "../libfsapfs/libfsapfs_file_system_btree.h"
#include "../libfsapfs/libfsapfs_inode.h"
#include "../libfsapfs/libfsapfs_io_handle.h"
#include "../libfsapfs/libfsapfs_object_map_btree.h"

uint8_t fsapfs_test_file_system_btree_data1[ 4096 ] = {
	0xf0, 0xac, 0xe4, 0x68, 0xe9, 0xb0, 0xe2, 0x5a, 0x04, 0x04, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x04, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x0e, 0x00, 0x00, 0x00,
	0x03, 0x00, 0x00, 0x00, 0x12, 0x00, 0x00, 0x00, 0x00, 0x00, 0xc0, 0x00, 0x0d, 0x01, 0x5b, 0x07,
	0xff, 0xff, 0x00, 0x00, 0xb8, 0x05, 0x74, 0x02, 0x19, 0x00, 0x18, 0x00, 0x90, 0x00, 0x12, 0x00,
	0x00, 0x00, 0x11, 0x00, 0x12, 0x00, 0x12, 0x00, 0x11, 0x00, 0x08, 0x00, 0x7e, 0x00, 0x6c, 0x00,
	0x39, 0x00, 0x17, 0x00, 0x16, 0x01, 0x12, 0x00, 0x31, 0x00, 0x08, 0x00, 0x04, 0x01, 0x74, 0x00,
	0x50, 0x00, 0x08, 0x00, 0x8a, 0x01, 0x74, 0x00, 0x58, 0x00, 0x1b, 0x00, 0x9c, 0x01, 0x12, 0x00,
	0x93, 0x00, 0x1d, 0x00, 0xd8, 0x02, 0x12, 0x00, 0xd0, 0x00, 0x1d, 0x00, 0x44, 0x04, 0x12, 0x00,
	0x73, 0x00, 0x08, 0x00, 0x90, 0x03, 0xa0, 0x00, 0x7b, 0x00, 0x08, 0x00, 0x14, 0x02, 0x04, 0x00,
	0x83, 0x00, 0x10, 0x00, 0x2c, 0x02, 0x18, 0x00, 0xb0, 0x00, 0x08, 0x00, 0x04, 0x05, 0xa8, 0x00,
	0xb8, 0x00, 0x08, 0x00, 0x4a, 0x02, 0x04, 0x00, 0xc0, 0x00, 0x10, 0x00, 0x46, 0x02, 0x18, 0x00,
	0xed, 0x00, 0x08, 0x00, 0x78, 0x06, 0xa8, 0x00, 0xf5, 0x00, 0x08, 0x00, 0xb6, 0x03, 0x04, 0x00,
	0xfd, 0x00, 0x10, 0x00, 0xb2, 0x03, 0x18, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x90,
	0x05, 0xe4, 0x71, 0xb6, 0x72, 0x6f, 0x6f, 0x74, 0x00, 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x30, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x90, 0x0c, 0x8c, 0xa6, 0xac, 0x70, 0x72, 0x69,
	0x76, 0x61, 0x74, 0x65, 0x2d, 0x64, 0x69, 0x72, 0x00, 0x03, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x30, 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x90, 0x0b, 0x14, 0xbe, 0x9c, 0x2e, 0x66, 0x73,
	0x65, 0x76, 0x65, 0x6e, 0x74, 0x73, 0x64, 0x00, 0x10, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x30,
	0x10, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x90, 0x0f, 0x14, 0x12, 0x11, 0x66, 0x73, 0x65, 0x76,
	0x65, 0x6e, 0x74, 0x73, 0x64, 0x2d, 0x75, 0x75, 0x69, 0x64, 0x00, 0x11, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x30, 0x11, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x60, 0x11, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x80, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x10, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x90, 0x11, 0x08, 0xef, 0x5f, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30,
	0x30, 0x37, 0x37, 0x37, 0x32, 0x30, 0x35, 0x00, 0x12, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x30,
	0x12, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x60, 0x12, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x80,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x10, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x90,
	0x11, 0xec, 0xcb, 0xd5, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x37, 0x37,
	0x37, 0x32, 0x30, 0x36, 0x00, 0x13, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x30, 0x13, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x60, 0x13, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x80, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x10, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x13, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0xf3, 0x5e, 0x44, 0x06, 0x5a, 0x23, 0x52, 0x15, 0xe1, 0x50, 0x45, 0x06, 0x5a, 0x23, 0x52, 0x15,
	0xe1, 0x50, 0x45, 0x06, 0x5a, 0x23, 0x52, 0x15, 0xf3, 0x5e, 0x44, 0x06, 0x5a, 0x23, 0x52, 0x15,
	0x00, 0x80, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x03, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x63, 0x00, 0x00, 0x00, 0x63, 0x00, 0x00, 0x00,
	0x80, 0x81, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x02, 0x00, 0x40, 0x00,
	0x04, 0x02, 0x11, 0x00, 0x08, 0x20, 0x28, 0x00, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30,
	0x30, 0x30, 0x37, 0x37, 0x37, 0x32, 0x30, 0x36, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x47, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x10, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x47, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x32, 0x04, 0x18, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x10, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0xd0, 0x05, 0xb4, 0x00, 0x00, 0x00, 0x00, 0x00, 0x13, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0xf3, 0x5e, 0x44, 0x06, 0x5a, 0x23, 0x52, 0x15, 0xe1, 0x50, 0x45, 0x06, 0x5a, 0x23, 0x52, 0x15,
	0xe1, 0x50, 0x45, 0x06, 0x5a, 0x23, 0x52, 0x15, 0xf3, 0x5e, 0x44, 0x06, 0x5a, 0x23, 0x52, 0x15,
	0x00, 0x80, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x03, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x63, 0x00, 0x00, 0x00, 0x63, 0x00, 0x00, 0x00,
	0x80, 0x81, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x03, 0x00, 0x48, 0x00,
	0x04, 0x02, 0x11, 0x00, 0x08, 0x20, 0x28, 0x00, 0x05, 0x00, 0x08, 0x00, 0x30, 0x30, 0x30, 0x30,
	0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x37, 0x37, 0x37, 0x32, 0x30, 0x36, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x47, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x10, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x47, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x10, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x12, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0xd4, 0x69, 0x40, 0x06, 0x5a, 0x23, 0x52, 0x15, 0xe5, 0xa2, 0x42, 0x06,
	0x5a, 0x23, 0x52, 0x15, 0xe5, 0xa2, 0x42, 0x06, 0x5a, 0x23, 0x52, 0x15, 0xd4, 0x69, 0x40, 0x06,
	0x5a, 0x23, 0x52, 0x15, 0x00, 0x80, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x03, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x63, 0x00, 0x00, 0x00,
	0x63, 0x00, 0x00, 0x00, 0x80, 0x81, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x02, 0x00, 0x40, 0x00, 0x04, 0x02, 0x11, 0x00, 0x08, 0x20, 0x28, 0x00, 0x30, 0x30, 0x30, 0x30,
	0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x37, 0x37, 0x37, 0x32, 0x30, 0x35, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x2e, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x10, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x2e, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xc6, 0x02, 0x18, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x10, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x13, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xf3, 0x5e, 0x44, 0x06,
	0x5a, 0x23, 0x52, 0x15, 0x08, 0x00, 0x9a, 0x03, 0x7c, 0x00, 0x00, 0x00, 0x00, 0x00, 0x13, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xf3, 0x5e, 0x44, 0x06, 0x5a, 0x23, 0x52, 0x15, 0xf3, 0x5e,
	0x44, 0x06, 0x5a, 0x23, 0x52, 0x15, 0xf3, 0x5e, 0x44, 0x06, 0x5a, 0x23, 0x52, 0x15, 0xf3, 0x5e,
	0x44, 0x06, 0x5a, 0x23, 0x52, 0x15, 0x00, 0x80, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x63, 0x00,
	0x00, 0x00, 0x63, 0x00, 0x00, 0x00, 0x80, 0x81, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x01, 0x00, 0x18, 0x00, 0x04, 0x02, 0x11, 0x00, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30,
	0x30, 0x30, 0x30, 0x30, 0x37, 0x37, 0x37, 0x32, 0x30, 0x36, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x10, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x67, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x5c, 0x04,
	0x0a, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x10, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x11, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x72, 0xc6, 0x73, 0x56, 0x55, 0x23, 0x52, 0x15,
	0x40, 0xc1, 0x45, 0x06, 0x5a, 0x23, 0x52, 0x15, 0x1b, 0xf8, 0x45, 0x06, 0x5a, 0x23, 0x52, 0x15,
	0x40, 0xc1, 0x45, 0x06, 0x5a, 0x23, 0x52, 0x15, 0x00, 0x80, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x63, 0x00, 0x00, 0x00, 0x63, 0x00, 0x00, 0x00, 0x80, 0x81, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x02, 0x00, 0x38, 0x00, 0x04, 0x02, 0x0f, 0x00, 0x08, 0x20, 0x28, 0x00,
	0x66, 0x73, 0x65, 0x76, 0x65, 0x6e, 0x74, 0x73, 0x64, 0x2d, 0x75, 0x75, 0x69, 0x64, 0x00, 0x00,
	0x24, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x10, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x24, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x10, 0x02, 0x18, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x10, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x12, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xd4, 0x69, 0x40, 0x06, 0x5a, 0x23, 0x52, 0x15,
	0x08, 0x00, 0xf0, 0x02, 0x7c, 0x00, 0x00, 0x00, 0x00, 0x00, 0x12, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0xd4, 0x69, 0x40, 0x06, 0x5a, 0x23, 0x52, 0x15, 0xd4, 0x69, 0x40, 0x06, 0x5a, 0x23,
	0x52, 0x15, 0xd4, 0x69, 0x40, 0x06, 0x5a, 0x23, 0x52, 0x15, 0xd4, 0x69, 0x40, 0x06, 0x5a, 0x23,
	0x52, 0x15, 0x00, 0x80, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x63, 0x00, 0x00, 0x00, 0x63, 0x00,
	0x00, 0x00, 0x80, 0x81, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00,
	0x18, 0x00, 0x04, 0x02, 0x11, 0x00, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30,
	0x37, 0x37, 0x37, 0x32, 0x30, 0x35, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00,
	0x00, 0x00, 0x00, 0x10, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x65, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x10, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x5d, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0xff, 0xff, 0x74, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x11, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x72, 0xc6, 0x73, 0x56, 0x55, 0x23, 0x52, 0x15,
	0x72, 0xc6, 0x73, 0x56, 0x55, 0x23, 0x52, 0x15, 0x72, 0xc6, 0x73, 0x56, 0x55, 0x23, 0x52, 0x15,
	0x72, 0xc6, 0x73, 0x56, 0x55, 0x23, 0x52, 0x15, 0x00, 0x80, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x63, 0x00, 0x00, 0x00, 0x63, 0x00, 0x00, 0x00, 0x80, 0x81, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x10, 0x00, 0x04, 0x02, 0x0f, 0x00, 0x66, 0x73, 0x65, 0x76,
	0x65, 0x6e, 0x74, 0x73, 0x64, 0x2d, 0x75, 0x75, 0x69, 0x64, 0x00, 0x00, 0x11, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x72, 0xc6, 0x73, 0x56, 0x55, 0x23, 0x52, 0x15, 0x08, 0x00, 0x02, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x10, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x20, 0x0f,
	0x71, 0x56, 0x55, 0x23, 0x52, 0x15, 0xfc, 0x68, 0x44, 0x06, 0x5a, 0x23, 0x52, 0x15, 0xfc, 0x68,
	0x44, 0x06, 0x5a, 0x23, 0x52, 0x15, 0xc1, 0xd6, 0x73, 0x56, 0x55, 0x23, 0x52, 0x15, 0x00, 0x80,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x03, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x04, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x63, 0x00, 0x00, 0x00, 0x63, 0x00, 0x00, 0x00, 0xc0, 0x41,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x10, 0x00, 0x04, 0x02,
	0x0b, 0x00, 0x2e, 0x66, 0x73, 0x65, 0x76, 0x65, 0x6e, 0x74, 0x73, 0x64, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x10, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x20, 0x0f, 0x71, 0x56, 0x55, 0x23,
	0x52, 0x15, 0x04, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x03, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x6b, 0x5b, 0xb8, 0x12, 0x55, 0x23, 0x52, 0x15, 0x6b, 0x5b, 0xb8, 0x12,
	0x55, 0x23, 0x52, 0x15, 0x6b, 0x5b, 0xb8, 0x12, 0x55, 0x23, 0x52, 0x15, 0x6b, 0x5b, 0xb8, 0x12,
	0x55, 0x23, 0x52, 0x15, 0x00, 0x80, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0xa4, 0x41, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x01, 0x00, 0x10, 0x00, 0x04, 0x02, 0x0c, 0x00, 0x70, 0x72, 0x69, 0x76, 0x61, 0x74, 0x65, 0x2d,
	0x64, 0x69, 0x72, 0x00, 0x00, 0x00, 0x00, 0x00, 0x03, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x6b, 0x5b, 0xb8, 0x12, 0x55, 0x23, 0x52, 0x15, 0x04, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xda, 0x41, 0xb8, 0x12, 0x55, 0x23,
	0x52, 0x15, 0x85, 0x2b, 0x71, 0x56, 0x55, 0x23, 0x52, 0x15, 0x85, 0x2b, 0x71, 0x56, 0x55, 0x23,
	0x52, 0x15, 0xda, 0x41, 0xb8, 0x12, 0x55, 0x23, 0x52, 0x15, 0x00, 0x80, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xfd, 0x41, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x08, 0x00, 0x04, 0x02, 0x05, 0x00, 0x72, 0x6f,
	0x6f, 0x74, 0x00, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xda, 0x41,
	0xb8, 0x12, 0x55, 0x23, 0x52, 0x15, 0x04, 0x00, 0x42, 0x00, 0x00, 0x00, 0x00, 0x10, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x1d, 0x00, 0x00, 0x00, 0xc0, 0x00, 0x00, 0x00,
	0x12, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };

#if defined( __GNUC__ ) && !defined( LIBFSAPFS_DLL_IMPORT )

/* Tests the libfsapfs_file_system_btree_initialize function
 * Returns 1 if successful or 0 if not
 */
int fsapfs_test_file_system_btree_initialize(
     void )
{
	libcerror_error_t *error                         = NULL;
	libfsapfs_file_system_btree_t *file_system_btree = NULL;
	int result                                       = 0;

#if defined( HAVE_FSAPFS_TEST_MEMORY )
	int number_of_malloc_fail_tests                  = 1;
	int number_of_memset_fail_tests                  = 1;
	int test_number                                  = 0;
#endif

	/* Test regular cases
	 */
	result = libfsapfs_file_system_btree_initialize(
	          &file_system_btree,
	          NULL,
	          NULL,
	          NULL,
	          NULL,
	          0,
	          0,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NOT_NULL(
	 "file_system_btree",
	 file_system_btree );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsapfs_file_system_btree_free(
	          &file_system_btree,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "file_system_btree",
	 file_system_btree );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsapfs_file_system_btree_initialize(
	          NULL,
	          NULL,
	          NULL,
	          NULL,
	          NULL,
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

	file_system_btree = (libfsapfs_file_system_btree_t *) 0x12345678UL;

	result = libfsapfs_file_system_btree_initialize(
	          &file_system_btree,
	          NULL,
	          NULL,
	          NULL,
	          NULL,
	          0,
	          0,
	          &error );

	file_system_btree = NULL;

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
		/* Test libfsapfs_file_system_btree_initialize with malloc failing
		 */
		fsapfs_test_malloc_attempts_before_fail = test_number;

		result = libfsapfs_file_system_btree_initialize(
		          &file_system_btree,
		          NULL,
		          NULL,
		          NULL,
		          NULL,
		          0,
		          0,
		          &error );

		if( fsapfs_test_malloc_attempts_before_fail != -1 )
		{
			fsapfs_test_malloc_attempts_before_fail = -1;

			if( file_system_btree != NULL )
			{
				libfsapfs_file_system_btree_free(
				 &file_system_btree,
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
			 "file_system_btree",
			 file_system_btree );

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
		/* Test libfsapfs_file_system_btree_initialize with memset failing
		 */
		fsapfs_test_memset_attempts_before_fail = test_number;

		result = libfsapfs_file_system_btree_initialize(
		          &file_system_btree,
		          NULL,
		          NULL,
		          NULL,
		          NULL,
		          0,
		          0,
		          &error );

		if( fsapfs_test_memset_attempts_before_fail != -1 )
		{
			fsapfs_test_memset_attempts_before_fail = -1;

			if( file_system_btree != NULL )
			{
				libfsapfs_file_system_btree_free(
				 &file_system_btree,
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
			 "file_system_btree",
			 file_system_btree );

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
	if( file_system_btree != NULL )
	{
		libfsapfs_file_system_btree_free(
		 &file_system_btree,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfsapfs_file_system_btree_free function
 * Returns 1 if successful or 0 if not
 */
int fsapfs_test_file_system_btree_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libfsapfs_file_system_btree_free(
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

/* Helper to append a variable-size B-tree entry to a 4096-byte node
 * (is_root != 0 uses footer_off = 4056; is_root == 0 uses footer_off = 4096)
 * Returns 1 if successful or -1 on error
 */
static int fsapfs_test_file_system_btree_add_var_entry(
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

/* Builds a 5-block (20480-byte) 2-level branch+leaf File System B-tree image:
 *   Block 0: Volume OMAP B-tree root leaf mapping 0x601 -> blk 2, 0x602 -> blk 3
 *   Block 1: FS B-tree root BRANCH node (flags=0x0001, level=1, 2 branch entries):
 *            entry 0: key=(INODE, 2) -> oid=0x601 (blk 2)
 *            entry 1: key=(DENTRY, 2, "zebra.txt") -> oid=0x602 (blk 3)
 *   Block 2: FS B-tree LEAF sub-node 0 (INODE 2 "root", DENTRY 2 "alpha.txt"->16)
 *   Block 3: FS B-tree LEAF sub-node 1 (DENTRY 2 "zebra.txt"->17, INODE 16 "alpha.txt",
 *            XATTR 16 "com.test.a", FILE_EXTENT 16, INODE 17 "zebra.txt")
 *   Block 4: Corrupt block for negative tests
 * Returns 1 if successful or -1 on error
 */
static int fsapfs_test_file_system_btree_build_branch_image(
            uint8_t *image,
            size_t image_size )
{
	uint8_t key_buf[ 64 ];
	uint8_t val_buf[ 256 ];

	uint8_t *blk          = NULL;
	uint64_t fsid_key     = 0;
	uint16_t entry_idx    = 0;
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
	/* Block 0: OMAP B-tree root leaf (maps 0x601 -> 2, 0x602 -> 3)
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
	byte_stream_copy_from_uint64_little_endian(
	 &( blk[ 72 ] ),
	 (uint64_t) 0x601 );
	byte_stream_copy_from_uint64_little_endian(
	 &( blk[ 80 ] ),
	 (uint64_t) 1 );
	byte_stream_copy_from_uint64_little_endian(
	 &( blk[ 88 ] ),
	 (uint64_t) 0x602 );
	byte_stream_copy_from_uint64_little_endian(
	 &( blk[ 96 ] ),
	 (uint64_t) 1 );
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

	/* Block 1: FS B-tree root BRANCH (object_type=0x00000002, flags=0x0001, level=1, 2 entries)
	 */
	blk          = &( image[ 1 * 4096 ] );
	key_cursor   = 0;
	value_cursor = 0;

	byte_stream_copy_from_uint64_little_endian(
	 &( blk[ 8 ] ),
	 (uint64_t) 0x600 );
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

	/* Branch entry 0: key=(INODE, 2) -> 0x601
	 */
	fsid_key = ( (uint64_t) 3 << 60 ) | 2;
	byte_stream_copy_from_uint64_little_endian(
	 key_buf,
	 fsid_key );
	byte_stream_copy_from_uint64_little_endian(
	 val_buf,
	 (uint64_t) 0x601 );
	if( fsapfs_test_file_system_btree_add_var_entry(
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
	/* Branch entry 1: key=(DENTRY, 2, "zebra.txt") -> 0x602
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
	     "zebra.txt",
	     10 ) == NULL )
	{
		return( -1 );
	}
	byte_stream_copy_from_uint64_little_endian(
	 val_buf,
	 (uint64_t) 0x602 );
	if( fsapfs_test_file_system_btree_add_var_entry(
	     blk,
	     1,
	     1,
	     16,
	     &key_cursor,
	     &value_cursor,
	     key_buf,
	     20,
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
	 (uint64_t) 7 );
	byte_stream_copy_from_uint64_little_endian(
	 &( blk[ 4088 ] ),
	 (uint64_t) 3 );
	fsapfs_test_synthetic_image_set_block_checksum(
	 blk );

	/* Block 2: FS B-tree LEAF sub-node 0 (object_type=0x00000003, flags=0x0002, 2 entries)
	 */
	blk          = &( image[ 2 * 4096 ] );
	entry_idx    = 0;
	key_cursor   = 0;
	value_cursor = 0;

	byte_stream_copy_from_uint64_little_endian(
	 &( blk[ 8 ] ),
	 (uint64_t) 0x601 );
	byte_stream_copy_from_uint64_little_endian(
	 &( blk[ 16 ] ),
	 (uint64_t) 1 );
	byte_stream_copy_from_uint32_little_endian(
	 &( blk[ 24 ] ),
	 (uint32_t) 0x00000003UL );
	byte_stream_copy_from_uint32_little_endian(
	 &( blk[ 28 ] ),
	 (uint32_t) 0x0000000eUL );
	byte_stream_copy_from_uint16_little_endian(
	 &( blk[ 32 ] ),
	 (uint16_t) 0x0002 );
	byte_stream_copy_from_uint32_little_endian(
	 &( blk[ 36 ] ),
	 (uint32_t) 2 );
	byte_stream_copy_from_uint16_little_endian(
	 &( blk[ 42 ] ),
	 (uint16_t) 16 );

	/* Entry 0: INODE 2 ("root")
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
	byte_stream_copy_from_uint32_little_endian(
	 &( val_buf[ 56 ] ),
	 (uint32_t) 2 );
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
	if( fsapfs_test_file_system_btree_add_var_entry(
	     blk,
	     0,
	     entry_idx++,
	     16,
	     &key_cursor,
	     &value_cursor,
	     key_buf,
	     8,
	     val_buf,
	     108 ) != 1 )
	{
		return( -1 );
	}
	/* Entry 1: DENTRY parent=2, "alpha.txt" -> 16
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
	     "alpha.txt",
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
	byte_stream_copy_from_uint16_little_endian(
	 &( val_buf[ 16 ] ),
	 (uint16_t) 8 );
	if( fsapfs_test_file_system_btree_add_var_entry(
	     blk,
	     0,
	     entry_idx++,
	     16,
	     &key_cursor,
	     &value_cursor,
	     key_buf,
	     20,
	     val_buf,
	     18 ) != 1 )
	{
		return( -1 );
	}
	fsapfs_test_synthetic_image_set_block_checksum(
	 blk );

	/* Block 3: FS B-tree LEAF sub-node 1 (object_type=0x00000003, flags=0x0002, 5 entries)
	 */
	blk          = &( image[ 3 * 4096 ] );
	entry_idx    = 0;
	key_cursor   = 0;
	value_cursor = 0;

	byte_stream_copy_from_uint64_little_endian(
	 &( blk[ 8 ] ),
	 (uint64_t) 0x602 );
	byte_stream_copy_from_uint64_little_endian(
	 &( blk[ 16 ] ),
	 (uint64_t) 1 );
	byte_stream_copy_from_uint32_little_endian(
	 &( blk[ 24 ] ),
	 (uint32_t) 0x00000003UL );
	byte_stream_copy_from_uint32_little_endian(
	 &( blk[ 28 ] ),
	 (uint32_t) 0x0000000eUL );
	byte_stream_copy_from_uint16_little_endian(
	 &( blk[ 32 ] ),
	 (uint16_t) 0x0002 );
	byte_stream_copy_from_uint32_little_endian(
	 &( blk[ 36 ] ),
	 (uint32_t) 5 );
	byte_stream_copy_from_uint16_little_endian(
	 &( blk[ 42 ] ),
	 (uint16_t) 40 );

	/* Entry 0: DENTRY parent=2, "zebra.txt" -> 17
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
	     "zebra.txt",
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
	 (uint64_t) 17 );
	byte_stream_copy_from_uint16_little_endian(
	 &( val_buf[ 16 ] ),
	 (uint16_t) 8 );
	if( fsapfs_test_file_system_btree_add_var_entry(
	     blk,
	     0,
	     entry_idx++,
	     40,
	     &key_cursor,
	     &value_cursor,
	     key_buf,
	     20,
	     val_buf,
	     18 ) != 1 )
	{
		return( -1 );
	}
	/* Entry 1: INODE 16 ("alpha.txt")
	 */
	fsid_key = ( (uint64_t) 3 << 60 ) | 16;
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
	 (uint64_t) 16 );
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
	     "alpha.txt",
	     10 ) == NULL )
	{
		return( -1 );
	}
	if( fsapfs_test_file_system_btree_add_var_entry(
	     blk,
	     0,
	     entry_idx++,
	     40,
	     &key_cursor,
	     &value_cursor,
	     key_buf,
	     8,
	     val_buf,
	     116 ) != 1 )
	{
		return( -1 );
	}
	/* Entry 2: XATTR on inode 16: "com.test.a" = "ok"
	 */
	fsid_key = ( (uint64_t) 4 << 60 ) | 16;
	byte_stream_copy_from_uint64_little_endian(
	 key_buf,
	 fsid_key );
	byte_stream_copy_from_uint16_little_endian(
	 &( key_buf[ 8 ] ),
	 (uint16_t) 11 );
	if( memory_copy(
	     &( key_buf[ 10 ] ),
	     "com.test.a",
	     11 ) == NULL )
	{
		return( -1 );
	}
	byte_stream_copy_from_uint16_little_endian(
	 &( val_buf[ 0 ] ),
	 (uint16_t) 2 );
	byte_stream_copy_from_uint16_little_endian(
	 &( val_buf[ 2 ] ),
	 (uint16_t) 2 );
	if( memory_copy(
	     &( val_buf[ 4 ] ),
	     "ok",
	     2 ) == NULL )
	{
		return( -1 );
	}
	if( fsapfs_test_file_system_btree_add_var_entry(
	     blk,
	     0,
	     entry_idx++,
	     40,
	     &key_cursor,
	     &value_cursor,
	     key_buf,
	     21,
	     val_buf,
	     6 ) != 1 )
	{
		return( -1 );
	}
	/* Entry 3: FILE_EXTENT on inode 16: logical=0, size=4096, paddr=4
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
	 (uint64_t) 4 );
	if( fsapfs_test_file_system_btree_add_var_entry(
	     blk,
	     0,
	     entry_idx++,
	     40,
	     &key_cursor,
	     &value_cursor,
	     key_buf,
	     16,
	     val_buf,
	     24 ) != 1 )
	{
		return( -1 );
	}
	/* Entry 4: INODE 17 ("zebra.txt")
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
	byte_stream_copy_from_uint64_little_endian(
	 &( val_buf[ 8 ] ),
	 (uint64_t) 17 );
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
	     "zebra.txt",
	     10 ) == NULL )
	{
		return( -1 );
	}
	if( fsapfs_test_file_system_btree_add_var_entry(
	     blk,
	     0,
	     entry_idx++,
	     40,
	     &key_cursor,
	     &value_cursor,
	     key_buf,
	     8,
	     val_buf,
	     116 ) != 1 )
	{
		return( -1 );
	}
	fsapfs_test_synthetic_image_set_block_checksum(
	 blk );

	return( 1 );
}

/* Tests 2-level branch+leaf traversal and error cases of libfsapfs_file_system_btree
 * Returns 1 if successful or 0 if not
 */
int fsapfs_test_file_system_btree_branch_and_leaf(
     void )
{
	uint16_t utf16_alpha[ 9 ]        = { 'a', 'l', 'p', 'h', 'a', '.', 't', 'x', 't' };
	uint16_t utf16_zebra[ 9 ]        = { 'z', 'e', 'b', 'r', 'a', '.', 't', 'x', 't' };
	uint16_t utf16_missing[ 7 ]      = { 'm', 'i', 's', 's', 'i', 'n', 'g' };
	uint16_t utf16_path_alpha[ 10 ]  = { '/', 'a', 'l', 'p', 'h', 'a', '.', 't', 'x', 't' };
	uint16_t utf16_path_zebra[ 10 ]  = { '/', 'z', 'e', 'b', 'r', 'a', '.', 't', 'x', 't' };
	uint16_t utf16_path_root[ 1 ]    = { '/' };

	libbfio_handle_t *file_io_handle                         = NULL;
	libcdata_array_t *array                                  = NULL;
	libcerror_error_t *error                                 = NULL;
	libfdata_vector_t *data_block_vector                     = NULL;
	libfsapfs_btree_entry_t *btree_entry                     = NULL;
	libfsapfs_btree_node_t *btree_node                       = NULL;
	libfsapfs_btree_node_t *root_node                        = NULL;
	libfsapfs_btree_node_t *sub_node                         = NULL;
	libfsapfs_container_data_handle_t *container_data_handle = NULL;
	libfsapfs_directory_record_t *directory_record           = NULL;
	libfsapfs_file_system_btree_t *file_system_btree         = NULL;
	libfsapfs_inode_t *inode                                 = NULL;
	libfsapfs_io_handle_t *io_handle                         = NULL;
	libfsapfs_object_map_btree_t *object_map_btree           = NULL;
	uint8_t *image                                           = NULL;
	uint64_t sub_node_block_number                           = 0;
	int count                                                = 0;
	int element_index                                        = 0;
	int result                                               = 0;

	image = (uint8_t *) memory_allocate(
	                     5 * 4096 );

	FSAPFS_TEST_ASSERT_IS_NOT_NULL(
	 "image",
	 image );

	result = fsapfs_test_file_system_btree_build_branch_image(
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

	result = libfsapfs_file_system_btree_initialize(
	          &file_system_btree,
	          io_handle,
	          NULL,
	          data_block_vector,
	          object_map_btree,
	          1,
	          0,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test get_root_node & get_sub_node
	 */
	result = libfsapfs_file_system_btree_get_root_node(
	          file_system_btree,
	          file_io_handle,
	          1,
	          &root_node,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_file_system_btree_get_sub_node(
	          file_system_btree,
	          file_io_handle,
	          2,
	          &sub_node,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test get_inode_by_identifier across both leaves (2 in leaf 0, 16 & 17 in leaf 1, 99 missing)
	 */
	result = libfsapfs_file_system_btree_get_inode_by_identifier(
	          file_system_btree,
	          file_io_handle,
	          2,
	          1,
	          &inode,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_inode_free(
	          &inode,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_file_system_btree_get_inode_by_identifier(
	          file_system_btree,
	          file_io_handle,
	          16,
	          1,
	          &inode,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_inode_free(
	          &inode,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_file_system_btree_get_inode_by_identifier(
	          file_system_btree,
	          file_io_handle,
	          99,
	          1,
	          &inode,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test get_directory_entries across branch -> both leaves (should collect alpha.txt & zebra.txt)
	 */
	result = libcdata_array_initialize(
	          &array,
	          0,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_file_system_btree_get_directory_entries(
	          file_system_btree,
	          file_io_handle,
	          2,
	          1,
	          array,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libcdata_array_get_number_of_entries(
	          array,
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

	result = libcdata_array_free(
	          &array,
	          (int (*)(intptr_t **, libcerror_error_t **)) &libfsapfs_directory_record_free,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test get_attributes across branch -> leaf 1
	 */
	result = libcdata_array_initialize(
	          &array,
	          0,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_file_system_btree_get_attributes(
	          file_system_btree,
	          file_io_handle,
	          16,
	          1,
	          array,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libcdata_array_get_number_of_entries(
	          array,
	          &count,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "count",
	 count,
	 1 );

	result = libcdata_array_free(
	          &array,
	          (int (*)(intptr_t **, libcerror_error_t **)) &libfsapfs_attribute_values_free,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test get_file_extents across branch -> leaf 1
	 */
	result = libcdata_array_initialize(
	          &array,
	          0,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_file_system_btree_get_file_extents(
	          file_system_btree,
	          file_io_handle,
	          16,
	          1,
	          array,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libcdata_array_get_number_of_entries(
	          array,
	          &count,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "count",
	 count,
	 1 );

	result = libcdata_array_free(
	          &array,
	          (int (*)(intptr_t **, libcerror_error_t **)) &libfsapfs_file_extent_free,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test get_inode_by_utf8_name across branch -> leaf 0, leaf 1, and missing
	 */
	result = libfsapfs_file_system_btree_get_inode_by_utf8_name(
	          file_system_btree,
	          file_io_handle,
	          2,
	          (uint8_t *) "alpha.txt",
	          9,
	          1,
	          &inode,
	          &directory_record,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_inode_free(
	          &inode,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_directory_record_free(
	          &directory_record,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_file_system_btree_get_inode_by_utf8_name(
	          file_system_btree,
	          file_io_handle,
	          2,
	          (uint8_t *) "zebra.txt",
	          9,
	          1,
	          &inode,
	          &directory_record,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_inode_free(
	          &inode,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_directory_record_free(
	          &directory_record,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_file_system_btree_get_inode_by_utf8_name(
	          file_system_btree,
	          file_io_handle,
	          2,
	          (uint8_t *) "missing",
	          7,
	          1,
	          &inode,
	          &directory_record,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test get_inode_by_utf16_name across branch -> leaf 0, leaf 1, and missing
	 */
	result = libfsapfs_file_system_btree_get_inode_by_utf16_name(
	          file_system_btree,
	          file_io_handle,
	          2,
	          utf16_alpha,
	          9,
	          1,
	          &inode,
	          &directory_record,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_inode_free(
	          &inode,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_directory_record_free(
	          &directory_record,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_file_system_btree_get_inode_by_utf16_name(
	          file_system_btree,
	          file_io_handle,
	          2,
	          utf16_zebra,
	          9,
	          1,
	          &inode,
	          &directory_record,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_inode_free(
	          &inode,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_directory_record_free(
	          &directory_record,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_file_system_btree_get_inode_by_utf16_name(
	          file_system_btree,
	          file_io_handle,
	          2,
	          utf16_missing,
	          7,
	          1,
	          &inode,
	          &directory_record,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test get_inode_by_utf8_path & get_inode_by_utf16_path across branch
	 */
	result = libfsapfs_file_system_btree_get_inode_by_utf8_path(
	          file_system_btree,
	          file_io_handle,
	          2,
	          (uint8_t *) "/",
	          1,
	          1,
	          &inode,
	          &directory_record,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_inode_free(
	          &inode,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_file_system_btree_get_inode_by_utf8_path(
	          file_system_btree,
	          file_io_handle,
	          2,
	          (uint8_t *) "/alpha.txt",
	          10,
	          1,
	          &inode,
	          &directory_record,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_inode_free(
	          &inode,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_directory_record_free(
	          &directory_record,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_file_system_btree_get_inode_by_utf8_path(
	          file_system_btree,
	          file_io_handle,
	          2,
	          (uint8_t *) "/zebra.txt",
	          10,
	          1,
	          &inode,
	          &directory_record,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_inode_free(
	          &inode,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_directory_record_free(
	          &directory_record,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_file_system_btree_get_inode_by_utf16_path(
	          file_system_btree,
	          file_io_handle,
	          2,
	          utf16_path_root,
	          1,
	          1,
	          &inode,
	          &directory_record,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_inode_free(
	          &inode,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_file_system_btree_get_inode_by_utf16_path(
	          file_system_btree,
	          file_io_handle,
	          2,
	          utf16_path_alpha,
	          10,
	          1,
	          &inode,
	          &directory_record,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_inode_free(
	          &inode,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_directory_record_free(
	          &directory_record,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_file_system_btree_get_inode_by_utf16_path(
	          file_system_btree,
	          file_io_handle,
	          2,
	          utf16_path_zebra,
	          10,
	          1,
	          &inode,
	          &directory_record,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_inode_free(
	          &inode,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_directory_record_free(
	          &directory_record,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test error cases across functions
	 */
	result = libfsapfs_file_system_btree_get_sub_node_block_number_from_entry(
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

	result = libfsapfs_file_system_btree_get_sub_node_block_number_from_entry(
	          file_system_btree,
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

	result = libfsapfs_file_system_btree_get_root_node(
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

	result = libfsapfs_file_system_btree_get_root_node(
	          file_system_btree,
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

	result = libfsapfs_file_system_btree_get_root_node(
	          file_system_btree,
	          file_io_handle,
	          4,
	          &root_node,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libfsapfs_file_system_btree_get_root_node(
	          file_system_btree,
	          file_io_handle,
	          0,
	          &root_node,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_system_btree_get_sub_node(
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

	result = libfsapfs_file_system_btree_get_sub_node(
	          file_system_btree,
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

	result = libfsapfs_file_system_btree_get_sub_node(
	          file_system_btree,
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

	result = libfsapfs_file_system_btree_get_entry_by_identifier(
	          NULL,
	          file_io_handle,
	          2,
	          3,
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

	result = libfsapfs_file_system_btree_get_inode_by_utf8_name(
	          NULL,
	          file_io_handle,
	          2,
	          (uint8_t *) "alpha.txt",
	          9,
	          1,
	          &inode,
	          &directory_record,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_system_btree_get_inode_by_utf8_name(
	          file_system_btree,
	          file_io_handle,
	          2,
	          NULL,
	          9,
	          1,
	          &inode,
	          &directory_record,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_system_btree_get_inode_by_utf8_name(
	          file_system_btree,
	          file_io_handle,
	          2,
	          (uint8_t *) "alpha.txt",
	          9,
	          1,
	          NULL,
	          &directory_record,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_system_btree_get_inode_by_utf8_name(
	          file_system_btree,
	          file_io_handle,
	          2,
	          (uint8_t *) "alpha.txt",
	          9,
	          1,
	          &inode,
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_system_btree_get_inode_by_utf16_name(
	          NULL,
	          file_io_handle,
	          2,
	          utf16_alpha,
	          9,
	          1,
	          &inode,
	          &directory_record,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_system_btree_get_inode_by_utf16_name(
	          file_system_btree,
	          file_io_handle,
	          2,
	          NULL,
	          9,
	          1,
	          &inode,
	          &directory_record,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_system_btree_get_inode_by_utf16_name(
	          file_system_btree,
	          file_io_handle,
	          2,
	          utf16_alpha,
	          9,
	          1,
	          NULL,
	          &directory_record,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_system_btree_get_inode_by_utf16_name(
	          file_system_btree,
	          file_io_handle,
	          2,
	          utf16_alpha,
	          9,
	          1,
	          &inode,
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_system_btree_get_directory_record_from_branch_node_by_utf8_name(
	          file_system_btree,
	          file_io_handle,
	          root_node,
	          2,
	          (uint8_t *) "alpha.txt",
	          9,
	          0,
	          1,
	          &directory_record,
	          -1,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_system_btree_get_directory_record_from_branch_node_by_utf16_name(
	          file_system_btree,
	          file_io_handle,
	          root_node,
	          2,
	          utf16_alpha,
	          9,
	          0,
	          1,
	          &directory_record,
	          -1,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_system_btree_get_directory_entries_from_branch_node(
	          file_system_btree,
	          file_io_handle,
	          root_node,
	          2,
	          1,
	          array,
	          -1,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_system_btree_get_attributes_from_branch_node(
	          file_system_btree,
	          file_io_handle,
	          root_node,
	          16,
	          1,
	          array,
	          -1,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_system_btree_get_file_extents_from_branch_node(
	          file_system_btree,
	          file_io_handle,
	          root_node,
	          16,
	          1,
	          array,
	          -1,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Additional NULL / invalid argument tests across leaf, branch, and top-level B-tree functions
	 */
	result = libfsapfs_file_system_btree_get_sub_node_block_number_from_entry(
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

	result = libfsapfs_file_system_btree_get_sub_node_block_number_from_entry(
	          file_system_btree,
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

	result = libfsapfs_file_system_btree_get_sub_node_block_number_from_entry(
	          file_system_btree,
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

	result = libfsapfs_file_system_btree_get_entry_from_node_by_identifier(
	          NULL,
	          root_node,
	          2,
	          3,
	          &btree_entry,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_system_btree_get_entry_from_node_by_identifier(
	          file_system_btree,
	          NULL,
	          2,
	          3,
	          &btree_entry,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_system_btree_get_entry_from_node_by_identifier(
	          file_system_btree,
	          root_node,
	          2,
	          3,
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_system_btree_get_entry_by_identifier(
	          file_system_btree,
	          file_io_handle,
	          2,
	          3,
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

	result = libfsapfs_file_system_btree_get_entry_by_identifier(
	          file_system_btree,
	          file_io_handle,
	          2,
	          3,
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

	result = libfsapfs_file_system_btree_get_directory_record_from_leaf_node_by_utf8_name(
	          NULL,
	          sub_node,
	          2,
	          (uint8_t *) "alpha.txt",
	          9,
	          0,
	          &directory_record,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_system_btree_get_directory_record_from_leaf_node_by_utf8_name(
	          file_system_btree,
	          NULL,
	          2,
	          (uint8_t *) "alpha.txt",
	          9,
	          0,
	          &directory_record,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_system_btree_get_directory_record_from_leaf_node_by_utf8_name(
	          file_system_btree,
	          sub_node,
	          2,
	          (uint8_t *) "alpha.txt",
	          9,
	          0,
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_system_btree_get_directory_record_from_branch_node_by_utf8_name(
	          NULL,
	          file_io_handle,
	          root_node,
	          2,
	          (uint8_t *) "alpha.txt",
	          9,
	          0,
	          1,
	          &directory_record,
	          0,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_system_btree_get_directory_record_from_branch_node_by_utf8_name(
	          file_system_btree,
	          file_io_handle,
	          NULL,
	          2,
	          (uint8_t *) "alpha.txt",
	          9,
	          0,
	          1,
	          &directory_record,
	          0,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_system_btree_get_directory_record_from_branch_node_by_utf8_name(
	          file_system_btree,
	          file_io_handle,
	          root_node,
	          2,
	          (uint8_t *) "alpha.txt",
	          9,
	          0,
	          1,
	          NULL,
	          0,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_system_btree_get_directory_record_from_leaf_node_by_utf16_name(
	          NULL,
	          sub_node,
	          2,
	          utf16_alpha,
	          9,
	          0,
	          &directory_record,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_system_btree_get_directory_record_from_leaf_node_by_utf16_name(
	          file_system_btree,
	          NULL,
	          2,
	          utf16_alpha,
	          9,
	          0,
	          &directory_record,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_system_btree_get_directory_record_from_leaf_node_by_utf16_name(
	          file_system_btree,
	          sub_node,
	          2,
	          utf16_alpha,
	          9,
	          0,
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_system_btree_get_directory_record_from_branch_node_by_utf16_name(
	          NULL,
	          file_io_handle,
	          root_node,
	          2,
	          utf16_alpha,
	          9,
	          0,
	          1,
	          &directory_record,
	          0,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_system_btree_get_directory_record_from_branch_node_by_utf16_name(
	          file_system_btree,
	          file_io_handle,
	          NULL,
	          2,
	          utf16_alpha,
	          9,
	          0,
	          1,
	          &directory_record,
	          0,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_system_btree_get_directory_record_from_branch_node_by_utf16_name(
	          file_system_btree,
	          file_io_handle,
	          root_node,
	          2,
	          utf16_alpha,
	          9,
	          0,
	          1,
	          NULL,
	          0,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_system_btree_get_directory_entries_from_leaf_node(
	          NULL,
	          sub_node,
	          2,
	          array,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_system_btree_get_directory_entries_from_leaf_node(
	          file_system_btree,
	          NULL,
	          2,
	          array,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_system_btree_get_directory_entries_from_leaf_node(
	          file_system_btree,
	          sub_node,
	          2,
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_system_btree_get_directory_entries_from_branch_node(
	          NULL,
	          file_io_handle,
	          root_node,
	          2,
	          1,
	          array,
	          0,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_system_btree_get_directory_entries_from_branch_node(
	          file_system_btree,
	          file_io_handle,
	          NULL,
	          2,
	          1,
	          array,
	          0,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_system_btree_get_directory_entries_from_branch_node(
	          file_system_btree,
	          file_io_handle,
	          root_node,
	          2,
	          1,
	          NULL,
	          0,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_system_btree_get_directory_entries(
	          NULL,
	          file_io_handle,
	          2,
	          1,
	          array,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_system_btree_get_directory_entries(
	          file_system_btree,
	          file_io_handle,
	          2,
	          1,
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_system_btree_get_attributes_from_leaf_node(
	          NULL,
	          sub_node,
	          16,
	          array,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_system_btree_get_attributes_from_leaf_node(
	          file_system_btree,
	          NULL,
	          16,
	          array,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_system_btree_get_sub_node(
	          file_system_btree,
	          file_io_handle,
	          3,
	          &sub_node,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_file_system_btree_get_attributes_from_leaf_node(
	          file_system_btree,
	          sub_node,
	          16,
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_system_btree_get_attributes_from_branch_node(
	          NULL,
	          file_io_handle,
	          root_node,
	          16,
	          1,
	          array,
	          0,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_system_btree_get_attributes_from_branch_node(
	          file_system_btree,
	          file_io_handle,
	          NULL,
	          16,
	          1,
	          array,
	          0,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_system_btree_get_attributes_from_branch_node(
	          file_system_btree,
	          file_io_handle,
	          root_node,
	          16,
	          1,
	          NULL,
	          0,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_system_btree_get_attributes(
	          NULL,
	          file_io_handle,
	          16,
	          1,
	          array,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_system_btree_get_attributes(
	          file_system_btree,
	          file_io_handle,
	          16,
	          1,
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_system_btree_get_file_extents_from_leaf_node(
	          NULL,
	          sub_node,
	          16,
	          array,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_system_btree_get_file_extents_from_leaf_node(
	          file_system_btree,
	          NULL,
	          16,
	          array,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_system_btree_get_file_extents_from_leaf_node(
	          file_system_btree,
	          sub_node,
	          16,
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_system_btree_get_file_extents_from_branch_node(
	          NULL,
	          file_io_handle,
	          root_node,
	          16,
	          1,
	          array,
	          0,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_system_btree_get_file_extents_from_branch_node(
	          file_system_btree,
	          file_io_handle,
	          NULL,
	          16,
	          1,
	          array,
	          0,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_system_btree_get_file_extents_from_branch_node(
	          file_system_btree,
	          file_io_handle,
	          root_node,
	          16,
	          1,
	          NULL,
	          0,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_system_btree_get_file_extents(
	          NULL,
	          file_io_handle,
	          16,
	          1,
	          array,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_system_btree_get_file_extents(
	          file_system_btree,
	          file_io_handle,
	          16,
	          1,
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_system_btree_get_inode_by_identifier(
	          NULL,
	          file_io_handle,
	          2,
	          1,
	          &inode,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_system_btree_get_inode_by_identifier(
	          file_system_btree,
	          file_io_handle,
	          2,
	          1,
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	inode = (libfsapfs_inode_t *) 0x12345678UL;

	result = libfsapfs_file_system_btree_get_inode_by_identifier(
	          file_system_btree,
	          file_io_handle,
	          2,
	          1,
	          &inode,
	          &error );

	inode = NULL;

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_system_btree_get_inode_by_utf8_path(
	          NULL,
	          file_io_handle,
	          2,
	          (uint8_t *) "/alpha.txt",
	          10,
	          1,
	          &inode,
	          &directory_record,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_system_btree_get_inode_by_utf8_path(
	          file_system_btree,
	          file_io_handle,
	          2,
	          NULL,
	          10,
	          1,
	          &inode,
	          &directory_record,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_system_btree_get_inode_by_utf8_path(
	          file_system_btree,
	          file_io_handle,
	          2,
	          (uint8_t *) "/alpha.txt",
	          10,
	          1,
	          NULL,
	          &directory_record,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_system_btree_get_inode_by_utf8_path(
	          file_system_btree,
	          file_io_handle,
	          2,
	          (uint8_t *) "/alpha.txt",
	          10,
	          1,
	          &inode,
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_system_btree_get_inode_by_utf16_path(
	          NULL,
	          file_io_handle,
	          2,
	          utf16_path_alpha,
	          10,
	          1,
	          &inode,
	          &directory_record,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_system_btree_get_inode_by_utf16_path(
	          file_system_btree,
	          file_io_handle,
	          2,
	          NULL,
	          10,
	          1,
	          &inode,
	          &directory_record,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_system_btree_get_inode_by_utf16_path(
	          file_system_btree,
	          file_io_handle,
	          2,
	          utf16_path_alpha,
	          10,
	          1,
	          NULL,
	          &directory_record,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_file_system_btree_get_inode_by_utf16_path(
	          file_system_btree,
	          file_io_handle,
	          2,
	          utf16_path_alpha,
	          10,
	          1,
	          &inode,
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test use_case_folding = 1 path in get_inode_by_utf8_name & get_inode_by_utf16_name
	 */
	file_system_btree->use_case_folding = 1;

	result = libfsapfs_file_system_btree_get_inode_by_utf8_name(
	          file_system_btree,
	          file_io_handle,
	          2,
	          (uint8_t *) "alpha.txt",
	          9,
	          1,
	          &inode,
	          &directory_record,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_inode_free(
	          &inode,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_directory_record_free(
	          &directory_record,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_file_system_btree_get_inode_by_utf16_name(
	          file_system_btree,
	          file_io_handle,
	          2,
	          utf16_alpha,
	          9,
	          1,
	          &inode,
	          &directory_record,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_inode_free(
	          &inode,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_directory_record_free(
	          &directory_record,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	file_system_btree->use_case_folding = 0;

#if defined( HAVE_FSAPFS_TEST_MEMORY )
	/* Test malloc failures across branch/leaf lookups on fresh B-tree instances
	 */
	for( element_index = 0;
	     element_index < 15;
	     element_index++ )
	{
		libfsapfs_file_system_btree_free(
		 &file_system_btree,
		 NULL );

		result = libfsapfs_file_system_btree_initialize(
		          &file_system_btree,
		          io_handle,
		          NULL,
		          data_block_vector,
		          object_map_btree,
		          1,
		          0,
		          &error );

		FSAPFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		fsapfs_test_malloc_attempts_before_fail = element_index;
		libfsapfs_file_system_btree_get_inode_by_utf8_path(
		 file_system_btree,
		 file_io_handle,
		 2,
		 (uint8_t *) "/alpha.txt",
		 10,
		 1,
		 &inode,
		 &directory_record,
		 &error );
		fsapfs_test_malloc_attempts_before_fail = -1;

		if( inode != NULL )
		{
			libfsapfs_inode_free(
			 &inode,
			 NULL );
		}
		if( directory_record != NULL )
		{
			libfsapfs_directory_record_free(
			 &directory_record,
			 NULL );
		}
		if( error != NULL )
		{
			libcerror_error_free(
			 &error );
		}
		libfsapfs_file_system_btree_free(
		 &file_system_btree,
		 NULL );

		result = libfsapfs_file_system_btree_initialize(
		          &file_system_btree,
		          io_handle,
		          NULL,
		          data_block_vector,
		          object_map_btree,
		          1,
		          0,
		          &error );

		FSAPFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		fsapfs_test_malloc_attempts_before_fail = element_index;
		libfsapfs_file_system_btree_get_inode_by_utf16_path(
		 file_system_btree,
		 file_io_handle,
		 2,
		 utf16_path_alpha,
		 10,
		 1,
		 &inode,
		 &directory_record,
		 &error );
		fsapfs_test_malloc_attempts_before_fail = -1;

		if( inode != NULL )
		{
			libfsapfs_inode_free(
			 &inode,
			 NULL );
		}
		if( directory_record != NULL )
		{
			libfsapfs_directory_record_free(
			 &directory_record,
			 NULL );
		}
		if( error != NULL )
		{
			libcerror_error_free(
			 &error );
		}
		result = libcdata_array_initialize(
		          &array,
		          0,
		          &error );

		FSAPFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		fsapfs_test_malloc_attempts_before_fail = element_index;
		libfsapfs_file_system_btree_get_directory_entries(
		 file_system_btree,
		 file_io_handle,
		 2,
		 1,
		 array,
		 &error );
		fsapfs_test_malloc_attempts_before_fail = -1;

		libcdata_array_free(
		 &array,
		 (int (*)(intptr_t **, libcerror_error_t **)) &libfsapfs_directory_record_free,
		 NULL );

		if( error != NULL )
		{
			libcerror_error_free(
			 &error );
		}
		result = libcdata_array_initialize(
		          &array,
		          0,
		          &error );

		FSAPFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		fsapfs_test_malloc_attempts_before_fail = element_index;
		libfsapfs_file_system_btree_get_attributes(
		 file_system_btree,
		 file_io_handle,
		 16,
		 1,
		 array,
		 &error );
		fsapfs_test_malloc_attempts_before_fail = -1;

		libcdata_array_free(
		 &array,
		 (int (*)(intptr_t **, libcerror_error_t **)) &libfsapfs_attribute_values_free,
		 NULL );

		if( error != NULL )
		{
			libcerror_error_free(
			 &error );
		}
		result = libcdata_array_initialize(
		          &array,
		          0,
		          &error );

		FSAPFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		fsapfs_test_malloc_attempts_before_fail = element_index;
		libfsapfs_file_system_btree_get_file_extents(
		 file_system_btree,
		 file_io_handle,
		 16,
		 1,
		 array,
		 &error );
		fsapfs_test_malloc_attempts_before_fail = -1;

		libcdata_array_free(
		 &array,
		 (int (*)(intptr_t **, libcerror_error_t **)) &libfsapfs_file_extent_free,
		 NULL );

		if( error != NULL )
		{
			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( HAVE_FSAPFS_TEST_MEMORY ) */

	/* Clean up
	 */
	result = libfsapfs_file_system_btree_free(
	          &file_system_btree,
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
	if( directory_record != NULL )
	{
		libfsapfs_directory_record_free(
		 &directory_record,
		 NULL );
	}
	if( inode != NULL )
	{
		libfsapfs_inode_free(
		 &inode,
		 NULL );
	}
	if( array != NULL )
	{
		libcdata_array_free(
		 &array,
		 NULL,
		 NULL );
	}
	if( file_system_btree != NULL )
	{
		libfsapfs_file_system_btree_free(
		 &file_system_btree,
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
	 "libfsapfs_file_system_btree_initialize",
	 fsapfs_test_file_system_btree_initialize );

	FSAPFS_TEST_RUN(
	 "libfsapfs_file_system_btree_free",
	 fsapfs_test_file_system_btree_free );

	FSAPFS_TEST_RUN(
	 "libfsapfs_file_system_btree_branch_and_leaf",
	 fsapfs_test_file_system_btree_branch_and_leaf );

#endif /* defined( __GNUC__ ) && !defined( LIBFSAPFS_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBFSAPFS_DLL_IMPORT )

on_error:
	return( EXIT_FAILURE );

#endif
}
