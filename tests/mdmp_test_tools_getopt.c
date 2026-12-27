/*
 * Tools getopt functions test program
 *
 * Copyright (C) 2014-2026, Joachim Metz <joachim.metz@gmail.com>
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
#include <memory.h>
#include <narrow_string.h>
#include <system_string.h>
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "mdmp_test_libcerror.h"
#include "mdmp_test_macros.h"
#include "mdmp_test_unused.h"

#include "../mdmptools/mdmptools_getopt.h"

/* Test options containing an option with an argument, an option without an argument,
 * an option without help text and a positional argument
 */
static mdmptools_option_t mdmp_test_tools_getopt_options1[] = {
	{ 'a', "alpha", "The alpha option" },
	{ 'b', NULL, "The beta option" },
	{ 'c', "charlie", NULL },
	{ 0, NULL, "The positional argument" } };

static mdmptools_option_t mdmp_test_tools_getopt_options2[] = {
	{ 'a', "alpha_long_option_name", "The alpha option with a very long help description that wraps over multiple lines in usage output" },
	{ 'd', "delta_long_option_name", "The delta option" },
	{ 'e', "echo_long_option_name", "The echo option" },
	{ 'f', "foxtrot_long_option_name", "The foxtrot option" },
	{ 'g', "golf_long_option_name", "The golf option" },
	{ 'h', NULL, "Shows this help" },
	{ 'v', NULL, "Verbose output" },
	{ 'V', NULL, "Print version" },
	{ 0, "source", "The source file to process" } };

/* Tests the mdmptools_getopt_wrapped_fprint function
 * Returns 1 if successful or 0 if not
 */
int mdmp_test_tools_getopt_wrapped_fprint(
     void )
{
	FILE *stream = NULL;

	/* Test invocation of function only
	 */
	stream = tmpfile();

	MDMP_TEST_ASSERT_IS_NOT_NULL(
	 "stream",
	 stream );

	mdmptools_getopt_wrapped_fprint(
	 NULL,
	 80,
	 0,
	 "",
	 "The text that is wrapped over multiple lines.",
	 narrow_string_length( "The text that is wrapped over multiple lines." ) );

	mdmptools_getopt_wrapped_fprint(
	 stream,
	 80,
	 0,
	 "",
	 NULL,
	 0 );

	mdmptools_getopt_wrapped_fprint(
	 stream,
	 80,
	 0,
	 NULL,
	 "The text that is wrapped over multiple lines.",
	 narrow_string_length( "The text that is wrapped over multiple lines." ) );

	mdmptools_getopt_wrapped_fprint(
	 stream,
	 80,
	 0,
	 "",
	 "The text that is wrapped over multiple lines.",
	 narrow_string_length( "The text that is wrapped over multiple lines." ) );

	mdmptools_getopt_wrapped_fprint(
	 stream,
	 20,
	 0,
	 "  ",
	 "The text that is wrapped over multiple lines using a small maximum line length.",
	 narrow_string_length( "The text that is wrapped over multiple lines using a small maximum line length." ) );

	mdmptools_getopt_wrapped_fprint(
	 stream,
	 80,
	 4,
	 "  ",
	 "The text that is wrapped over multiple lines using a start line index.",
	 narrow_string_length( "The text that is wrapped over multiple lines using a start line index." ) );

	if( stream != NULL )
	{
		fclose(
		 stream );
	}
	return( 1 );

on_error:
	if( stream != NULL )
	{
		fclose(
		 stream );
	}
	return( 0 );
}

/* Tests the mdmptools_getopt_usage_fprint function
 * Returns 1 if successful or 0 if not
 */
