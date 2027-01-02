/*
 * Library debug functions test program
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
#include <file_stream.h>
#include <memory.h>
#include <narrow_string.h>
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "mdmp_test_functions.h"
#include "mdmp_test_libbfio.h"
#include "mdmp_test_libcerror.h"
#include "mdmp_test_libmdmp.h"
#include "mdmp_test_macros.h"
#include "mdmp_test_unused.h"

#if defined( __GNUC__ ) && !defined( LIBMDMP_DLL_IMPORT )
#include "../libmdmp/libmdmp_debug.h"
#endif

#if defined( __GNUC__ ) && !defined( LIBMDMP_DLL_IMPORT )
#if defined( HAVE_DEBUG_OUTPUT )

/* Tests the libmdmp_debug_print_file_flags function
 * Returns 1 if successful or 0 if not
 */
int mdmp_test_debug_print_file_flags(
     void )
{
	/* Test invocation of function only
	 */
	libmdmp_debug_print_file_flags(
	 0x00000000UL );

	libmdmp_debug_print_file_flags(
	 0x001fffffUL );

	return( 1 );
}

/* Tests the libmdmp_debug_get_stream_type function
 * Returns 1 if successful or 0 if not
 */
int mdmp_test_debug_get_stream_type(
     void )
{
	const char *stream_type_string = NULL;
	uint32_t stream_type           = 0;
	int result                     = 0;

	/* Test regular cases
	 */
	for( stream_type = 0;
	     stream_type <= 18;
	     stream_type++ )
	{
		stream_type_string = libmdmp_debug_get_stream_type(
		                      stream_type );

		MDMP_TEST_ASSERT_IS_NOT_NULL(
		 "stream_type_string",
		 stream_type_string );
	}
	stream_type_string = libmdmp_debug_get_stream_type(
	                      99 );

	MDMP_TEST_ASSERT_IS_NOT_NULL(
	 "stream_type_string",
	 stream_type_string );

	result = narrow_string_compare(
	          stream_type_string,
	          "UNKNOWN",
	          8 );

	MDMP_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	return( 1 );

on_error:
	return( 0 );
}

/* Tests the libmdmp_debug_print_read_offsets function
 * Returns 1 if successful or 0 if not
 */
int mdmp_test_debug_print_read_offsets(
     void )
{
	uint8_t data[ 16 ];
	uint8_t read_buffer[ 16 ];

	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	ssize_t read_count               = 0;
	void *memset_result              = NULL;
	int result                       = 0;

	/* Initialize test
	 */
	memset_result = memory_set(
	                 data,
	                 0,
	                 16 );

	MDMP_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	result = mdmp_test_open_file_io_handle(
	          &file_io_handle,
	          data,
	          16,
	          &error );

	MDMP_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MDMP_TEST_ASSERT_IS_NOT_NULL(
	 "file_io_handle",
	 file_io_handle );

	MDMP_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbfio_handle_set_track_offsets_read(
	          file_io_handle,
	          1,
	          &error );

	MDMP_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MDMP_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	read_count = libbfio_handle_read_buffer(
	              file_io_handle,
	              read_buffer,
	              16,
	              &error );

	MDMP_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 16 );

	MDMP_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libmdmp_debug_print_read_offsets(
	          file_io_handle,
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
	result = libmdmp_debug_print_read_offsets(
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

	/* Clean up
	 */
	result = mdmp_test_close_file_io_handle(
	          &file_io_handle,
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
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( HAVE_DEBUG_OUTPUT ) */
#endif /* defined( __GNUC__ ) && !defined( LIBMDMP_DLL_IMPORT ) */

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

#if defined( __GNUC__ ) && !defined( LIBMDMP_DLL_IMPORT )
#if defined( HAVE_DEBUG_OUTPUT )

	MDMP_TEST_RUN(
	 "libmdmp_debug_print_file_flags",
	 mdmp_test_debug_print_file_flags );

	MDMP_TEST_RUN(
	 "libmdmp_debug_get_stream_type",
	 mdmp_test_debug_get_stream_type );

	MDMP_TEST_RUN(
	 "libmdmp_debug_print_read_offsets",
	 mdmp_test_debug_print_read_offsets );

#endif /* defined( HAVE_DEBUG_OUTPUT ) */
#endif /* defined( __GNUC__ ) && !defined( LIBMDMP_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBMDMP_DLL_IMPORT )
#if defined( HAVE_DEBUG_OUTPUT )
on_error:
	return( EXIT_FAILURE );
#endif
#endif
}
