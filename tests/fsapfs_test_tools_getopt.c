/*
 * Tools getopt functions test program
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
#include <narrow_string.h>
#include <system_string.h>
#include <types.h>
#include <wide_string.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "fsapfs_test_macros.h"
#include "fsapfs_test_unused.h"

#include "../fsapfstools/fsapfstools_getopt.h"

/* The test options used by the tests
 */
static const fsapfstools_option_t fsapfs_test_tools_getopt_options[] =
{
	{ 'B', "bodyfile", "Output file system information as a bodyfile" },
	{ 'E', "identifier", "Show information about a specific file system entry" },
	{ 'F', "path", "Show information about a specific file system entry by path" },
	{ 'f', "file_system_index", "Show information about a specific file system" },
	{ 'h', NULL, "Shows this help" },
	{ 'o', "offset", "Specify the volume offset in bytes" },
	{ 'p', "password", "Specify the password" },
	{ 'r', "recovery_password", "Specify the recovery password" },
	{ 'v', NULL, "Verbose output to stderr" },
	{ 'V', NULL, "Print version" },
	{ 'x', NULL, NULL },
	{ 0, "source", "The source file" },
	{ 0, "mount_point", "The directory to serve as mount point" },
};

#if !defined( HAVE_GETOPT )

/* Tests the fsapfstools_getopt function
 * Returns 1 if successful or 0 if not
 */
int fsapfs_test_tools_getopt(
     void )
{
	system_character_t *argv1[ 6 ] = {
		_SYSTEM_STRING( "fsapfstest" ),
		_SYSTEM_STRING( "-hv" ),
		_SYSTEM_STRING( "-o123" ),
		_SYSTEM_STRING( "-p" ),
		_SYSTEM_STRING( "secret" ),
		_SYSTEM_STRING( "source.raw" ) };
	system_character_t *argv2[ 3 ] = {
		_SYSTEM_STRING( "fsapfstest" ),
		_SYSTEM_STRING( "--" ),
		_SYSTEM_STRING( "source.raw" ) };
	system_character_t *argv3[ 2 ] = {
		_SYSTEM_STRING( "fsapfstest" ),
		_SYSTEM_STRING( "" ) };
	system_character_t *argv4[ 2 ] = {
		_SYSTEM_STRING( "fsapfstest" ),
		_SYSTEM_STRING( "-z" ) };
	system_character_t *argv5[ 2 ] = {
		_SYSTEM_STRING( "fsapfstest" ),
		_SYSTEM_STRING( "-o" ) };
	system_integer_t option        = 0;
	int result                     = 0;

	/* Test grouped flags, attached argument, separate argument, and positional stop
	 */
	optind = 1;
	optarg = NULL;

	option = fsapfstools_getopt(
	          6,
	          argv1,
	          _SYSTEM_STRING( "hvo:p:" ) );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "option",
	 (int) option,
	 (int) 'h' );

	option = fsapfstools_getopt(
	          6,
	          argv1,
	          _SYSTEM_STRING( "hvo:p:" ) );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "option",
	 (int) option,
	 (int) 'v' );

	option = fsapfstools_getopt(
	          6,
	          argv1,
	          _SYSTEM_STRING( "hvo:p:" ) );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "option",
	 (int) option,
	 (int) 'o' );

	FSAPFS_TEST_ASSERT_IS_NOT_NULL(
	 "optarg",
	 optarg );

	result = system_string_compare(
	          optarg,
	          _SYSTEM_STRING( "123" ),
	          3 );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	option = fsapfstools_getopt(
	          6,
	          argv1,
	          _SYSTEM_STRING( "hvo:p:" ) );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "option",
	 (int) option,
	 (int) 'p' );

	FSAPFS_TEST_ASSERT_IS_NOT_NULL(
	 "optarg",
	 optarg );

	result = system_string_compare(
	          optarg,
	          _SYSTEM_STRING( "secret" ),
	          6 );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	option = fsapfstools_getopt(
	          6,
	          argv1,
	          _SYSTEM_STRING( "hvo:p:" ) );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "option",
	 (int) option,
	 -1 );

	/* Test end of arguments
	 */
	optind = 6;

	option = fsapfstools_getopt(
	          6,
	          argv1,
	          _SYSTEM_STRING( "hvo:p:" ) );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "option",
	 (int) option,
	 -1 );

	/* Test double dash '--'
	 */
	optind = 1;

	option = fsapfstools_getopt(
	          3,
	          argv2,
	          _SYSTEM_STRING( "hv" ) );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "option",
	 (int) option,
	 -1 );

	/* Test empty argument string
	 */
	optind = 1;

	option = fsapfstools_getopt(
	          2,
	          argv3,
	          _SYSTEM_STRING( "hv" ) );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "option",
	 (int) option,
	 -1 );

	/* Test unknown option
	 */
	optind = 1;

	option = fsapfstools_getopt(
	          2,
	          argv4,
	          _SYSTEM_STRING( "hv" ) );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "option",
	 (int) option,
	 (int) '?' );

	/* Test missing option argument
	 */
	optind = 1;

	option = fsapfstools_getopt(
	          2,
	          argv5,
	          _SYSTEM_STRING( "o:" ) );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "option",
	 (int) option,
	 (int) ':' );

	optind = 1;
	optarg = NULL;

	return( 1 );

