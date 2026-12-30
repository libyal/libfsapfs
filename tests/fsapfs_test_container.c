/*
 * Library container type test program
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
#include <narrow_string.h>
#include <system_string.h>
#include <types.h>
#include <wide_string.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "fsapfs_test_functions.h"
#include "fsapfs_test_getopt.h"
#include "fsapfs_test_libbfio.h"
#include "fsapfs_test_libcerror.h"
#include "fsapfs_test_libclocale.h"
#include "fsapfs_test_libfsapfs.h"
#include "fsapfs_test_libuna.h"
#include "fsapfs_test_macros.h"
#include "fsapfs_test_memory.h"
#include "fsapfs_test_rwlock.h"
#include "fsapfs_test_synthetic_image.h"

#include "../libfsapfs/libfsapfs_container.h"

#if defined( HAVE_WIDE_SYSTEM_CHARACTER ) && SIZEOF_WCHAR_T != 2 && SIZEOF_WCHAR_T != 4
#error Unsupported size of wchar_t
#endif

/* Define to make fsapfs_test_container generate verbose output
#define FSAPFS_TEST_CONTAINER_VERBOSE
 */

#if !defined( LIBFSAPFS_HAVE_BFIO )

LIBFSAPFS_EXTERN \
int libfsapfs_check_container_signature_file_io_handle(
     libbfio_handle_t *file_io_handle,
     libcerror_error_t **error );

LIBFSAPFS_EXTERN \
int libfsapfs_container_open_file_io_handle(
     libfsapfs_container_t *container,
     libbfio_handle_t *file_io_handle,
     int access_flags,
     libfsapfs_error_t **error );

#endif /* !defined( LIBFSAPFS_HAVE_BFIO ) */

/* Creates and opens a source container
 * Returns 1 if successful or -1 on error
 */
int fsapfs_test_container_open_source(
     libfsapfs_container_t **container,
     libbfio_handle_t *file_io_handle,
     libcerror_error_t **error )
{
	static char *function = "fsapfs_test_container_open_source";
	int result            = 0;

	if( container == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid container.",
		 function );

		return( -1 );
	}
	if( file_io_handle == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid file IO handle.",
		 function );

		return( -1 );
	}
	if( libfsapfs_container_initialize(
	     container,
	     error ) != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_INITIALIZE_FAILED,
		 "%s: unable to initialize container.",
		 function );

		goto on_error;
	}
	result = libfsapfs_container_open_file_io_handle(
	          *container,
	          file_io_handle,
	          LIBFSAPFS_OPEN_READ,
	          error );

	if( result != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_IO,
		 LIBCERROR_IO_ERROR_OPEN_FAILED,
		 "%s: unable to open container.",
		 function );

		goto on_error;
	}
	return( 1 );

on_error:
	if( *container != NULL )
	{
		libfsapfs_container_free(
		 container,
		 NULL );
	}
	return( -1 );
}

/* Closes and frees a source container
 * Returns 1 if successful or -1 on error
 */
int fsapfs_test_container_close_source(
     libfsapfs_container_t **container,
     libcerror_error_t **error )
{
	static char *function = "fsapfs_test_container_close_source";
	int result            = 0;

	if( container == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid container.",
		 function );

		return( -1 );
	}
	if( libfsapfs_container_close(
	     *container,
	     error ) != 0 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_IO,
		 LIBCERROR_IO_ERROR_CLOSE_FAILED,
		 "%s: unable to close container.",
		 function );

		result = -1;
	}
	if( libfsapfs_container_free(
	     container,
	     error ) != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_FINALIZE_FAILED,
		 "%s: unable to free container.",
		 function );

		result = -1;
	}
	return( result );
}

/* Tests the libfsapfs_container_initialize function
 * Returns 1 if successful or 0 if not
 */
