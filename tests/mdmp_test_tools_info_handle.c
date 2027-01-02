/*
 * Tools info_handle type test program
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
#include <byte_stream.h>
#include <file_stream.h>
#include <memory.h>
#include <narrow_string.h>
#include <system_string.h>
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "mdmp_test_libcerror.h"
#include "mdmp_test_macros.h"
#include "mdmp_test_memory.h"
#include "mdmp_test_unused.h"

#include "../mdmptools/info_handle.h"

/* Tests the info_handle_initialize function
 * Returns 1 if successful or 0 if not
 */
int mdmp_test_tools_info_handle_initialize(
     void )
{
	info_handle_t *info_handle      = NULL;
	libcerror_error_t *error        = NULL;
	int result                      = 0;

#if defined( HAVE_MDMP_TEST_MEMORY )
	int number_of_malloc_fail_tests = 1;
	int number_of_memset_fail_tests = 1;
	int test_number                 = 0;
#endif

	/* Test regular cases
	 */
	result = info_handle_initialize(
	          &info_handle,
	          &error );

	MDMP_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MDMP_TEST_ASSERT_IS_NOT_NULL(
	 "info_handle",
	 info_handle );

	MDMP_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = info_handle_free(
	          &info_handle,
	          &error );

	MDMP_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MDMP_TEST_ASSERT_IS_NULL(
	 "info_handle",
	 info_handle );

	MDMP_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = info_handle_initialize(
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

	info_handle = (info_handle_t *) 0x12345678UL;

	result = info_handle_initialize(
	          &info_handle,
	          &error );

	info_handle = NULL;

	MDMP_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	MDMP_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if defined( HAVE_MDMP_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test info_handle_initialize with malloc failing
		 */
		mdmp_test_malloc_attempts_before_fail = test_number;

		result = info_handle_initialize(
		          &info_handle,
		          &error );

		if( mdmp_test_malloc_attempts_before_fail != -1 )
		{
			mdmp_test_malloc_attempts_before_fail = -1;

			if( info_handle != NULL )
			{
				info_handle_free(
				 &info_handle,
				 NULL );
			}
		}
		else
		{
			MDMP_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			MDMP_TEST_ASSERT_IS_NULL(
			 "info_handle",
			 info_handle );

			MDMP_TEST_ASSERT_IS_NOT_NULL(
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
		/* Test info_handle_initialize with memset failing
		 */
		mdmp_test_memset_attempts_before_fail = test_number;

		result = info_handle_initialize(
		          &info_handle,
		          &error );

		if( mdmp_test_memset_attempts_before_fail != -1 )
		{
			mdmp_test_memset_attempts_before_fail = -1;

			if( info_handle != NULL )
			{
				info_handle_free(
				 &info_handle,
				 NULL );
			}
		}
		else
		{
			MDMP_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			MDMP_TEST_ASSERT_IS_NULL(
			 "info_handle",
			 info_handle );

			MDMP_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( HAVE_MDMP_TEST_MEMORY ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( info_handle != NULL )
	{
		info_handle_free(
		 &info_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the info_handle_free function
 * Returns 1 if successful or 0 if not
 */
int mdmp_test_tools_info_handle_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = info_handle_free(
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the info_handle_get_stream_type function
 * Returns 1 if successful or 0 if not
 */
int mdmp_test_tools_info_handle_get_stream_type(
     void )
{
	const char *expected_stream_type_strings[] = {
		"UnusedStream",
		"ReservedStream0",
		"ReservedStream1",
		"ThreadListStream",
		"ModuleListStream",
		"MemoryListStream",
		"ExceptionStream",
		"SystemInfoStream",
		"ThreadExListStream",
		"Memory64ListStream",
		"CommentStreamA",
		"CommentStreamW",
		"HandleDataStream",
		"FunctionTableStream",
		"UnloadedModuleListStream",
		"MiscInfoStream",
		"MemoryInfoListStream",
		"ThreadInfoListStream",
		"HandleOperationListStream" };

	const char *stream_type_string = NULL;
	size_t string_length           = 0;
	uint32_t stream_type           = 0;
	int result                     = 0;

	/* Test the known stream types
	 */
	for( stream_type = 0;
	     stream_type < sizeof( expected_stream_type_strings ) / sizeof( expected_stream_type_strings[ 0 ] );
	     stream_type++ )
	{
		stream_type_string = info_handle_get_stream_type(
		                      stream_type );

		string_length = narrow_string_length(
		                 expected_stream_type_strings[ stream_type ] );

		result = narrow_string_compare(
		          stream_type_string,
		          expected_stream_type_strings[ stream_type ],
		          string_length );

		MDMP_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );
	}
	/* Test an unknown stream type
	 */
	stream_type_string = info_handle_get_stream_type(
	                      19 );

	string_length = narrow_string_length(
	                 "UNKNOWN" );

	result = narrow_string_compare(
	          stream_type_string,
	          "UNKNOWN",
	          string_length );

	MDMP_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	return( 1 );

on_error:
	return( 0 );
}

/* Tests the info_handle_set_ascii_codepage function
 * Returns 1 if successful or 0 if not
 */
int mdmp_test_tools_info_handle_set_ascii_codepage(
     void )
{
	info_handle_t *info_handle = NULL;
	libcerror_error_t *error   = NULL;
	int result                  = 0;

	/* Test error cases
	 */
	result = info_handle_set_ascii_codepage(
	          NULL,
	          _SYSTEM_STRING( "ascii" ),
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
	result = info_handle_initialize(
	          &info_handle,
	          &error );

	MDMP_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MDMP_TEST_ASSERT_IS_NOT_NULL(
	 "info_handle",
	 info_handle );

	MDMP_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = info_handle_set_ascii_codepage(
	          info_handle,
	          _SYSTEM_STRING( "ascii" ),
	          &error );

	MDMP_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MDMP_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = info_handle_set_ascii_codepage(
	          info_handle,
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

	result = info_handle_set_ascii_codepage(
	          info_handle,
	          _SYSTEM_STRING( "unsupported" ),
	          &error );

	MDMP_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	MDMP_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = info_handle_free(
	          &info_handle,
	          &error );

	MDMP_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MDMP_TEST_ASSERT_IS_NULL(
	 "info_handle",
	 info_handle );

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
	if( info_handle != NULL )
	{
		info_handle_free(
		 &info_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the info_handle_signal_abort function
 * Returns 1 if successful or 0 if not
 */
int mdmp_test_tools_info_handle_signal_abort(
     void )
{
	info_handle_t *info_handle = NULL;
	libcerror_error_t *error   = NULL;
	int result                  = 0;

	/* Test error cases
	 */
	result = info_handle_signal_abort(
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
	result = info_handle_initialize(
	          &info_handle,
	          &error );

	MDMP_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MDMP_TEST_ASSERT_IS_NOT_NULL(
	 "info_handle",
	 info_handle );

	MDMP_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = info_handle_signal_abort(
	          info_handle,
	          &error );

	MDMP_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MDMP_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	MDMP_TEST_ASSERT_EQUAL_INT(
	 "abort",
	 info_handle->abort,
	 1 );

	result = info_handle_free(
	          &info_handle,
	          &error );

	MDMP_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MDMP_TEST_ASSERT_IS_NULL(
	 "info_handle",
	 info_handle );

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
	if( info_handle != NULL )
	{
		info_handle_free(
		 &info_handle,
		 NULL );
	}
	return( 0 );
}

/* Generates the test file data
 * The generated data consists of a minimal MDMP file that contains a single stream.
 * Returns newly allocated file data or NULL
 */
static uint8_t *mdmp_test_tools_info_handle_generate_file_data(
                  void )
{
	uint8_t *file_data = NULL;

	file_data = memory_allocate(
	             48 );

	if( file_data == NULL )
	{
		return( NULL );
	}
	if( memory_set(
	     file_data,
	     0,
	     48 ) == NULL )
	{
		memory_free(
		 file_data );

		return( NULL );
	}
	file_data[ 0 ] = 'M';
	file_data[ 1 ] = 'D';
	file_data[ 2 ] = 'M';
	file_data[ 3 ] = 'P';

	byte_stream_copy_from_uint16_little_endian(
	 &( file_data[ 4 ] ),
	 0x0203 );

	byte_stream_copy_from_uint32_little_endian(
	 &( file_data[ 8 ] ),
	 1 );

	byte_stream_copy_from_uint32_little_endian(
	 &( file_data[ 12 ] ),
	 28 );

	byte_stream_copy_from_uint32_little_endian(
	 &( file_data[ 28 ] ),
	 3 );

	byte_stream_copy_from_uint32_little_endian(
	 &( file_data[ 32 ] ),
	 8 );

	byte_stream_copy_from_uint32_little_endian(
	 &( file_data[ 36 ] ),
	 40 );

	if( memory_set(
	     &( file_data[ 40 ] ),
	     0x41,
	     8 ) == NULL )
	{
		memory_free(
		 file_data );

		return( NULL );
	}
	return( file_data );
}

/* Tests the info_handle_open_input, info_handle_file_fprint and info_handle_close_input functions
 * Returns 1 if successful or 0 if not
 */
int mdmp_test_tools_info_handle_file_fprint(
     void )
{
	const system_character_t *temp_filename = _SYSTEM_STRING( "mdmp_test_tools_info_handle.mdmp" );
	FILE *file_stream                       = NULL;
	FILE *notify_stream                       = NULL;
	info_handle_t *info_handle                = NULL;
	libcerror_error_t *error                  = NULL;
	uint8_t *file_data                         = NULL;
	int result                                    = 0;

	/* Test error cases
	 */
	result = info_handle_open_input(
	          NULL,
	          temp_filename,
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

	result = info_handle_close_input(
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

	result = info_handle_file_fprint(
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

	/* Test with a minimal MDMP file
	 */
	file_data = mdmp_test_tools_info_handle_generate_file_data();

	MDMP_TEST_ASSERT_IS_NOT_NULL(
	 "file_data",
	 file_data );

	file_stream = fopen(
	               "mdmp_test_tools_info_handle.mdmp",
	               "wb" );

	MDMP_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	fwrite(
	 file_data,
	 1,
	 48,
	 file_stream );

	fclose(
	 file_stream );

	file_stream = NULL;

	notify_stream = tmpfile();

	MDMP_TEST_ASSERT_IS_NOT_NULL(
	 "notify_stream",
	 notify_stream );

	result = info_handle_initialize(
	          &info_handle,
	          &error );

	MDMP_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MDMP_TEST_ASSERT_IS_NOT_NULL(
	 "info_handle",
	 info_handle );

	MDMP_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	info_handle->notify_stream = notify_stream;

	/* Test close_input and file_fprint before the input is opened
	 */
	result = info_handle_close_input(
	          info_handle,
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

	result = info_handle_file_fprint(
	          info_handle,
	          &error );

	MDMP_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MDMP_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test open_input with a nonexistent file
	 */
	result = info_handle_open_input(
	          info_handle,
	          _SYSTEM_STRING( "nonexistent_mdmp_test_file.mdmp" ),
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

	/* Test open_input with a NULL filename
	 */
	result = info_handle_open_input(
	          info_handle,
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

	/* Test open_input, file_fprint and close_input with the test file
	 */
	result = info_handle_open_input(
	          info_handle,
	          temp_filename,
	          &error );

	MDMP_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MDMP_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = info_handle_file_fprint(
	          info_handle,
	          &error );

	MDMP_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MDMP_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = info_handle_close_input(
	          info_handle,
	          &error );

	MDMP_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	MDMP_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test open_input with a file that has an invalid signature
	 */
	file_data[ 0 ] = 'X';

	file_stream = fopen(
	               "mdmp_test_tools_info_handle.mdmp",
	               "wb" );

	MDMP_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	fwrite(
	 file_data,
	 1,
	 48,
	 file_stream );

	fclose(
	 file_stream );

	file_stream = NULL;

	result = info_handle_open_input(
	          info_handle,
	          temp_filename,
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

	/* Clean up
	 */
	result = info_handle_free(
	          &info_handle,
	          &error );

	MDMP_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MDMP_TEST_ASSERT_IS_NULL(
	 "info_handle",
	 info_handle );

	MDMP_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	fclose(
	 notify_stream );

	notify_stream = NULL;

	remove(
	 "mdmp_test_tools_info_handle.mdmp" );

	memory_free(
	 file_data );

	file_data = NULL;

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( info_handle != NULL )
	{
		info_handle_free(
		 &info_handle,
		 NULL );
	}
	if( file_stream != NULL )
	{
		fclose(
		 file_stream );
	}
	if( notify_stream != NULL )
	{
		fclose(
		 notify_stream );
	}
	remove(
	 "mdmp_test_tools_info_handle.mdmp" );

	if( file_data != NULL )
	{
		memory_free(
		 file_data );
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
	 "info_handle_initialize",
	 mdmp_test_tools_info_handle_initialize );

	MDMP_TEST_RUN(
	 "info_handle_free",
	 mdmp_test_tools_info_handle_free );

	MDMP_TEST_RUN(
	 "info_handle_get_stream_type",
	 mdmp_test_tools_info_handle_get_stream_type );

	MDMP_TEST_RUN(
	 "info_handle_set_ascii_codepage",
	 mdmp_test_tools_info_handle_set_ascii_codepage );

	MDMP_TEST_RUN(
	 "info_handle_signal_abort",
	 mdmp_test_tools_info_handle_signal_abort );

	MDMP_TEST_RUN(
	 "info_handle_file_fprint",
	 mdmp_test_tools_info_handle_file_fprint );

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}

