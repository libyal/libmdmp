/*
 * Library stream_descriptor type test program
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
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "mdmp_test_functions.h"
#include "mdmp_test_libcerror.h"
#include "mdmp_test_libmdmp.h"
#include "mdmp_test_macros.h"
#include "mdmp_test_memory.h"
#include "mdmp_test_unused.h"

#include "../libmdmp/libmdmp_stream.h"
#include "../libmdmp/libmdmp_stream_descriptor.h"

#if defined( __GNUC__ ) && !defined( LIBMDMP_DLL_IMPORT )

/* Tests the libmdmp_stream_descriptor_initialize function
 * Returns 1 if successful or 0 if not
 */
int mdmp_test_stream_descriptor_initialize(
     void )
{
	libcerror_error_t *error                       = NULL;
	libmdmp_stream_descriptor_t *stream_descriptor = NULL;
	int result                                     = 0;

#if defined( HAVE_MDMP_TEST_MEMORY )
	int number_of_malloc_fail_tests                = 4;
	int number_of_memset_fail_tests                = 1;
	int test_number                                = 0;
#endif

	/* Test regular cases
	 */
	result = libmdmp_stream_descriptor_initialize(
	          &stream_descriptor,
	          &error );

	MDMP_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MDMP_TEST_ASSERT_IS_NOT_NULL(
	 "stream_descriptor",
	 stream_descriptor );

	MDMP_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libmdmp_stream_descriptor_free(
	          &stream_descriptor,
	          &error );

	MDMP_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MDMP_TEST_ASSERT_IS_NULL(
	 "stream_descriptor",
	 stream_descriptor );

	MDMP_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libmdmp_stream_descriptor_initialize(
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

	stream_descriptor = (libmdmp_stream_descriptor_t *) 0x12345678UL;

	result = libmdmp_stream_descriptor_initialize(
	          &stream_descriptor,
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

	stream_descriptor = NULL;

#if defined( HAVE_MDMP_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test libmdmp_stream_descriptor_initialize with malloc failing
		 */
		mdmp_test_malloc_attempts_before_fail = test_number;

		result = libmdmp_stream_descriptor_initialize(
		          &stream_descriptor,
		          &error );

		if( mdmp_test_malloc_attempts_before_fail != -1 )
		{
			mdmp_test_malloc_attempts_before_fail = -1;

			if( stream_descriptor != NULL )
			{
				libmdmp_stream_descriptor_free(
				 &stream_descriptor,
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
			 "stream_descriptor",
			 stream_descriptor );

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
		/* Test libmdmp_stream_descriptor_initialize with memset failing
		 */
		mdmp_test_memset_attempts_before_fail = test_number;

		result = libmdmp_stream_descriptor_initialize(
		          &stream_descriptor,
		          &error );

		if( mdmp_test_memset_attempts_before_fail != -1 )
		{
			mdmp_test_memset_attempts_before_fail = -1;

			if( stream_descriptor != NULL )
			{
				libmdmp_stream_descriptor_free(
				 &stream_descriptor,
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
			 "stream_descriptor",
			 stream_descriptor );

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
	if( stream_descriptor != NULL )
	{
		libmdmp_stream_descriptor_free(
		 &stream_descriptor,
		 NULL );
	}
	return( 0 );
}

/* Tests the libmdmp_stream_descriptor_free function
 * Returns 1 if successful or 0 if not
 */
int mdmp_test_stream_descriptor_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libmdmp_stream_descriptor_free(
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

/* Tests the libmdmp_stream_descriptor_set_data_range function
 * Returns 1 if successful or 0 if not
 */
int mdmp_test_stream_descriptor_set_data_range(
     void )
{
	libcerror_error_t *error                       = NULL;
	libmdmp_stream_descriptor_t *stream_descriptor = NULL;
	libmdmp_stream_descriptor_t null_stream_descriptor;
	libmdmp_stream_t *stream                       = NULL;
	libbfio_handle_t *file_io_handle               = NULL;
	uint8_t *data                                  = NULL;
	uint8_t *read_buffer                           = NULL;
	off64_t start_offset                           = 0;
	size64_t size                                  = 0;
	ssize_t read_count                             = 0;
	void *memset_result                            = NULL;
	int result                                     = 0;

	/* Test regular cases
	 */
	data = mdmp_test_generate_sequential_data(
	        32 );

	MDMP_TEST_ASSERT_IS_NOT_NULL(
	 "data",
	 data );

	result = libmdmp_stream_descriptor_initialize(
	          &stream_descriptor,
	          &error );

	if( result != 1 )
	{
		memory_free(
		 data );

		return( 0 );
	}
	result = libmdmp_stream_descriptor_set_data_range(
	          stream_descriptor,
	          8,
	          16,
	          &error );

	MDMP_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MDMP_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Verify the data range end-to-end through a stream
	 */
	result = mdmp_test_open_file_io_handle(
	          &file_io_handle,
	          data,
	          32,
	          &error );

	if( result != 1 )
	{
		goto on_error;
	}
	result = libmdmp_stream_initialize(
	          &stream,
	          NULL,
	          file_io_handle,
	          stream_descriptor,
	          &error );

	if( result != 1 )
	{
		goto on_error;
	}
	result = libmdmp_stream_get_size(
	          stream,
	          &size,
	          &error );

	MDMP_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MDMP_TEST_ASSERT_EQUAL_UINT64(
	 "size",
	 size,
	 (uint64_t) 16 );

	MDMP_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libmdmp_stream_get_start_offset(
	          stream,
	          &start_offset,
	          &error );

	MDMP_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MDMP_TEST_ASSERT_EQUAL_INT64(
	 "start_offset",
	 start_offset,
	 (int64_t) 8 );

	MDMP_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	read_buffer = (uint8_t *) memory_allocate(
	                           16 );

	MDMP_TEST_ASSERT_IS_NOT_NULL(
	 "read_buffer",
	 read_buffer );

	read_count = libmdmp_stream_read_buffer(
	              stream,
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

	result = memory_compare(
	          read_buffer,
	          &( data[ 8 ] ),
	          16 );

	MDMP_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test error cases
	 */
	result = libmdmp_stream_descriptor_set_data_range(
	          NULL,
	          0,
	          16,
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

	result = libmdmp_stream_descriptor_set_data_range(
	          stream_descriptor,
	          -1,
	          16,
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

	memset_result = memory_set(
	                 &null_stream_descriptor,
	                 0,
	                 sizeof( libmdmp_stream_descriptor_t ) );

	MDMP_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	result = libmdmp_stream_descriptor_set_data_range(
	          &null_stream_descriptor,
	          0,
	          16,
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

	if( stream != NULL )
	{
		libmdmp_stream_free(
		 &stream,
		 NULL );
	}
	if( stream_descriptor != NULL )
	{
		libmdmp_stream_descriptor_free(
		 &stream_descriptor,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		mdmp_test_close_file_io_handle(
		 &file_io_handle,
		 NULL );
	}
	if( read_buffer != NULL )
	{
		memory_free(
		 read_buffer );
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
	if( stream != NULL )
	{
		libmdmp_stream_free(
		 &stream,
		 NULL );
	}
	if( stream_descriptor != NULL )
	{
		libmdmp_stream_descriptor_free(
		 &stream_descriptor,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		mdmp_test_close_file_io_handle(
		 &file_io_handle,
		 NULL );
	}
	if( read_buffer != NULL )
	{
		memory_free(
		 read_buffer );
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
	 "libmdmp_stream_descriptor_initialize",
	 mdmp_test_stream_descriptor_initialize );

	MDMP_TEST_RUN(
	 "libmdmp_stream_descriptor_free",
	 mdmp_test_stream_descriptor_free );

	MDMP_TEST_RUN(
	 "libmdmp_stream_descriptor_set_data_range",
	 mdmp_test_stream_descriptor_set_data_range );

#endif /* defined( __GNUC__ ) && !defined( LIBMDMP_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBMDMP_DLL_IMPORT )
on_error:
	return( EXIT_FAILURE );
#endif
}

