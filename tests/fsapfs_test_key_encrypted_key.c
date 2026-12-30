/*
 * Library key_encrypted_key type test program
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

#include "fsapfs_test_libcerror.h"
#include "fsapfs_test_libfsapfs.h"
#include "fsapfs_test_macros.h"
#include "fsapfs_test_memory.h"
#include "fsapfs_test_unused.h"

#include "../libfsapfs/libfsapfs_key_encrypted_key.h"

#if defined( __GNUC__ ) && !defined( LIBFSAPFS_DLL_IMPORT )

/* macOS 26 per-user KEK record (162 bytes) with a 22-byte keyblob[2]
 * metadata attribute, captured from a disposable admin/admin VM.
 */
uint8_t fsapfs_test_key_encrypted_key_data1[ 162 ] = {
	0x30, 0x81, 0x9f, 0x80, 0x01, 0x00, 0x81, 0x20, 0x6b, 0x1c, 0x2e, 0xc7, 0x80, 0x18, 0x60, 0x47,
	0x0d, 0x39, 0x0e, 0x0b, 0x4d, 0xb6, 0x59, 0x4c, 0x86, 0x74, 0xd0, 0x50, 0xa0, 0xf7, 0x88, 0x70,
	0x67, 0x38, 0x2d, 0x4d, 0x45, 0xe8, 0x30, 0xb9, 0x82, 0x08, 0x07, 0xda, 0xe2, 0x4e, 0xc2, 0x05,
	0xfe, 0x57, 0xa3, 0x6e, 0x80, 0x01, 0x00, 0x81, 0x10, 0xfa, 0xa4, 0x13, 0xcd, 0xc9, 0xf6, 0x45,
	0x43, 0xba, 0x84, 0xb8, 0x94, 0x39, 0xc4, 0x07, 0x32, 0x82, 0x16, 0x49, 0x00, 0x00, 0x00, 0x02,
	0x00, 0x96, 0xd7, 0x25, 0xec, 0x34, 0xd8, 0x42, 0xac, 0x97, 0x64, 0xe4, 0x3f, 0x81, 0x80, 0x4f,
	0x57, 0x83, 0x28, 0x7c, 0xb2, 0xae, 0xf5, 0x82, 0xde, 0x67, 0x50, 0x23, 0xe9, 0x77, 0xb6, 0xe6,
	0xff, 0xca, 0x85, 0x45, 0xf8, 0x08, 0x15, 0x5e, 0x2b, 0x73, 0x75, 0xf8, 0x3c, 0xcf, 0x65, 0xe9,
	0xf4, 0x1b, 0x8c, 0xe7, 0x12, 0x09, 0x9b, 0xfb, 0x67, 0x59, 0x9f, 0x84, 0x03, 0x08, 0x89, 0x50,
	0x85, 0x10, 0x51, 0x42, 0xaf, 0x0b, 0xf4, 0x34, 0xde, 0x02, 0x9f, 0x9f, 0x4f, 0x1a, 0x85, 0x38,
	0x43, 0x0e };

/* macOS 26 personal recovery key (PRK) KEK record (162 bytes) of the
 * same container. A second, independent record with a 22-byte
 * keyblob[2] metadata attribute, carrying the crypto user identifier
 * Apple uses for the personal recovery key:
 * EBC6C064-0000-11AA-AA11-00306543ECAC.
 */
uint8_t fsapfs_test_key_encrypted_key_data2[ 162 ] = {
	0x30, 0x81, 0x9f, 0x80, 0x01, 0x00, 0x81, 0x20, 0x5a, 0xb0, 0xa1, 0x4d, 0xbe, 0xbc, 0xdf, 0x6b,
	0xea, 0x99, 0xbf, 0x48, 0xe9, 0xcd, 0xd2, 0x5e, 0xfc, 0xf6, 0x3b, 0xed, 0xd0, 0x32, 0xfc, 0xe4,
	0x9a, 0x00, 0xc5, 0x5c, 0x42, 0x7d, 0x85, 0xfd, 0x82, 0x08, 0x8c, 0x69, 0xca, 0xc5, 0xec, 0xf6,
	0x3a, 0x99, 0xa3, 0x6e, 0x80, 0x01, 0x00, 0x81, 0x10, 0xeb, 0xc6, 0xc0, 0x64, 0x00, 0x00, 0x11,
	0xaa, 0xaa, 0x11, 0x00, 0x30, 0x65, 0x43, 0xec, 0xac, 0x82, 0x16, 0x49, 0x00, 0x00, 0x00, 0x02,
	0x00, 0x96, 0xd7, 0x25, 0xec, 0x34, 0xd8, 0x42, 0xac, 0x97, 0x64, 0xe4, 0x3f, 0x81, 0x80, 0x4f,
	0x57, 0x83, 0x28, 0xd1, 0x92, 0x75, 0xdf, 0x33, 0x8b, 0x1b, 0x76, 0x83, 0x6c, 0x09, 0xfa, 0x12,
	0x34, 0xb9, 0x35, 0x5d, 0x4f, 0xac, 0xee, 0xe2, 0x51, 0xd7, 0xf4, 0x54, 0x92, 0xac, 0x33, 0xe1,
	0xfd, 0x0d, 0xef, 0xae, 0xfd, 0x61, 0x4d, 0xb1, 0x43, 0xba, 0x65, 0x84, 0x03, 0x0a, 0x6b, 0x25,
	0x85, 0x10, 0xd8, 0x3c, 0x49, 0x3c, 0x5a, 0x10, 0x78, 0xdd, 0xc1, 0xe3, 0x6b, 0x3d, 0x4d, 0x37,
	0xdf, 0xa7 };

/* macOS 26 container key bag VEK entry (388 bytes): 2-byte long-form
 * DER lengths on the outer SEQUENCE and the keyblob, a 22-byte
 * metadata attribute, a 16-byte keyblob[4], a 3-byte keyblob[5] and
 * additional keyblob[6], [7] and [8] attributes.
 */
uint8_t fsapfs_test_key_encrypted_key_data3[ 388 ] = {
	0x30, 0x82, 0x01, 0x80, 0x80, 0x01, 0x00, 0x81, 0x20, 0x73, 0x24, 0xfa, 0x3a, 0x90, 0xb7, 0x5a,
	0xe5, 0xc5, 0x55, 0x19, 0x3b, 0xac, 0xc1, 0x77, 0x00, 0x7c, 0x09, 0x69, 0xbd, 0x85, 0x12, 0x47,
	0xcf, 0xa9, 0x48, 0x24, 0xf2, 0x0f, 0xe4, 0xbb, 0x22, 0x82, 0x08, 0xee, 0x54, 0x57, 0x36, 0xc5,
	0x9b, 0x91, 0xb5, 0xa3, 0x82, 0x01, 0x4d, 0x80, 0x01, 0x00, 0x81, 0x10, 0x66, 0xeb, 0x31, 0xc4,
	0x19, 0x7c, 0x43, 0xa2, 0xb8, 0x33, 0xc5, 0x20, 0x52, 0x88, 0x4e, 0x9c, 0x82, 0x16, 0x29, 0x00,
	0x00, 0x00, 0x01, 0x01, 0x96, 0xd7, 0x25, 0xec, 0x34, 0xd8, 0x42, 0xac, 0x97, 0x64, 0xe4, 0x3f,
	0x81, 0x80, 0x4f, 0x57, 0x83, 0x28, 0xd7, 0xec, 0xb1, 0xc0, 0x14, 0x0b, 0x97, 0x65, 0x88, 0x89,
	0xbb, 0xce, 0xe5, 0xf4, 0x1d, 0xee, 0x20, 0xeb, 0xd8, 0x9e, 0x48, 0x96, 0x0d, 0x7d, 0x3c, 0x00,
	0x28, 0xed, 0x1b, 0xe4, 0x9c, 0x44, 0xce, 0x8a, 0x1b, 0xbf, 0x17, 0x32, 0x4e, 0x3d, 0x84, 0x10,
	0x8b, 0x84, 0xc6, 0x38, 0xa6, 0x23, 0x48, 0xaa, 0x8e, 0x5e, 0x8d, 0x6d, 0x87, 0xff, 0x33, 0x89,
	0x85, 0x03, 0x35, 0xad, 0x36, 0x86, 0x10, 0xfa, 0x4f, 0xc6, 0xc0, 0x2a, 0x69, 0xe4, 0x71, 0xc2,
	0x97, 0xa3, 0xd8, 0xca, 0x9f, 0x6d, 0xdc, 0x87, 0x10, 0xd3, 0xc8, 0xb8, 0x78, 0x90, 0x9b, 0xa8,
	0x55, 0x11, 0xe0, 0x14, 0x77, 0x68, 0x52, 0x15, 0x26, 0x88, 0x81, 0xb8, 0x77, 0x91, 0x82, 0x20,
	0x68, 0x55, 0x87, 0x79, 0x79, 0x4b, 0x7c, 0xd2, 0x00, 0xf0, 0x71, 0x41, 0xe2, 0xea, 0x17, 0xa6,
	0x4c, 0x55, 0xbe, 0xa3, 0xbe, 0xb2, 0xee, 0x1b, 0x91, 0x14, 0x58, 0x04, 0xf8, 0x6b, 0xbd, 0x58,
	0x19, 0xcd, 0x33, 0x5f, 0x96, 0xd6, 0xcd, 0xb8, 0xb3, 0xbf, 0x9d, 0x7f, 0x5e, 0x4a, 0xe4, 0x82,
	0xb7, 0xb6, 0x3d, 0xcc, 0x1c, 0x9a, 0x5a, 0xa9, 0x87, 0xc9, 0x72, 0x0d, 0xc6, 0x34, 0x6d, 0x1f,
	0x24, 0x76, 0x83, 0x08, 0x7b, 0x94, 0x04, 0xeb, 0xda, 0x95, 0x81, 0xa5, 0x2e, 0xbb, 0x98, 0xcc,
	0xca, 0xc2, 0x31, 0x13, 0xcc, 0x6e, 0x18, 0x8b, 0x40, 0xb9, 0xa3, 0x7f, 0x4d, 0x38, 0x79, 0xa6,
	0x33, 0x72, 0x91, 0x9e, 0x55, 0x2a, 0xe0, 0xe5, 0x44, 0xaa, 0xd6, 0xc0, 0x37, 0x0a, 0x3c, 0xb7,
	0x18, 0xde, 0x57, 0xd7, 0xa7, 0x0f, 0x1c, 0x67, 0xee, 0x32, 0xb1, 0xdc, 0x63, 0x6d, 0x2a, 0x94,
	0xce, 0xdd, 0xd6, 0x94, 0x4a, 0x65, 0x39, 0xb6, 0x4c, 0x84, 0xc5, 0x77, 0x56, 0x98, 0x19, 0xbf,
	0x4a, 0x80, 0x40, 0xf4, 0xae, 0x9c, 0x41, 0x30, 0xe1, 0xfb, 0x57, 0xa1, 0x77, 0x40, 0xdf, 0x34,
	0x70, 0x4d, 0xfb, 0xa1, 0x5f, 0x7b, 0x3f, 0x09, 0x18, 0x22, 0x29, 0xee, 0x56, 0x2c, 0x60, 0xa8,
	0x2d, 0x29, 0x5b, 0x92 };