on_error:
	return( 0 );
}

#endif /* !defined( HAVE_GETOPT ) */

/* Tests the fsapfstools_getopt_get_options_string function
 * Returns 1 if successful or 0 if not
 */
int fsapfs_test_tools_getopt_get_options_string(
     void )
{
	system_character_t options_string[ 32 ];

	size_t options_string_length = 0;
	int result                   = 0;

	/* Test regular cases
	 */
	result = fsapfstools_getopt_get_options_string(
	          fsapfs_test_tools_getopt_options,
	          13,
	          options_string,
	          32 );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	options_string_length = system_string_length(
	                         options_string );

	FSAPFS_TEST_ASSERT_EQUAL_SIZE(
	 "options_string_length",
	 options_string_length,
	 (size_t) 17 );

	result = system_string_compare(
	          options_string,
	          _SYSTEM_STRING( "B:E:F:f:ho:p:r:vV" ),
	          17 );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test without options
	 */
	result = fsapfstools_getopt_get_options_string(
	          fsapfs_test_tools_getopt_options,
	          0,
	          options_string,
	          32 );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSAPFS_TEST_ASSERT_EQUAL_UINT8(
	 "options_string[ 0 ]",
	 (uint8_t) options_string[ 0 ],
	 0 );

	/* Test error cases
	 */
	result = fsapfstools_getopt_get_options_string(
	          NULL,
	          13,
	          options_string,
	          32 );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	result = fsapfstools_getopt_get_options_string(
	          fsapfs_test_tools_getopt_options,
	          13,
	          NULL,
	          32 );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	result = fsapfstools_getopt_get_options_string(
	          fsapfs_test_tools_getopt_options,
	          13,
	          options_string,
	          0 );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	result = fsapfstools_getopt_get_options_string(
	          fsapfs_test_tools_getopt_options,
	          13,
	          options_string,
	          1 );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	result = fsapfstools_getopt_get_options_string(
	          fsapfs_test_tools_getopt_options,
	          13,
	          options_string,
	          17 );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	return( 1 );

on_error:
	return( 0 );
}

/* Tests the fsapfstools_getopt_wrapped_fprint function
 * Returns 1 if successful or 0 if not
 */
int fsapfs_test_tools_getopt_wrapped_fprint(
     void )
{
	char buffer[ 256 ];

	FILE *file_stream   = NULL;
	size_t read_count   = 0;
	size_t iterator     = 0;
	int number_of_lines = 0;
	int result          = 0;

	/* Test error cases
	 * The function should return without printing anything
	 */
	fsapfstools_getopt_wrapped_fprint(
	 NULL,
	 20,
	 0,
	 "",
	 "The quick brown fox",
	 19 );

	fsapfstools_getopt_wrapped_fprint(
	 stdout,
	 0,
	 0,
	 "",
	 "The quick brown fox",
	 19 );

	fsapfstools_getopt_wrapped_fprint(
	 stdout,
	 20,
	 -1,
	 "",
	 "The quick brown fox",
	 19 );

	fsapfstools_getopt_wrapped_fprint(
	 stdout,
	 20,
	 20,
	 "",
	 "The quick brown fox",
	 19 );

	fsapfstools_getopt_wrapped_fprint(
	 stdout,
	 20,
	 0,
	 "",
	 NULL,
	 0 );

	fsapfstools_getopt_wrapped_fprint(
	 stdout,
	 20,
	 0,
	 NULL,
	 "The quick brown fox",
	 19 );

	/* Test wrapping text without indentation
	 */
	file_stream = file_stream_open(
	               _SYSTEM_STRING( "fsapfs_test_tools_getopt.log" ),
	               FILE_STREAM_OPEN_WRITE );

	FSAPFS_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	fsapfstools_getopt_wrapped_fprint(
	 file_stream,
	 20,
	 0,
	 "",
	 "The quick brown fox jumps over the lazy dog",
	 43 );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	file_stream = file_stream_open(
	               _SYSTEM_STRING( "fsapfs_test_tools_getopt.log" ),
	               FILE_STREAM_OPEN_READ );

	FSAPFS_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	read_count = file_stream_read(
	              file_stream,
	              buffer,
	              sizeof( buffer ) );

	FSAPFS_TEST_ASSERT_GREATER_THAN_INT(
	 "read_count",
	 (int) read_count,
	 0 );

	result = narrow_string_compare(
	          buffer,
	          "The quick brown fox",
	          19 );

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	for( iterator = 0;
	     iterator < read_count;
	     iterator++ )
	{
		if( buffer[ iterator ] == '\n' )
		{
			number_of_lines++;
		}
	}
	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "number_of_lines",
	 number_of_lines,
	 3 );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test wrapping text with indentation
	 */
	file_stream = file_stream_open(
	               _SYSTEM_STRING( "fsapfs_test_tools_getopt.log" ),
	               FILE_STREAM_OPEN_WRITE );

	FSAPFS_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	fsapfstools_getopt_wrapped_fprint(
	 file_stream,
	 20,
	 4,
	 "\t",
	 "The quick brown fox jumps over the lazy dog",
	 43 );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	file_stream = file_stream_open(
	               _SYSTEM_STRING( "fsapfs_test_tools_getopt.log" ),
	               FILE_STREAM_OPEN_READ );

	FSAPFS_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	read_count = file_stream_read(
	              file_stream,
	              buffer,
	              sizeof( buffer ) );

	FSAPFS_TEST_ASSERT_GREATER_THAN_INT(
	 "read_count",
	 (int) read_count,
	 0 );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	remove(
	 "fsapfs_test_tools_getopt.log" );

	return( 1 );

