/*
 * Library stream type test program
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

#if defined( __GNUC__ ) && !defined( LIBMDMP_DLL_IMPORT )

/* Tests the libmdmp_stream_initialize function
 * Returns 1 if successful or 0 if not
 */
int mdmp_test_stream_initialize(
     void )
{
	libcerror_error_t *error                       = NULL;
	libmdmp_stream_t *stream                       = NULL;
	libbfio_handle_t *file_io_handle               = NULL;
	libmdmp_stream_descriptor_t *stream_descriptor = NULL;
	uint8_t *data                                  = NULL;
	int result                                     = 0;

#if defined( HAVE_MDMP_TEST_MEMORY )
	int number_of_malloc_fail_tests                = 1;
	int number_of_memset_fail_tests                = 1;
	int test_number                                = 0;
#endif

	/* Test regular cases
	 */
	data = mdmp_test_generate_zeroed_data(
	        16 );

	MDMP_TEST_ASSERT_IS_NOT_NULL(
	 "data",
	 data );

	result = mdmp_test_open_test_stream(
	          &stream,
	          &file_io_handle,
	          &stream_descriptor,
	          data,
	          16,
	          &error );

	MDMP_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MDMP_TEST_ASSERT_IS_NOT_NULL(
	 "stream",
	 stream );

	MDMP_TEST_ASSERT_IS_NOT_NULL(
	 "file_io_handle",
	 file_io_handle );

	MDMP_TEST_ASSERT_IS_NOT_NULL(
	 "stream_descriptor",
	 stream_descriptor );

	MDMP_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libmdmp_stream_free(
	          &stream,
	          &error );

	MDMP_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MDMP_TEST_ASSERT_IS_NULL(
	 "stream",
	 stream );

	MDMP_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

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

	memory_free(
	 data );

	data = NULL;

	/* Test error cases
	 */
	result = libmdmp_stream_initialize(
	          NULL,
	          NULL,
	          NULL,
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

	stream = (libmdmp_stream_t *) 0x12345678UL;

	result = libmdmp_stream_initialize(
	          &stream,
	          NULL,
	          NULL,
	          NULL,
	          &error );

	stream = NULL;

	MDMP_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	MDMP_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libmdmp_stream_initialize(
	          &stream,
	          NULL,
	          NULL,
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

#if defined( HAVE_MDMP_TEST_MEMORY )

	result = libmdmp_stream_descriptor_initialize(
	          &stream_descriptor,
	          &error );

	if( result != 1 )
	{
		goto on_error;
	}
	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test libmdmp_stream_initialize with malloc failing
		 */
		mdmp_test_malloc_attempts_before_fail = test_number;

		result = libmdmp_stream_initialize(
		          &stream,
		          NULL,
		          NULL,
		          stream_descriptor,
		          &error );

		if( mdmp_test_malloc_attempts_before_fail != -1 )
		{
			mdmp_test_malloc_attempts_before_fail = -1;

			if( stream != NULL )
			{
				libmdmp_stream_free(
				 &stream,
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
			 "stream",
			 stream );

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
		/* Test libmdmp_stream_initialize with memset failing
		 */
		mdmp_test_memset_attempts_before_fail = test_number;

		result = libmdmp_stream_initialize(
		          &stream,
		          NULL,
		          NULL,
		          stream_descriptor,
		          &error );

		if( mdmp_test_memset_attempts_before_fail != -1 )
		{
			mdmp_test_memset_attempts_before_fail = -1;

			if( stream != NULL )
			{
				libmdmp_stream_free(
				 &stream,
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
			 "stream",
			 stream );

			MDMP_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
	result = libmdmp_stream_descriptor_free(
	          &stream_descriptor,
	          &error );

	if( result != 1 )
	{
		goto on_error;
	}
#endif /* defined( HAVE_MDMP_TEST_MEMORY ) */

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
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	if( stream_descriptor != NULL )
	{
		libmdmp_stream_descriptor_free(
		 &stream_descriptor,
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

/* Tests the libmdmp_stream_free function
 * Returns 1 if successful or 0 if not
 */
int mdmp_test_stream_free(
     void )
{
	libcerror_error_t *error                       = NULL;
	libmdmp_stream_t *stream                       = NULL;
	int result                                     = 0;

#if defined( __GNUC__ ) && !defined( LIBMDMP_DLL_IMPORT )
	libmdmp_stream_descriptor_t *stream_descriptor = NULL;
#endif

#if defined( __GNUC__ ) && !defined( LIBMDMP_DLL_IMPORT )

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

	result = libmdmp_stream_initialize(
	          &stream,
	          NULL,
	          NULL,
	          stream_descriptor,
	          &error );

	MDMP_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MDMP_TEST_ASSERT_IS_NOT_NULL(
	 "stream",
	 stream );

	MDMP_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libmdmp_stream_free(
	          &stream,
	          &error );

	MDMP_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MDMP_TEST_ASSERT_IS_NULL(
	 "stream",
	 stream );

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

#endif /* defined( __GNUC__ ) && !defined( LIBMDMP_DLL_IMPORT ) */

	/* Test error cases
	 */
	result = libmdmp_stream_free(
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
	if( stream != NULL )
	{
		libmdmp_stream_free(
		 &stream,
		 NULL );
	}
#if defined( __GNUC__ ) && !defined( LIBMDMP_DLL_IMPORT )
	if( stream_descriptor != NULL )
	{
		libmdmp_stream_descriptor_free(
		 &stream_descriptor,
		 NULL );
	}
#endif
	return( 0 );
}

#if defined( __GNUC__ ) && !defined( LIBMDMP_DLL_IMPORT )

/* Tests the libmdmp_stream_get_type function
 * Returns 1 if successful or 0 if not
 */
int mdmp_test_stream_get_type(
     void )
{
	libcerror_error_t *error                       = NULL;
	libmdmp_stream_t *stream                       = NULL;
	libbfio_handle_t *file_io_handle               = NULL;
	libmdmp_stream_descriptor_t *stream_descriptor = NULL;
	uint8_t *data                                  = NULL;
	uint32_t type                                  = 0;
	int result                                     = 0;

	/* Test regular cases
	 */
	data = mdmp_test_generate_zeroed_data(
	        16 );

	MDMP_TEST_ASSERT_IS_NOT_NULL(
	 "data",
	 data );

	result = mdmp_test_open_test_stream(
	          &stream,
	          &file_io_handle,
	          &stream_descriptor,
	          data,
	          16,
	          &error );

	MDMP_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MDMP_TEST_ASSERT_IS_NOT_NULL(
	 "stream",
	 stream );

	MDMP_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	stream_descriptor->type = 0x12345678UL;

	result = libmdmp_stream_get_type(
	          stream,
	          &type,
	          &error );

	MDMP_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MDMP_TEST_ASSERT_EQUAL_UINT32(
	 "type",
	 type,
	 (uint32_t) 0x12345678UL );

	MDMP_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libmdmp_stream_get_type(
	          NULL,
	          &type,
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

	result = libmdmp_stream_get_type(
	          stream,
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
	result = libmdmp_stream_free(
	          &stream,
	          &error );

	MDMP_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MDMP_TEST_ASSERT_IS_NULL(
	 "stream",
	 stream );

	MDMP_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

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

	memory_free(
	 data );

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
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	if( stream_descriptor != NULL )
	{
		libmdmp_stream_descriptor_free(
		 &stream_descriptor,
		 NULL );
	}
	if( data != NULL )
	{
		memory_free(
		 data );
	}
	return( 0 );
}

/* Tests the libmdmp_stream_read_buffer function
 * Returns 1 if successful or 0 if not
 */
int mdmp_test_stream_read_buffer(
     void )
{
	libcerror_error_t *error                       = NULL;
	libmdmp_stream_t *stream                       = NULL;
	libbfio_handle_t *file_io_handle               = NULL;
	libmdmp_stream_descriptor_t *stream_descriptor = NULL;
	uint8_t *data                                  = NULL;
	uint8_t *read_buffer                           = NULL;
	off64_t offset                                 = 0;
	ssize_t read_count                             = 0;
	void *memset_result                            = NULL;
	int result                                     = 0;

	/* Test regular cases
	 */
	data = mdmp_test_generate_sequential_data(
	        16 );

	MDMP_TEST_ASSERT_IS_NOT_NULL(
	 "data",
	 data );

	read_buffer = memory_allocate(
	               16 );

	MDMP_TEST_ASSERT_IS_NOT_NULL(
	 "read_buffer",
	 read_buffer );

	memset_result = memory_set(
	                 read_buffer,
	                 0,
	                 16 );

	MDMP_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	result = mdmp_test_open_test_stream(
	          &stream,
	          &file_io_handle,
	          &stream_descriptor,
	          data,
	          16,
	          &error );

	MDMP_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MDMP_TEST_ASSERT_IS_NOT_NULL(
	 "stream",
	 stream );

	MDMP_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	read_count = libmdmp_stream_read_buffer(
	              stream,
	              read_buffer,
	              16,
	              &error );

	MDMP_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 16 );

	result = memory_compare(
	          read_buffer,
	          data,
	          16 );

	MDMP_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	MDMP_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	offset = libmdmp_stream_seek_offset(
	          stream,
	          (off64_t) 4,
	          SEEK_SET,
	          &error );

	MDMP_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 offset );

	MDMP_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	read_count = libmdmp_stream_read_buffer(
	              stream,
	              read_buffer,
	              4,
	              &error );

	MDMP_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 4 );

	result = memory_compare(
	          read_buffer,
	          data + 4,
	          4 );

	MDMP_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	MDMP_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Reading beyond the end of the stream returns only the remaining data
	 */
	read_count = libmdmp_stream_read_buffer(
	              stream,
	              read_buffer,
	              16,
	              &error );

	MDMP_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 8 );

	MDMP_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Reading at the end of the stream returns no data
	 */
	read_count = libmdmp_stream_read_buffer(
	              stream,
	              read_buffer,
	              16,
	              &error );

	MDMP_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 0 );

	MDMP_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	read_count = libmdmp_stream_read_buffer(
	              NULL,
	              read_buffer,
	              16,
	              &error );

	MDMP_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	MDMP_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = libmdmp_stream_free(
	          &stream,
	          &error );

	MDMP_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MDMP_TEST_ASSERT_IS_NULL(
	 "stream",
	 stream );

	MDMP_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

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

	memory_free(
	 data );

	memory_free(
	 read_buffer );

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
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	if( stream_descriptor != NULL )
	{
		libmdmp_stream_descriptor_free(
		 &stream_descriptor,
		 NULL );
	}
	if( data != NULL )
	{
		memory_free(
		 data );
	}
	if( read_buffer != NULL )
	{
		memory_free(
		 read_buffer );
	}
	return( 0 );
}

/* Tests the libmdmp_stream_read_buffer_at_offset function
 * Returns 1 if successful or 0 if not
 */
int mdmp_test_stream_read_buffer_at_offset(
     void )
{
	libcerror_error_t *error                       = NULL;
	libmdmp_stream_t *stream                       = NULL;
	libbfio_handle_t *file_io_handle               = NULL;
	libmdmp_stream_descriptor_t *stream_descriptor = NULL;
	uint8_t *data                                  = NULL;
	uint8_t *read_buffer                           = NULL;
	ssize_t read_count                             = 0;
	void *memset_result                            = NULL;
	int result                                     = 0;

	/* Test regular cases
	 */
	data = mdmp_test_generate_sequential_data(
	        16 );

	MDMP_TEST_ASSERT_IS_NOT_NULL(
	 "data",
	 data );

	read_buffer = memory_allocate(
	               16 );

	MDMP_TEST_ASSERT_IS_NOT_NULL(
	 "read_buffer",
	 read_buffer );

	memset_result = memory_set(
	                 read_buffer,
	                 0,
	                 16 );

	MDMP_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	result = mdmp_test_open_test_stream(
	          &stream,
	          &file_io_handle,
	          &stream_descriptor,
	          data,
	          16,
	          &error );

	MDMP_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MDMP_TEST_ASSERT_IS_NOT_NULL(
	 "stream",
	 stream );

	MDMP_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	read_count = libmdmp_stream_read_buffer_at_offset(
	              stream,
	              read_buffer,
	              16,
	              (off64_t) 0,
	              &error );

	MDMP_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 16 );

	result = memory_compare(
	          read_buffer,
	          data,
	          16 );

	MDMP_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	MDMP_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	read_count = libmdmp_stream_read_buffer_at_offset(
	              stream,
	              read_buffer,
	              4,
	              (off64_t) 4,
	              &error );

	MDMP_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 4 );

	result = memory_compare(
	          read_buffer,
	          data + 4,
	          4 );

	MDMP_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	MDMP_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Reading at the end of the stream returns no data
	 */
	read_count = libmdmp_stream_read_buffer_at_offset(
	              stream,
	              read_buffer,
	              4,
	              (off64_t) 16,
	              &error );

	MDMP_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 0 );

	MDMP_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	read_count = libmdmp_stream_read_buffer_at_offset(
	              NULL,
	              read_buffer,
	              16,
	              (off64_t) 0,
	              &error );

	MDMP_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	MDMP_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = libmdmp_stream_free(
	          &stream,
	          &error );

	MDMP_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MDMP_TEST_ASSERT_IS_NULL(
	 "stream",
	 stream );

	MDMP_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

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

	memory_free(
	 data );

	memory_free(
	 read_buffer );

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
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	if( stream_descriptor != NULL )
	{
		libmdmp_stream_descriptor_free(
		 &stream_descriptor,
		 NULL );
	}
	if( data != NULL )
	{
		memory_free(
		 data );
	}
	if( read_buffer != NULL )
	{
		memory_free(
		 read_buffer );
	}
	return( 0 );
}

/* Tests the libmdmp_stream_seek_offset function
 * Returns 1 if successful or 0 if not
 */
int mdmp_test_stream_seek_offset(
     void )
{
	libcerror_error_t *error                       = NULL;
	libmdmp_stream_t *stream                       = NULL;
	libbfio_handle_t *file_io_handle               = NULL;
	libmdmp_stream_descriptor_t *stream_descriptor = NULL;
	uint8_t *data                                  = NULL;
	off64_t offset                                 = 0;
	int result                                     = 0;

	/* Test regular cases
	 */
	data = mdmp_test_generate_zeroed_data(
	        16 );

	MDMP_TEST_ASSERT_IS_NOT_NULL(
	 "data",
	 data );

	result = mdmp_test_open_test_stream(
	          &stream,
	          &file_io_handle,
	          &stream_descriptor,
	          data,
	          16,
	          &error );

	MDMP_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MDMP_TEST_ASSERT_IS_NOT_NULL(
	 "stream",
	 stream );

	MDMP_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	offset = libmdmp_stream_seek_offset(
	          stream,
	          (off64_t) 4,
	          SEEK_SET,
	          &error );

	MDMP_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) 4 );

	MDMP_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	offset = libmdmp_stream_seek_offset(
	          stream,
	          (off64_t) 2,
	          SEEK_CUR,
	          &error );

	MDMP_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) 6 );

	MDMP_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	offset = libmdmp_stream_seek_offset(
	          stream,
	          (off64_t) -4,
	          SEEK_END,
	          &error );

	MDMP_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) 12 );

	MDMP_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	offset = libmdmp_stream_seek_offset(
	          stream,
	          (off64_t) 0,
	          SEEK_SET,
	          &error );

	MDMP_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) 0 );

	MDMP_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	offset = libmdmp_stream_seek_offset(
	          NULL,
	          (off64_t) 0,
	          SEEK_SET,
	          &error );

	MDMP_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) -1 );

	MDMP_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	offset = libmdmp_stream_seek_offset(
	          stream,
	          (off64_t) 0,
	          42,
	          &error );

	MDMP_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) -1 );

	MDMP_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	offset = libmdmp_stream_seek_offset(
	          stream,
	          (off64_t) -1,
	          SEEK_SET,
	          &error );

	MDMP_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) -1 );

	MDMP_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = libmdmp_stream_free(
	          &stream,
	          &error );

	MDMP_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MDMP_TEST_ASSERT_IS_NULL(
	 "stream",
	 stream );

	MDMP_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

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

	memory_free(
	 data );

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
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	if( stream_descriptor != NULL )
	{
		libmdmp_stream_descriptor_free(
		 &stream_descriptor,
		 NULL );
	}
	if( data != NULL )
	{
		memory_free(
		 data );
	}
	return( 0 );
}

