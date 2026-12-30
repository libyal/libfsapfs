/*
 * Library encryption_context type test program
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

#include "../libfsapfs/libfsapfs_definitions.h"
#include "../libfsapfs/libfsapfs_encryption_context.h"

#if defined( __GNUC__ ) && !defined( LIBFSAPFS_DLL_IMPORT )

/* Tests the libfsapfs_encryption_context_initialize function
 * Returns 1 if successful or 0 if not
 */
int fsapfs_test_encryption_context_initialize(
     void )
{
	libcerror_error_t *error                = NULL;
	libfsapfs_encryption_context_t *context = NULL;
	int result                              = 0;

#if defined( HAVE_FSAPFS_TEST_MEMORY )
	int number_of_malloc_fail_tests         = 2;
	int number_of_memset_fail_tests         = 2;
	int test_number                         = 0;
#endif

	/* Test regular cases
	 */
	result = libfsapfs_encryption_context_initialize(
	          &context,
	          LIBFSAPFS_ENCRYPTION_METHOD_AES_128_XTS,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NOT_NULL(
	 "context",
	 context );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsapfs_encryption_context_free(
	          &context,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "context",
	 context );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsapfs_encryption_context_initialize(
	          NULL,
	          LIBFSAPFS_ENCRYPTION_METHOD_AES_128_XTS,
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

	context = (libfsapfs_encryption_context_t *) 0x12345678UL;

	result = libfsapfs_encryption_context_initialize(
	          &context,
	          LIBFSAPFS_ENCRYPTION_METHOD_AES_128_XTS,
	          &error );

	context = NULL;

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSAPFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsapfs_encryption_context_initialize(
	          &context,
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

#if defined( HAVE_FSAPFS_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test libfsapfs_encryption_context_initialize with malloc failing
		 */
		fsapfs_test_malloc_attempts_before_fail = test_number;

		result = libfsapfs_encryption_context_initialize(
		          &context,
		          LIBFSAPFS_ENCRYPTION_METHOD_AES_128_XTS,
		          &error );

		if( fsapfs_test_malloc_attempts_before_fail != -1 )
		{
			fsapfs_test_malloc_attempts_before_fail = -1;

			if( context != NULL )
			{
				libfsapfs_encryption_context_free(
				 &context,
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
			 "context",
			 context );

			FSAPFS_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
#if defined( OPTIMIZATION_DISABLED )
	for( test_number = 0;
	     test_number < number_of_memset_fail_tests;
	     test_number++ )
	{
		/* Test libfsapfs_encryption_context_initialize with memset failing
		 */
		fsapfs_test_memset_attempts_before_fail = test_number;

		result = libfsapfs_encryption_context_initialize(
		          &context,
		          LIBFSAPFS_ENCRYPTION_METHOD_AES_128_XTS,
		          &error );

		if( fsapfs_test_memset_attempts_before_fail != -1 )
		{
			fsapfs_test_memset_attempts_before_fail = -1;

			if( context != NULL )
			{
				libfsapfs_encryption_context_free(
				 &context,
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
			 "context",
			 context );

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
	if( context != NULL )
	{
		libfsapfs_encryption_context_free(
		 &context,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfsapfs_encryption_context_free function
 * Returns 1 if successful or 0 if not
 */
int fsapfs_test_encryption_context_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libfsapfs_encryption_context_free(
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

/* Tests the libfsapfs_encryption_context_set_keys function
 * Returns 1 if successful or 0 if not
 */
int fsapfs_test_encryption_context_set_keys(
     void )
{
	uint8_t key[ 16 ] = {
		0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07,
		0x08, 0x09, 0x0a, 0x0b, 0x0c, 0x0d, 0x0e, 0x0f };
	uint8_t tweak_key[ 16 ] = {
		0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17,
		0x18, 0x19, 0x1a, 0x1b, 0x1c, 0x1d, 0x1e, 0x1f };

	libcerror_error_t *error                = NULL;
	libfsapfs_encryption_context_t *context = NULL;
	int result                              = 0;

	/* Initialize test
	 */
	result = libfsapfs_encryption_context_initialize(
	          &context,
	          LIBFSAPFS_ENCRYPTION_METHOD_AES_128_XTS,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NOT_NULL(
	 "context",
	 context );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libfsapfs_encryption_context_set_keys(
	          context,
	          key,
	          16,
	          tweak_key,
	          16,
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
	result = libfsapfs_encryption_context_set_keys(
	          NULL,
	          key,
	          16,
	          tweak_key,
	          16,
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

	result = libfsapfs_encryption_context_set_keys(
	          context,
	          NULL,
	          16,
	          tweak_key,
	          16,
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

	result = libfsapfs_encryption_context_set_keys(
	          context,
	          key,
	          (size_t) SSIZE_MAX + 1,
	          tweak_key,
	          16,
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

	result = libfsapfs_encryption_context_set_keys(
	          context,
	          key,
	          16,
	          NULL,
	          16,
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

	result = libfsapfs_encryption_context_set_keys(
	          context,
	          key,
	          16,
	          tweak_key,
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

	result = libfsapfs_encryption_context_set_keys(
	          context,
	          key,
	          8,
	          tweak_key,
	          16,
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

	result = libfsapfs_encryption_context_set_keys(
	          context,
	          key,
	          16,
	          tweak_key,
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

	/* Clean up
	 */
	result = libfsapfs_encryption_context_free(
	          &context,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "context",
	 context );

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
	if( context != NULL )
	{
		libfsapfs_encryption_context_free(
		 &context,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfsapfs_encryption_context_crypt function
 * Returns 1 if successful or 0 if not
 */
int fsapfs_test_encryption_context_crypt(
     void )
{
	uint8_t input_data[ 1024 ];
	uint8_t output_data[ 1024 ];
	uint8_t key[ 16 ] = {
		0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07,
		0x08, 0x09, 0x0a, 0x0b, 0x0c, 0x0d, 0x0e, 0x0f };
	uint8_t tweak_key[ 16 ] = {
		0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17,
		0x18, 0x19, 0x1a, 0x1b, 0x1c, 0x1d, 0x1e, 0x1f };

	libcerror_error_t *error                = NULL;
	libfsapfs_encryption_context_t *context = NULL;
	int result                              = 0;

#if defined( HAVE_FSAPFS_TEST_MEMORY )
	int number_of_memset_fail_tests         = 1;
	int test_number                         = 0;
#endif

	/* Initialize test
	 */
	if( memory_set(
	     input_data,
	     0x41,
	     1024 ) == NULL )
	{
		goto on_error;
	}
	result = libfsapfs_encryption_context_initialize(
	          &context,
	          LIBFSAPFS_ENCRYPTION_METHOD_AES_128_XTS,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NOT_NULL(
	 "context",
	 context );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsapfs_encryption_context_set_keys(
	          context,
	          key,
	          16,
	          tweak_key,
	          16,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libfsapfs_encryption_context_crypt(
	          context,
	          LIBFSAPFS_ENCRYPTION_CRYPT_MODE_DECRYPT,
	          input_data,
	          1024,
	          output_data,
	          1024,
	          0,
	          512,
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
	result = libfsapfs_encryption_context_crypt(
	          NULL,
	          LIBFSAPFS_ENCRYPTION_CRYPT_MODE_DECRYPT,
	          input_data,
	          1024,
	          output_data,
	          1024,
	          0,
	          512,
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

	result = libfsapfs_encryption_context_crypt(
	          context,
	          -1,
	          input_data,
	          1024,
	          output_data,
	          1024,
	          0,
	          512,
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

	result = libfsapfs_encryption_context_crypt(
	          context,
	          LIBFSAPFS_ENCRYPTION_CRYPT_MODE_DECRYPT,
	          NULL,
	          1024,
	          output_data,
	          1024,
	          0,
	          512,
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

	result = libfsapfs_encryption_context_crypt(
	          context,
	          LIBFSAPFS_ENCRYPTION_CRYPT_MODE_DECRYPT,
	          input_data,
	          (size_t) SSIZE_MAX + 1,
	          output_data,
	          1024,
	          0,
	          512,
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

	result = libfsapfs_encryption_context_crypt(
	          context,
	          LIBFSAPFS_ENCRYPTION_CRYPT_MODE_DECRYPT,
	          input_data,
	          1024,
	          NULL,
	          1024,
	          0,
	          512,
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

	result = libfsapfs_encryption_context_crypt(
	          context,
	          LIBFSAPFS_ENCRYPTION_CRYPT_MODE_DECRYPT,
	          input_data,
	          1024,
	          output_data,
	          (size_t) SSIZE_MAX + 1,
	          0,
	          512,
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

	result = libfsapfs_encryption_context_crypt(
	          context,
	          LIBFSAPFS_ENCRYPTION_CRYPT_MODE_DECRYPT,
	          input_data,
	          1024,
	          output_data,
	          512,
	          0,
	          512,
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
		/* Test libfsapfs_encryption_context_crypt with memset failing
		 */
		fsapfs_test_memset_attempts_before_fail = test_number;

		result = libfsapfs_encryption_context_crypt(
		          context,
		          LIBFSAPFS_ENCRYPTION_CRYPT_MODE_DECRYPT,
		          input_data,
		          1024,
		          output_data,
		          1024,
		          0,
		          512,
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
#endif /* defined( HAVE_FSAPFS_TEST_MEMORY ) */

	/* Clean up
	 */
	result = libfsapfs_encryption_context_free(
	          &context,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "context",
	 context );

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
	if( context != NULL )
	{
		libfsapfs_encryption_context_free(
		 &context,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfsapfs_encryption_aes_key_unwrap function
 * Returns 1 if successful or 0 if not
 */
int fsapfs_test_encryption_aes_key_unwrap(
     void )
{
	/* RFC 3394 Section 4.1: Wrap 128 bits of Key Data with a 128-bit KEK
	 */
	uint8_t key[ 16 ] = {
		0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07,
		0x08, 0x09, 0x0a, 0x0b, 0x0c, 0x0d, 0x0e, 0x0f };
	uint8_t wrapped_data[ 24 ] = {
		0x1f, 0xa6, 0x8b, 0x0a, 0x81, 0x12, 0xb4, 0x47,
		0xae, 0xf3, 0x4b, 0xd8, 0xfb, 0x5a, 0x7b, 0x82,
		0x9d, 0x3e, 0x86, 0x23, 0x71, 0xd2, 0xcf, 0xe5 };
	uint8_t expected_unwrapped_data[ 24 ] = {
		0xa6, 0xa6, 0xa6, 0xa6, 0xa6, 0xa6, 0xa6, 0xa6,
		0x00, 0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77,
		0x88, 0x99, 0xaa, 0xbb, 0xcc, 0xdd, 0xee, 0xff };
	uint8_t unwrapped_data[ 24 ];

	libcerror_error_t *error        = NULL;
	int result                      = 0;

#if defined( HAVE_FSAPFS_TEST_MEMORY )
	int number_of_malloc_fail_tests = 1;
#if !defined( HAVE_LIBCRYPTO )
	int number_of_memcpy_fail_tests = 5;
#endif
	int test_number                 = 0;
#endif

	/* Test regular cases
	 */
	result = libfsapfs_encryption_aes_key_unwrap(
	          key,
	          128,
	          wrapped_data,
	          24,
	          unwrapped_data,
	          24,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          unwrapped_data,
	          expected_unwrapped_data,
	          24 );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test error cases
	 */
	result = libfsapfs_encryption_aes_key_unwrap(
	          NULL,
	          128,
	          wrapped_data,
	          24,
	          unwrapped_data,
	          24,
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

	result = libfsapfs_encryption_aes_key_unwrap(
	          key,
	          64,
	          wrapped_data,
	          24,
	          unwrapped_data,
	          24,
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

	result = libfsapfs_encryption_aes_key_unwrap(
	          key,
	          128,
	          NULL,
	          24,
	          unwrapped_data,
	          24,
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

	result = libfsapfs_encryption_aes_key_unwrap(
	          key,
	          128,
	          wrapped_data,
	          (size_t) SSIZE_MAX + 1,
	          unwrapped_data,
	          24,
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

	result = libfsapfs_encryption_aes_key_unwrap(
	          key,
	          128,
	          wrapped_data,
	          8,
	          unwrapped_data,
	          24,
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

	result = libfsapfs_encryption_aes_key_unwrap(
	          key,
	          128,
	          wrapped_data,
	          17,
	          unwrapped_data,
	          24,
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

	result = libfsapfs_encryption_aes_key_unwrap(
	          key,
	          128,
	          wrapped_data,
	          24,
	          NULL,
	          24,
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

	result = libfsapfs_encryption_aes_key_unwrap(
	          key,
	          128,
	          wrapped_data,
	          24,
	          unwrapped_data,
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

	result = libfsapfs_encryption_aes_key_unwrap(
	          key,
	          128,
	          wrapped_data,
	          24,
	          unwrapped_data,
	          16,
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

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test libfsapfs_encryption_aes_key_unwrap with malloc failing
		 */
		fsapfs_test_malloc_attempts_before_fail = test_number;

		result = libfsapfs_encryption_aes_key_unwrap(
		          key,
		          128,
		          wrapped_data,
		          24,
		          unwrapped_data,
		          24,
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
#if !defined( HAVE_LIBCRYPTO )
#if defined( OPTIMIZATION_DISABLED )
	for( test_number = 0;
	     test_number < number_of_memcpy_fail_tests;
	     test_number++ )
	{
		/* Test libfsapfs_encryption_aes_key_unwrap with memcpy failing
		 */
		fsapfs_test_memcpy_attempts_before_fail = test_number;

		result = libfsapfs_encryption_aes_key_unwrap(
		          key,
		          128,
		          wrapped_data,
		          24,
		          unwrapped_data,
		          24,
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
#endif /* !defined( HAVE_LIBCRYPTO ) */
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
	 "libfsapfs_encryption_context_initialize",
	 fsapfs_test_encryption_context_initialize );

	FSAPFS_TEST_RUN(
	 "libfsapfs_encryption_context_free",
	 fsapfs_test_encryption_context_free );

	FSAPFS_TEST_RUN(
	 "libfsapfs_encryption_context_set_keys",
	 fsapfs_test_encryption_context_set_keys );

	FSAPFS_TEST_RUN(
	 "libfsapfs_encryption_context_crypt",
	 fsapfs_test_encryption_context_crypt );

	FSAPFS_TEST_RUN(
	 "libfsapfs_encryption_aes_key_unwrap",
	 fsapfs_test_encryption_aes_key_unwrap );

#endif /* defined( __GNUC__ ) && !defined( LIBFSAPFS_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBFSAPFS_DLL_IMPORT )

on_error:
	return( EXIT_FAILURE );

#endif
}
