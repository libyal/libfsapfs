/*
 * Library name_hash functions test program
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
#include "fsapfs_test_unused.h"

#include "../libfsapfs/libfsapfs_name_hash.h"

#if defined( __GNUC__ ) && !defined( LIBFSAPFS_DLL_IMPORT )

/* Tests the libfsapfs_name_hash_calculate_from_utf8_string function
 * Returns 1 if successful or 0 if not
 */
int fsapfs_test_name_hash_calculate_from_utf8_string(
     void )
{
	uint8_t invalid_utf8_string[ 1 ]   = { 0xff };
	uint8_t nfc_utf8_string[ 5 ]       = { 'T', 0xc3, 0xa9, 'S', 't' };
	uint8_t nfd_utf8_string[ 6 ]       = { 'T', 'e', 0xcc, 0x81, 'S', 't' };
	uint8_t special_utf8_string[ 106 ] = {
		0xc3, 0x9f, 0xc4, 0xb0, 0xc5, 0x89, 0xd6, 0x87, 0xe1, 0xba, 0x9a, 0xe1, 0xbe, 0x80, 0xe1, 0xbe,
		0xb2, 0xe1, 0xbe, 0xb3, 0xe1, 0xbe, 0xb4, 0xe1, 0xbe, 0xb6, 0xe1, 0xbe, 0xb7, 0xe1, 0xbe, 0xbc,
		0xe1, 0xbf, 0x82, 0xe1, 0xbf, 0x83, 0xe1, 0xbf, 0x84, 0xe1, 0xbf, 0x86, 0xe1, 0xbf, 0x87, 0xe1,
		0xbf, 0x8c, 0xe1, 0xbf, 0xb2, 0xe1, 0xbf, 0xb3, 0xe1, 0xbf, 0xb4, 0xe1, 0xbf, 0xb6, 0xe1, 0xbf,
		0xb7, 0xe1, 0xbf, 0xbc, 0xef, 0xac, 0x80, 0xef, 0xac, 0x81, 0xef, 0xac, 0x82, 0xef, 0xac, 0x83,
		0xef, 0xac, 0x84, 0xef, 0xac, 0x85, 0xef, 0xac, 0x86, 0xef, 0xac, 0x93, 0xef, 0xac, 0x94, 0xef,
		0xac, 0x95, 0xef, 0xac, 0x96, 0xef, 0xac, 0x97, 0x41, 0x00 };
	uint8_t utf8_string[ 4 ]           = { 'T', 'e', 'S', 't' };
	libcerror_error_t *error           = NULL;
	uint32_t lowercase_name_hash       = 0;
	uint32_t name_hash                 = 0;
	int result                         = 0;

	/* Test regular cases
	 */
	name_hash = 0;

	result = libfsapfs_name_hash_calculate_from_utf8_string(
	          &name_hash,
	          utf8_string,
	          4,
	          0,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_EQUAL_UINT32(
	 "name_hash",
	 name_hash,
	 (uint32_t) 0x0000996aUL );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	name_hash = 0;

	result = libfsapfs_name_hash_calculate_from_utf8_string(
	          &name_hash,
	          nfc_utf8_string,
	          5,
	          0,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_EQUAL_UINT32(
	 "name_hash",
	 name_hash,
	 (uint32_t) 0x00190453UL );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	name_hash = 0;

	result = libfsapfs_name_hash_calculate_from_utf8_string(
	          &name_hash,
	          nfd_utf8_string,
	          6,
	          0,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_EQUAL_UINT32(
	 "name_hash",
	 name_hash,
	 (uint32_t) 0x00190453UL );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases (case folding)
	 */
	name_hash = 0;

	result = libfsapfs_name_hash_calculate_from_utf8_string(
	          &name_hash,
	          utf8_string,
	          4,
	          1,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	lowercase_name_hash = 0;

	result = libfsapfs_name_hash_calculate_from_utf8_string(
	          &lowercase_name_hash,
	          (uint8_t *) "test",
	          4,
	          0,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_EQUAL_UINT32(
	 "name_hash",
	 name_hash,
	 lowercase_name_hash );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	name_hash = 0;

	result = libfsapfs_name_hash_calculate_from_utf8_string(
	          &name_hash,
	          special_utf8_string,
	          106,
	          1,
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
	name_hash = 0;

	result = libfsapfs_name_hash_calculate_from_utf8_string(
	          &name_hash,
	          invalid_utf8_string,
	          1,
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

	result = libfsapfs_name_hash_calculate_from_utf8_string(
	          NULL,
	          utf8_string,
	          4,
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

	result = libfsapfs_name_hash_calculate_from_utf8_string(
	          &name_hash,
	          NULL,
	          4,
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

	result = libfsapfs_name_hash_calculate_from_utf8_string(
	          &name_hash,
	          utf8_string,
	          (size_t) SSIZE_MAX + 1,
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libfsapfs_name_hash_calculate_from_utf16_string function
 * Returns 1 if successful or 0 if not
 */
int fsapfs_test_name_hash_calculate_from_utf16_string(
     void )
{
	uint16_t invalid_utf16_string[ 1 ]   = { 0xd800 };
	uint16_t nfc_utf16_string[ 4 ]       = { 'T', 0x00e9, 'S', 't' };
	uint16_t nfd_utf16_string[ 5 ]       = { 'T', 'e', 0x0301, 'S', 't' };
	uint16_t special_utf16_string[ 38 ]  = {
		0x00df, 0x0130, 0x0149, 0x0587, 0x1e9a, 0x1f80, 0x1fb2, 0x1fb3,
		0x1fb4, 0x1fb6, 0x1fb7, 0x1fbc, 0x1fc2, 0x1fc3, 0x1fc4, 0x1fc6,
		0x1fc7, 0x1fcc, 0x1ff2, 0x1ff3, 0x1ff4, 0x1ff6, 0x1ff7, 0x1ffc,
		0xfb00, 0xfb01, 0xfb02, 0xfb03, 0xfb04, 0xfb05, 0xfb06, 0xfb13,
		0xfb14, 0xfb15, 0xfb16, 0xfb17, 0x0041, 0x0000 };
	uint16_t utf16_lowercase_string[ 4 ] = { 't', 'e', 's', 't' };
	uint16_t utf16_string[ 4 ]           = { 'T', 'e', 'S', 't' };
	libcerror_error_t *error             = NULL;
	uint32_t lowercase_name_hash         = 0;
	uint32_t name_hash                   = 0;
	int result                           = 0;

	/* Test regular cases
	 */
	name_hash = 0;

	result = libfsapfs_name_hash_calculate_from_utf16_string(
	          &name_hash,
	          utf16_string,
	          4,
	          0,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_EQUAL_UINT32(
	 "name_hash",
	 name_hash,
	 (uint32_t) 0x0000996aUL );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	name_hash = 0;

	result = libfsapfs_name_hash_calculate_from_utf16_string(
	          &name_hash,
	          nfc_utf16_string,
	          4,
	          0,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_EQUAL_UINT32(
	 "name_hash",
	 name_hash,
	 (uint32_t) 0x00190453UL );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	name_hash = 0;

	result = libfsapfs_name_hash_calculate_from_utf16_string(
	          &name_hash,
	          nfd_utf16_string,
	          5,
	          0,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_EQUAL_UINT32(
	 "name_hash",
	 name_hash,
	 (uint32_t) 0x00190453UL );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases (case folding)
	 */
	name_hash = 0;

	result = libfsapfs_name_hash_calculate_from_utf16_string(
	          &name_hash,
	          utf16_string,
	          4,
	          1,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	lowercase_name_hash = 0;

	result = libfsapfs_name_hash_calculate_from_utf16_string(
	          &lowercase_name_hash,
	          utf16_lowercase_string,
	          4,
	          0,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_EQUAL_UINT32(
	 "name_hash",
	 name_hash,
	 lowercase_name_hash );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	name_hash = 0;

	result = libfsapfs_name_hash_calculate_from_utf16_string(
	          &name_hash,
	          special_utf16_string,
	          38,
	          1,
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
	name_hash = 0;

	result = libfsapfs_name_hash_calculate_from_utf16_string(
	          &name_hash,
	          invalid_utf16_string,
	          1,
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

	result = libfsapfs_name_hash_calculate_from_utf16_string(
	          NULL,
	          utf16_string,
	          4,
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

	result = libfsapfs_name_hash_calculate_from_utf16_string(
	          &name_hash,
	          NULL,
	          4,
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

	result = libfsapfs_name_hash_calculate_from_utf16_string(
	          &name_hash,
	          utf16_string,
	          (size_t) SSIZE_MAX + 1,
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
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
	 "libfsapfs_name_hash_calculate_from_utf8_string",
	 fsapfs_test_name_hash_calculate_from_utf8_string );

	FSAPFS_TEST_RUN(
	 "libfsapfs_name_hash_calculate_from_utf16_string",
	 fsapfs_test_name_hash_calculate_from_utf16_string );

#endif /* defined( __GNUC__ ) && !defined( LIBFSAPFS_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBFSAPFS_DLL_IMPORT )

on_error:
	return( EXIT_FAILURE );

#endif /* defined( __GNUC__ ) && !defined( LIBFSAPFS_DLL_IMPORT ) */
}