/* KEK record with the pre-macOS 26 8-byte keyblob[2] metadata
 * attribute, to safeguard the original code path.
 */
uint8_t fsapfs_test_key_encrypted_key_data4[ 148 ] = {
	0x30, 0x81, 0x91, 0x80, 0x01, 0x00, 0x81, 0x20, 0x6b, 0x1c, 0x2e, 0xc7, 0x80, 0x18, 0x60, 0x47,
	0x0d, 0x39, 0x0e, 0x0b, 0x4d, 0xb6, 0x59, 0x4c, 0x86, 0x74, 0xd0, 0x50, 0xa0, 0xf7, 0x88, 0x70,
	0x67, 0x38, 0x2d, 0x4d, 0x45, 0xe8, 0x30, 0xb9, 0x82, 0x08, 0x07, 0xda, 0xe2, 0x4e, 0xc2, 0x05,
	0xfe, 0x57, 0xa3, 0x60, 0x80, 0x01, 0x00, 0x81, 0x10, 0xfa, 0xa4, 0x13, 0xcd, 0xc9, 0xf6, 0x45,
	0x43, 0xba, 0x84, 0xb8, 0x94, 0x39, 0xc4, 0x07, 0x32, 0x82, 0x08, 0x02, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x83, 0x28, 0x7c, 0xb2, 0xae, 0xf5, 0x82, 0xde, 0x67, 0x50, 0x23, 0xe9, 0x77,
	0xb6, 0xe6, 0xff, 0xca, 0x85, 0x45, 0xf8, 0x08, 0x15, 0x5e, 0x2b, 0x73, 0x75, 0xf8, 0x3c, 0xcf,
	0x65, 0xe9, 0xf4, 0x1b, 0x8c, 0xe7, 0x12, 0x09, 0x9b, 0xfb, 0x67, 0x59, 0x9f, 0x84, 0x03, 0x08,
	0x89, 0x50, 0x85, 0x10, 0x51, 0x42, 0xaf, 0x0b, 0xf4, 0x34, 0xde, 0x02, 0x9f, 0x9f, 0x4f, 0x1a,
	0x85, 0x38, 0x43, 0x0e };

/* KEK record with 1-byte long-form (0x81) DER lengths on the object and
 * on the keyblob attribute. The unsupported keyblob[6] attribute
 * precedes keyblob[4] and keyblob[5], so both remain observable.
 */
uint8_t fsapfs_test_key_encrypted_key_data5[ 181 ] = {
	0x30, 0x81, 0xb2, 0x80, 0x01, 0x00, 0x81, 0x20, 0x6b, 0x1c, 0x2e, 0xc7, 0x80, 0x18, 0x60, 0x47,
	0x0d, 0x39, 0x0e, 0x0b, 0x4d, 0xb6, 0x59, 0x4c, 0x86, 0x74, 0xd0, 0x50, 0xa0, 0xf7, 0x88, 0x70,
	0x67, 0x38, 0x2d, 0x4d, 0x45, 0xe8, 0x30, 0xb9, 0x82, 0x08, 0x07, 0xda, 0xe2, 0x4e, 0xc2, 0x05,
	0xfe, 0x57, 0xa3, 0x81, 0x80, 0x80, 0x01, 0x00, 0x81, 0x10, 0xfa, 0xa4, 0x13, 0xcd, 0xc9, 0xf6,
	0x45, 0x43, 0xba, 0x84, 0xb8, 0x94, 0x39, 0xc4, 0x07, 0x32, 0x82, 0x16, 0x49, 0x00, 0x00, 0x00,
	0x02, 0x00, 0x96, 0xd7, 0x25, 0xec, 0x34, 0xd8, 0x42, 0xac, 0x97, 0x64, 0xe4, 0x3f, 0x81, 0x80,
	0x4f, 0x57, 0x83, 0x28, 0x7c, 0xb2, 0xae, 0xf5, 0x82, 0xde, 0x67, 0x50, 0x23, 0xe9, 0x77, 0xb6,
	0xe6, 0xff, 0xca, 0x85, 0x45, 0xf8, 0x08, 0x15, 0x5e, 0x2b, 0x73, 0x75, 0xf8, 0x3c, 0xcf, 0x65,
	0xe9, 0xf4, 0x1b, 0x8c, 0xe7, 0x12, 0x09, 0x9b, 0xfb, 0x67, 0x59, 0x9f, 0x86, 0x10, 0x00, 0x01,
	0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0a, 0x0b, 0x0c, 0x0d, 0x0e, 0x0f, 0x84, 0x03,
	0x08, 0x89, 0x50, 0x85, 0x10, 0x51, 0x42, 0xaf, 0x0b, 0xf4, 0x34, 0xde, 0x02, 0x9f, 0x9f, 0x4f,
	0x1a, 0x85, 0x38, 0x43, 0x0e };

/* KEK record with 2-byte long-form (0x82) DER lengths on the object and
 * on the keyblob attribute, and with 1-byte and 2-byte long-form DER
 * lengths on the keyblob[6] and keyblob[7] attributes. Both precede
 * keyblob[4] and keyblob[5], so those remain observable.
 */
