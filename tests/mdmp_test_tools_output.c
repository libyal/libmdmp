/*
 * Tools output functions test program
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
#include <file_stream.h>
#include <types.h>

#if defined( HAVE_IO_H ) || defined( WINAPI )
#include <io.h>
#endif

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "mdmp_test_libcerror.h"
#include "mdmp_test_macros.h"
#include "mdmp_test_unused.h"

#include "../mdmptools/mdmptools_output.h"

/* Tests the mdmptools_output_initialize function
 * Returns 1 if successful or 0 if not
 */
int mdmp_test_tools_output_initialize(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	result = mdmptools_output_initialize(
	          _IONBF,
	          &error );

	MDMP_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MDMP_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = mdmptools_output_initialize(
	          _IOLBF,
	          &error );

	MDMP_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MDMP_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = mdmptools_output_initialize(
	          _IOFBF,
	          &error );

	MDMP_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MDMP_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = mdmptools_output_initialize(
	          42,
	          &error );

	MDMP_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	MDMP_TEST_ASSERT_IS_NOT_NULL(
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

/* Tests the mdmptools_output_copyright_fprint function
 * Returns 1 if successful or 0 if not
 */
int mdmp_test_tools_output_copyright_fprint(
     void )
{
	FILE *stream = NULL;

	/* Test invocation of function only
	 */
	stream = tmpfile();

	MDMP_TEST_ASSERT_IS_NOT_NULL(
	 "stream",
	 stream );

	mdmptools_output_copyright_fprint(
	 NULL );

	mdmptools_output_copyright_fprint(
	 stream );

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

/* Tests the mdmptools_output_version_fprint function
 * Returns 1 if successful or 0 if not
 */
int mdmp_test_tools_output_version_fprint(
     void )
{
	FILE *stream = NULL;

	/* Test invocation of function only
	 */
	stream = tmpfile();

	MDMP_TEST_ASSERT_IS_NOT_NULL(
	 "stream",
	 stream );

	mdmptools_output_version_fprint(
	 NULL,
	 "mdmpinfo" );

	mdmptools_output_version_fprint(
	 stream,
	 NULL );

	mdmptools_output_version_fprint(
	 stream,
	 "mdmpinfo" );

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

/* Tests the mdmptools_output_version_detailed_fprint function
 * Returns 1 if successful or 0 if not
 */
int mdmp_test_tools_output_version_detailed_fprint(
     void )
{
	FILE *stream = NULL;

	/* Test invocation of function only
	 */
	stream = tmpfile();

	MDMP_TEST_ASSERT_IS_NOT_NULL(
	 "stream",
	 stream );

	mdmptools_output_version_detailed_fprint(
	 NULL,
	 "mdmpinfo" );

	mdmptools_output_version_detailed_fprint(
	 stream,
	 NULL );

	mdmptools_output_version_detailed_fprint(
	 stream,
	 "mdmpinfo" );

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
	 "mdmptools_output_initialize",
	 mdmp_test_tools_output_initialize );

	MDMP_TEST_RUN(
	 "mdmptools_output_copyright_fprint",
	 mdmp_test_tools_output_copyright_fprint );

	MDMP_TEST_RUN(
	 "mdmptools_output_version_fprint",
	 mdmp_test_tools_output_version_fprint );

	MDMP_TEST_RUN(
	 "mdmptools_output_version_detailed_fprint",
	 mdmp_test_tools_output_version_detailed_fprint );

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}

