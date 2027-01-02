/*
 * Library stream_io_handle type test program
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

#include "../libmdmp/libmdmp_stream_io_handle.h"

#if defined( __GNUC__ ) && !defined( LIBMDMP_DLL_IMPORT )

/* Tests the libmdmp_stream_io_handle_initialize function
 * Returns 1 if successful or 0 if not
 */
int mdmp_test_stream_io_handle_initialize(
     void )
{
	libcerror_error_t *error              = NULL;
	libmdmp_stream_io_handle_t *io_handle = NULL;
	libmdmp_stream_t *stream              = NULL;
	int result                            = 0;

#if defined( HAVE_MDMP_TEST_MEMORY )
	int number_of_malloc_fail_tests       = 1;
	int number_of_memset_fail_tests       = 1;
	int test_number                       = 0;
#endif

	/* Test regular cases
	 */
	stream = (libmdmp_stream_t *) 0x12345678UL;

	result = libmdmp_stream_io_handle_initialize(
	          &io_handle,
	          stream,
	          &error );

	MDMP_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MDMP_TEST_ASSERT_IS_NOT_NULL(
	 "io_handle",
	 io_handle );

	MDMP_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libmdmp_stream_io_handle_free(
	          &io_handle,
	          &error );

	MDMP_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MDMP_TEST_ASSERT_IS_NULL(
	 "io_handle",
	 io_handle );

	MDMP_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libmdmp_stream_io_handle_initialize(
	          NULL,
	          stream,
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

	io_handle = (libmdmp_stream_io_handle_t *) 0x12345678UL;

	result = libmdmp_stream_io_handle_initialize(
	          &io_handle,
	          stream,
	          &error );

	io_handle = NULL;

	MDMP_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	MDMP_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libmdmp_stream_io_handle_initialize(
	          &io_handle,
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

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test libmdmp_stream_io_handle_initialize with malloc failing
		 */
		mdmp_test_malloc_attempts_before_fail = test_number;

		result = libmdmp_stream_io_handle_initialize(
		          &io_handle,
		          stream,
		          &error );

		if( mdmp_test_malloc_attempts_before_fail != -1 )
		{
			mdmp_test_malloc_attempts_before_fail = -1;

			if( io_handle != NULL )
			{
				libmdmp_stream_io_handle_free(
				 &io_handle,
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
			 "io_handle",
			 io_handle );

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
		/* Test libmdmp_stream_io_handle_initialize with memset failing
		 */
		mdmp_test_memset_attempts_before_fail = test_number;

		result = libmdmp_stream_io_handle_initialize(
		          &io_handle,
		          stream,
		          &error );

		if( mdmp_test_memset_attempts_before_fail != -1 )
		{
			mdmp_test_memset_attempts_before_fail = -1;

			if( io_handle != NULL )
			{
				libmdmp_stream_io_handle_free(
				 &io_handle,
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
			 "io_handle",
			 io_handle );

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
	if( io_handle != NULL )
	{
		libmdmp_stream_io_handle_free(
		 &io_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libmdmp_stream_io_handle_free function
 * Returns 1 if successful or 0 if not
 */
int mdmp_test_stream_io_handle_free(
     void )
{
	libcerror_error_t *error              = NULL;
	libmdmp_stream_io_handle_t *io_handle = NULL;
	libmdmp_stream_t *stream              = NULL;
	int result                            = 0;

	/* Test regular cases
	 */
	stream = (libmdmp_stream_t *) 0x12345678UL;

	result = libmdmp_stream_io_handle_initialize(
	          &io_handle,
	          stream,
	          &error );

	MDMP_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MDMP_TEST_ASSERT_IS_NOT_NULL(
	 "io_handle",
	 io_handle );

	MDMP_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libmdmp_stream_io_handle_free(
	          &io_handle,
	          &error );

	MDMP_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MDMP_TEST_ASSERT_IS_NULL(
	 "io_handle",
	 io_handle );

	MDMP_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libmdmp_stream_io_handle_free(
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
	if( io_handle != NULL )
	{
		libmdmp_stream_io_handle_free(
		 &io_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libmdmp_stream_io_handle_clone function
 * Returns 1 if successful or 0 if not
 */
int mdmp_test_stream_io_handle_clone(
     void )
{
	libcerror_error_t *error                          = NULL;
	libmdmp_stream_io_handle_t *destination_io_handle = NULL;
	libmdmp_stream_io_handle_t *source_io_handle      = NULL;
	libmdmp_stream_t *stream                          = NULL;
	int result                                        = 0;

	/* Test regular cases
	 */
	stream = (libmdmp_stream_t *) 0x12345678UL;

	result = libmdmp_stream_io_handle_initialize(
	          &source_io_handle,
	          stream,
	          &error );

	MDMP_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MDMP_TEST_ASSERT_IS_NOT_NULL(
	 "source_io_handle",
	 source_io_handle );

	MDMP_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	source_io_handle->access_flags = 0x12345678;

	result = libmdmp_stream_io_handle_clone(
	          &destination_io_handle,
	          source_io_handle,
	          &error );

	MDMP_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MDMP_TEST_ASSERT_IS_NOT_NULL(
	 "destination_io_handle",
	 destination_io_handle );

	MDMP_TEST_ASSERT_EQUAL_INT(
	 "access_flags",
	 destination_io_handle->access_flags,
	 0x12345678 );

	MDMP_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libmdmp_stream_io_handle_free(
	          &destination_io_handle,
	          &error );

	MDMP_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MDMP_TEST_ASSERT_IS_NULL(
	 "destination_io_handle",
	 destination_io_handle );

	MDMP_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#if defined( HAVE_MDMP_TEST_MEMORY )

	/* Test libmdmp_stream_io_handle_clone with malloc failing
	 */
	mdmp_test_malloc_attempts_before_fail = 0;

	result = libmdmp_stream_io_handle_clone(
	          &destination_io_handle,
	          source_io_handle,
	          &error );

	if( mdmp_test_malloc_attempts_before_fail != -1 )
	{
		mdmp_test_malloc_attempts_before_fail = -1;

		if( destination_io_handle != NULL )
		{
			libmdmp_stream_io_handle_free(
			 &destination_io_handle,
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
		 "destination_io_handle",
		 destination_io_handle );

		MDMP_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
#endif /* defined( HAVE_MDMP_TEST_MEMORY ) */

	result = libmdmp_stream_io_handle_clone(
	          &destination_io_handle,
	          NULL,
	          &error );

	MDMP_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MDMP_TEST_ASSERT_IS_NULL(
	 "destination_io_handle",
	 destination_io_handle );

	MDMP_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libmdmp_stream_io_handle_free(
	          &source_io_handle,
	          &error );

	MDMP_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MDMP_TEST_ASSERT_IS_NULL(
	 "source_io_handle",
	 source_io_handle );

	MDMP_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libmdmp_stream_io_handle_clone(
	          NULL,
	          source_io_handle,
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

	destination_io_handle = (libmdmp_stream_io_handle_t *) 0x12345678UL;

	result = libmdmp_stream_io_handle_clone(
	          &destination_io_handle,
	          source_io_handle,
	          &error );

	destination_io_handle = NULL;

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
	if( destination_io_handle != NULL )
	{
		libmdmp_stream_io_handle_free(
		 &destination_io_handle,
		 NULL );
	}
	if( source_io_handle != NULL )
	{
		libmdmp_stream_io_handle_free(
		 &source_io_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libmdmp_stream_io_handle_open function
 * Returns 1 if successful or 0 if not
 */
int mdmp_test_stream_io_handle_open(
     void )
{
	libcerror_error_t *error              = NULL;
	libmdmp_stream_io_handle_t *io_handle = NULL;
	libmdmp_stream_io_handle_t null_io_handle;
	libmdmp_stream_t *stream              = NULL;
	void *memset_result                   = NULL;
	int result                            = 0;

	/* Test regular cases
	 */
	stream = (libmdmp_stream_t *) 0x12345678UL;

	result = libmdmp_stream_io_handle_initialize(
	          &io_handle,
	          stream,
	          &error );

	MDMP_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MDMP_TEST_ASSERT_IS_NOT_NULL(
	 "io_handle",
	 io_handle );

	MDMP_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libmdmp_stream_io_handle_open(
	          io_handle,
	          LIBBFIO_OPEN_READ,
	          &error );

	MDMP_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MDMP_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libmdmp_stream_io_handle_close(
	          io_handle,
	          &error );

	MDMP_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	MDMP_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libmdmp_stream_io_handle_free(
	          &io_handle,
	          &error );

	MDMP_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MDMP_TEST_ASSERT_IS_NULL(
	 "io_handle",
	 io_handle );

	MDMP_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libmdmp_stream_io_handle_open(
	          NULL,
	          LIBBFIO_OPEN_READ,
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
	                 &null_io_handle,
	                 0,
	                 sizeof( libmdmp_stream_io_handle_t ) );

	MDMP_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	result = libmdmp_stream_io_handle_open(
	          &null_io_handle,
	          LIBBFIO_OPEN_READ,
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

	result = libmdmp_stream_io_handle_initialize(
	          &io_handle,
	          stream,
	          &error );

	if( result != 1 )
	{
		goto on_error;
	}
	result = libmdmp_stream_io_handle_open(
	          io_handle,
	          LIBBFIO_OPEN_READ,
	          &error );

	if( result != 1 )
	{
		goto on_error;
	}
	result = libmdmp_stream_io_handle_open(
	          io_handle,
	          LIBBFIO_OPEN_READ,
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

	result = libmdmp_stream_io_handle_close(
	          io_handle,
	          &error );

	if( result != 0 )
	{
		goto on_error;
	}
	result = libmdmp_stream_io_handle_open(
	          io_handle,
	          0,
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

	result = libmdmp_stream_io_handle_open(
	          io_handle,
	          LIBBFIO_OPEN_READ | LIBBFIO_ACCESS_FLAG_WRITE,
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

	result = libmdmp_stream_io_handle_free(
	          &io_handle,
	          &error );

	if( result != 1 )
	{
		goto on_error;
	}
	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( io_handle != NULL )
	{
		libmdmp_stream_io_handle_free(
		 &io_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libmdmp_stream_io_handle_close function
 * Returns 1 if successful or 0 if not
 */
int mdmp_test_stream_io_handle_close(
     void )
{
	libcerror_error_t *error              = NULL;
	libmdmp_stream_io_handle_t *io_handle = NULL;
	libmdmp_stream_io_handle_t null_io_handle;
	libmdmp_stream_t *stream              = NULL;
	void *memset_result                   = NULL;
	int result                            = 0;

	/* Test regular cases
	 */
	stream = (libmdmp_stream_t *) 0x12345678UL;

	result = libmdmp_stream_io_handle_initialize(
	          &io_handle,
	          stream,
	          &error );

	MDMP_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MDMP_TEST_ASSERT_IS_NOT_NULL(
	 "io_handle",
	 io_handle );

	MDMP_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libmdmp_stream_io_handle_open(
	          io_handle,
	          LIBBFIO_OPEN_READ,
	          &error );

	if( result != 1 )
	{
		goto on_error;
	}
	result = libmdmp_stream_io_handle_close(
	          io_handle,
	          &error );

	MDMP_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	MDMP_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libmdmp_stream_io_handle_close(
	          io_handle,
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

	result = libmdmp_stream_io_handle_free(
	          &io_handle,
	          &error );

	MDMP_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MDMP_TEST_ASSERT_IS_NULL(
	 "io_handle",
	 io_handle );

	MDMP_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libmdmp_stream_io_handle_close(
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

	memset_result = memory_set(
	                 &null_io_handle,
	                 0,
	                 sizeof( libmdmp_stream_io_handle_t ) );

	MDMP_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	result = libmdmp_stream_io_handle_close(
	          &null_io_handle,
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

	result = libmdmp_stream_io_handle_initialize(
	          &io_handle,
	          stream,
	          &error );

	if( result != 1 )
	{
		goto on_error;
	}
	result = libmdmp_stream_io_handle_close(
	          io_handle,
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

	result = libmdmp_stream_io_handle_free(
	          &io_handle,
	          &error );

	if( result != 1 )
	{
		goto on_error;
	}
	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( io_handle != NULL )
	{
		libmdmp_stream_io_handle_free(
		 &io_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libmdmp_stream_io_handle_read function
 * Returns 1 if successful or 0 if not
 */
int mdmp_test_stream_io_handle_read(
     void )
{
	libcerror_error_t *error                       = NULL;
	libmdmp_stream_io_handle_t *io_handle          = NULL;
	libmdmp_stream_io_handle_t null_io_handle;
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

	if( result != 1 )
	{
		memory_free(
		 data );

		memory_free(
		 read_buffer );

		return( 0 );
	}
	result = libmdmp_stream_io_handle_initialize(
	          &io_handle,
	          stream,
	          &error );

	if( result != 1 )
	{
		goto on_error;
	}
	result = libmdmp_stream_io_handle_open(
	          io_handle,
	          LIBBFIO_OPEN_READ,
	          &error );

	if( result != 1 )
	{
		goto on_error;
	}
	read_count = libmdmp_stream_io_handle_read(
	              io_handle,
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

	result = libmdmp_stream_io_handle_close(
	          io_handle,
	          &error );

	if( result != 0 )
	{
		goto on_error;
	}
	/* Reading from a closed IO handle fails
	 */
	read_count = libmdmp_stream_io_handle_read(
	              io_handle,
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

	/* Test error cases
	 */
	result = libmdmp_stream_io_handle_open(
	          io_handle,
	          LIBBFIO_OPEN_READ,
	          &error );

	if( result != 1 )
	{
		goto on_error;
	}
	read_count = libmdmp_stream_io_handle_read(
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

	memset_result = memory_set(
	                 &null_io_handle,
	                 0,
	                 sizeof( libmdmp_stream_io_handle_t ) );

	MDMP_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	read_count = libmdmp_stream_io_handle_read(
	              &null_io_handle,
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

	/* Reading with NULL buffer fails
	 */
	read_count = libmdmp_stream_io_handle_read(
	              io_handle,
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

	/* Reading without read access fails
	 */
	io_handle->access_flags = 0;

	read_count = libmdmp_stream_io_handle_read(
	              io_handle,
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
	result = libmdmp_stream_io_handle_free(
	          &io_handle,
	          &error );

	if( result != 1 )
	{
		goto on_error;
	}
	result = libmdmp_stream_free(
	          &stream,
	          &error );

	if( result != 1 )
	{
		goto on_error;
	}
	result = mdmp_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	if( result != 0 )
	{
		goto on_error;
	}
	result = libmdmp_stream_descriptor_free(
	          &stream_descriptor,
	          &error );

	if( result != 1 )
	{
		goto on_error;
	}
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
	if( io_handle != NULL )
	{
		libmdmp_stream_io_handle_free(
		 &io_handle,
		 NULL );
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

/* Tests the libmdmp_stream_io_handle_write function
 * Returns 1 if successful or 0 if not
 */
int mdmp_test_stream_io_handle_write(
     void )
{
	uint8_t data[ 16 ];

	libcerror_error_t *error              = NULL;
	libmdmp_stream_io_handle_t *io_handle = NULL;
	libmdmp_stream_t *stream              = NULL;
	libmdmp_stream_io_handle_t null_io_handle;
	size_t data_index                     = 0;
	ssize_t write_count                   = 0;
	void *memset_result                   = NULL;
	int result                            = 0;

	/* Test regular cases
	 */
	for( data_index = 0;
	     data_index < 16;
	     data_index++ )
	{
		data[ data_index ] = (uint8_t) data_index;
	}
	stream = (libmdmp_stream_t *) 0x12345678UL;

	result = libmdmp_stream_io_handle_initialize(
	          &io_handle,
	          stream,
	          &error );

	if( result != 1 )
	{
		return( 0 );
	}
	result = libmdmp_stream_io_handle_open(
	          io_handle,
	          LIBBFIO_OPEN_READ,
	          &error );

	if( result != 1 )
	{
		goto on_error;
	}
	/* Writing without write access fails
	 */
	write_count = libmdmp_stream_io_handle_write(
	               io_handle,
	               data,
	               16,
	               &error );

	MDMP_TEST_ASSERT_EQUAL_SSIZE(
	 "write_count",
	 write_count,
	 (ssize_t) -1 );

	MDMP_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Note that write access is currently not supported through the
	 * public interface hence the access flags are set directly
	 */
	io_handle->access_flags |= LIBBFIO_ACCESS_FLAG_WRITE;

	write_count = libmdmp_stream_io_handle_write(
	               io_handle,
	               data,
	               16,
	               &error );

	MDMP_TEST_ASSERT_EQUAL_SSIZE(
	 "write_count",
	 write_count,
	 (ssize_t) 0 );

	MDMP_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libmdmp_stream_io_handle_close(
	          io_handle,
	          &error );

	if( result != 0 )
	{
		goto on_error;
	}
	result = libmdmp_stream_io_handle_free(
	          &io_handle,
	          &error );

	if( result != 1 )
	{
		goto on_error;
	}
	/* Test error cases
	 */
	write_count = libmdmp_stream_io_handle_write(
	               NULL,
	               data,
	               16,
	               &error );

	MDMP_TEST_ASSERT_EQUAL_SSIZE(
	 "write_count",
	 write_count,
	 (ssize_t) -1 );

	MDMP_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	memset_result = memory_set(
	                 &null_io_handle,
	                 0,
	                 sizeof( libmdmp_stream_io_handle_t ) );

	MDMP_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	write_count = libmdmp_stream_io_handle_write(
	               &null_io_handle,
	               data,
	               16,
	               &error );

	MDMP_TEST_ASSERT_EQUAL_SSIZE(
	 "write_count",
	 write_count,
	 (ssize_t) -1 );

	MDMP_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libmdmp_stream_io_handle_initialize(
	          &io_handle,
	          stream,
	          &error );

	if( result != 1 )
	{
		goto on_error;
	}
	/* Writing when not open fails
	 */
	write_count = libmdmp_stream_io_handle_write(
	               io_handle,
	               data,
	               16,
	               &error );

	MDMP_TEST_ASSERT_EQUAL_SSIZE(
	 "write_count",
	 write_count,
	 (ssize_t) -1 );

	MDMP_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libmdmp_stream_io_handle_open(
	          io_handle,
	          LIBBFIO_OPEN_READ,
	          &error );

	if( result != 1 )
	{
		goto on_error;
	}
	io_handle->access_flags |= LIBBFIO_ACCESS_FLAG_WRITE;

	write_count = libmdmp_stream_io_handle_write(
	               io_handle,
	               NULL,
	               16,
	               &error );

	MDMP_TEST_ASSERT_EQUAL_SSIZE(
	 "write_count",
	 write_count,
	 (ssize_t) -1 );

	MDMP_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	write_count = libmdmp_stream_io_handle_write(
	               io_handle,
	               data,
	               (size_t) SSIZE_MAX + 1,
	               &error );

	MDMP_TEST_ASSERT_EQUAL_SSIZE(
	 "write_count",
	 write_count,
	 (ssize_t) -1 );

	MDMP_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libmdmp_stream_io_handle_close(
	          io_handle,
	          &error );

	if( result != 0 )
	{
		goto on_error;
	}
	result = libmdmp_stream_io_handle_free(
	          &io_handle,
	          &error );

	if( result != 1 )
	{
		goto on_error;
	}
	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( io_handle != NULL )
	{
		libmdmp_stream_io_handle_free(
		 &io_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libmdmp_stream_io_handle_seek_offset function
 * Returns 1 if successful or 0 if not
 */
int mdmp_test_stream_io_handle_seek_offset(
     void )
{
	libcerror_error_t *error                       = NULL;
	libmdmp_stream_io_handle_t *io_handle          = NULL;
	libmdmp_stream_io_handle_t null_io_handle;
	libmdmp_stream_t *stream                       = NULL;
	libbfio_handle_t *file_io_handle               = NULL;
	libmdmp_stream_descriptor_t *stream_descriptor = NULL;
	uint8_t *data                                  = NULL;
	off64_t offset                                 = 0;
	void *memset_result                            = NULL;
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

	if( result != 1 )
	{
		memory_free(
		 data );

		return( 0 );
	}
	result = libmdmp_stream_io_handle_initialize(
	          &io_handle,
	          stream,
	          &error );

	if( result != 1 )
	{
		goto on_error;
	}
	result = libmdmp_stream_io_handle_open(
	          io_handle,
	          LIBBFIO_OPEN_READ,
	          &error );

	if( result != 1 )
	{
		goto on_error;
	}
	offset = libmdmp_stream_io_handle_seek_offset(
	          io_handle,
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

	offset = libmdmp_stream_io_handle_seek_offset(
	          io_handle,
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

	offset = libmdmp_stream_io_handle_seek_offset(
	          io_handle,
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

	result = libmdmp_stream_io_handle_close(
	          io_handle,
	          &error );

	if( result != 0 )
	{
		goto on_error;
	}
	/* Seeking in a closed IO handle fails
	 */
	offset = libmdmp_stream_io_handle_seek_offset(
	          io_handle,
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

	/* Test error cases
	 */
	result = libmdmp_stream_io_handle_open(
	          io_handle,
	          LIBBFIO_OPEN_READ,
	          &error );

	if( result != 1 )
	{
		goto on_error;
	}
	offset = libmdmp_stream_io_handle_seek_offset(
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

	memset_result = memory_set(
	                 &null_io_handle,
	                 0,
	                 sizeof( libmdmp_stream_io_handle_t ) );

	MDMP_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	offset = libmdmp_stream_io_handle_seek_offset(
	          &null_io_handle,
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

	offset = libmdmp_stream_io_handle_seek_offset(
	          io_handle,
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

	offset = libmdmp_stream_io_handle_seek_offset(
	          io_handle,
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
	result = libmdmp_stream_io_handle_free(
	          &io_handle,
	          &error );

	if( result != 1 )
	{
		goto on_error;
	}
	result = libmdmp_stream_free(
	          &stream,
	          &error );

	if( result != 1 )
	{
		goto on_error;
	}
	result = mdmp_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	if( result != 0 )
	{
		goto on_error;
	}
	result = libmdmp_stream_descriptor_free(
	          &stream_descriptor,
	          &error );

	if( result != 1 )
	{
		goto on_error;
	}
	memory_free(
	 data );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( io_handle != NULL )
	{
		libmdmp_stream_io_handle_free(
		 &io_handle,
		 NULL );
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

/* Tests the libmdmp_stream_io_handle_exists function
 * Returns 1 if successful or 0 if not
 */
int mdmp_test_stream_io_handle_exists(
     void )
{
	libcerror_error_t *error              = NULL;
	libmdmp_stream_io_handle_t *io_handle = NULL;
	libmdmp_stream_io_handle_t null_io_handle;
	libmdmp_stream_t *stream              = NULL;
	void *memset_result                   = NULL;
	int result                            = 0;

	/* Test regular cases
	 */
	stream = (libmdmp_stream_t *) 0x12345678UL;

	result = libmdmp_stream_io_handle_initialize(
	          &io_handle,
	          stream,
	          &error );

	if( result != 1 )
	{
		return( 0 );
	}
	result = libmdmp_stream_io_handle_exists(
	          io_handle,
	          &error );

	MDMP_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MDMP_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libmdmp_stream_io_handle_free(
	          &io_handle,
	          &error );

	if( result != 1 )
	{
		goto on_error;
	}
	/* Test error cases
	 */
	result = libmdmp_stream_io_handle_exists(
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

	memset_result = memory_set(
	                 &null_io_handle,
	                 0,
	                 sizeof( libmdmp_stream_io_handle_t ) );

	MDMP_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	result = libmdmp_stream_io_handle_exists(
	          &null_io_handle,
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
	if( io_handle != NULL )
	{
		libmdmp_stream_io_handle_free(
		 &io_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libmdmp_stream_io_handle_is_open function
 * Returns 1 if successful or 0 if not
 */
int mdmp_test_stream_io_handle_is_open(
     void )
{
	libcerror_error_t *error              = NULL;
	libmdmp_stream_io_handle_t *io_handle = NULL;
	libmdmp_stream_io_handle_t null_io_handle;
	libmdmp_stream_t *stream              = NULL;
	void *memset_result                   = NULL;
	int result                            = 0;

	/* Test regular cases
	 */
	stream = (libmdmp_stream_t *) 0x12345678UL;

	result = libmdmp_stream_io_handle_initialize(
	          &io_handle,
	          stream,
	          &error );

	if( result != 1 )
	{
		return( 0 );
	}
	result = libmdmp_stream_io_handle_is_open(
	          io_handle,
	          &error );

	MDMP_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	MDMP_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libmdmp_stream_io_handle_open(
	          io_handle,
	          LIBBFIO_OPEN_READ,
	          &error );

	if( result != 1 )
	{
		goto on_error;
	}
	result = libmdmp_stream_io_handle_is_open(
	          io_handle,
	          &error );

	MDMP_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MDMP_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libmdmp_stream_io_handle_close(
	          io_handle,
	          &error );

	if( result != 0 )
	{
		goto on_error;
	}
	result = libmdmp_stream_io_handle_is_open(
	          io_handle,
	          &error );

	MDMP_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	MDMP_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libmdmp_stream_io_handle_free(
	          &io_handle,
	          &error );

	if( result != 1 )
	{
		goto on_error;
	}
	/* Test error cases
	 */
	result = libmdmp_stream_io_handle_is_open(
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

	memset_result = memory_set(
	                 &null_io_handle,
	                 0,
	                 sizeof( libmdmp_stream_io_handle_t ) );

	MDMP_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	result = libmdmp_stream_io_handle_is_open(
	          &null_io_handle,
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
	if( io_handle != NULL )
	{
		libmdmp_stream_io_handle_free(
		 &io_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libmdmp_stream_io_handle_get_size function
 * Returns 1 if successful or 0 if not
 */
int mdmp_test_stream_io_handle_get_size(
     void )
{
	libcerror_error_t *error                       = NULL;
	libmdmp_stream_io_handle_t *io_handle          = NULL;
	libmdmp_stream_io_handle_t null_io_handle;
	libmdmp_stream_t *stream                       = NULL;
	libbfio_handle_t *file_io_handle               = NULL;
	libmdmp_stream_descriptor_t *stream_descriptor = NULL;
	uint8_t *data                                  = NULL;
	size64_t size                                  = 0;
	void *memset_result                            = NULL;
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

	if( result != 1 )
	{
		memory_free(
		 data );

		return( 0 );
	}
	result = libmdmp_stream_io_handle_initialize(
	          &io_handle,
	          stream,
	          &error );

	if( result != 1 )
	{
		goto on_error;
	}
	result = libmdmp_stream_io_handle_get_size(
	          io_handle,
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
	result = libmdmp_stream_io_handle_get_size(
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

	memset_result = memory_set(
	                 &null_io_handle,
	                 0,
	                 sizeof( libmdmp_stream_io_handle_t ) );

	MDMP_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	result = libmdmp_stream_io_handle_get_size(
	          &null_io_handle,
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

	result = libmdmp_stream_io_handle_get_size(
	          io_handle,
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
	result = libmdmp_stream_io_handle_free(
	          &io_handle,
	          &error );

	if( result != 1 )
	{
		goto on_error;
	}
	result = libmdmp_stream_free(
	          &stream,
	          &error );

	if( result != 1 )
	{
		goto on_error;
	}
	result = mdmp_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	if( result != 0 )
	{
		goto on_error;
	}
	result = libmdmp_stream_descriptor_free(
	          &stream_descriptor,
	          &error );

	if( result != 1 )
	{
		goto on_error;
	}
	memory_free(
	 data );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( io_handle != NULL )
	{
		libmdmp_stream_io_handle_free(
		 &io_handle,
		 NULL );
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
	 "libmdmp_stream_io_handle_initialize",
	 mdmp_test_stream_io_handle_initialize );

	MDMP_TEST_RUN(
	 "libmdmp_stream_io_handle_free",
	 mdmp_test_stream_io_handle_free );

	MDMP_TEST_RUN(
	 "libmdmp_stream_io_handle_clone",
	 mdmp_test_stream_io_handle_clone );

	MDMP_TEST_RUN(
	 "libmdmp_stream_io_handle_open",
	 mdmp_test_stream_io_handle_open );

	MDMP_TEST_RUN(
	 "libmdmp_stream_io_handle_close",
	 mdmp_test_stream_io_handle_close );

	MDMP_TEST_RUN(
	 "libmdmp_stream_io_handle_read",
	 mdmp_test_stream_io_handle_read );

	MDMP_TEST_RUN(
	 "libmdmp_stream_io_handle_write",
	 mdmp_test_stream_io_handle_write );

	MDMP_TEST_RUN(
	 "libmdmp_stream_io_handle_seek_offset",
	 mdmp_test_stream_io_handle_seek_offset );

	MDMP_TEST_RUN(
	 "libmdmp_stream_io_handle_exists",
	 mdmp_test_stream_io_handle_exists );

	MDMP_TEST_RUN(
	 "libmdmp_stream_io_handle_is_open",
	 mdmp_test_stream_io_handle_is_open );

	MDMP_TEST_RUN(
	 "libmdmp_stream_io_handle_get_size",
	 mdmp_test_stream_io_handle_get_size );

#endif /* defined( __GNUC__ ) && !defined( LIBMDMP_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBMDMP_DLL_IMPORT )
on_error:
	return( EXIT_FAILURE );
#endif
}