uint8_t fsapfs_test_key_encrypted_key_data6[ 600 ] = {
	0x30, 0x82, 0x02, 0x54, 0x80, 0x01, 0x00, 0x81, 0x20, 0x6b, 0x1c, 0x2e, 0xc7, 0x80, 0x18, 0x60,
	0x47, 0x0d, 0x39, 0x0e, 0x0b, 0x4d, 0xb6, 0x59, 0x4c, 0x86, 0x74, 0xd0, 0x50, 0xa0, 0xf7, 0x88,
	0x70, 0x67, 0x38, 0x2d, 0x4d, 0x45, 0xe8, 0x30, 0xb9, 0x82, 0x08, 0x07, 0xda, 0xe2, 0x4e, 0xc2,
	0x05, 0xfe, 0x57, 0xa3, 0x82, 0x02, 0x21, 0x80, 0x01, 0x00, 0x81, 0x10, 0xfa, 0xa4, 0x13, 0xcd,
	0xc9, 0xf6, 0x45, 0x43, 0xba, 0x84, 0xb8, 0x94, 0x39, 0xc4, 0x07, 0x32, 0x82, 0x16, 0x49, 0x00,
	0x00, 0x00, 0x02, 0x00, 0x96, 0xd7, 0x25, 0xec, 0x34, 0xd8, 0x42, 0xac, 0x97, 0x64, 0xe4, 0x3f,
	0x81, 0x80, 0x4f, 0x57, 0x83, 0x28, 0x7c, 0xb2, 0xae, 0xf5, 0x82, 0xde, 0x67, 0x50, 0x23, 0xe9,
	0x77, 0xb6, 0xe6, 0xff, 0xca, 0x85, 0x45, 0xf8, 0x08, 0x15, 0x5e, 0x2b, 0x73, 0x75, 0xf8, 0x3c,
	0xcf, 0x65, 0xe9, 0xf4, 0x1b, 0x8c, 0xe7, 0x12, 0x09, 0x9b, 0xfb, 0x67, 0x59, 0x9f, 0x86, 0x81,
	0x80, 0x00, 0x03, 0x06, 0x09, 0x0c, 0x0f, 0x12, 0x15, 0x18, 0x1b, 0x1e, 0x21, 0x24, 0x27, 0x2a,
	0x2d, 0x30, 0x33, 0x36, 0x39, 0x3c, 0x3f, 0x42, 0x45, 0x48, 0x4b, 0x4e, 0x51, 0x54, 0x57, 0x5a,
	0x5d, 0x60, 0x63, 0x66, 0x69, 0x6c, 0x6f, 0x72, 0x75, 0x78, 0x7b, 0x7e, 0x81, 0x84, 0x87, 0x8a,
	0x8d, 0x90, 0x93, 0x96, 0x99, 0x9c, 0x9f, 0xa2, 0xa5, 0xa8, 0xab, 0xae, 0xb1, 0xb4, 0xb7, 0xba,
	0xbd, 0xc0, 0xc3, 0xc6, 0xc9, 0xcc, 0xcf, 0xd2, 0xd5, 0xd8, 0xdb, 0xde, 0xe1, 0xe4, 0xe7, 0xea,
	0xed, 0xf0, 0xf3, 0xf6, 0xf9, 0xfc, 0xff, 0x02, 0x05, 0x08, 0x0b, 0x0e, 0x11, 0x14, 0x17, 0x1a,
	0x1d, 0x20, 0x23, 0x26, 0x29, 0x2c, 0x2f, 0x32, 0x35, 0x38, 0x3b, 0x3e, 0x41, 0x44, 0x47, 0x4a,
	0x4d, 0x50, 0x53, 0x56, 0x59, 0x5c, 0x5f, 0x62, 0x65, 0x68, 0x6b, 0x6e, 0x71, 0x74, 0x77, 0x7a,
	0x7d, 0x87, 0x82, 0x01, 0x2c, 0x00, 0x07, 0x0e, 0x15, 0x1c, 0x23, 0x2a, 0x31, 0x38, 0x3f, 0x46,
	0x4d, 0x54, 0x5b, 0x62, 0x69, 0x70, 0x77, 0x7e, 0x85, 0x8c, 0x93, 0x9a, 0xa1, 0xa8, 0xaf, 0xb6,
	0xbd, 0xc4, 0xcb, 0xd2, 0xd9, 0xe0, 0xe7, 0xee, 0xf5, 0xfc, 0x03, 0x0a, 0x11, 0x18, 0x1f, 0x26,
	0x2d, 0x34, 0x3b, 0x42, 0x49, 0x50, 0x57, 0x5e, 0x65, 0x6c, 0x73, 0x7a, 0x81, 0x88, 0x8f, 0x96,
	0x9d, 0xa4, 0xab, 0xb2, 0xb9, 0xc0, 0xc7, 0xce, 0xd5, 0xdc, 0xe3, 0xea, 0xf1, 0xf8, 0xff, 0x06,
	0x0d, 0x14, 0x1b, 0x22, 0x29, 0x30, 0x37, 0x3e, 0x45, 0x4c, 0x53, 0x5a, 0x61, 0x68, 0x6f, 0x76,
	0x7d, 0x84, 0x8b, 0x92, 0x99, 0xa0, 0xa7, 0xae, 0xb5, 0xbc, 0xc3, 0xca, 0xd1, 0xd8, 0xdf, 0xe6,
	0xed, 0xf4, 0xfb, 0x02, 0x09, 0x10, 0x17, 0x1e, 0x25, 0x2c, 0x33, 0x3a, 0x41, 0x48, 0x4f, 0x56,
	0x5d, 0x64, 0x6b, 0x72, 0x79, 0x80, 0x87, 0x8e, 0x95, 0x9c, 0xa3, 0xaa, 0xb1, 0xb8, 0xbf, 0xc6,
	0xcd, 0xd4, 0xdb, 0xe2, 0xe9, 0xf0, 0xf7, 0xfe, 0x05, 0x0c, 0x13, 0x1a, 0x21, 0x28, 0x2f, 0x36,
	0x3d, 0x44, 0x4b, 0x52, 0x59, 0x60, 0x67, 0x6e, 0x75, 0x7c, 0x83, 0x8a, 0x91, 0x98, 0x9f, 0xa6,
	0xad, 0xb4, 0xbb, 0xc2, 0xc9, 0xd0, 0xd7, 0xde, 0xe5, 0xec, 0xf3, 0xfa, 0x01, 0x08, 0x0f, 0x16,
	0x1d, 0x24, 0x2b, 0x32, 0x39, 0x40, 0x47, 0x4e, 0x55, 0x5c, 0x63, 0x6a, 0x71, 0x78, 0x7f, 0x86,
	0x8d, 0x94, 0x9b, 0xa2, 0xa9, 0xb0, 0xb7, 0xbe, 0xc5, 0xcc, 0xd3, 0xda, 0xe1, 0xe8, 0xef, 0xf6,
	0xfd, 0x04, 0x0b, 0x12, 0x19, 0x20, 0x27, 0x2e, 0x35, 0x3c, 0x43, 0x4a, 0x51, 0x58, 0x5f, 0x66,
	0x6d, 0x74, 0x7b, 0x82, 0x89, 0x90, 0x97, 0x9e, 0xa5, 0xac, 0xb3, 0xba, 0xc1, 0xc8, 0xcf, 0xd6,
	0xdd, 0xe4, 0xeb, 0xf2, 0xf9, 0x00, 0x07, 0x0e, 0x15, 0x1c, 0x23, 0x2a, 0x31, 0x38, 0x3f, 0x46,
	0x4d, 0x54, 0x5b, 0x62, 0x69, 0x70, 0x77, 0x7e, 0x85, 0x8c, 0x93, 0x9a, 0xa1, 0xa8, 0xaf, 0xb6,
	0xbd, 0xc4, 0xcb, 0xd2, 0xd9, 0xe0, 0xe7, 0xee, 0xf5, 0xfc, 0x03, 0x0a, 0x11, 0x18, 0x1f, 0x26,
	0x2d, 0x84, 0x03, 0x08, 0x89, 0x50, 0x85, 0x10, 0x51, 0x42, 0xaf, 0x0b, 0xf4, 0x34, 0xde, 0x02,
	0x9f, 0x9f, 0x4f, 0x1a, 0x85, 0x38, 0x43, 0x0e };

/* KEK record followed by trailing data that itself looks like a wrapped
 * KEK packed object attribute. The attributes are bound by the object
 * value data, so the trailing data must not be parsed.
 */
uint8_t fsapfs_test_key_encrypted_key_data7[ 223 ] = {
	0x30, 0x81, 0x91, 0x80, 0x01, 0x00, 0x81, 0x20, 0x6b, 0x1c, 0x2e, 0xc7, 0x80, 0x18, 0x60, 0x47,
	0x0d, 0x39, 0x0e, 0x0b, 0x4d, 0xb6, 0x59, 0x4c, 0x86, 0x74, 0xd0, 0x50, 0xa0, 0xf7, 0x88, 0x70,
	0x67, 0x38, 0x2d, 0x4d, 0x45, 0xe8, 0x30, 0xb9, 0x82, 0x08, 0x07, 0xda, 0xe2, 0x4e, 0xc2, 0x05,
	0xfe, 0x57, 0xa3, 0x60, 0x80, 0x01, 0x00, 0x81, 0x10, 0xfa, 0xa4, 0x13, 0xcd, 0xc9, 0xf6, 0x45,
	0x43, 0xba, 0x84, 0xb8, 0x94, 0x39, 0xc4, 0x07, 0x32, 0x82, 0x08, 0x02, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x83, 0x28, 0x7c, 0xb2, 0xae, 0xf5, 0x82, 0xde, 0x67, 0x50, 0x23, 0xe9, 0x77,
	0xb6, 0xe6, 0xff, 0xca, 0x85, 0x45, 0xf8, 0x08, 0x15, 0x5e, 0x2b, 0x73, 0x75, 0xf8, 0x3c, 0xcf,
	0x65, 0xe9, 0xf4, 0x1b, 0x8c, 0xe7, 0x12, 0x09, 0x9b, 0xfb, 0x67, 0x59, 0x9f, 0x84, 0x03, 0x08,
	0x89, 0x50, 0x85, 0x10, 0x51, 0x42, 0xaf, 0x0b, 0xf4, 0x34, 0xde, 0x02, 0x9f, 0x9f, 0x4f, 0x1a,
	0x85, 0x38, 0x43, 0x0e, 0xa3, 0x49, 0x80, 0x01, 0x00, 0x81, 0x10, 0x00, 0x01, 0x02, 0x03, 0x04,
	0x05, 0x06, 0x07, 0x08, 0x09, 0x0a, 0x0b, 0x0c, 0x0d, 0x0e, 0x0f, 0x82, 0x08, 0x02, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x83, 0x28, 0x40, 0x41, 0x42, 0x43, 0x44, 0x45, 0x46, 0x47, 0x48,
	0x49, 0x4a, 0x4b, 0x4c, 0x4d, 0x4e, 0x4f, 0x50, 0x51, 0x52, 0x53, 0x54, 0x55, 0x56, 0x57, 0x58,
	0x59, 0x5a, 0x5b, 0x5c, 0x5d, 0x5e, 0x5f, 0x60, 0x61, 0x62, 0x63, 0x64, 0x65, 0x66, 0x67 };

/* KEK record with an unsupported 12-byte keyblob[2] metadata
 * attribute value data size.
 */
uint8_t fsapfs_test_key_encrypted_key_error_data1[ 152 ] = {
	0x30, 0x81, 0x95, 0x80, 0x01, 0x00, 0x81, 0x20, 0x6b, 0x1c, 0x2e, 0xc7, 0x80, 0x18, 0x60, 0x47,
	0x0d, 0x39, 0x0e, 0x0b, 0x4d, 0xb6, 0x59, 0x4c, 0x86, 0x74, 0xd0, 0x50, 0xa0, 0xf7, 0x88, 0x70,
	0x67, 0x38, 0x2d, 0x4d, 0x45, 0xe8, 0x30, 0xb9, 0x82, 0x08, 0x07, 0xda, 0xe2, 0x4e, 0xc2, 0x05,
	0xfe, 0x57, 0xa3, 0x64, 0x80, 0x01, 0x00, 0x81, 0x10, 0xfa, 0xa4, 0x13, 0xcd, 0xc9, 0xf6, 0x45,
	0x43, 0xba, 0x84, 0xb8, 0x94, 0x39, 0xc4, 0x07, 0x32, 0x82, 0x0c, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x83, 0x28, 0x7c, 0xb2, 0xae, 0xf5, 0x82, 0xde, 0x67,
	0x50, 0x23, 0xe9, 0x77, 0xb6, 0xe6, 0xff, 0xca, 0x85, 0x45, 0xf8, 0x08, 0x15, 0x5e, 0x2b, 0x73,
	0x75, 0xf8, 0x3c, 0xcf, 0x65, 0xe9, 0xf4, 0x1b, 0x8c, 0xe7, 0x12, 0x09, 0x9b, 0xfb, 0x67, 0x59,
	0x9f, 0x84, 0x03, 0x08, 0x89, 0x50, 0x85, 0x10, 0x51, 0x42, 0xaf, 0x0b, 0xf4, 0x34, 0xde, 0x02,
	0x9f, 0x9f, 0x4f, 0x1a, 0x85, 0x38, 0x43, 0x0e };

