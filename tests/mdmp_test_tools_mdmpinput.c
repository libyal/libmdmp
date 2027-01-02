/*
 * Tools mdmpinput functions test program
 *
 * Copyright (C) 2014-2027, Joachim Metz <joachim.metz@gmail.com>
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
#include <system_string.h>
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "mdmp_test_libcerror.h"
#include "mdmp_test_libmdmp.h"
#include "mdmp_test_macros.h"
#include "mdmp_test_unused.h"

#include "../mdmptools/mdmpinput.h"

/* Tests the mdmpinput_determine_ascii_codepage function
 * Returns 1 if successful or 0 if not
 */
int mdmp_test_tools_mdmpinput_determine_ascii_codepage(
     void )
{
	libcerror_error_t *error = NULL;
	int ascii_codepage        = 0;
	int result                = 0;

	/* Test error cases
	 */
	result = mdmpinput_determine_ascii_codepage(
	          NULL,
	          &ascii_codepage,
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

	result = mdmpinput_determine_ascii_codepage(
	          _SYSTEM_STRING( "ascii" ),
	          NULL,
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

	/* Test regular cases
	 */
	result = mdmpinput_determine_ascii_codepage(
	          _SYSTEM_STRING( "ascii" ),
	          &ascii_codepage,
	          &error );

	MDMP_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MDMP_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	MDMP_TEST_ASSERT_EQUAL_INT(
	 "ascii_codepage",
	 ascii_codepage,
	 LIBMDMP_CODEPAGE_ASCII );

	result = mdmpinput_determine_ascii_codepage(
	          _SYSTEM_STRING( "windows-874" ),
	          &ascii_codepage,
	          &error );

	MDMP_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MDMP_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	MDMP_TEST_ASSERT_EQUAL_INT(
	 "ascii_codepage",
	 ascii_codepage,
	 LIBMDMP_CODEPAGE_WINDOWS_874 );

	result = mdmpinput_determine_ascii_codepage(
	          _SYSTEM_STRING( "windows_874" ),
	          &ascii_codepage,
	          &error );

	MDMP_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MDMP_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	MDMP_TEST_ASSERT_EQUAL_INT(
	 "ascii_codepage",
	 ascii_codepage,
	 LIBMDMP_CODEPAGE_WINDOWS_874 );

	result = mdmpinput_determine_ascii_codepage(
	          _SYSTEM_STRING( "windows-932" ),
	          &ascii_codepage,
	          &error );

	MDMP_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MDMP_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	MDMP_TEST_ASSERT_EQUAL_INT(
	 "ascii_codepage",
	 ascii_codepage,
	 LIBMDMP_CODEPAGE_WINDOWS_932 );

	result = mdmpinput_determine_ascii_codepage(
	          _SYSTEM_STRING( "windows-936" ),
	          &ascii_codepage,
	          &error );

	MDMP_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MDMP_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	MDMP_TEST_ASSERT_EQUAL_INT(
	 "ascii_codepage",
	 ascii_codepage,
	 LIBMDMP_CODEPAGE_WINDOWS_936 );

	result = mdmpinput_determine_ascii_codepage(
	          _SYSTEM_STRING( "windows-1250" ),
	          &ascii_codepage,
	          &error );

	MDMP_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MDMP_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	MDMP_TEST_ASSERT_EQUAL_INT(
	 "ascii_codepage",
	 ascii_codepage,
	 LIBMDMP_CODEPAGE_WINDOWS_1250 );

	result = mdmpinput_determine_ascii_codepage(
	          _SYSTEM_STRING( "windows-1251" ),
	          &ascii_codepage,
	          &error );

	MDMP_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MDMP_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	MDMP_TEST_ASSERT_EQUAL_INT(
	 "ascii_codepage",
	 ascii_codepage,
	 LIBMDMP_CODEPAGE_WINDOWS_1251 );

	result = mdmpinput_determine_ascii_codepage(
	          _SYSTEM_STRING( "windows-1252" ),
	          &ascii_codepage,
	          &error );

	MDMP_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MDMP_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	MDMP_TEST_ASSERT_EQUAL_INT(
	 "ascii_codepage",
	 ascii_codepage,
	 LIBMDMP_CODEPAGE_WINDOWS_1252 );

	result = mdmpinput_determine_ascii_codepage(
	          _SYSTEM_STRING( "windows-1253" ),
	          &ascii_codepage,
	          &error );

	MDMP_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MDMP_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	MDMP_TEST_ASSERT_EQUAL_INT(
	 "ascii_codepage",
	 ascii_codepage,
	 LIBMDMP_CODEPAGE_WINDOWS_1253 );

	result = mdmpinput_determine_ascii_codepage(
	          _SYSTEM_STRING( "windows-1254" ),
	          &ascii_codepage,
	          &error );

	MDMP_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MDMP_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	MDMP_TEST_ASSERT_EQUAL_INT(
	 "ascii_codepage",
	 ascii_codepage,
	 LIBMDMP_CODEPAGE_WINDOWS_1254 );

	result = mdmpinput_determine_ascii_codepage(
	          _SYSTEM_STRING( "windows-1255" ),
	          &ascii_codepage,
	          &error );

	MDMP_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MDMP_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	MDMP_TEST_ASSERT_EQUAL_INT(
	 "ascii_codepage",
	 ascii_codepage,
	 LIBMDMP_CODEPAGE_WINDOWS_1255 );

	result = mdmpinput_determine_ascii_codepage(
	          _SYSTEM_STRING( "windows-1256" ),
	          &ascii_codepage,
	          &error );

	MDMP_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MDMP_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	MDMP_TEST_ASSERT_EQUAL_INT(
	 "ascii_codepage",
	 ascii_codepage,
	 LIBMDMP_CODEPAGE_WINDOWS_1256 );

	result = mdmpinput_determine_ascii_codepage(
	          _SYSTEM_STRING( "windows-1257" ),
	          &ascii_codepage,
	          &error );

	MDMP_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MDMP_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	MDMP_TEST_ASSERT_EQUAL_INT(
	 "ascii_codepage",
	 ascii_codepage,
	 LIBMDMP_CODEPAGE_WINDOWS_1257 );

	result = mdmpinput_determine_ascii_codepage(
	          _SYSTEM_STRING( "windows-1258" ),
	          &ascii_codepage,
	          &error );

	MDMP_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MDMP_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	MDMP_TEST_ASSERT_EQUAL_INT(
	 "ascii_codepage",
	 ascii_codepage,
	 LIBMDMP_CODEPAGE_WINDOWS_1258 );

	/* Test unsupported values
	 */
	result = mdmpinput_determine_ascii_codepage(
	          _SYSTEM_STRING( "" ),
	          &ascii_codepage,
	          &error );

	MDMP_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	MDMP_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = mdmpinput_determine_ascii_codepage(
	          _SYSTEM_STRING( "unknown" ),
	          &ascii_codepage,
	          &error );

	MDMP_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	MDMP_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = mdmpinput_determine_ascii_codepage(
	          _SYSTEM_STRING( "windowsX1250" ),
	          &ascii_codepage,
	          &error );

	MDMP_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	MDMP_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = mdmpinput_determine_ascii_codepage(
	          _SYSTEM_STRING( "windows-125" ),
	          &ascii_codepage,
	          &error );

	MDMP_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	MDMP_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = mdmpinput_determine_ascii_codepage(
	          _SYSTEM_STRING( "windows-1259" ),
	          &ascii_codepage,
	          &error );

	MDMP_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	MDMP_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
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
	 "mdmpinput_determine_ascii_codepage",
	 mdmp_test_tools_mdmpinput_determine_ascii_codepage );

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}