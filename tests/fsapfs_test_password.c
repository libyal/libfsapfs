/*
 * Library password functions test program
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

#include "../libfsapfs/libfsapfs_password.h"

/* PBKDF2-HMAC-SHA256 test vectors
 * password: "password"
 * salt: "salt"
 * https://tools.ietf.org/html/draft-jonsson-derbyshire-hmac-sha256-01
 */
uint8_t fsapfs_test_password_1_iteration_derived_key[ 32 ] = {
	0x12, 0x0f, 0xb6, 0xcf, 0xfc, 0xf8, 0xb3, 0x2c,
	0x43, 0xe7, 0x22, 0x52, 0x56, 0xc4, 0xf8, 0x37,
	0xa8, 0x65, 0x48, 0xc9, 0x2c, 0xcc, 0x35, 0x48,
	0x08, 0x05, 0x98, 0x7c, 0xb7, 0x0b, 0xe1, 0x7b };

uint8_t fsapfs_test_password_4096_iterations_derived_key[ 32 ] = {
	0xc5, 0xe4, 0x78, 0xd5, 0x92, 0x88, 0xc8, 0x41,
	0xaa, 0x53, 0x0d, 0xb6, 0x84, 0x5c, 0x4c, 0x8d,
	0x96, 0x28, 0x93, 0xa0, 0x01, 0xce, 0x4e, 0x11,
	0xa4, 0x96, 0x38, 0x73, 0xaa, 0x98, 0x13, 0x4a };

uint8_t fsapfs_test_password_4096_iterations_derived_key_two_blocks[ 64 ] = {
	0xc5, 0xe4, 0x78, 0xd5, 0x92, 0x88, 0xc8, 0x41,
	0xaa, 0x53, 0x0d, 0xb6, 0x84, 0x5c, 0x4c, 0x8d,
	0x96, 0x28, 0x93, 0xa0, 0x01, 0xce, 0x4e, 0x11,
	0xa4, 0x96, 0x38, 0x73, 0xaa, 0x98, 0x13, 0x4a,
	0xf7, 0xad, 0x98, 0xc1, 0xb4, 0x58, 0xce, 0x3f,
	0xd7, 0x4c, 0xa3, 0x5b, 0xeb, 0xa3, 0xcd, 0xa7,
	0xb8, 0xd1, 0x03, 0x8d, 0x6a, 0x87, 0x07, 0x1b,
	0x91, 0x8f, 0x83, 0x74, 0x05, 0xf3, 0xfe, 0x77 };

#if defined( __GNUC__ ) && !defined( LIBFSAPFS_DLL_IMPORT )

/* Tests the libfsapfs_password_pbkdf2 function
 * Returns 1 if successful or 0 if not
 */
int fsapfs_test_password_pbkdf2(
     void )
{
	const uint8_t *password     = (const uint8_t *) "password";
	const uint8_t *salt         = (const uint8_t *) "salt";
	libcerror_error_t *error    = NULL;
	uint8_t output_data[ 64 ]   = { 0 };
	int result                  = 0;

#if defined( HAVE_FSAPFS_TEST_MEMORY )
	int number_of_memcpy_fail_tests          = 1;
	int number_of_memset_fail_tests          = 1;
	int number_of_malloc_fail_tests          = 1;
	int test_number                          = 0;
#endif

	/* Test regular cases
	 */
	result = libfsapfs_password_pbkdf2(
	          password,
	          8,
	          salt,
	          4,
	          1,
	          output_data,
	          sizeof( fsapfs_test_password_1_iteration_derived_key ),
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          output_data,
	          fsapfs_test_password_1_iteration_derived_key,
	          sizeof( fsapfs_test_password_1_iteration_derived_key ) );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libfsapfs_password_pbkdf2(
	          password,
	          8,
	          salt,
	          4,
	          4096,
	          output_data,
	          sizeof( fsapfs_test_password_4096_iterations_derived_key ),
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          output_data,
	          fsapfs_test_password_4096_iterations_derived_key,
	          sizeof( fsapfs_test_password_4096_iterations_derived_key ) );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libfsapfs_password_pbkdf2(
	          password,
	          8,
	          salt,
	          4,
	          4096,
	          output_data,
	          sizeof( fsapfs_test_password_4096_iterations_derived_key_two_blocks ),
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          output_data,
	          fsapfs_test_password_4096_iterations_derived_key_two_blocks,
	          sizeof( fsapfs_test_password_4096_iterations_derived_key_two_blocks ) );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test error cases
	 */
	result = libfsapfs_password_pbkdf2(
	          NULL,
	          8,
	          salt,
	          4,
	          1,
	          output_data,
	          sizeof( output_data ),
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

	result = libfsapfs_password_pbkdf2(
	          password,
	          8,
	          NULL,
	          4,
	          1,
	          output_data,
	          sizeof( output_data ),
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

	result = libfsapfs_password_pbkdf2(
	          password,
	          8,
	          salt,
	          4,
	          0,
	          output_data,
	          sizeof( output_data ),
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

	result = libfsapfs_password_pbkdf2(
	          password,
	          8,
	          salt,
	          4,
	          1,
	          NULL,
	          sizeof( output_data ),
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

#if defined( HAVE_FSAPFS_TEST_MEMORY )

#if defined( OPTIMIZATION_DISABLED )
	for( test_number = 0;
	     test_number < number_of_memset_fail_tests;
	     test_number++ )
	{
		/* Test libfsapfs_password_pbkdf2 with memset failing
		 */
		fsapfs_test_memset_attempts_before_fail = test_number;

		result = libfsapfs_password_pbkdf2(
		          password,
		          8,
		          salt,
		          4,
		          1,
		          output_data,
		          sizeof( output_data ),
		          &error );

		if( fsapfs_test_memset_attempts_before_fail != -1 )
		{
			fsapfs_test_memset_attempts_before_fail = -1;
		}
		else
		{
			FSAPFS_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			FSAPFS_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( OPTIMIZATION_DISABLED ) */

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test libfsapfs_password_pbkdf2 with malloc failing
		 */
		fsapfs_test_malloc_attempts_before_fail = test_number;

		result = libfsapfs_password_pbkdf2(
		          password,
		          8,
		          salt,
		          4,
		          1,
		          output_data,
		          sizeof( output_data ),
		          &error );

		if( fsapfs_test_malloc_attempts_before_fail != -1 )
		{
			fsapfs_test_malloc_attempts_before_fail = -1;
		}
		else
		{
			FSAPFS_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			FSAPFS_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
#if defined( OPTIMIZATION_DISABLED )
	for( test_number = 0;
	     test_number < number_of_memcpy_fail_tests;
	     test_number++ )
	{
		/* Test libfsapfs_password_pbkdf2 with memcpy failing
		 */
		fsapfs_test_memcpy_attempts_before_fail = test_number;

		result = libfsapfs_password_pbkdf2(
		          password,
		          8,
		          salt,
		          4,
		          1,
		          output_data,
		          sizeof( output_data ),
		          &error );

		if( fsapfs_test_memcpy_attempts_before_fail != -1 )
		{
			fsapfs_test_memcpy_attempts_before_fail = -1;
		}
		else
		{
			FSAPFS_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			FSAPFS_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( OPTIMIZATION_DISABLED ) */
#endif /* defined( HAVE_FSAPFS_TEST_MEMORY ) */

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
	 "libfsapfs_password_pbkdf2",
	 fsapfs_test_password_pbkdf2 );

#endif /* defined( __GNUC__ ) && !defined( LIBFSAPFS_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBFSAPFS_DLL_IMPORT )

on_error:
	return( EXIT_FAILURE );

#endif
}
