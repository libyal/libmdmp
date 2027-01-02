/*
 * Library file_header type test program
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

#include <byte_stream.h>
#include <common.h>
#include <file_stream.h>
#include <memory.h>
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "mdmp_test_functions.h"
#include "mdmp_test_libbfio.h"
#include "mdmp_test_libcerror.h"
#include "mdmp_test_libmdmp.h"
#include "mdmp_test_macros.h"
#include "mdmp_test_memory.h"
#include "mdmp_test_unused.h"

#include "../libmdmp/libmdmp_file_header.h"
#include "../libmdmp/mdmp_file_header.h"

#if defined( __GNUC__ ) && !defined( LIBMDMP_DLL_IMPORT )

/* Generates the test file header data
 * The generated data consists of a minimal MDMP file header.
 * Returns newly allocated file header data or NULL
 */
uint8_t *mdmp_test_file_header_generate_data(
          void )
{
	uint8_t *data    = NULL;
	size_t data_size = sizeof( mdmp_file_header_t );

	data = (uint8_t *) memory_allocate(
	                    data_size );

	if( data == NULL )
	{
		return( NULL );
	}
	if( memory_set(
	     data,
	     0,
	     data_size ) == NULL )
	{
		memory_free(
		 data );

		return( NULL );
	}
	data[ 0 ] = 'M';
	data[ 1 ] = 'D';
	data[ 2 ] = 'M';
	data[ 3 ] = 'P';

	byte_stream_copy_from_uint16_little_endian(
	 &( data[ 4 ] ),
	 0x0203 );

	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 8 ] ),
	 0x04030201 );

	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 12 ] ),
	 0x08070605 );

	return( data );
}

/* Tests the libmdmp_file_header_initialize function
 * Returns 1 if successful or 0 if not
 */