/* KEK record with an 8-byte keyblob[2] metadata attribute and a 15-byte
 * keyblob[5] salt. The 22-byte metadata attribute gates the macOS 26
 * behaviour, so this legacy record must still be rejected.
 */
uint8_t fsapfs_test_key_encrypted_key_error_data2[ 147 ] = {
	0x30, 0x81, 0x90, 0x80, 0x01, 0x00, 0x81, 0x20, 0x6b, 0x1c, 0x2e, 0xc7, 0x80, 0x18, 0x60, 0x47,
	0x0d, 0x39, 0x0e, 0x0b, 0x4d, 0xb6, 0x59, 0x4c, 0x86, 0x74, 0xd0, 0x50, 0xa0, 0xf7, 0x88, 0x70,
	0x67, 0x38, 0x2d, 0x4d, 0x45, 0xe8, 0x30, 0xb9, 0x82, 0x08, 0x07, 0xda, 0xe2, 0x4e, 0xc2, 0x05,
	0xfe, 0x57, 0xa3, 0x5f, 0x80, 0x01, 0x00, 0x81, 0x10, 0xfa, 0xa4, 0x13, 0xcd, 0xc9, 0xf6, 0x45,
	0x43, 0xba, 0x84, 0xb8, 0x94, 0x39, 0xc4, 0x07, 0x32, 0x82, 0x08, 0x02, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x83, 0x28, 0x7c, 0xb2, 0xae, 0xf5, 0x82, 0xde, 0x67, 0x50, 0x23, 0xe9, 0x77,
	0xb6, 0xe6, 0xff, 0xca, 0x85, 0x45, 0xf8, 0x08, 0x15, 0x5e, 0x2b, 0x73, 0x75, 0xf8, 0x3c, 0xcf,
	0x65, 0xe9, 0xf4, 0x1b, 0x8c, 0xe7, 0x12, 0x09, 0x9b, 0xfb, 0x67, 0x59, 0x9f, 0x84, 0x03, 0x08,
	0x89, 0x50, 0x85, 0x0f, 0x51, 0x42, 0xaf, 0x0b, 0xf4, 0x34, 0xde, 0x02, 0x9f, 0x9f, 0x4f, 0x1a,
	0x85, 0x38, 0x43 };

/* KEK record with an 8-byte keyblob[2] metadata attribute and a 16-byte
 * keyblob[4] number of iterations. Rejected for the same reason.
 */
uint8_t fsapfs_test_key_encrypted_key_error_data3[ 161 ] = {
	0x30, 0x81, 0x9e, 0x80, 0x01, 0x00, 0x81, 0x20, 0x6b, 0x1c, 0x2e, 0xc7, 0x80, 0x18, 0x60, 0x47,
	0x0d, 0x39, 0x0e, 0x0b, 0x4d, 0xb6, 0x59, 0x4c, 0x86, 0x74, 0xd0, 0x50, 0xa0, 0xf7, 0x88, 0x70,
	0x67, 0x38, 0x2d, 0x4d, 0x45, 0xe8, 0x30, 0xb9, 0x82, 0x08, 0x07, 0xda, 0xe2, 0x4e, 0xc2, 0x05,
	0xfe, 0x57, 0xa3, 0x6d, 0x80, 0x01, 0x00, 0x81, 0x10, 0xfa, 0xa4, 0x13, 0xcd, 0xc9, 0xf6, 0x45,
	0x43, 0xba, 0x84, 0xb8, 0x94, 0x39, 0xc4, 0x07, 0x32, 0x82, 0x08, 0x02, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x83, 0x28, 0x7c, 0xb2, 0xae, 0xf5, 0x82, 0xde, 0x67, 0x50, 0x23, 0xe9, 0x77,
	0xb6, 0xe6, 0xff, 0xca, 0x85, 0x45, 0xf8, 0x08, 0x15, 0x5e, 0x2b, 0x73, 0x75, 0xf8, 0x3c, 0xcf,
	0x65, 0xe9, 0xf4, 0x1b, 0x8c, 0xe7, 0x12, 0x09, 0x9b, 0xfb, 0x67, 0x59, 0x9f, 0x84, 0x10, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x85,
	0x10, 0x51, 0x42, 0xaf, 0x0b, 0xf4, 0x34, 0xde, 0x02, 0x9f, 0x9f, 0x4f, 0x1a, 0x85, 0x38, 0x43,
	0x0e };

/* KEK record with an empty keyblob[4] number of iterations.
 */
uint8_t fsapfs_test_key_encrypted_key_error_data4[ 159 ] = {
	0x30, 0x81, 0x9c, 0x80, 0x01, 0x00, 0x81, 0x20, 0x6b, 0x1c, 0x2e, 0xc7, 0x80, 0x18, 0x60, 0x47,
	0x0d, 0x39, 0x0e, 0x0b, 0x4d, 0xb6, 0x59, 0x4c, 0x86, 0x74, 0xd0, 0x50, 0xa0, 0xf7, 0x88, 0x70,
	0x67, 0x38, 0x2d, 0x4d, 0x45, 0xe8, 0x30, 0xb9, 0x82, 0x08, 0x07, 0xda, 0xe2, 0x4e, 0xc2, 0x05,
	0xfe, 0x57, 0xa3, 0x6b, 0x80, 0x01, 0x00, 0x81, 0x10, 0xfa, 0xa4, 0x13, 0xcd, 0xc9, 0xf6, 0x45,
	0x43, 0xba, 0x84, 0xb8, 0x94, 0x39, 0xc4, 0x07, 0x32, 0x82, 0x16, 0x49, 0x00, 0x00, 0x00, 0x02,
	0x00, 0x96, 0xd7, 0x25, 0xec, 0x34, 0xd8, 0x42, 0xac, 0x97, 0x64, 0xe4, 0x3f, 0x81, 0x80, 0x4f,
	0x57, 0x83, 0x28, 0x7c, 0xb2, 0xae, 0xf5, 0x82, 0xde, 0x67, 0x50, 0x23, 0xe9, 0x77, 0xb6, 0xe6,
	0xff, 0xca, 0x85, 0x45, 0xf8, 0x08, 0x15, 0x5e, 0x2b, 0x73, 0x75, 0xf8, 0x3c, 0xcf, 0x65, 0xe9,
	0xf4, 0x1b, 0x8c, 0xe7, 0x12, 0x09, 0x9b, 0xfb, 0x67, 0x59, 0x9f, 0x84, 0x00, 0x85, 0x10, 0x51,
	0x42, 0xaf, 0x0b, 0xf4, 0x34, 0xde, 0x02, 0x9f, 0x9f, 0x4f, 0x1a, 0x85, 0x38, 0x43, 0x0e };

/* Truncated record in which the object 0x81 long-form length byte is
 * missing.
 */
uint8_t fsapfs_test_key_encrypted_key_error_data5[ 2 ] = {
	0x30, 0x81 };

/* Truncated record in which only 1 of the 2 object 0x82 long-form length
 * bytes is present.
 */
uint8_t fsapfs_test_key_encrypted_key_error_data6[ 3 ] = {
	0x30, 0x82, 0x01 };

/* Truncated record in which an attribute tag is present but its length
 * byte is missing.
 */
uint8_t fsapfs_test_key_encrypted_key_error_data7[ 3 ] = {
	0x30, 0x01, 0x80 };

/* Truncated record in which the attribute 0x81 long-form length byte is
 * missing.
 */
uint8_t fsapfs_test_key_encrypted_key_error_data8[ 4 ] = {
	0x30, 0x02, 0x80, 0x81 };

/* Truncated record in which only 1 of the 2 attribute 0x82 long-form
 * length bytes is present.
 */
uint8_t fsapfs_test_key_encrypted_key_error_data9[ 5 ] = {
	0x30, 0x03, 0x80, 0x82, 0x00 };

/* Record with attribute value data running past the object value data.
 */
uint8_t fsapfs_test_key_encrypted_key_error_data10[ 6 ] = {
	0x30, 0x04, 0x80, 0x03, 0x00, 0x00 };

/* Truncated record in which a wrapped KEK packed object attribute tag is
 * present but its length byte is missing.
 */
uint8_t fsapfs_test_key_encrypted_key_error_data11[ 8 ] = {
	0x30, 0x06, 0xa3, 0x04, 0x80, 0x01, 0x00, 0x84 };

/* Truncated record in which the wrapped KEK packed object attribute 0x81
 * long-form length byte is missing.
 */
uint8_t fsapfs_test_key_encrypted_key_error_data12[ 9 ] = {
	0x30, 0x07, 0xa3, 0x05, 0x80, 0x01, 0x00, 0x84, 0x81 };

/* Truncated record in which neither of the 2 wrapped KEK packed object
 * attribute 0x82 long-form length bytes is present.
 */
uint8_t fsapfs_test_key_encrypted_key_error_data13[ 9 ] = {
	0x30, 0x07, 0xa3, 0x05, 0x80, 0x01, 0x00, 0x84, 0x82 };

/* Record with wrapped KEK packed object attribute value data running past
 * the wrapped KEK packed object.
 */
uint8_t fsapfs_test_key_encrypted_key_error_data14[ 10 ] = {
	0x30, 0x08, 0xa3, 0x06, 0x80, 0x01, 0x00, 0x81, 0x10, 0x00 };