int fsapfs_test_container_initialize(
     void )
{
	libcerror_error_t *error         = NULL;
	libfsapfs_container_t *container = NULL;
	int result                       = 0;

#if defined( HAVE_FSAPFS_TEST_MEMORY )
	int number_of_malloc_fail_tests  = 1;
	int number_of_memset_fail_tests  = 1;
	int test_number                  = 0;
#endif

	/* Test regular cases
	 */
	result = libfsapfs_container_initialize(
	          &container,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NOT_NULL(
	 "container",
	 container );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsapfs_container_free(
	          &container,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "container",
	 container );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsapfs_container_initialize(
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

	container = (libfsapfs_container_t *) 0x12345678UL;

	result = libfsapfs_container_initialize(
	          &container,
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

	container = NULL;

#if defined( HAVE_FSAPFS_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test libfsapfs_container_initialize with malloc failing
		 */
		fsapfs_test_malloc_attempts_before_fail = test_number;

		result = libfsapfs_container_initialize(
		          &container,
		          &error );

		if( fsapfs_test_malloc_attempts_before_fail != -1 )
		{
			fsapfs_test_malloc_attempts_before_fail = -1;

			if( container != NULL )
			{
				libfsapfs_container_free(
				 &container,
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
			 "container",
			 container );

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
		/* Test libfsapfs_container_initialize with memset failing
		 */
		fsapfs_test_memset_attempts_before_fail = test_number;

		result = libfsapfs_container_initialize(
		          &container,
		          &error );

		if( fsapfs_test_memset_attempts_before_fail != -1 )
		{
			fsapfs_test_memset_attempts_before_fail = -1;

			if( container != NULL )
			{
				libfsapfs_container_free(
				 &container,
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
			 "container",
			 container );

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
	if( container != NULL )
	{
		libfsapfs_container_free(
		 &container,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfsapfs_container_free function
 * Returns 1 if successful or 0 if not
 */
int fsapfs_test_container_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libfsapfs_container_free(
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

/* Tests the libfsapfs_container_open function
 * Returns 1 if successful or 0 if not
 */
int fsapfs_test_container_open(
     const system_character_t *source )
{
	char narrow_source[ 256 ];

	libcerror_error_t *error         = NULL;
	libfsapfs_container_t *container = NULL;
	int result                       = 0;

	/* Initialize test
	 */
	result = fsapfs_test_get_narrow_source(
	          source,
	          narrow_source,
	          256,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsapfs_container_initialize(
	          &container,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NOT_NULL(
	 "container",
	 container );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test open
	 */
	result = libfsapfs_container_open(
	          container,
	          narrow_source,
	          LIBFSAPFS_OPEN_READ,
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
	result = libfsapfs_container_open(
	          container,
	          narrow_source,
	          LIBFSAPFS_OPEN_READ,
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
	result = libfsapfs_container_free(
	          &container,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "container",
	 container );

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
	if( container != NULL )
	{
		libfsapfs_container_free(
		 &container,
		 NULL );
	}
	return( 0 );
}

#if defined( HAVE_WIDE_CHARACTER_TYPE )

/* Tests the libfsapfs_container_open_wide function
 * Returns 1 if successful or 0 if not
 */
int fsapfs_test_container_open_wide(
     const system_character_t *source )
{
	wchar_t wide_source[ 256 ];

	libcerror_error_t *error         = NULL;
	libfsapfs_container_t *container = NULL;
	int result                       = 0;

	/* Initialize test
	 */
	result = fsapfs_test_get_wide_source(
	          source,
	          wide_source,
	          256,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsapfs_container_initialize(
	          &container,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NOT_NULL(
	 "container",
	 container );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test open
	 */
	result = libfsapfs_container_open_wide(
	          container,
	          wide_source,
	          LIBFSAPFS_OPEN_READ,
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
	result = libfsapfs_container_open_wide(
	          container,
	          wide_source,
	          LIBFSAPFS_OPEN_READ,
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
	result = libfsapfs_container_free(
	          &container,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "container",
	 container );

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
	if( container != NULL )
	{
		libfsapfs_container_free(
		 &container,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

/* Tests the libfsapfs_container_open_file_io_handle function
 * Returns 1 if successful or 0 if not
 */
int fsapfs_test_container_open_file_io_handle(
     const system_character_t *source )
{
	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	libfsapfs_container_t *container = NULL;
	size_t string_length             = 0;
	int result                       = 0;

	FSAPFS_TEST_ASSERT_IS_NOT_NULL(
	 "source",
	 source );

	/* Initialize test
	 */
	result = libbfio_file_initialize(
	          &file_io_handle,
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

	string_length = system_string_length(
	                 source );

#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	result = libbfio_file_set_name_wide(
	          file_io_handle,
	          source,
	          string_length,
	          &error );
#else
	result = libbfio_file_set_name(
	          file_io_handle,
	          source,
	          string_length,
	          &error );
#endif
	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsapfs_container_initialize(
	          &container,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NOT_NULL(
	 "container",
	 container );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libfsapfs_container_open_file_io_handle(
	          container,
	          file_io_handle,
	          LIBFSAPFS_OPEN_READ,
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
	result = libfsapfs_container_open_file_io_handle(
	          NULL,
	          file_io_handle,
	          LIBFSAPFS_OPEN_READ,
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

	result = libfsapfs_container_open_file_io_handle(
	          container,
	          NULL,
	          LIBFSAPFS_OPEN_READ,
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

	result = libfsapfs_container_open_file_io_handle(
	          container,
	          file_io_handle,
	          -1,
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

	/* Test open when already opened
	 */
	result = libfsapfs_container_open_file_io_handle(
	          container,
	          file_io_handle,
	          LIBFSAPFS_OPEN_READ,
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
	result = libfsapfs_container_free(
	          &container,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "container",
	 container );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbfio_handle_free(
	          &file_io_handle,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "file_io_handle",
	 file_io_handle );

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
	if( container != NULL )
	{
		libfsapfs_container_free(
		 &container,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfsapfs_container_close function
 * Returns 1 if successful or 0 if not
 */
int fsapfs_test_container_close(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libfsapfs_container_close(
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

/* Tests the libfsapfs_container_open and libfsapfs_container_close functions
 * Returns 1 if successful or 0 if not
 */
int fsapfs_test_container_open_close(
     const system_character_t *source )
{
	libcerror_error_t *error         = NULL;
	libfsapfs_container_t *container = NULL;
	int result                       = 0;

	/* Initialize test
	 */
	result = libfsapfs_container_initialize(
	          &container,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NOT_NULL(
	 "container",
	 container );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test open and close
	 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	result = libfsapfs_container_open_wide(
	          container,
	          source,
	          LIBFSAPFS_OPEN_READ,
	          &error );
#else
	result = libfsapfs_container_open(
	          container,
	          source,
	          LIBFSAPFS_OPEN_READ,
	          &error );
#endif

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsapfs_container_close(
	          container,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test open and close a second time to validate clean up on close
	 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	result = libfsapfs_container_open_wide(
	          container,
	          source,
	          LIBFSAPFS_OPEN_READ,
	          &error );
#else
	result = libfsapfs_container_open(
	          container,
	          source,
	          LIBFSAPFS_OPEN_READ,
	          &error );
#endif

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsapfs_container_close(
	          container,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Clean up
	 */
	result = libfsapfs_container_free(
	          &container,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_IS_NULL(
	 "container",
	 container );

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
	if( container != NULL )
	{
		libfsapfs_container_free(
		 &container,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfsapfs_container_signal_abort function
 * Returns 1 if successful or 0 if not
 */
int fsapfs_test_container_signal_abort(
     libfsapfs_container_t *container )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = libfsapfs_container_signal_abort(
	          container,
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
	result = libfsapfs_container_signal_abort(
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

/* Tests the libfsapfs_container_get_size function
 * Returns 1 if successful or 0 if not
 */
int fsapfs_test_container_get_size(
     libfsapfs_container_t *container )
{
	libcerror_error_t *error = NULL;
	size64_t size            = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = libfsapfs_container_get_size(
	          container,
	          &size,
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
	result = libfsapfs_container_get_size(
	          NULL,
	          &size,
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

	result = libfsapfs_container_get_size(
	          container,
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

/* Tests the libfsapfs_container_get_number_of_volumes function
 * Returns 1 if successful or 0 if not
 */
int fsapfs_test_container_get_number_of_volumes(
     libfsapfs_container_t *container )
{
	libcerror_error_t *error = NULL;
	int number_of_volumes    = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = libfsapfs_container_get_number_of_volumes(
	          container,
	          &number_of_volumes,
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
	result = libfsapfs_container_get_number_of_volumes(
	          NULL,
	          &number_of_volumes,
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

	result = libfsapfs_container_get_number_of_volumes(
	          container,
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

/* Computes and writes the APFS Fletcher-64 checksum for a 4096-byte block
 */
void fsapfs_test_container_set_block_checksum(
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

/* Helper to append a variable-size B-tree entry to a 4096-byte root leaf node
 * Returns 1 if successful or -1 on error
 */
int fsapfs_test_container_btree_add_var_entry(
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
	uint16_t key_base     = (uint16_t) ( entries_base + entries_table_size );
	uint16_t toc_off      = (uint16_t) ( entries_base + ( entry_index * 8 ) );
	uint16_t key_off      = *key_cursor;
	uint16_t val_off      = (uint16_t) ( *value_cursor + value_size );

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

/* Builds a valid 11-block (45056-byte) synthetic APFS container image in memory
 * Returns 1 if successful or -1 on error
 */
int fsapfs_test_container_build_synthetic_image(
     uint8_t *image )
{
	uint8_t container_uuid[ 16 ] = {
		0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0a, 0x0b, 0x0c, 0x0d, 0x0e, 0x0f, 0x10 };
	uint8_t volume_uuid[ 16 ]    = {
		0xa0, 0xa1, 0xa2, 0xa3, 0xa4, 0xa5, 0xa6, 0xa7, 0xa8, 0xa9, 0xaa, 0xab, 0xac, 0xad, 0xae, 0xaf };
	uint8_t key_buf[ 64 ];
	uint8_t val_buf[ 256 ];

	uint8_t *blk                 = NULL;
	uint64_t fsid_key            = 0;
	uint16_t entry_idx           = 0;
	uint16_t key_cursor          = 0;
	uint16_t toc_size            = 0;
	uint16_t value_cursor        = 0;

	if( memory_set(
	     image,
	     0,
	     11 * 4096 ) == NULL )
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
	 (uint64_t) 11 );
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
	fsapfs_test_container_set_block_checksum(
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
	fsapfs_test_container_set_block_checksum(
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
	fsapfs_test_container_set_block_checksum(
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
	/* Entry 0 fixed-size TOC at offset 56: key_off=0, val_off=16
	 */
	byte_stream_copy_from_uint16_little_endian(
	 &( blk[ 56 ] ),
	 (uint16_t) 0 );
	byte_stream_copy_from_uint16_little_endian(
	 &( blk[ 58 ] ),
	 (uint16_t) 16 );
	/* Key at 56 + 16 = 72: oid=0x402, xid=1
	 */
	byte_stream_copy_from_uint64_little_endian(
	 &( blk[ 72 ] ),
	 (uint64_t) 0x402 );
	byte_stream_copy_from_uint64_little_endian(
	 &( blk[ 80 ] ),
	 (uint64_t) 1 );
	/* Value at 4056 - 16 = 4040: flags=0, size=4096, paddr=4
	 */
	byte_stream_copy_from_uint32_little_endian(
	 &( blk[ 4044 ] ),
	 (uint32_t) 4096 );
	byte_stream_copy_from_uint64_little_endian(
	 &( blk[ 4048 ] ),
	 (uint64_t) 4 );
	/* Footer at 4056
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
	 (uint64_t) 1 );
	byte_stream_copy_from_uint64_little_endian(
	 &( blk[ 4088 ] ),
	 (uint64_t) 1 );
	fsapfs_test_container_set_block_checksum(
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
	byte_stream_copy_from_uint64_little_endian(
	 &( blk[ 88 ] ),
	 (uint64_t) 10 );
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
	 &( blk[ 152 ] ),
	 (uint64_t) 8 );
	byte_stream_copy_from_uint64_little_endian(
	 &( blk[ 176 ] ),
	 (uint64_t) 20 );
	byte_stream_copy_from_uint64_little_endian(
	 &( blk[ 184 ] ),
	 (uint64_t) 2 );
	byte_stream_copy_from_uint64_little_endian(
	 &( blk[ 192 ] ),
	 (uint64_t) 2 );
	byte_stream_copy_from_uint64_little_endian(
	 &( blk[ 200 ] ),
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
	byte_stream_copy_from_uint64_little_endian(
	 &( blk[ 264 ] ),
	 (uint64_t) 1 );
	if( memory_copy(
	     &( blk[ 704 ] ),
	     "TestVolume",
	     11 ) == NULL )
	{
		return( -1 );
	}
	fsapfs_test_container_set_block_checksum(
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
	fsapfs_test_container_set_block_checksum(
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
	fsapfs_test_container_set_block_checksum(
	 blk );

	/* Block 7: File System B-tree root leaf (11 variable-size entries)
	 */
	blk          = &( image[ 7 * 4096 ] );
	toc_size     = 11 * 8;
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
	 (uint32_t) 11 );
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
	 (uint32_t) 3 );
	byte_stream_copy_from_uint16_little_endian(
	 &( val_buf[ 80 ] ),
	 (uint16_t) 0x41ed );
	/* 1 xfield: name "root\0" (5 bytes, padded to 8)
	 */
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
	if( fsapfs_test_container_btree_add_var_entry(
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
	/* Entry 1: DENTRY parent=2, "hello.txt" -> 16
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
	if( fsapfs_test_container_btree_add_var_entry(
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
	/* Entry 2: DENTRY parent=2, "link.txt" -> 17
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
	if( fsapfs_test_container_btree_add_var_entry(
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
	/* Entry 3: DENTRY parent=2, "subdir" -> 18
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
	if( fsapfs_test_container_btree_add_var_entry(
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
	/* Entry 4: INODE 16 ("hello.txt", regular file, 13 bytes)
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
	/* 2 xfields: name "hello.txt\0" (10 -> 16) + data_stream (40)
	 */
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
	if( fsapfs_test_container_btree_add_var_entry(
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
	/* Entry 5: XATTR on inode 16: "com.test.attr" = "val12" (inline, flags=2)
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
	if( fsapfs_test_container_btree_add_var_entry(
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
	/* Entry 6: FILE_EXTENT on inode 16: logical=0, size=4096, paddr=9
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
	if( fsapfs_test_container_btree_add_var_entry(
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
	/* Entry 7: INODE 17 ("link.txt", symlink)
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
	if( fsapfs_test_container_btree_add_var_entry(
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
	/* Entry 8: XATTR on inode 17: "com.apple.fs.symlink" = "hello.txt\0"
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
	if( fsapfs_test_container_btree_add_var_entry(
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
	/* Entry 9: INODE 18 ("subdir", directory)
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
	if( fsapfs_test_container_btree_add_var_entry(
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
	/* Entry 10: DENTRY parent=18, "nested.txt" -> 16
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
	if( fsapfs_test_container_btree_add_var_entry(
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
	/* Block 7 Footer
	 */
	byte_stream_copy_from_uint32_little_endian(
	 &( blk[ 4060 ] ),
	 (uint32_t) 4096 );
	byte_stream_copy_from_uint64_little_endian(
	 &( blk[ 4080 ] ),
	 (uint64_t) 11 );
	byte_stream_copy_from_uint64_little_endian(
	 &( blk[ 4088 ] ),
	 (uint64_t) 1 );
	fsapfs_test_container_set_block_checksum(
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
	if( fsapfs_test_container_btree_add_var_entry(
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
	fsapfs_test_container_set_block_checksum(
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
	fsapfs_test_container_set_block_checksum(
	 blk );

	return( 1 );
}

/* Tests reading a synthetic in-memory APFS container, volume, snapshots,
 * file entries, extended attributes, and data streams
 * Returns 1 if successful or 0 if not
 */
int fsapfs_test_container_read_synthetic(
     void )
{
	uint16_t utf16_attr_name[ 13 ]   = { 'c', 'o', 'm', '.', 't', 'e', 's', 't', '.', 'a', 't', 't', 'r' };
	uint16_t utf16_file_name[ 9 ]    = { 'h', 'e', 'l', 'l', 'o', '.', 't', 'x', 't' };
	uint16_t utf16_nested_path[ 18 ] = { '/', 's', 'u', 'b', 'd', 'i', 'r', '/', 'n', 'e', 's', 't', 'e', 'd', '.', 't', 'x', 't' };
	uint16_t utf16_missing_path[ 8 ] = { '/', 'm', 'i', 's', 's', 'i', 'n', 'g' };
	uint16_t utf16_buf[ 64 ];
	uint8_t data_buf[ 64 ];
	uint8_t utf8_buf[ 64 ];
	uint8_t uuid_data[ 16 ];

	libbfio_handle_t *file_io_handle                   = NULL;
	libcerror_error_t *error                           = NULL;
	libfsapfs_container_t *container                   = NULL;
	libfsapfs_extended_attribute_t *extended_attribute = NULL;
	libfsapfs_file_entry_t *file_entry                 = NULL;
	libfsapfs_file_entry_t *parent_entry               = NULL;
	libfsapfs_file_entry_t *root_entry                 = NULL;
	libfsapfs_file_entry_t *sub_entry                  = NULL;
	libfsapfs_snapshot_t *snapshot                     = NULL;
	libfsapfs_volume_t *volume                         = NULL;
	uint8_t *image                                     = NULL;
	size64_t extent_size                               = 0;
	size64_t size_64bit                                = 0;
	off64_t extent_offset                              = 0;
	off64_t offset                                     = 0;
	ssize_t read_count                                 = 0;
	size_t string_size                                 = 0;
	uint64_t compat_flags                              = 0;
	uint64_t identifier                                = 0;
	uint64_t incompat_flags                            = 0;
	uint64_t ro_compat_flags                           = 0;
	int64_t posix_time                                 = 0;
	uint32_t extent_flags                              = 0;
	uint32_t value_32bit                               = 0;
	uint32_t value_32bit_2                             = 0;
	uint16_t file_mode                                 = 0;
	int count                                          = 0;
	int result                                         = 0;

	image = (uint8_t *) memory_allocate(
	                     11 * 4096 );

	FSAPFS_TEST_ASSERT_IS_NOT_NULL(
	 "image",
	 image );

	result = fsapfs_test_container_build_synthetic_image(
	          image );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = fsapfs_test_open_file_io_handle(
	          &file_io_handle,
	          image,
	          11 * 4096,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Check signature and open container
	 */
	result = libfsapfs_check_container_signature_file_io_handle(
	          file_io_handle,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_container_initialize(
	          &container,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_container_open_file_io_handle(
	          container,
	          file_io_handle,
	          LIBFSAPFS_OPEN_READ,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Container getters
	 */
	result = libfsapfs_container_is_locked(
	          container,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libfsapfs_container_get_size(
	          container,
	          &size_64bit,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_EQUAL_UINT64(
	 "size_64bit",
	 size_64bit,
	 (uint64_t) ( 11 * 4096 ) );

	result = libfsapfs_container_get_identifier(
	          container,
	          uuid_data,
	          16,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_container_get_number_of_volumes(
	          container,
	          &count,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "count",
	 count,
	 1 );

	/* Open volume 0 and exercise volume getters
	 */
	result = libfsapfs_container_get_volume_by_index(
	          container,
	          0,
	          &volume,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_volume_is_locked(
	          volume,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libfsapfs_volume_unlock(
	          volume,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_volume_get_features_flags(
	          volume,
	          &compat_flags,
	          &incompat_flags,
	          &ro_compat_flags,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_volume_get_size(
	          volume,
	          &size_64bit,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	result = libfsapfs_volume_get_identifier(
	          volume,
	          uuid_data,
	          16,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_volume_get_utf8_name_size(
	          volume,
	          &string_size,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_EQUAL_SIZE(
	 "string_size",
	 string_size,
	 (size_t) 11 );

	result = libfsapfs_volume_get_utf8_name(
	          volume,
	          utf8_buf,
	          64,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_volume_get_utf16_name_size(
	          volume,
	          &string_size,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_volume_get_utf16_name(
	          volume,
	          utf16_buf,
	          64,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_volume_get_next_file_entry_identifier(
	          volume,
	          &identifier,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_EQUAL_UINT64(
	 "identifier",
	 identifier,
	 (uint64_t) 20 );

	/* Snapshots
	 */
	result = libfsapfs_volume_get_number_of_snapshots(
	          volume,
	          &count,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "count",
	 count,
	 1 );

	result = libfsapfs_volume_get_snapshot_by_index(
	          volume,
	          0,
	          &snapshot,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_snapshot_get_utf8_name_size(
	          snapshot,
	          &string_size,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_EQUAL_SIZE(
	 "string_size",
	 string_size,
	 (size_t) 6 );

	result = libfsapfs_snapshot_get_utf8_name(
	          snapshot,
	          utf8_buf,
	          64,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_snapshot_get_utf16_name_size(
	          snapshot,
	          &string_size,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_snapshot_get_utf16_name(
	          snapshot,
	          utf16_buf,
	          64,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_snapshot_free(
	          &snapshot,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Root directory and sub-file entries
	 */
	result = libfsapfs_volume_get_root_directory(
	          volume,
	          &root_entry,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_file_entry_get_number_of_sub_file_entries(
	          root_entry,
	          &count,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "count",
	 count,
	 3 );

	result = libfsapfs_file_entry_get_sub_file_entry_by_index(
	          root_entry,
	          0,
	          &sub_entry,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_file_entry_free(
	          &sub_entry,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_file_entry_get_sub_file_entry_by_utf8_name(
	          root_entry,
	          (uint8_t *) "hello.txt",
	          9,
	          &file_entry,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Exercise all file_entry getters on hello.txt
	 */
	result = libfsapfs_file_entry_get_identifier(
	          file_entry,
	          &identifier,
	          &error );
	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );
	FSAPFS_TEST_ASSERT_EQUAL_UINT64(
	 "identifier",
	 identifier,
	 (uint64_t) 16 );

	result = libfsapfs_file_entry_get_parent_identifier(
	          file_entry,
	          &identifier,
	          &error );
	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );
	FSAPFS_TEST_ASSERT_EQUAL_UINT64(
	 "identifier",
	 identifier,
	 (uint64_t) 2 );

	result = libfsapfs_file_entry_get_parent_file_entry(
	          file_entry,
	          &parent_entry,
	          &error );
	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );
	result = libfsapfs_file_entry_free(
	          &parent_entry,
	          &error );
	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_file_entry_get_creation_time(
	          file_entry,
	          &posix_time,
	          &error );
	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );
	result = libfsapfs_file_entry_get_modification_time(
	          file_entry,
	          &posix_time,
	          &error );
	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );
	result = libfsapfs_file_entry_get_access_time(
	          file_entry,
	          &posix_time,
	          &error );
	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );
	result = libfsapfs_file_entry_get_inode_change_time(
	          file_entry,
	          &posix_time,
	          &error );
	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );
	result = libfsapfs_file_entry_get_added_time(
	          file_entry,
	          &posix_time,
	          &error );
	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );
	result = libfsapfs_file_entry_get_file_mode(
	          file_entry,
	          &file_mode,
	          &error );
	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );
	result = libfsapfs_file_entry_get_number_of_links(
	          file_entry,
	          &value_32bit,
	          &error );
	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );
	result = libfsapfs_file_entry_get_owner_identifier(
	          file_entry,
	          &value_32bit,
	          &error );
	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );
	result = libfsapfs_file_entry_get_group_identifier(
	          file_entry,
	          &value_32bit,
	          &error );
	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );
	result = libfsapfs_file_entry_get_device_identifier(
	          file_entry,
	          &value_32bit,
	          &error );
	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );
	result = libfsapfs_file_entry_get_device_number(
	          file_entry,
	          &value_32bit,
	          &value_32bit_2,
	          &error );
	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );
	result = libfsapfs_file_entry_get_utf8_name_size(
	          file_entry,
	          &string_size,
	          &error );
	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );
	result = libfsapfs_file_entry_get_utf8_name(
	          file_entry,
	          utf8_buf,
	          64,
	          &error );
	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );
	result = libfsapfs_file_entry_get_utf16_name_size(
	          file_entry,
	          &string_size,
	          &error );
	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );
	result = libfsapfs_file_entry_get_utf16_name(
	          file_entry,
	          utf16_buf,
	          64,
	          &error );
	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );
	result = libfsapfs_file_entry_get_size(
	          file_entry,
	          &size_64bit,
	          &error );
	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );
	FSAPFS_TEST_ASSERT_EQUAL_UINT64(
	 "size_64bit",
	 size_64bit,
	 (uint64_t) 13 );

	/* Read, seek, and extents on hello.txt
	 */
	read_count = libfsapfs_file_entry_read_buffer(
	              file_entry,
	              data_buf,
	              13,
	              &error );
	FSAPFS_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 13 );
	result = memory_compare(
	          data_buf,
	          "Hello, APFS!\n",
	          13 );
	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libfsapfs_file_entry_get_offset(
	          file_entry,
	          &offset,
	          &error );
	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );
	FSAPFS_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) 13 );

	offset = libfsapfs_file_entry_seek_offset(
	          file_entry,
	          7,
	          SEEK_SET,
	          &error );
	FSAPFS_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) 7 );

	read_count = libfsapfs_file_entry_read_buffer_at_offset(
	              file_entry,
	              data_buf,
	              4,
	              7,
	              &error );
	FSAPFS_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 4 );
	result = memory_compare(
	          data_buf,
	          "APFS",
	          4 );
	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libfsapfs_file_entry_get_number_of_extents(
	          file_entry,
	          &count,
	          &error );
	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );
	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "count",
	 count,
	 1 );

	result = libfsapfs_file_entry_get_extent_by_index(
	          file_entry,
	          0,
	          &extent_offset,
	          &extent_size,
	          &extent_flags,
	          &error );
	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Extended attributes on hello.txt
	 */
	result = libfsapfs_file_entry_get_number_of_extended_attributes(
	          file_entry,
	          &count,
	          &error );
	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );
	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "count",
	 count,
	 1 );

	result = libfsapfs_file_entry_has_extended_attribute_by_utf8_name(
	          file_entry,
	          (uint8_t *) "com.test.attr",
	          13,
	          &error );
	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_file_entry_has_extended_attribute_by_utf16_name(
	          file_entry,
	          utf16_attr_name,
	          13,
	          &error );
	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_file_entry_get_extended_attribute_by_index(
	          file_entry,
	          0,
	          &extended_attribute,
	          &error );
	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	read_count = libfsapfs_extended_attribute_read_buffer(
	              extended_attribute,
	              data_buf,
	              5,
	              &error );
	FSAPFS_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 5 );
	result = memory_compare(
	          data_buf,
	          "val12",
	          5 );
	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libfsapfs_extended_attribute_free(
	          &extended_attribute,
	          &error );
	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_file_entry_get_extended_attribute_by_utf8_name(
	          file_entry,
	          (uint8_t *) "com.test.attr",
	          13,
	          &extended_attribute,
	          &error );
	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );
	result = libfsapfs_extended_attribute_free(
	          &extended_attribute,
	          &error );
	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_file_entry_get_extended_attribute_by_utf16_name(
	          file_entry,
	          utf16_attr_name,
	          13,
	          &extended_attribute,
	          &error );
	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );
	result = libfsapfs_extended_attribute_free(
	          &extended_attribute,
	          &error );
	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_file_entry_free(
	          &file_entry,
	          &error );
	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Sub-entry by UTF-16 name
	 */
	result = libfsapfs_file_entry_get_sub_file_entry_by_utf16_name(
	          root_entry,
	          utf16_file_name,
	          9,
	          &file_entry,
	          &error );
	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );
	result = libfsapfs_file_entry_free(
	          &file_entry,
	          &error );
	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_file_entry_free(
	          &root_entry,
	          &error );
	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Symlink target on /link.txt
	 */
	result = libfsapfs_volume_get_file_entry_by_utf8_path(
	          volume,
	          (uint8_t *) "/link.txt",
	          9,
	          &file_entry,
	          &error );
	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_file_entry_get_utf8_symbolic_link_target_size(
	          file_entry,
	          &string_size,
	          &error );
	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );
	FSAPFS_TEST_ASSERT_EQUAL_SIZE(
	 "string_size",
	 string_size,
	 (size_t) 10 );

	result = libfsapfs_file_entry_get_utf8_symbolic_link_target(
	          file_entry,
	          utf8_buf,
	          64,
	          &error );
	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_file_entry_get_utf16_symbolic_link_target_size(
	          file_entry,
	          &string_size,
	          &error );
	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_file_entry_get_utf16_symbolic_link_target(
	          file_entry,
	          utf16_buf,
	          64,
	          &error );
	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_file_entry_free(
	          &file_entry,
	          &error );
	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Lookup by identifier, nested UTF-8/UTF-16 paths, and missing paths
	 */
	result = libfsapfs_volume_get_file_entry_by_identifier(
	          volume,
	          16,
	          &file_entry,
	          &error );
	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test file_entry invalid-argument error paths
	 */
	result = libfsapfs_file_entry_get_identifier(
	          file_entry,
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );
	result = libfsapfs_file_entry_get_parent_identifier(
	          file_entry,
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );
	result = libfsapfs_file_entry_get_parent_file_entry(
	          file_entry,
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );
	result = libfsapfs_file_entry_get_creation_time(
	          file_entry,
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );
	result = libfsapfs_file_entry_get_modification_time(
	          file_entry,
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );
	result = libfsapfs_file_entry_get_access_time(
	          file_entry,
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );
	result = libfsapfs_file_entry_get_inode_change_time(
	          file_entry,
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );
	result = libfsapfs_file_entry_get_added_time(
	          file_entry,
	          &posix_time,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );
	result = libfsapfs_file_entry_get_file_mode(
	          file_entry,
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );
	result = libfsapfs_file_entry_get_number_of_links(
	          file_entry,
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );
	result = libfsapfs_file_entry_get_owner_identifier(
	          file_entry,
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );
	result = libfsapfs_file_entry_get_group_identifier(
	          file_entry,
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );
	result = libfsapfs_file_entry_get_device_identifier(
	          file_entry,
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );
	result = libfsapfs_file_entry_get_device_number(
	          file_entry,
	          NULL,
	          &value_32bit_2,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );
	result = libfsapfs_file_entry_get_utf8_name_size(
	          file_entry,
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );
	result = libfsapfs_file_entry_get_utf8_name(
	          file_entry,
	          NULL,
	          64,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );
	result = libfsapfs_file_entry_get_utf16_name_size(
	          file_entry,
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );
	result = libfsapfs_file_entry_get_utf16_name(
	          file_entry,
	          NULL,
	          64,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );
	result = libfsapfs_file_entry_get_utf8_symbolic_link_target_size(
	          file_entry,
	          &string_size,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );
	result = libfsapfs_file_entry_get_utf8_symbolic_link_target(
	          file_entry,
	          utf8_buf,
	          64,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );
	result = libfsapfs_file_entry_get_utf16_symbolic_link_target_size(
	          file_entry,
	          &string_size,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );
	result = libfsapfs_file_entry_get_utf16_symbolic_link_target(
	          file_entry,
	          utf16_buf,
	          64,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );
	result = libfsapfs_file_entry_get_number_of_extended_attributes(
	          file_entry,
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );
	result = libfsapfs_file_entry_get_extended_attribute_by_index(
	          file_entry,
	          -1,
	          &extended_attribute,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );
	result = libfsapfs_file_entry_has_extended_attribute_by_utf8_name(
	          file_entry,
	          (uint8_t *) "no.such.attr",
	          12,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );
	result = libfsapfs_file_entry_get_extended_attribute_by_utf8_name(
	          file_entry,
	          (uint8_t *) "no.such.attr",
	          12,
	          &extended_attribute,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );
	result = libfsapfs_file_entry_get_number_of_sub_file_entries(
	          file_entry,
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );
	result = libfsapfs_file_entry_get_sub_file_entry_by_index(
	          file_entry,
	          -1,
	          &sub_entry,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );
	read_count = libfsapfs_file_entry_read_buffer(
	              file_entry,
	              NULL,
	              13,
	              &error );

	FSAPFS_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );
	libcerror_error_free(
	 &error );
	read_count = libfsapfs_file_entry_read_buffer_at_offset(
	              file_entry,
	              NULL,
	              13,
	              0,
	              &error );

	FSAPFS_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );
	libcerror_error_free(
	 &error );
	offset = libfsapfs_file_entry_seek_offset(
	          file_entry,
	          -1,
	          SEEK_SET,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) -1 );
	libcerror_error_free(
	 &error );
	result = libfsapfs_file_entry_get_offset(
	          file_entry,
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );
	result = libfsapfs_file_entry_get_size(
	          file_entry,
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );
	result = libfsapfs_file_entry_get_number_of_extents(
	          file_entry,
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );
	result = libfsapfs_file_entry_get_extent_by_index(
	          file_entry,
	          -1,
	          &extent_offset,
	          &extent_size,
	          &extent_flags,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );

	result = libfsapfs_file_entry_free(
	          &file_entry,
	          &error );
	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test volume password setters and error cases
	 */
	result = libfsapfs_volume_set_utf8_password(
	          volume,
	          (uint8_t *) "password",
	          8,
	          &error );
	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_volume_set_utf16_password(
	          volume,
	          utf16_file_name,
	          9,
	          &error );
	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_volume_set_utf8_recovery_password(
	          volume,
	          (uint8_t *) "AAAA-BBBB-CCCC-DDDD-EEEE-FFFF",
	          29,
	          &error );
	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_volume_set_utf16_recovery_password(
	          volume,
	          utf16_file_name,
	          9,
	          &error );
	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_volume_set_utf8_password(
	          NULL,
	          (uint8_t *) "p",
	          1,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );
	result = libfsapfs_volume_set_utf8_password(
	          volume,
	          NULL,
	          1,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );
	result = libfsapfs_volume_set_utf16_password(
	          NULL,
	          utf16_file_name,
	          1,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );
	result = libfsapfs_volume_set_utf16_password(
	          volume,
	          NULL,
	          1,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );
	result = libfsapfs_volume_set_utf8_recovery_password(
	          NULL,
	          (uint8_t *) "p",
	          1,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );
	result = libfsapfs_volume_set_utf8_recovery_password(
	          volume,
	          NULL,
	          1,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );
	result = libfsapfs_volume_set_utf16_recovery_password(
	          NULL,
	          utf16_file_name,
	          1,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );
	result = libfsapfs_volume_set_utf16_recovery_password(
	          volume,
	          NULL,
	          1,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );

	result = libfsapfs_volume_is_locked(
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );
	result = libfsapfs_volume_unlock(
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );
	result = libfsapfs_volume_get_features_flags(
	          NULL,
	          &compat_flags,
	          &incompat_flags,
	          &ro_compat_flags,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );
	result = libfsapfs_volume_get_size(
	          NULL,
	          &size_64bit,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );
	result = libfsapfs_volume_get_identifier(
	          NULL,
	          uuid_data,
	          16,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );
	result = libfsapfs_volume_get_utf8_name_size(
	          NULL,
	          &string_size,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );
	result = libfsapfs_volume_get_utf8_name(
	          NULL,
	          utf8_buf,
	          64,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );
	result = libfsapfs_volume_get_utf16_name_size(
	          NULL,
	          &string_size,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );
	result = libfsapfs_volume_get_utf16_name(
	          NULL,
	          utf16_buf,
	          64,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );
	result = libfsapfs_volume_get_next_file_entry_identifier(
	          NULL,
	          &identifier,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );
	result = libfsapfs_volume_get_root_directory(
	          NULL,
	          &root_entry,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );
	result = libfsapfs_volume_get_file_entry_by_identifier(
	          NULL,
	          16,
	          &file_entry,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );
	result = libfsapfs_volume_get_file_entry_by_utf8_path(
	          NULL,
	          (uint8_t *) "/",
	          1,
	          &file_entry,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );
	result = libfsapfs_volume_get_file_entry_by_utf16_path(
	          NULL,
	          utf16_nested_path,
	          1,
	          &file_entry,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );
	result = libfsapfs_volume_get_number_of_snapshots(
	          NULL,
	          &count,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );
	result = libfsapfs_volume_get_snapshot_by_index(
	          NULL,
	          0,
	          &snapshot,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );
	result = libfsapfs_volume_get_snapshot_by_index(
	          volume,
	          -1,
	          &snapshot,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );

	/* Test container error cases and signal_abort
	 */
	result = libfsapfs_container_signal_abort(
	          container,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );
	result = libfsapfs_container_signal_abort(
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );
	result = libfsapfs_container_is_locked(
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );
	result = libfsapfs_container_get_size(
	          NULL,
	          &size_64bit,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );
	result = libfsapfs_container_get_size(
	          container,
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );
	result = libfsapfs_container_get_identifier(
	          NULL,
	          uuid_data,
	          16,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );
	result = libfsapfs_container_get_identifier(
	          container,
	          NULL,
	          16,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );
	result = libfsapfs_container_get_number_of_volumes(
	          NULL,
	          &count,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );
	result = libfsapfs_container_get_number_of_volumes(
	          container,
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );
	result = libfsapfs_container_get_volume_by_index(
	          NULL,
	          0,
	          &volume,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );
	result = libfsapfs_container_get_volume_by_index(
	          container,
	          -1,
	          &volume,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );
	result = libfsapfs_container_get_volume_by_index(
	          container,
	          1,
	          &volume,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );

	result = libfsapfs_volume_get_file_entry_by_identifier(
	          volume,
	          9999,
	          &file_entry,
	          &error );
	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libfsapfs_volume_get_file_entry_by_utf8_path(
	          volume,
	          (uint8_t *) "/subdir/nested.txt",
	          18,
	          &file_entry,
	          &error );
	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );
	result = libfsapfs_file_entry_free(
	          &file_entry,
	          &error );
	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_volume_get_file_entry_by_utf8_path(
	          volume,
	          (uint8_t *) "/missing",
	          8,
	          &file_entry,
	          &error );
	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libfsapfs_volume_get_file_entry_by_utf16_path(
	          volume,
	          utf16_nested_path,
	          18,
	          &file_entry,
	          &error );
	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );
	result = libfsapfs_file_entry_free(
	          &file_entry,
	          &error );
	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_volume_get_file_entry_by_utf16_path(
	          volume,
	          utf16_missing_path,
	          8,
	          &file_entry,
	          &error );
	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Clean up
	 */
	result = libfsapfs_volume_free(
	          &volume,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_container_close(
	          container,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libfsapfs_container_free(
	          &container,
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

	return(
	 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( extended_attribute != NULL )
	{
		libfsapfs_extended_attribute_free(
		 &extended_attribute,
		 NULL );
	}
	if( parent_entry != NULL )
	{
		libfsapfs_file_entry_free(
		 &parent_entry,
		 NULL );
	}
	if( sub_entry != NULL )
	{
		libfsapfs_file_entry_free(
		 &sub_entry,
		 NULL );
	}
	if( file_entry != NULL )
	{
		libfsapfs_file_entry_free(
		 &file_entry,
		 NULL );
	}
	if( root_entry != NULL )
	{
		libfsapfs_file_entry_free(
		 &root_entry,
		 NULL );
	}
	if( snapshot != NULL )
	{
		libfsapfs_snapshot_free(
		 &snapshot,
		 NULL );
	}
	if( volume != NULL )
	{
		libfsapfs_volume_free(
		 &volume,
		 NULL );
	}
	if( container != NULL )
	{
		libfsapfs_container_free(
		 &container,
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
	return(
	 0 );
}

/* Tests rwlock and memory fault injection paths on libfsapfs_container
 * Returns 1 if successful or 0 if not
 */
int fsapfs_test_container_fault_injection(
     void )
{
	uint8_t identifier[ 16 ];

	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	libfsapfs_container_t *container = NULL;
	libfsapfs_volume_t *volume       = NULL;
	uint8_t *image                   = NULL;
	int result                       = 0;

#if defined( HAVE_FSAPFS_TEST_RWLOCK_HOOK )
	size64_t size_64bit              = 0;
	int count                        = 0;
	int mode                         = 0;
#endif

#if defined( HAVE_FSAPFS_TEST_RWLOCK_HOOK ) || defined( HAVE_FSAPFS_TEST_MEMORY )
	int test_number                  = 0;
#endif

	image = (uint8_t *) memory_allocate(
	                     FSAPFS_TEST_SYNTHETIC_IMAGE_SIZE );

	FSAPFS_TEST_ASSERT_IS_NOT_NULL(
	 "image",
	 image );

	result = fsapfs_test_synthetic_image_build(
	          image,
	          FSAPFS_TEST_SYNTHETIC_IMAGE_SIZE );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = fsapfs_test_open_file_io_handle(
	          &file_io_handle,
	          image,
	          FSAPFS_TEST_SYNTHETIC_IMAGE_SIZE,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

#if defined( HAVE_FSAPFS_TEST_MEMORY )
	/* Test container_open_file_io_handle across malloc attempts 0..60
	 */
	for( test_number = 0;
	     test_number < 60;
	     test_number++ )
	{
		result = libfsapfs_container_initialize(
		          &container,
		          &error );

		FSAPFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		fsapfs_test_malloc_attempts_before_fail = test_number;
		libfsapfs_container_open_file_io_handle(
		 container,
		 file_io_handle,
		 LIBFSAPFS_OPEN_READ,
		 &error );
		fsapfs_test_malloc_attempts_before_fail = -1;

		if( error != NULL )
		{
			libcerror_error_free(
			 &error );
		}
		libfsapfs_container_close(
		 container,
		 NULL );
		libfsapfs_container_free(
		 &container,
		 NULL );
	}
#endif /* defined( HAVE_FSAPFS_TEST_MEMORY ) */

	result = libfsapfs_container_initialize(
	          &container,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsapfs_container_open_file_io_handle(
	          container,
	          file_io_handle,
	          LIBFSAPFS_OPEN_READ,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Error cases for get_identifier and get_volume_by_index
	 */
	result = libfsapfs_container_get_identifier(
	          NULL,
	          identifier,
	          16,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_container_get_identifier(
	          container,
	          NULL,
	          16,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_container_get_identifier(
	          container,
	          identifier,
	          8,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_container_get_volume_by_index(
	          NULL,
	          0,
	          &volume,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_container_get_volume_by_index(
	          container,
	          0,
	          NULL,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_container_get_volume_by_index(
	          container,
	          -1,
	          &volume,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsapfs_container_get_volume_by_index(
	          container,
	          99,
	          &volume,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

#if defined( HAVE_FSAPFS_TEST_RWLOCK_HOOK )
	for( mode = 0;
	     mode < 3;
	     mode++ )
	{
		for( test_number = 0;
		     test_number < 6;
		     test_number++ )
		{
			if( mode == 0 )
			{
				fsapfs_test_pthread_rwlock_rdlock_attempts_before_fail = 0;
			}
			else if( mode == 1 )
			{
				fsapfs_test_pthread_rwlock_wrlock_attempts_before_fail = 0;
			}
#if defined( HAVE_PTHREAD_RWLOCK_UNLOCK_HOOK )
			else
			{
				fsapfs_test_pthread_rwlock_unlock_attempts_before_fail = 0;
			}
#endif
			switch( test_number )
			{
				case 0:
					libfsapfs_container_is_locked( container, &error );
					break;
				case 1:
					libfsapfs_container_get_size( container, &size_64bit, &error );
					break;
				case 2:
					libfsapfs_container_get_identifier( container, identifier, 16, &error );
					break;
				case 3:
					libfsapfs_container_get_number_of_volumes( container, &count, &error );
					break;
				case 4:
					libfsapfs_container_get_volume_by_index( container, 0, &volume, &error );
					break;
				case 5:
					libfsapfs_container_signal_abort( container, &error );
					break;
			}
			fsapfs_test_pthread_rwlock_rdlock_attempts_before_fail = -1;
			fsapfs_test_pthread_rwlock_wrlock_attempts_before_fail = -1;
#if defined( HAVE_PTHREAD_RWLOCK_UNLOCK_HOOK )
			fsapfs_test_pthread_rwlock_unlock_attempts_before_fail = -1;
#endif
			if( error != NULL )
			{
				libcerror_error_free(
				 &error );
			}
			if( volume != NULL )
			{
				libfsapfs_volume_free(
				 &volume,
				 NULL );
			}
		}
	}
#endif /* defined( HAVE_FSAPFS_TEST_RWLOCK_HOOK ) */

	result = libfsapfs_container_close(
	          container,
	          &error );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libfsapfs_container_free(
	          &container,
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
	if( volume != NULL )
	{
		libfsapfs_volume_free(
		 &volume,
		 NULL );
	}
	if( container != NULL )
	{
		libfsapfs_container_free(
		 &container,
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

/* The main program
 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
int wmain(
     int argc,
     wchar_t * const argv[] )
#else
int main(
     int argc,
     char * const argv[] )
#endif
{
	libbfio_handle_t *file_io_handle  = NULL;
	libcerror_error_t *error          = NULL;
	libfsapfs_container_t *container  = NULL;
	system_character_t *option_offset = NULL;
	system_character_t *source        = NULL;
	uint8_t *synthetic_image          = NULL;
	system_integer_t option           = 0;
	size_t string_length              = 0;
	off64_t volume_offset             = 0;
	int is_synthetic_source           = 0;
	int result                        = 0;

	while( ( option = fsapfs_test_getopt(
	                   argc,
	                   argv,
	                   _SYSTEM_STRING( "o:p:" ) ) ) != (system_integer_t) -1 )
	{
		switch( option )
		{
			case (system_integer_t) '?':
			default:
				fprintf(
				 stderr,
				 "Invalid argument: %" PRIs_SYSTEM ".\n",
				 argv[ optind - 1 ] );

				return( EXIT_FAILURE );

			case (system_integer_t) 'o':
				option_offset = optarg;

				break;

			case (system_integer_t) 'p':
				break;
		}
	}
	if( optind < argc )
	{
		source = argv[ optind ];
	}
	if( option_offset != NULL )
	{
		string_length = system_string_length(
		                 option_offset );

		result = fsapfs_test_system_string_copy_from_64_bit_in_decimal(
		          option_offset,
		          string_length + 1,
		          (uint64_t *) &volume_offset,
		          &error );

		FSAPFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		FSAPFS_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
#if defined( HAVE_DEBUG_OUTPUT ) && defined( FSAPFS_TEST_CONTAINER_VERBOSE )
	libfsapfs_notify_set_verbose(
	 1 );
	libfsapfs_notify_set_stream(
	 stderr,
	 NULL );
#endif

	FSAPFS_TEST_RUN(
	 "libfsapfs_container_initialize",
	 fsapfs_test_container_initialize );

	FSAPFS_TEST_RUN(
	 "libfsapfs_container_free",
	 fsapfs_test_container_free );

	FSAPFS_TEST_RUN(
	 "libfsapfs_container_read_synthetic",
	 fsapfs_test_container_read_synthetic );

	FSAPFS_TEST_RUN(
	 "libfsapfs_container_fault_injection",
	 fsapfs_test_container_fault_injection );

#if !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 )
	if( source == NULL )
	{
		synthetic_image = (uint8_t *) memory_allocate(
		                               FSAPFS_TEST_SYNTHETIC_IMAGE_SIZE );

		FSAPFS_TEST_ASSERT_IS_NOT_NULL(
		 "synthetic_image",
		 synthetic_image );

		result = fsapfs_test_synthetic_image_build(
		          synthetic_image,
		          FSAPFS_TEST_SYNTHETIC_IMAGE_SIZE );

		FSAPFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = fsapfs_test_synthetic_image_write_file(
		          _SYSTEM_STRING( "fsapfs_test_container.tmp" ),
		          synthetic_image,
		          FSAPFS_TEST_SYNTHETIC_IMAGE_SIZE,
		          &error );

		memory_free(
		 synthetic_image );

		synthetic_image = NULL;

		FSAPFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		source              = _SYSTEM_STRING( "fsapfs_test_container.tmp" );
		is_synthetic_source = 1;
	}
	if( source != NULL )
	{
		result = libbfio_file_range_initialize(
		          &file_io_handle,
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

		string_length = system_string_length(
		                 source );

#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
		result = libbfio_file_range_set_name_wide(
		          file_io_handle,
		          source,
		          string_length,
		          &error );
#else
		result = libbfio_file_range_set_name(
		          file_io_handle,
		          source,
		          string_length,
		          &error );
#endif
		FSAPFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		FSAPFS_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = libbfio_file_range_set(
		          file_io_handle,
		          volume_offset,
		          0,
		          &error );

		FSAPFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		FSAPFS_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = libfsapfs_check_container_signature_file_io_handle(
		          file_io_handle,
		          &error );

		FSAPFS_TEST_ASSERT_NOT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		FSAPFS_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	if( ( result != 0 )
	 && ( volume_offset == 0 ) )
	{
		FSAPFS_TEST_RUN_WITH_ARGS(
		 "libfsapfs_container_open",
		 fsapfs_test_container_open,
		 source );

#if defined( HAVE_WIDE_CHARACTER_TYPE )

		FSAPFS_TEST_RUN_WITH_ARGS(
		 "libfsapfs_container_open_wide",
		 fsapfs_test_container_open_wide,
		 source );

#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

		FSAPFS_TEST_RUN_WITH_ARGS(
		 "libfsapfs_container_open_file_io_handle",
		 fsapfs_test_container_open_file_io_handle,
		 source );

		FSAPFS_TEST_RUN(
		 "libfsapfs_container_close",
		 fsapfs_test_container_close );

		FSAPFS_TEST_RUN_WITH_ARGS(
		 "libfsapfs_container_open_close",
		 fsapfs_test_container_open_close,
		 source );
	}
	if( result != 0 )
	{
		/* Initialize test
		 */
		result = fsapfs_test_container_open_source(
		          &container,
		          file_io_handle,
		          &error );

		FSAPFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		FSAPFS_TEST_ASSERT_IS_NOT_NULL(
		 "container",
		 container );

		FSAPFS_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		FSAPFS_TEST_RUN_WITH_ARGS(
		 "libfsapfs_container_signal_abort",
		 fsapfs_test_container_signal_abort,
		 container );

#if defined( __GNUC__ ) && !defined( LIBFSAPFS_DLL_IMPORT )

		/* TODO: add tests for libfsapfs_internal_container_open_read
		 */

#endif /* defined( __GNUC__ ) && !defined( LIBFSAPFS_DLL_IMPORT ) */

		FSAPFS_TEST_RUN_WITH_ARGS(
		 "libfsapfs_container_get_size",
		 fsapfs_test_container_get_size,
		 container );

		/* TODO: add tests for libfsapfs_container_get_identifier
		 */

		FSAPFS_TEST_RUN_WITH_ARGS(
		 "libfsapfs_container_get_number_of_volumes",
		 fsapfs_test_container_get_number_of_volumes,
		 container );

		/* TODO: add tests for libfsapfs_container_get_volume_by_index
		 */

		/* Clean up
		 */
		result = fsapfs_test_container_close_source(
		          &container,
		          &error );

		FSAPFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );

		FSAPFS_TEST_ASSERT_IS_NULL(
		 "container",
		 container );

		FSAPFS_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = libbfio_handle_free(
		          &file_io_handle,
		          &error );

		FSAPFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		FSAPFS_TEST_ASSERT_IS_NULL(
		 "file_io_handle",
		 file_io_handle );

		FSAPFS_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	if( is_synthetic_source != 0 )
	{
		remove( "fsapfs_test_container.tmp" );
	}
#endif /* !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 ) */

	return( EXIT_SUCCESS );

on_error:
	if( is_synthetic_source != 0 )
	{
		remove( "fsapfs_test_container.tmp" );
	}
	if( synthetic_image != NULL )
	{
		memory_free(
		 synthetic_image );
	}
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( container != NULL )
	{
		fsapfs_test_container_close_source(
		 &container,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	return( EXIT_FAILURE );
}