int mdmp_test_tools_getopt_usage_fprint(
     void )
{
	FILE *stream = NULL;

	/* Test invocation of function only
	 */
	stream = tmpfile();

	MDMP_TEST_ASSERT_IS_NOT_NULL(
	 "stream",
	 stream );

	mdmptools_getopt_usage_fprint(
	 NULL,
	 "mdmpgetopttest",
	 "The description of the test program.",
	 mdmp_test_tools_getopt_options1,
	 sizeof( mdmp_test_tools_getopt_options1 ) / sizeof( mdmptools_option_t ) );

	mdmptools_getopt_usage_fprint(
	 stream,
	 NULL,
	 "The description of the test program.",
	 mdmp_test_tools_getopt_options1,
	 sizeof( mdmp_test_tools_getopt_options1 ) / sizeof( mdmptools_option_t ) );

	mdmptools_getopt_usage_fprint(
	 stream,
	 "mdmpgetopttest",
	 "The description of the test program.",
	 NULL,
	 0 );

	mdmptools_getopt_usage_fprint(
	 stream,
	 "mdmpgetopttest",
	 NULL,
	 mdmp_test_tools_getopt_options1,
	 sizeof( mdmp_test_tools_getopt_options1 ) / sizeof( mdmptools_option_t ) );

	mdmptools_getopt_usage_fprint(
	 stream,
	 "mdmpgetopttest",
	 "The description of the test program.",
	 mdmp_test_tools_getopt_options1,
	 sizeof( mdmp_test_tools_getopt_options1 ) / sizeof( mdmptools_option_t ) );

	mdmptools_getopt_usage_fprint(
	 stream,
	 "mdmpgetopttest",
	 "The description of the test program.",
	 mdmp_test_tools_getopt_options1,
	 0 );

	mdmptools_getopt_usage_fprint(
	 stream,
	 "mdmpgetopttest",
	 "The description of the test program.",
	 mdmp_test_tools_getopt_options2,
	 sizeof( mdmp_test_tools_getopt_options2 ) / sizeof( mdmptools_option_t ) );

	if( stream != NULL )
	{
		fclose(
		 stream );
	}
	return( 1 );

on_error:
	if( stream != NULL )
	{
		fclose(
		 stream );
	}
	return( 0 );
}

/* Tests the mdmptools_getopt_get_options_string function
 * Returns 1 if successful or 0 if not
 */
int mdmp_test_tools_getopt_get_options_string(
     void )
{
	const system_character_t expected_options_string[] = { 'a', ':', 'b', 0 };
	system_character_t options_string[ 16 ]            = { 0 };
	int result                                         = 0;

	/* Test error cases
	 */
	result = mdmptools_getopt_get_options_string(
	          NULL,
	          0,
	          options_string,
	          sizeof( options_string ) / sizeof( system_character_t ) );

	MDMP_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	result = mdmptools_getopt_get_options_string(
	          mdmp_test_tools_getopt_options1,
	          sizeof( mdmp_test_tools_getopt_options1 ) / sizeof( mdmptools_option_t ),
	          NULL,
	          0 );

	MDMP_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	result = mdmptools_getopt_get_options_string(
	          mdmp_test_tools_getopt_options1,
	          sizeof( mdmp_test_tools_getopt_options1 ) / sizeof( mdmptools_option_t ),
	          options_string,
	          1 );

	MDMP_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	result = mdmptools_getopt_get_options_string(
	          mdmp_test_tools_getopt_options1,
	          sizeof( mdmp_test_tools_getopt_options1 ) / sizeof( mdmptools_option_t ),
	          options_string,
	          3 );

	MDMP_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	result = mdmptools_getopt_get_options_string(
	          mdmp_test_tools_getopt_options1,
	          sizeof( mdmp_test_tools_getopt_options1 ) / sizeof( mdmptools_option_t ),
	          options_string,
	          2 );

	MDMP_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	/* Test regular cases
	 */
	result = mdmptools_getopt_get_options_string(
	          mdmp_test_tools_getopt_options1,
	          sizeof( mdmp_test_tools_getopt_options1 ) / sizeof( mdmptools_option_t ),
	          options_string,
	          sizeof( options_string ) / sizeof( system_character_t ) );

	MDMP_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = memory_compare(
	          options_string,
	          expected_options_string,
	          sizeof( expected_options_string ) );

	MDMP_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = mdmptools_getopt_get_options_string(
	          mdmp_test_tools_getopt_options1,
	          0,
	          options_string,
	          sizeof( options_string ) / sizeof( system_character_t ) );

	MDMP_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	return( 1 );

on_error:
	return( 0 );
}

/* The main program
 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
int wmain(
     int argc MDMP_TEST_ATTRIBUTE_UNUSED,
     wchar_t * const argv[] MDMP_TEST_ATTRIBUTE_UNUSED )
#else
int main(
     int argc MDMP_TEST_ATTRIBUTE_UNUSED,
     char * const argv[] MDMP_TEST_ATTRIBUTE_UNUSED )
#endif
{
	MDMP_TEST_UNREFERENCED_PARAMETER( argc )
	MDMP_TEST_UNREFERENCED_PARAMETER( argv )

	MDMP_TEST_RUN(
	 "mdmptools_getopt_wrapped_fprint",
	 mdmp_test_tools_getopt_wrapped_fprint );

	MDMP_TEST_RUN(
	 "mdmptools_getopt_usage_fprint",
	 mdmp_test_tools_getopt_usage_fprint );

	MDMP_TEST_RUN(
	 "mdmptools_getopt_get_options_string",
	 mdmp_test_tools_getopt_get_options_string );

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}