/* Expected HMAC of the per-user KEK record.
 */
uint8_t fsapfs_test_key_encrypted_key_hmac1[ 32 ] = {
	0x6b, 0x1c, 0x2e, 0xc7, 0x80, 0x18, 0x60, 0x47, 0x0d, 0x39, 0x0e, 0x0b, 0x4d, 0xb6, 0x59, 0x4c,
	0x86, 0x74, 0xd0, 0x50, 0xa0, 0xf7, 0x88, 0x70, 0x67, 0x38, 0x2d, 0x4d, 0x45, 0xe8, 0x30, 0xb9 };

/* Expected keyblob[1] identifier of the per-user KEK record.
 */
uint8_t fsapfs_test_key_encrypted_key_identifier1[ 16 ] = {
	0xfa, 0xa4, 0x13, 0xcd, 0xc9, 0xf6, 0x45, 0x43, 0xba, 0x84, 0xb8, 0x94, 0x39, 0xc4, 0x07, 0x32 };

/* Expected keyblob[3] wrapped KEK of the per-user KEK record.
 */
uint8_t fsapfs_test_key_encrypted_key_wrapped_kek1[ 40 ] = {
	0x7c, 0xb2, 0xae, 0xf5, 0x82, 0xde, 0x67, 0x50, 0x23, 0xe9, 0x77, 0xb6, 0xe6, 0xff, 0xca, 0x85,
	0x45, 0xf8, 0x08, 0x15, 0x5e, 0x2b, 0x73, 0x75, 0xf8, 0x3c, 0xcf, 0x65, 0xe9, 0xf4, 0x1b, 0x8c,
	0xe7, 0x12, 0x09, 0x9b, 0xfb, 0x67, 0x59, 0x9f };

/* Expected keyblob[5] salt of the per-user KEK record.
 */
uint8_t fsapfs_test_key_encrypted_key_salt1[ 16 ] = {
	0x51, 0x42, 0xaf, 0x0b, 0xf4, 0x34, 0xde, 0x02, 0x9f, 0x9f, 0x4f, 0x1a, 0x85, 0x38, 0x43, 0x0e };

/* Expected HMAC of the PRK KEK record.
 */
uint8_t fsapfs_test_key_encrypted_key_hmac2[ 32 ] = {
	0x5a, 0xb0, 0xa1, 0x4d, 0xbe, 0xbc, 0xdf, 0x6b, 0xea, 0x99, 0xbf, 0x48, 0xe9, 0xcd, 0xd2, 0x5e,
	0xfc, 0xf6, 0x3b, 0xed, 0xd0, 0x32, 0xfc, 0xe4, 0x9a, 0x00, 0xc5, 0x5c, 0x42, 0x7d, 0x85, 0xfd };

/* Expected keyblob[1] identifier of the PRK KEK record.
 */
uint8_t fsapfs_test_key_encrypted_key_identifier2[ 16 ] = {
	0xeb, 0xc6, 0xc0, 0x64, 0x00, 0x00, 0x11, 0xaa, 0xaa, 0x11, 0x00, 0x30, 0x65, 0x43, 0xec, 0xac };

/* Expected keyblob[3] wrapped KEK of the PRK KEK record.
 */
uint8_t fsapfs_test_key_encrypted_key_wrapped_kek2[ 40 ] = {
	0xd1, 0x92, 0x75, 0xdf, 0x33, 0x8b, 0x1b, 0x76, 0x83, 0x6c, 0x09, 0xfa, 0x12, 0x34, 0xb9, 0x35,
	0x5d, 0x4f, 0xac, 0xee, 0xe2, 0x51, 0xd7, 0xf4, 0x54, 0x92, 0xac, 0x33, 0xe1, 0xfd, 0x0d, 0xef,
	0xae, 0xfd, 0x61, 0x4d, 0xb1, 0x43, 0xba, 0x65 };

/* Expected keyblob[5] salt of the PRK KEK record.
 */
uint8_t fsapfs_test_key_encrypted_key_salt2[ 16 ] = {
	0xd8, 0x3c, 0x49, 0x3c, 0x5a, 0x10, 0x78, 0xdd, 0xc1, 0xe3, 0x6b, 0x3d, 0x4d, 0x37, 0xdf, 0xa7 };

/* Expected HMAC of the container key bag VEK entry.
 */
uint8_t fsapfs_test_key_encrypted_key_hmac3[ 32 ] = {
	0x73, 0x24, 0xfa, 0x3a, 0x90, 0xb7, 0x5a, 0xe5, 0xc5, 0x55, 0x19, 0x3b, 0xac, 0xc1, 0x77, 0x00,
	0x7c, 0x09, 0x69, 0xbd, 0x85, 0x12, 0x47, 0xcf, 0xa9, 0x48, 0x24, 0xf2, 0x0f, 0xe4, 0xbb, 0x22 };

/* Expected keyblob[1] identifier (volume identifier) of the VEK entry.
 */
uint8_t fsapfs_test_key_encrypted_key_identifier3[ 16 ] = {
	0x66, 0xeb, 0x31, 0xc4, 0x19, 0x7c, 0x43, 0xa2, 0xb8, 0x33, 0xc5, 0x20, 0x52, 0x88, 0x4e, 0x9c };

/* Expected keyblob[3] wrapped volume key of the VEK entry.
 */
uint8_t fsapfs_test_key_encrypted_key_wrapped_kek3[ 40 ] = {
	0xd7, 0xec, 0xb1, 0xc0, 0x14, 0x0b, 0x97, 0x65, 0x88, 0x89, 0xbb, 0xce, 0xe5, 0xf4, 0x1d, 0xee,
	0x20, 0xeb, 0xd8, 0x9e, 0x48, 0x96, 0x0d, 0x7d, 0x3c, 0x00, 0x28, 0xed, 0x1b, 0xe4, 0x9c, 0x44,
	0xce, 0x8a, 0x1b, 0xbf, 0x17, 0x32, 0x4e, 0x3d };

/* An all-zero salt. The VEK entry carries a 3-byte keyblob[5] that is
 * not a PBKDF2 salt, so the salt must be left untouched.
 */
uint8_t fsapfs_test_key_encrypted_key_empty_salt[ 16 ] = {
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };

/* Tests the libfsapfs_key_encrypted_key_initialize function
 * Returns 1 if successful or 0 if not
 */