/* Tests the libmdmp_stream_get_offset function
 * Returns 1 if successful or 0 if not
 */
int mdmp_test_stream_get_offset(
     void )
{
	libcerror_error_t *error                       = NULL;
	libmdmp_stream_t *stream                       = NULL;
	libbfio_handle_t *file_io_handle               = NULL;
	libmdmp_stream_descriptor_t *stream_descriptor = NULL;
	uint8_t *data                                  = NULL;
	off64_t offset                                 = 0;
	int result                                     = 0;

	/* Test regular cases
	 */
	data = mdmp_test_generate_zeroed_data(
	        16 );

	MDMP_TEST_ASSERT_IS_NOT_NULL(
	 "data",
	 data );

	result = mdmp_test_open_test_stream(
	          &stream,
	          &file_io_handle,
	          &stream_descriptor,
	          data,
	          16,
	          &error );

	MDMP_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MDMP_TEST_ASSERT_IS_NOT_NULL(
	 "stream",
	 stream );

	MDMP_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libmdmp_stream_get_offset(
	          stream,
	          &offset,
	          &error );

	MDMP_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MDMP_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) 0 );

	MDMP_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	offset = libmdmp_stream_seek_offset(
	          stream,
	          (off64_t) 8,
	          SEEK_SET,
	          &error );

	MDMP_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) 8 );

	MDMP_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libmdmp_stream_get_offset(
	          stream,
	          &offset,
	          &error );

	MDMP_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MDMP_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) 8 );

	MDMP_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libmdmp_stream_get_offset(
	          NULL,
	          &offset,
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

	result = libmdmp_stream_get_offset(
	          stream,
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
	result = libmdmp_stream_free(
	          &stream,
	          &error );

	MDMP_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MDMP_TEST_ASSERT_IS_NULL(
	 "stream",
	 stream );

	MDMP_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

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

	memory_free(
	 data );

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
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	if( stream_descriptor != NULL )
	{
		libmdmp_stream_descriptor_free(
		 &stream_descriptor,
		 NULL );
	}
	if( data != NULL )
	{
		memory_free(
		 data );
	}
	return( 0 );
}

/* Tests the libmdmp_stream_get_size function
 * Returns 1 if successful or 0 if not
 */
int mdmp_test_stream_get_size(
     void )
{
	libcerror_error_t *error                       = NULL;
	libmdmp_stream_t *stream                       = NULL;
	libbfio_handle_t *file_io_handle               = NULL;
	libmdmp_stream_descriptor_t *stream_descriptor = NULL;
	uint8_t *data                                  = NULL;
	size64_t size                                  = 0;
	int result                                     = 0;

	/* Test regular cases
	 */
	data = mdmp_test_generate_zeroed_data(
	        16 );

	MDMP_TEST_ASSERT_IS_NOT_NULL(
	 "data",
	 data );

	result = mdmp_test_open_test_stream(
	          &stream,
	          &file_io_handle,
	          &stream_descriptor,
	          data,
	          16,
	          &error );

	MDMP_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MDMP_TEST_ASSERT_IS_NOT_NULL(
	 "stream",
	 stream );

	MDMP_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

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
	 (size64_t) 16 );

	MDMP_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libmdmp_stream_get_size(
	          NULL,
	          &size,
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

	result = libmdmp_stream_get_size(
	          stream,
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
	result = libmdmp_stream_free(
	          &stream,
	          &error );

	MDMP_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MDMP_TEST_ASSERT_IS_NULL(
	 "stream",
	 stream );

	MDMP_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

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

	memory_free(
	 data );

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
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	if( stream_descriptor != NULL )
	{
		libmdmp_stream_descriptor_free(
		 &stream_descriptor,
		 NULL );
	}
	if( data != NULL )
	{
		memory_free(
		 data );
	}
	return( 0 );
}

/* Tests the libmdmp_stream_get_start_offset function
 * Returns 1 if successful or 0 if not
 */
int mdmp_test_stream_get_start_offset(
     void )
{
	libcerror_error_t *error                       = NULL;
	libmdmp_stream_t *stream                       = NULL;
	libbfio_handle_t *file_io_handle               = NULL;
	libmdmp_stream_descriptor_t *stream_descriptor = NULL;
	uint8_t *data                                  = NULL;
	off64_t start_offset                           = 0;
	int result                                     = 0;

	/* Test regular cases
	 */
	data = mdmp_test_generate_zeroed_data(
	        16 );

	MDMP_TEST_ASSERT_IS_NOT_NULL(
	 "data",
	 data );

	result = mdmp_test_open_test_stream(
	          &stream,
	          &file_io_handle,
	          &stream_descriptor,
	          data,
	          16,
	          &error );

	MDMP_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MDMP_TEST_ASSERT_IS_NOT_NULL(
	 "stream",
	 stream );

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
	 (int64_t) 0 );

	MDMP_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libmdmp_stream_get_start_offset(
	          NULL,
	          &start_offset,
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
	result = libmdmp_stream_free(
	          &stream,
	          &error );

	MDMP_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MDMP_TEST_ASSERT_IS_NULL(
	 "stream",
	 stream );

	MDMP_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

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

	memory_free(
	 data );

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
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	if( stream_descriptor != NULL )
	{
		libmdmp_stream_descriptor_free(
		 &stream_descriptor,
		 NULL );
	}
	if( data != NULL )
	{
		memory_free(
		 data );
	}
	return( 0 );
}

/* Tests the libmdmp_stream_get_data_file_io_handle function
 * Returns 1 if successful or 0 if not
 */
int mdmp_test_stream_get_data_file_io_handle(
     void )
{
	libcerror_error_t *error                       = NULL;
	libmdmp_stream_t *stream                       = NULL;
	libbfio_handle_t *file_io_handle               = NULL;
	libbfio_handle_t *stream_file_io_handle        = NULL;
	libmdmp_stream_descriptor_t *stream_descriptor = NULL;
	uint8_t *data                                  = NULL;
	uint8_t *read_buffer                           = NULL;
	off64_t offset                                 = 0;
	size64_t size                                  = 0;
	ssize_t read_count                             = 0;
	uint32_t stream_type                           = 0;
	void *memset_result                            = NULL;
	int result                                     = 0;

#if defined( HAVE_MDMP_TEST_MEMORY )
	int test_number                                = 0;
#endif

	/* Test regular cases
	 */
	data = mdmp_test_generate_sequential_data(
	        16 );

	MDMP_TEST_ASSERT_IS_NOT_NULL(
	 "data",
	 data );

	read_buffer = memory_allocate(
	               16 );

	MDMP_TEST_ASSERT_IS_NOT_NULL(
	 "read_buffer",
	 read_buffer );

	memset_result = memory_set(
	                 read_buffer,
	                 0,
	                 16 );

	MDMP_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	result = mdmp_test_open_test_stream(
	          &stream,
	          &file_io_handle,
	          &stream_descriptor,
	          data,
	          16,
	          &error );

	MDMP_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MDMP_TEST_ASSERT_IS_NOT_NULL(
	 "stream",
	 stream );

	MDMP_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libmdmp_stream_get_data_file_io_handle(
	          stream,
	          &stream_file_io_handle,
	          &error );

	MDMP_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MDMP_TEST_ASSERT_IS_NOT_NULL(
	 "stream_file_io_handle",
	 stream_file_io_handle );

	MDMP_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbfio_handle_open(
	          stream_file_io_handle,
	          LIBBFIO_OPEN_READ,
	          &error );

	MDMP_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MDMP_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	read_count = libbfio_handle_read_buffer(
	              stream_file_io_handle,
	              read_buffer,
	              16,
	              &error );

	MDMP_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 16 );

	result = memory_compare(
	          read_buffer,
	          data,
	          16 );

	MDMP_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	MDMP_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbfio_handle_close(
	          stream_file_io_handle,
	          &error );

	MDMP_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	MDMP_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbfio_handle_free(
	          &stream_file_io_handle,
	          &error );

	MDMP_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MDMP_TEST_ASSERT_IS_NULL(
	 "stream_file_io_handle",
	 stream_file_io_handle );

	MDMP_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libmdmp_stream_get_data_file_io_handle(
	          NULL,
	          &stream_file_io_handle,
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

	result = libmdmp_stream_get_data_file_io_handle(
	          stream,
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

	stream_file_io_handle = (libbfio_handle_t *) 0x12345678UL;

	result = libmdmp_stream_get_data_file_io_handle(
	          stream,
	          &stream_file_io_handle,
	          &error );

	stream_file_io_handle = NULL;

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
	     test_number < 2;
	     test_number++ )
	{
		/* Test libmdmp_stream_get_data_file_io_handle with malloc failing
		 */
		mdmp_test_malloc_attempts_before_fail = test_number;

		result = libmdmp_stream_get_data_file_io_handle(
		          stream,
		          &stream_file_io_handle,
		          &error );

		if( mdmp_test_malloc_attempts_before_fail != -1 )
		{
			mdmp_test_malloc_attempts_before_fail = -1;

			if( stream_file_io_handle != NULL )
			{
				libbfio_handle_free(
				 &stream_file_io_handle,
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
			 "stream_file_io_handle",
			 stream_file_io_handle );

			MDMP_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( HAVE_MDMP_TEST_MEMORY ) */

	/* Test error cases when stream descriptor is missing
	 */
	( (libmdmp_internal_stream_t *) stream )->stream_descriptor = NULL;

	result = libmdmp_stream_get_type(
	          stream,
	          &stream_type,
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

	read_count = libmdmp_stream_read_buffer(
	              stream,
	              read_buffer,
	              16,
	              &error );

	MDMP_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	MDMP_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	offset = libmdmp_stream_seek_offset(
	          stream,
	          0,
	          SEEK_SET,
	          &error );

	MDMP_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) -1 );

	MDMP_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libmdmp_stream_get_offset(
	          stream,
	          &offset,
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

	result = libmdmp_stream_get_size(
	          stream,
	          &size,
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

	result = libmdmp_stream_get_start_offset(
	          stream,
	          &offset,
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

	( (libmdmp_internal_stream_t *) stream )->stream_descriptor = stream_descriptor;

	/* Test read buffer and start offset failure paths
	 */
	read_count = libmdmp_stream_read_buffer(
	              stream,
	              NULL,
	              16,
	              &error );

	MDMP_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	MDMP_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	read_count = libmdmp_stream_read_buffer_at_offset(
	              stream,
	              NULL,
	              16,
	              0,
	              &error );

	MDMP_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	MDMP_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libmdmp_stream_get_start_offset(
	          stream,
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
	result = libmdmp_stream_free(
	          &stream,
	          &error );

	MDMP_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MDMP_TEST_ASSERT_IS_NULL(
	 "stream",
	 stream );

	MDMP_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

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

	memory_free(
	 data );

	memory_free(
	 read_buffer );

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
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	if( stream_file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &stream_file_io_handle,
		 NULL );
	}
	if( stream_descriptor != NULL )
	{
		libmdmp_stream_descriptor_free(
		 &stream_descriptor,
		 NULL );
	}
	if( data != NULL )
	{
		memory_free(
		 data );
	}
	if( read_buffer != NULL )
	{
		memory_free(
		 read_buffer );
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
	 "libmdmp_stream_initialize",
	 mdmp_test_stream_initialize );

#endif /* defined( __GNUC__ ) && !defined( LIBMDMP_DLL_IMPORT ) */

	MDMP_TEST_RUN(
	 "libmdmp_stream_free",
	 mdmp_test_stream_free );

#if defined( __GNUC__ ) && !defined( LIBMDMP_DLL_IMPORT )

	MDMP_TEST_RUN(
	 "libmdmp_stream_get_type",
	 mdmp_test_stream_get_type );

	MDMP_TEST_RUN(
	 "libmdmp_stream_read_buffer",
	 mdmp_test_stream_read_buffer );

	MDMP_TEST_RUN(
	 "libmdmp_stream_read_buffer_at_offset",
	 mdmp_test_stream_read_buffer_at_offset );

	MDMP_TEST_RUN(
	 "libmdmp_stream_seek_offset",
	 mdmp_test_stream_seek_offset );

	MDMP_TEST_RUN(
	 "libmdmp_stream_get_offset",
	 mdmp_test_stream_get_offset );

	MDMP_TEST_RUN(
	 "libmdmp_stream_get_size",
	 mdmp_test_stream_get_size );

	MDMP_TEST_RUN(
	 "libmdmp_stream_get_start_offset",
	 mdmp_test_stream_get_start_offset );

	MDMP_TEST_RUN(
	 "libmdmp_stream_get_data_file_io_handle",
	 mdmp_test_stream_get_data_file_io_handle );

#endif /* defined( __GNUC__ ) && !defined( LIBMDMP_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