int mdmp_test_file_header_initialize(
     void )
{
	libcerror_error_t *error           = NULL;
	libmdmp_file_header_t *file_header = NULL;
	int result                         = 0;

#if defined( HAVE_MDMP_TEST_MEMORY )
	int number_of_malloc_fail_tests    = 1;
	int number_of_memset_fail_tests    = 1;
	int test_number                    = 0;
#endif

	/* Test regular cases
	 */
	result = libmdmp_file_header_initialize(
	          &file_header,
	          &error );

	MDMP_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MDMP_TEST_ASSERT_IS_NOT_NULL(
	 "file_header",
	 file_header );

	MDMP_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libmdmp_file_header_free(
	          &file_header,
	          &error );

	MDMP_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MDMP_TEST_ASSERT_IS_NULL(
	 "file_header",
	 file_header );

	MDMP_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libmdmp_file_header_initialize(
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

	file_header = (libmdmp_file_header_t *) 0x12345678UL;

	result = libmdmp_file_header_initialize(
	          &file_header,
	          &error );

	file_header = NULL;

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
		/* Test libmdmp_file_header_initialize with malloc failing
		 */
		mdmp_test_malloc_attempts_before_fail = test_number;

		result = libmdmp_file_header_initialize(
		          &file_header,
		          &error );

		if( mdmp_test_malloc_attempts_before_fail != -1 )
		{
			mdmp_test_malloc_attempts_before_fail = -1;

			if( file_header != NULL )
			{
				libmdmp_file_header_free(
				 &file_header,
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
			 "file_header",
			 file_header );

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
		/* Test libmdmp_file_header_initialize with memset failing
		 */
		mdmp_test_memset_attempts_before_fail = test_number;

		result = libmdmp_file_header_initialize(
		          &file_header,
		          &error );

		if( mdmp_test_memset_attempts_before_fail != -1 )
		{
			mdmp_test_memset_attempts_before_fail = -1;

			if( file_header != NULL )
			{
				libmdmp_file_header_free(
				 &file_header,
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
			 "file_header",
			 file_header );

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
	if( file_header != NULL )
	{
		libmdmp_file_header_free(
		 &file_header,
		 NULL );
	}
	return( 0 );
}

/* Tests the libmdmp_file_header_free function
 * Returns 1 if successful or 0 if not
 */
int mdmp_test_file_header_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libmdmp_file_header_free(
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

/* Tests the libmdmp_file_header_read_data function
 * Returns 1 if successful or 0 if not
 */
int mdmp_test_file_header_read_data(
     void )
{
	libcerror_error_t *error           = NULL;
	libmdmp_file_header_t *file_header = NULL;
	uint8_t *data                      = NULL;
	int result                         = 0;

	/* Test regular cases
	 */
	data = mdmp_test_file_header_generate_data();

	MDMP_TEST_ASSERT_IS_NOT_NULL(
	 "data",
	 data );

	result = libmdmp_file_header_initialize(
	          &file_header,
	          &error );

	MDMP_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libmdmp_file_header_read_data(
	          file_header,
	          data,
	          sizeof( mdmp_file_header_t ),
	          &error );

	MDMP_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MDMP_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	MDMP_TEST_ASSERT_EQUAL_UINT16(
	 "file_header->version",
	 file_header->version,
	 0x0203 );

	MDMP_TEST_ASSERT_EQUAL_UINT32(
	 "file_header->number_of_streams",
	 file_header->number_of_streams,
	 0x04030201 );

	MDMP_TEST_ASSERT_EQUAL_UINT32(
	 "file_header->streams_directory_offset",
	 file_header->streams_directory_offset,
	 0x08070605 );

	/* Test error cases
	 */
	result = libmdmp_file_header_read_data(
	          NULL,
	          data,
	          sizeof( mdmp_file_header_t ),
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

	result = libmdmp_file_header_read_data(
	          file_header,
	          NULL,
	          sizeof( mdmp_file_header_t ),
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

	result = libmdmp_file_header_read_data(
	          file_header,
	          data,
	          sizeof( mdmp_file_header_t ) - 1,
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

	result = libmdmp_file_header_read_data(
	          file_header,
	          data,
	          (size_t) SSIZE_MAX + 1,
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

	data[ 0 ] = 'X';

	result = libmdmp_file_header_read_data(
	          file_header,
	          data,
	          sizeof( mdmp_file_header_t ),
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

	if( file_header != NULL )
	{
		libmdmp_file_header_free(
		 &file_header,
		 NULL );
	}
	if( data != NULL )
	{
		memory_free(
		 data );
	}
	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( file_header != NULL )
	{
		libmdmp_file_header_free(
		 &file_header,
		 NULL );
	}
	if( data != NULL )
	{
		memory_free(
		 data );
	}
	return( 0 );
}

/* Tests the libmdmp_file_header_read_file_io_handle function
 * Returns 1 if successful or 0 if not
 */
int mdmp_test_file_header_read_file_io_handle(
     void )
{
	libcerror_error_t *error           = NULL;
	libmdmp_file_header_t *file_header = NULL;
	libbfio_handle_t *file_io_handle   = NULL;
	uint8_t *data                      = NULL;
	int result                         = 0;

	/* Test regular cases
	 */
	data = mdmp_test_file_header_generate_data();

	MDMP_TEST_ASSERT_IS_NOT_NULL(
	 "data",
	 data );

	result = libmdmp_file_header_initialize(
	          &file_header,
	          &error );

	MDMP_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mdmp_test_open_file_io_handle(
	          &file_io_handle,
	          data,
	          sizeof( mdmp_file_header_t ),
	          &error );

	MDMP_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libmdmp_file_header_read_file_io_handle(
	          file_header,
	          file_io_handle,
	          &error );

	MDMP_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MDMP_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	MDMP_TEST_ASSERT_EQUAL_UINT16(
	 "file_header->version",
	 file_header->version,
	 0x0203 );

	MDMP_TEST_ASSERT_EQUAL_UINT32(
	 "file_header->number_of_streams",
	 file_header->number_of_streams,
	 0x04030201 );

	MDMP_TEST_ASSERT_EQUAL_UINT32(
	 "file_header->streams_directory_offset",
	 file_header->streams_directory_offset,
	 0x08070605 );

	/* Test error cases
	 */
	result = libmdmp_file_header_read_file_io_handle(
	          NULL,
	          file_io_handle,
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

	result = libmdmp_file_header_read_file_io_handle(
	          file_header,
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

	/* Reading less than the file header size fails
	 */
	result = mdmp_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	MDMP_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = mdmp_test_open_file_io_handle(
	          &file_io_handle,
	          data,
	          sizeof( mdmp_file_header_t ) - 1,
	          &error );

	MDMP_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libmdmp_file_header_read_file_io_handle(
	          file_header,
	          file_io_handle,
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

	/* Reading an invalid signature fails
	 */
	result = mdmp_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	MDMP_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	data[ 0 ] = 'X';

	result = mdmp_test_open_file_io_handle(
	          &file_io_handle,
	          data,
	          sizeof( mdmp_file_header_t ),
	          &error );

	MDMP_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libmdmp_file_header_read_file_io_handle(
	          file_header,
	          file_io_handle,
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

	if( file_io_handle != NULL )
	{
		mdmp_test_close_file_io_handle(
		 &file_io_handle,
		 NULL );
	}
	if( file_header != NULL )
	{
		libmdmp_file_header_free(
		 &file_header,
		 NULL );
	}
	if( data != NULL )
	{
		memory_free(
		 data );
	}
	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( file_header != NULL )
	{
		libmdmp_file_header_free(
		 &file_header,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		mdmp_test_close_file_io_handle(
		 &file_io_handle,
		 NULL );
	}
	if( data != NULL )
	{
		memory_free(
		 data );
	}
	return( 0 );
}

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

	MDMP_TEST_RUN(
	 "libmdmp_file_header_initialize",
	 mdmp_test_file_header_initialize );

	MDMP_TEST_RUN(
	 "libmdmp_file_header_free",
	 mdmp_test_file_header_free );

	MDMP_TEST_RUN(
	 "libmdmp_file_header_read_data",
	 mdmp_test_file_header_read_data );

	MDMP_TEST_RUN(
	 "libmdmp_file_header_read_file_io_handle",
	 mdmp_test_file_header_read_file_io_handle );

#endif /* defined( __GNUC__ ) && !defined( LIBMDMP_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBMDMP_DLL_IMPORT )
on_error:
	return( EXIT_FAILURE );
#endif
}