on_error:
	if( file_stream != NULL )
	{
		file_stream_close(
		 file_stream );
	}
	remove(
	 "fsapfs_test_tools_getopt.log" );

	return( 0 );
}

/* Tests the fsapfstools_getopt_usage_fprint function
 * Returns 1 if successful or 0 if not
 */
int fsapfs_test_tools_getopt_usage_fprint(
     void )
{
	char buffer[ 2048 ];

	FILE *file_stream   = NULL;
	char *search_result = NULL;
	size_t read_count   = 0;
	int result          = 0;

	/* Test error cases
	 * The function should return without printing anything
	 */
	fsapfstools_getopt_usage_fprint(
	 NULL,
	 "fsapfstest",
	 "Test description",
	 fsapfs_test_tools_getopt_options,
	 13 );

	fsapfstools_getopt_usage_fprint(
	 stdout,
	 NULL,
	 "Test description",
	 fsapfs_test_tools_getopt_options,
	 13 );

	fsapfstools_getopt_usage_fprint(
	 stdout,
	 "fsapfstest",
	 "Test description",
	 NULL,
	 13 );

	/* Test printing the usage information
	 */
	file_stream = file_stream_open(
	               _SYSTEM_STRING( "fsapfs_test_tools_getopt.log" ),
	               FILE_STREAM_OPEN_WRITE );

	FSAPFS_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	fsapfstools_getopt_usage_fprint(
	 file_stream,
	 "fsapfstest",
	 "Test description",
	 fsapfs_test_tools_getopt_options,
	 13 );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	file_stream = file_stream_open(
	               _SYSTEM_STRING( "fsapfs_test_tools_getopt.log" ),
	               FILE_STREAM_OPEN_READ );

	FSAPFS_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	read_count = file_stream_read(
	              file_stream,
	              buffer,
	              sizeof( buffer ) - 1 );

	FSAPFS_TEST_ASSERT_GREATER_THAN_INT(
	 "read_count",
	 (int) read_count,
	 0 );

	buffer[ read_count ] = 0;

	search_result = narrow_string_search_string(
	                 buffer,
	                 "Usage:",
	                 6 );

	FSAPFS_TEST_ASSERT_IS_NOT_NULL(
	 "usage",
	 search_result );

	search_result = narrow_string_search_string(
	                 buffer,
	                 "bodyfile",
	                 8 );

	FSAPFS_TEST_ASSERT_IS_NOT_NULL(
	 "bodyfile",
	 search_result );

	search_result = narrow_string_search_string(
	                 buffer,
	                 "source",
	                 6 );

	FSAPFS_TEST_ASSERT_IS_NOT_NULL(
	 "source",
	 search_result );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	FSAPFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	remove(
	 "fsapfs_test_tools_getopt.log" );

	return( 1 );

on_error:
	if( file_stream != NULL )
	{
		file_stream_close(
		 file_stream );
	}
	remove(
	 "fsapfs_test_tools_getopt.log" );

	return( 0 );
}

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

#if !defined( HAVE_GETOPT )

	FSAPFS_TEST_RUN(
	 "fsapfstools_getopt",
	 fsapfs_test_tools_getopt );

#endif /* !defined( HAVE_GETOPT ) */

	FSAPFS_TEST_RUN(
	 "fsapfstools_getopt_get_options_string",
	 fsapfs_test_tools_getopt_get_options_string );

	FSAPFS_TEST_RUN(
	 "fsapfstools_getopt_wrapped_fprint",
	 fsapfs_test_tools_getopt_wrapped_fprint );

	FSAPFS_TEST_RUN(
	 "fsapfstools_getopt_usage_fprint",
	 fsapfs_test_tools_getopt_usage_fprint );

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