int fsapfs_test_key_encrypted_key_initialize(
     void )
{
	libcerror_error_t *error                         = NULL;
	libfsapfs_key_encrypted_key_t *key_encrypted_key = NULL;
	int result                                       = 0;

#if defined( HAVE_FSAPFS_TEST_MEMORY )
	int number_of_malloc_fail_tests                  = 1;
	int number_of_memset_fail_tests                  = 1;
	int test_number                                  = 0;
#endif

	/* Test regular cases
	 */
	result = libfsapfs_key_encrypted_key_initialize(
	          &key_encrypted_key,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NOT_NULL(
	 "key_encrypted_key",
	 key_encrypted_key );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsapfs_key_encrypted_key_free(
	          &key_encrypted_key,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "key_encrypted_key",
	 key_encrypted_key );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsapfs_key_encrypted_key_initialize(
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

	key_encrypted_key = (libfsapfs_key_encrypted_key_t *) 0x12345678UL;

	result = libfsapfs_key_encrypted_key_initialize(
	          &key_encrypted_key,
	          &error );

	key_encrypted_key = NULL;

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
		/* Test libfsapfs_key_encrypted_key_initialize with malloc failing
		 */
		fsapfs_test_malloc_attempts_before_fail = test_number;

		result = libfsapfs_key_encrypted_key_initialize(
		          &key_encrypted_key,
		          &error );

		if( fsapfs_test_malloc_attempts_before_fail != -1 )
		{
			fsapfs_test_malloc_attempts_before_fail = -1;

			if( key_encrypted_key != NULL )
			{
				libfsapfs_key_encrypted_key_free(
				 &key_encrypted_key,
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
			 "key_encrypted_key",
			 key_encrypted_key );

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
		/* Test libfsapfs_key_encrypted_key_initialize with memset failing
		 */
		fsapfs_test_memset_attempts_before_fail = test_number;

		result = libfsapfs_key_encrypted_key_initialize(
		          &key_encrypted_key,
		          &error );

		if( fsapfs_test_memset_attempts_before_fail != -1 )
		{
			fsapfs_test_memset_attempts_before_fail = -1;

			if( key_encrypted_key != NULL )
			{
				libfsapfs_key_encrypted_key_free(
				 &key_encrypted_key,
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
			 "key_encrypted_key",
			 key_encrypted_key );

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
	if( key_encrypted_key != NULL )
	{
		libfsapfs_key_encrypted_key_free(
		 &key_encrypted_key,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfsapfs_key_encrypted_key_free function
 * Returns 1 if successful or 0 if not
 */
int fsapfs_test_key_encrypted_key_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libfsapfs_key_encrypted_key_free(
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

/* Tests the libfsapfs_key_encrypted_key_read_data function
 * Returns 1 if successful or 0 if not
 */
int fsapfs_test_key_encrypted_key_read_data(
     void )
{
	libcerror_error_t *error                         = NULL;
	libfsapfs_key_encrypted_key_t *key_encrypted_key = NULL;
	int result                                       = 0;

	/* Every regular case starts from a freshly initialized key encrypted
	 * key, since libfsapfs_key_encrypted_key_read_data only sets the
	 * attributes a record actually carries.
	 */

	/* Test regular case of a macOS 26 per-user KEK record, which has a
	 * 22-byte keyblob[2] metadata attribute instead of an 8-byte one. The
	 * first 4 bytes of a 22-byte metadata attribute are not the encryption
	 * method, so it is normalized to 0 (AES-256).
	 */
	result = libfsapfs_key_encrypted_key_initialize(
	          &key_encrypted_key,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NOT_NULL(
	 "key_encrypted_key",
	 key_encrypted_key );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsapfs_key_encrypted_key_read_data(
	          key_encrypted_key,
	          fsapfs_test_key_encrypted_key_data1,
	          162,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          key_encrypted_key->hmac,
	          fsapfs_test_key_encrypted_key_hmac1,
	          32 );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = memory_compare(
	          key_encrypted_key->identifier,
	          fsapfs_test_key_encrypted_key_identifier1,
	          16 );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = memory_compare(
	          key_encrypted_key->wrapped_kek,
	          fsapfs_test_key_encrypted_key_wrapped_kek1,
	          40 );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = memory_compare(
	          key_encrypted_key->salt,
	          fsapfs_test_key_encrypted_key_salt1,
	          16 );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FSAPFS_TEST_ASSERT_EQUAL_UINT64(
	 "key_encrypted_key->number_of_iterations",
	 key_encrypted_key->number_of_iterations,
	 (uint64_t) 559440 );

	FSAPFS_TEST_ASSERT_EQUAL_UINT32(
	 "key_encrypted_key->flags",
	 key_encrypted_key->flags,
	 (uint32_t) 0 );

	result = libfsapfs_key_encrypted_key_free(
	          &key_encrypted_key,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "key_encrypted_key",
	 key_encrypted_key );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular case of the personal recovery key KEK record of the same
	 * container. A second, independent 22-byte metadata record.
	 */
	result = libfsapfs_key_encrypted_key_initialize(
	          &key_encrypted_key,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NOT_NULL(
	 "key_encrypted_key",
	 key_encrypted_key );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsapfs_key_encrypted_key_read_data(
	          key_encrypted_key,
	          fsapfs_test_key_encrypted_key_data2,
	          162,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          key_encrypted_key->hmac,
	          fsapfs_test_key_encrypted_key_hmac2,
	          32 );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = memory_compare(
	          key_encrypted_key->identifier,
	          fsapfs_test_key_encrypted_key_identifier2,
	          16 );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = memory_compare(
	          key_encrypted_key->wrapped_kek,
	          fsapfs_test_key_encrypted_key_wrapped_kek2,
	          40 );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = memory_compare(
	          key_encrypted_key->salt,
	          fsapfs_test_key_encrypted_key_salt2,
	          16 );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FSAPFS_TEST_ASSERT_EQUAL_UINT64(
	 "key_encrypted_key->number_of_iterations",
	 key_encrypted_key->number_of_iterations,
	 (uint64_t) 682789 );

	FSAPFS_TEST_ASSERT_EQUAL_UINT32(
	 "key_encrypted_key->flags",
	 key_encrypted_key->flags,
	 (uint32_t) 0 );

	result = libfsapfs_key_encrypted_key_free(
	          &key_encrypted_key,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "key_encrypted_key",
	 key_encrypted_key );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular case of a macOS 26 container key bag VEK entry. It uses
	 * 2-byte long-form DER lengths on the outer SEQUENCE and the keyblob, a
	 * 1-byte long-form DER length on keyblob[8], and it carries a 16-byte
	 * keyblob[4] and a 3-byte keyblob[5] that are neither an iteration count
	 * nor a PBKDF2 salt, so the number of iterations and the salt must be
	 * left at their initial value.
	 */
	result = libfsapfs_key_encrypted_key_initialize(
	          &key_encrypted_key,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NOT_NULL(
	 "key_encrypted_key",
	 key_encrypted_key );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsapfs_key_encrypted_key_read_data(
	          key_encrypted_key,
	          fsapfs_test_key_encrypted_key_data3,
	          388,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          key_encrypted_key->hmac,
	          fsapfs_test_key_encrypted_key_hmac3,
	          32 );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = memory_compare(
	          key_encrypted_key->identifier,
	          fsapfs_test_key_encrypted_key_identifier3,
	          16 );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = memory_compare(
	          key_encrypted_key->wrapped_kek,
	          fsapfs_test_key_encrypted_key_wrapped_kek3,
	          40 );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = memory_compare(
	          key_encrypted_key->salt,
	          fsapfs_test_key_encrypted_key_empty_salt,
	          16 );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FSAPFS_TEST_ASSERT_EQUAL_UINT64(
	 "key_encrypted_key->number_of_iterations",
	 key_encrypted_key->number_of_iterations,
	 (uint64_t) 0 );

	FSAPFS_TEST_ASSERT_EQUAL_UINT32(
	 "key_encrypted_key->flags",
	 key_encrypted_key->flags,
	 (uint32_t) 0 );

	result = libfsapfs_key_encrypted_key_free(
	          &key_encrypted_key,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "key_encrypted_key",
	 key_encrypted_key );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular case of a KEK record with the pre-macOS 26 8-byte
	 * keyblob[2] metadata attribute, where the first 4 bytes are the
	 * encryption method.
	 */
	result = libfsapfs_key_encrypted_key_initialize(
	          &key_encrypted_key,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NOT_NULL(
	 "key_encrypted_key",
	 key_encrypted_key );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsapfs_key_encrypted_key_read_data(
	          key_encrypted_key,
	          fsapfs_test_key_encrypted_key_data4,
	          148,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          key_encrypted_key->hmac,
	          fsapfs_test_key_encrypted_key_hmac1,
	          32 );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = memory_compare(
	          key_encrypted_key->identifier,
	          fsapfs_test_key_encrypted_key_identifier1,
	          16 );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = memory_compare(
	          key_encrypted_key->wrapped_kek,
	          fsapfs_test_key_encrypted_key_wrapped_kek1,
	          40 );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = memory_compare(
	          key_encrypted_key->salt,
	          fsapfs_test_key_encrypted_key_salt1,
	          16 );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FSAPFS_TEST_ASSERT_EQUAL_UINT64(
	 "key_encrypted_key->number_of_iterations",
	 key_encrypted_key->number_of_iterations,
	 (uint64_t) 559440 );

	FSAPFS_TEST_ASSERT_EQUAL_UINT32(
	 "key_encrypted_key->flags",
	 key_encrypted_key->flags,
	 (uint32_t) 2 );

	result = libfsapfs_key_encrypted_key_free(
	          &key_encrypted_key,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "key_encrypted_key",
	 key_encrypted_key );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular case of a KEK record with 1-byte long-form (0x81) DER
	 * lengths on the object and on the keyblob attribute.
	 */
	result = libfsapfs_key_encrypted_key_initialize(
	          &key_encrypted_key,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NOT_NULL(
	 "key_encrypted_key",
	 key_encrypted_key );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsapfs_key_encrypted_key_read_data(
	          key_encrypted_key,
	          fsapfs_test_key_encrypted_key_data5,
	          181,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          key_encrypted_key->hmac,
	          fsapfs_test_key_encrypted_key_hmac1,
	          32 );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = memory_compare(
	          key_encrypted_key->identifier,
	          fsapfs_test_key_encrypted_key_identifier1,
	          16 );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = memory_compare(
	          key_encrypted_key->wrapped_kek,
	          fsapfs_test_key_encrypted_key_wrapped_kek1,
	          40 );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = memory_compare(
	          key_encrypted_key->salt,
	          fsapfs_test_key_encrypted_key_salt1,
	          16 );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FSAPFS_TEST_ASSERT_EQUAL_UINT64(
	 "key_encrypted_key->number_of_iterations",
	 key_encrypted_key->number_of_iterations,
	 (uint64_t) 559440 );

	FSAPFS_TEST_ASSERT_EQUAL_UINT32(
	 "key_encrypted_key->flags",
	 key_encrypted_key->flags,
	 (uint32_t) 0 );

	result = libfsapfs_key_encrypted_key_free(
	          &key_encrypted_key,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "key_encrypted_key",
	 key_encrypted_key );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular case of a KEK record with 2-byte long-form (0x82) DER
	 * lengths on the object and on the keyblob attribute, and 1-byte and
	 * 2-byte long-form DER lengths on keyblob attributes. The recognized
	 * keyblob[4] and keyblob[5] follow both long-form attributes, so they
	 * are only set if parsing continued past them.
	 */
	result = libfsapfs_key_encrypted_key_initialize(
	          &key_encrypted_key,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NOT_NULL(
	 "key_encrypted_key",
	 key_encrypted_key );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsapfs_key_encrypted_key_read_data(
	          key_encrypted_key,
	          fsapfs_test_key_encrypted_key_data6,
	          600,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          key_encrypted_key->hmac,
	          fsapfs_test_key_encrypted_key_hmac1,
	          32 );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = memory_compare(
	          key_encrypted_key->identifier,
	          fsapfs_test_key_encrypted_key_identifier1,
	          16 );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = memory_compare(
	          key_encrypted_key->wrapped_kek,
	          fsapfs_test_key_encrypted_key_wrapped_kek1,
	          40 );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = memory_compare(
	          key_encrypted_key->salt,
	          fsapfs_test_key_encrypted_key_salt1,
	          16 );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FSAPFS_TEST_ASSERT_EQUAL_UINT64(
	 "key_encrypted_key->number_of_iterations",
	 key_encrypted_key->number_of_iterations,
	 (uint64_t) 559440 );

	FSAPFS_TEST_ASSERT_EQUAL_UINT32(
	 "key_encrypted_key->flags",
	 key_encrypted_key->flags,
	 (uint32_t) 0 );

	result = libfsapfs_key_encrypted_key_free(
	          &key_encrypted_key,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "key_encrypted_key",
	 key_encrypted_key );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular case of a KEK record followed by trailing data that
	 * itself looks like a wrapped KEK packed object attribute. The
	 * attributes are bound by the object value data, so the trailing
	 * wrapped KEK packed object must not replace the one in the record.
	 */
	result = libfsapfs_key_encrypted_key_initialize(
	          &key_encrypted_key,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NOT_NULL(
	 "key_encrypted_key",
	 key_encrypted_key );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsapfs_key_encrypted_key_read_data(
	          key_encrypted_key,
	          fsapfs_test_key_encrypted_key_data7,
	          223,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          key_encrypted_key->hmac,
	          fsapfs_test_key_encrypted_key_hmac1,
	          32 );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = memory_compare(
	          key_encrypted_key->identifier,
	          fsapfs_test_key_encrypted_key_identifier1,
	          16 );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = memory_compare(
	          key_encrypted_key->wrapped_kek,
	          fsapfs_test_key_encrypted_key_wrapped_kek1,
	          40 );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = memory_compare(
	          key_encrypted_key->salt,
	          fsapfs_test_key_encrypted_key_salt1,
	          16 );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FSAPFS_TEST_ASSERT_EQUAL_UINT64(
	 "key_encrypted_key->number_of_iterations",
	 key_encrypted_key->number_of_iterations,
	 (uint64_t) 559440 );

	FSAPFS_TEST_ASSERT_EQUAL_UINT32(
	 "key_encrypted_key->flags",
	 key_encrypted_key->flags,
	 (uint32_t) 2 );

	result = libfsapfs_key_encrypted_key_free(
	          &key_encrypted_key,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "key_encrypted_key",
	 key_encrypted_key );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsapfs_key_encrypted_key_initialize(
	          &key_encrypted_key,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NOT_NULL(
	 "key_encrypted_key",
	 key_encrypted_key );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsapfs_key_encrypted_key_read_data(
	          NULL,
	          fsapfs_test_key_encrypted_key_data1,
	          162,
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

	result = libfsapfs_key_encrypted_key_read_data(
	          key_encrypted_key,
	          NULL,
	          162,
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

	result = libfsapfs_key_encrypted_key_read_data(
	          key_encrypted_key,
	          fsapfs_test_key_encrypted_key_data1,
	          1,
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

	result = libfsapfs_key_encrypted_key_read_data(
	          key_encrypted_key,
	          fsapfs_test_key_encrypted_key_data1,
	          (size_t) SSIZE_MAX + 1,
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

	/* Test error case of a record truncated inside the object value data
	 */
	result = libfsapfs_key_encrypted_key_read_data(
	          key_encrypted_key,
	          fsapfs_test_key_encrypted_key_data1,
	          32,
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

	/* Test error case of an unsupported keyblob[2] metadata attribute value
	 * data size, which is neither 8 nor 22.
	 */
	result = libfsapfs_key_encrypted_key_read_data(
	          key_encrypted_key,
	          fsapfs_test_key_encrypted_key_error_data1,
	          152,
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

	/* Test error case of an 8-byte keyblob[2] metadata attribute combined
	 * with a 15-byte keyblob[5]. Only the 22-byte metadata attribute
	 * allows keyblob[5] to be something other than a PBKDF2 salt, so a
	 * corrupt legacy record must still be reported as unsupported.
	 */
	result = libfsapfs_key_encrypted_key_read_data(
	          key_encrypted_key,
	          fsapfs_test_key_encrypted_key_error_data2,
	          147,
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

	/* Test error case of an 8-byte keyblob[2] metadata attribute combined
	 * with a 16-byte keyblob[4]. Rejected for the same reason.
	 */
	result = libfsapfs_key_encrypted_key_read_data(
	          key_encrypted_key,
	          fsapfs_test_key_encrypted_key_error_data3,
	          161,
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

	/* Test error case of an empty keyblob[4] number of iterations.
	 */
	result = libfsapfs_key_encrypted_key_read_data(
	          key_encrypted_key,
	          fsapfs_test_key_encrypted_key_error_data4,
	          159,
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

	/* Test error case of a record truncated before the object 0x81
	 * long-form length byte.
	 */
	result = libfsapfs_key_encrypted_key_read_data(
	          key_encrypted_key,
	          fsapfs_test_key_encrypted_key_error_data5,
	          2,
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

	/* Test error case of a record truncated inside the object 0x82
	 * long-form length bytes.
	 */
	result = libfsapfs_key_encrypted_key_read_data(
	          key_encrypted_key,
	          fsapfs_test_key_encrypted_key_error_data6,
	          3,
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

	/* Test error case of a record truncated before an attribute length byte.
	 */
	result = libfsapfs_key_encrypted_key_read_data(
	          key_encrypted_key,
	          fsapfs_test_key_encrypted_key_error_data7,
	          3,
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

	/* Test error case of a record truncated before an attribute 0x81
	 * long-form length byte.
	 */
	result = libfsapfs_key_encrypted_key_read_data(
	          key_encrypted_key,
	          fsapfs_test_key_encrypted_key_error_data8,
	          4,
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

	/* Test error case of a record truncated inside the attribute 0x82
	 * long-form length bytes.
	 */
	result = libfsapfs_key_encrypted_key_read_data(
	          key_encrypted_key,
	          fsapfs_test_key_encrypted_key_error_data9,
	          5,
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

	/* Test error case of attribute value data running past the object value
	 * data.
	 */
	result = libfsapfs_key_encrypted_key_read_data(
	          key_encrypted_key,
	          fsapfs_test_key_encrypted_key_error_data10,
	          6,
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

	/* Test error case of a record truncated before a wrapped KEK packed
	 * object attribute length byte.
	 */
	result = libfsapfs_key_encrypted_key_read_data(
	          key_encrypted_key,
	          fsapfs_test_key_encrypted_key_error_data11,
	          8,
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

	/* Test error case of a record truncated before a wrapped KEK packed
	 * object attribute 0x81 long-form length byte.
	 */
	result = libfsapfs_key_encrypted_key_read_data(
	          key_encrypted_key,
	          fsapfs_test_key_encrypted_key_error_data12,
	          9,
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

	/* Test error case of a record truncated before the wrapped KEK packed
	 * object attribute 0x82 long-form length bytes.
	 */
	result = libfsapfs_key_encrypted_key_read_data(
	          key_encrypted_key,
	          fsapfs_test_key_encrypted_key_error_data13,
	          9,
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

	/* Test error case of wrapped KEK packed object attribute value data
	 * running past the wrapped KEK packed object.
	 */
	result = libfsapfs_key_encrypted_key_read_data(
	          key_encrypted_key,
	          fsapfs_test_key_encrypted_key_error_data14,
	          10,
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
	result = libfsapfs_key_encrypted_key_free(
	          &key_encrypted_key,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "key_encrypted_key",
	 key_encrypted_key );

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
	if( key_encrypted_key != NULL )
	{
		libfsapfs_key_encrypted_key_free(
		 &key_encrypted_key,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfsapfs_key_encrypted_key_unlock_with_key function
 * Returns 1 if successful or 0 if not
 */
int fsapfs_test_key_encrypted_key_unlock_with_key(
     void )
{
	uint8_t expected_unlocked_128[ 32 ] = {
		0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17, 0x18, 0x19, 0x1a, 0x1b, 0x1c, 0x1d, 0x1e, 0x1f,
		0x17, 0x13, 0xf0, 0x4b, 0xc3, 0x60, 0x86, 0x61, 0xc3, 0x31, 0x7d, 0xae, 0xd1, 0x90, 0xc0, 0x91 };
	uint8_t expected_unlocked_256[ 32 ] = {
		0x20, 0x21, 0x22, 0x23, 0x24, 0x25, 0x26, 0x27, 0x28, 0x29, 0x2a, 0x2b, 0x2c, 0x2d, 0x2e, 0x2f,
		0x30, 0x31, 0x32, 0x33, 0x34, 0x35, 0x36, 0x37, 0x38, 0x39, 0x3a, 0x3b, 0x3c, 0x3d, 0x3e, 0x3f };
	uint8_t identifier[ 16 ]            = {
		0xa0, 0xa1, 0xa2, 0xa3, 0xa4, 0xa5, 0xa6, 0xa7, 0xa8, 0xa9, 0xaa, 0xab, 0xac, 0xad, 0xae, 0xaf };
	uint8_t key[ 32 ]                   = {
		0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0a, 0x0b, 0x0c, 0x0d, 0x0e, 0x0f,
		0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17, 0x18, 0x19, 0x1a, 0x1b, 0x1c, 0x1d, 0x1e, 0x1f };
	uint8_t wrong_key[ 32 ]             = {
		0xff, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0a, 0x0b, 0x0c, 0x0d, 0x0e, 0x0f,
		0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17, 0x18, 0x19, 0x1a, 0x1b, 0x1c, 0x1d, 0x1e, 0x1f };
	uint8_t wrapped_key_128[ 24 ]       = {
		0xfb, 0x8c, 0xbd, 0x94, 0x0c, 0xd8, 0x08, 0x57, 0x28, 0x5e, 0xd5, 0x44, 0xd5, 0x51, 0x14, 0x1a,
		0xd7, 0xd5, 0x6f, 0xdc, 0x5f, 0x9a, 0x01, 0x70 };
	uint8_t wrapped_key_256[ 40 ]       = {
		0x04, 0xf8, 0xa3, 0xc3, 0xc3, 0x02, 0xd3, 0xb0, 0xb7, 0xe9, 0x4b, 0x14, 0xdc, 0xf8, 0x5a, 0xd1,
		0xda, 0x69, 0xcd, 0x74, 0x05, 0x6e, 0xd7, 0x90, 0x7d, 0x3c, 0xb4, 0x9f, 0xb2, 0x77, 0x99, 0xa4,
		0x10, 0x4d, 0xb0, 0x58, 0xf2, 0x90, 0x1a, 0xdb };
	uint8_t unlocked_key[ 32 ];

	libcerror_error_t *error                         = NULL;
	libfsapfs_key_encrypted_key_t *key_encrypted_key = NULL;
	void *memcpy_result                              = NULL;
	int result                                       = 0;

	/* Initialize test
	 */
	result = libfsapfs_key_encrypted_key_initialize(
	          &key_encrypted_key,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NOT_NULL(
	 "key_encrypted_key",
	 key_encrypted_key );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases (flags == 0, AES-256)
	 */
	key_encrypted_key->flags = 0;

	memcpy_result = memory_copy(
	                 key_encrypted_key->wrapped_kek,
	                 wrapped_key_256,
	                 40 );

	FSAPFS_TEST_ASSERT_IS_NOT_NULL(
	 "memcpy_result",
	 memcpy_result );

	result = libfsapfs_key_encrypted_key_unlock_with_key(
	          key_encrypted_key,
	          key,
	          256,
	          unlocked_key,
	          256,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          unlocked_key,
	          expected_unlocked_256,
	          32 );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test wrong key returns 0
	 */
	result = libfsapfs_key_encrypted_key_unlock_with_key(
	          key_encrypted_key,
	          wrong_key,
	          256,
	          unlocked_key,
	          256,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases (flags == 2, AES-128 + SHA-256 tweak)
	 */
	key_encrypted_key->flags = 2;

	memcpy_result = memory_copy(
	                 key_encrypted_key->identifier,
	                 identifier,
	                 16 );

	FSAPFS_TEST_ASSERT_IS_NOT_NULL(
	 "memcpy_result",
	 memcpy_result );

	memcpy_result = memory_copy(
	                 key_encrypted_key->wrapped_kek,
	                 wrapped_key_128,
	                 24 );

	FSAPFS_TEST_ASSERT_IS_NOT_NULL(
	 "memcpy_result",
	 memcpy_result );

	result = libfsapfs_key_encrypted_key_unlock_with_key(
	          key_encrypted_key,
	          key,
	          256,
	          unlocked_key,
	          256,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          unlocked_key,
	          expected_unlocked_128,
	          32 );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test error cases
	 */
	result = libfsapfs_key_encrypted_key_unlock_with_key(
	          NULL,
	          key,
	          256,
	          unlocked_key,
	          256,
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

	key_encrypted_key->flags = 99;

	result = libfsapfs_key_encrypted_key_unlock_with_key(
	          key_encrypted_key,
	          key,
	          256,
	          unlocked_key,
	          256,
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

	key_encrypted_key->flags = 0;

	result = libfsapfs_key_encrypted_key_unlock_with_key(
	          key_encrypted_key,
	          NULL,
	          256,
	          unlocked_key,
	          256,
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

	result = libfsapfs_key_encrypted_key_unlock_with_key(
	          key_encrypted_key,
	          key,
	          128,
	          unlocked_key,
	          256,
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

	result = libfsapfs_key_encrypted_key_unlock_with_key(
	          key_encrypted_key,
	          key,
	          256,
	          NULL,
	          256,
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

	result = libfsapfs_key_encrypted_key_unlock_with_key(
	          key_encrypted_key,
	          key,
	          256,
	          unlocked_key,
	          128,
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
	result = libfsapfs_key_encrypted_key_free(
	          &key_encrypted_key,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "key_encrypted_key",
	 key_encrypted_key );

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
	if( key_encrypted_key != NULL )
	{
		libfsapfs_key_encrypted_key_free(
		 &key_encrypted_key,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfsapfs_key_encrypted_key_unlock_with_password function
 * Returns 1 if successful or 0 if not
 */
int fsapfs_test_key_encrypted_key_unlock_with_password(
     void )
{
	uint8_t expected_unlocked_128[ 16 ] = {
		0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17, 0x18, 0x19, 0x1a, 0x1b, 0x1c, 0x1d, 0x1e, 0x1f };
	uint8_t expected_unlocked_256[ 32 ] = {
		0x20, 0x21, 0x22, 0x23, 0x24, 0x25, 0x26, 0x27, 0x28, 0x29, 0x2a, 0x2b, 0x2c, 0x2d, 0x2e, 0x2f,
		0x30, 0x31, 0x32, 0x33, 0x34, 0x35, 0x36, 0x37, 0x38, 0x39, 0x3a, 0x3b, 0x3c, 0x3d, 0x3e, 0x3f };
	uint8_t salt[ 16 ]                  = {
		0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0a, 0x0b, 0x0c, 0x0d, 0x0e, 0x0f, 0x10 };
	uint8_t wrapped_pw_128[ 24 ]        = {
		0x33, 0x5b, 0x03, 0xa8, 0x62, 0x86, 0x1b, 0xc6, 0xd8, 0xd4, 0xbc, 0xcc, 0xc1, 0x58, 0xfe, 0xff,
		0x3c, 0x73, 0x30, 0x0c, 0xf5, 0xda, 0x73, 0xf2 };
	uint8_t wrapped_pw_256[ 40 ]        = {
		0x55, 0x5c, 0x9a, 0x67, 0x1e, 0x21, 0x34, 0x9b, 0x60, 0xce, 0x54, 0xac, 0x35, 0xd1, 0x4b, 0xdf,
		0x68, 0x69, 0xee, 0x52, 0xb8, 0xe0, 0x41, 0x9b, 0x05, 0x98, 0x86, 0x6c, 0x45, 0xed, 0xa2, 0x4e,
		0x87, 0x0e, 0x9d, 0x38, 0x8b, 0xec, 0x33, 0xe5 };
	uint8_t unlocked_key[ 32 ];

	libcerror_error_t *error                         = NULL;
	libfsapfs_key_encrypted_key_t *key_encrypted_key = NULL;
	void *memcpy_result                              = NULL;
	int result                                       = 0;

	/* Initialize test
	 */
	result = libfsapfs_key_encrypted_key_initialize(
	          &key_encrypted_key,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NOT_NULL(
	 "key_encrypted_key",
	 key_encrypted_key );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	key_encrypted_key->number_of_iterations = 1;

	memcpy_result = memory_copy(
	                 key_encrypted_key->salt,
	                 salt,
	                 16 );

	FSAPFS_TEST_ASSERT_IS_NOT_NULL(
	 "memcpy_result",
	 memcpy_result );

	/* Test regular cases (flags == 0, AES-256)
	 */
	key_encrypted_key->flags = 0;

	memcpy_result = memory_copy(
	                 key_encrypted_key->wrapped_kek,
	                 wrapped_pw_256,
	                 40 );

	FSAPFS_TEST_ASSERT_IS_NOT_NULL(
	 "memcpy_result",
	 memcpy_result );

	result = libfsapfs_key_encrypted_key_unlock_with_password(
	          key_encrypted_key,
	          (uint8_t *) "password",
	          8,
	          unlocked_key,
	          256,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          unlocked_key,
	          expected_unlocked_256,
	          32 );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test wrong password returns 0
	 */
	result = libfsapfs_key_encrypted_key_unlock_with_password(
	          key_encrypted_key,
	          (uint8_t *) "wrong",
	          5,
	          unlocked_key,
	          256,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases (flags == 2, AES-128)
	 */
	key_encrypted_key->flags = 2;

	memcpy_result = memory_copy(
	                 key_encrypted_key->wrapped_kek,
	                 wrapped_pw_128,
	                 24 );

	FSAPFS_TEST_ASSERT_IS_NOT_NULL(
	 "memcpy_result",
	 memcpy_result );

	result = libfsapfs_key_encrypted_key_unlock_with_password(
	          key_encrypted_key,
	          (uint8_t *) "password",
	          8,
	          unlocked_key,
	          256,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          unlocked_key,
	          expected_unlocked_128,
	          16 );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test error cases
	 */
	result = libfsapfs_key_encrypted_key_unlock_with_password(
	          NULL,
	          (uint8_t *) "password",
	          8,
	          unlocked_key,
	          256,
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

	key_encrypted_key->flags = 99;

	result = libfsapfs_key_encrypted_key_unlock_with_password(
	          key_encrypted_key,
	          (uint8_t *) "password",
	          8,
	          unlocked_key,
	          256,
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

	key_encrypted_key->flags = 0;

	result = libfsapfs_key_encrypted_key_unlock_with_password(
	          key_encrypted_key,
	          (uint8_t *) "password",
	          8,
	          NULL,
	          256,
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

	result = libfsapfs_key_encrypted_key_unlock_with_password(
	          key_encrypted_key,
	          (uint8_t *) "password",
	          8,
	          unlocked_key,
	          128,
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

	result = libfsapfs_key_encrypted_key_unlock_with_password(
	          key_encrypted_key,
	          NULL,
	          8,
	          unlocked_key,
	          256,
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
	result = libfsapfs_key_encrypted_key_free(
	          &key_encrypted_key,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "key_encrypted_key",
	 key_encrypted_key );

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
	if( key_encrypted_key != NULL )
	{
		libfsapfs_key_encrypted_key_free(
		 &key_encrypted_key,
		 NULL );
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
	 "libfsapfs_key_encrypted_key_initialize",
	 fsapfs_test_key_encrypted_key_initialize );

	FSAPFS_TEST_RUN(
	 "libfsapfs_key_encrypted_key_free",
	 fsapfs_test_key_encrypted_key_free );

	FSAPFS_TEST_RUN(
	 "libfsapfs_key_encrypted_key_read_data",
	 fsapfs_test_key_encrypted_key_read_data );

	FSAPFS_TEST_RUN(
	 "libfsapfs_key_encrypted_key_unlock_with_key",
	 fsapfs_test_key_encrypted_key_unlock_with_key );

	FSAPFS_TEST_RUN(
	 "libfsapfs_key_encrypted_key_unlock_with_password",
	 fsapfs_test_key_encrypted_key_unlock_with_password );

#endif /* defined( __GNUC__ ) && !defined( LIBFSAPFS_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBFSAPFS_DLL_IMPORT )

on_error:
	return( EXIT_FAILURE );

#endif
}

