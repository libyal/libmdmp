/*
 * Library io_handle type test program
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
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "mdmp_test_functions.h"
#include "mdmp_test_libcdata.h"
#include "mdmp_test_libcerror.h"
#include "mdmp_test_libmdmp.h"
#include "mdmp_test_macros.h"
#include "mdmp_test_memory.h"
#include "mdmp_test_unused.h"

#include "../libmdmp/libmdmp_io_handle.h"
#include "../libmdmp/libmdmp_stream.h"
#include "../libmdmp/mdmp_file_header.h"

#if defined( __GNUC__ ) && !defined( LIBMDMP_DLL_IMPORT )

/* Generates the test image data
 * The generated image data consists of a minimal MDMP streams directory,
 * with two stream descriptors.
 * Returns newly allocated image data or NULL
 */
static uint8_t *mdmp_test_io_handle_generate_image_data(
                 void )
{
	uint8_t *image_data = NULL;

	image_data = memory_allocate(
	               72 );

	if( image_data == NULL )
	{
		return( NULL );
	}
	if( memory_set(
	     image_data,
	     0,
	     72 ) == NULL )
	{
		memory_free(
		 image_data );

		return( NULL );
	}
	byte_stream_copy_from_uint32_little_endian(
	 image_data,
	 3 );
	byte_stream_copy_from_uint32_little_endian(
	 &( image_data[ 4 ] ),
	 16 );
	byte_stream_copy_from_uint32_little_endian(
	 &( image_data[ 8 ] ),
	 32 );

	byte_stream_copy_from_uint32_little_endian(
	 &( image_data[ 12 ] ),
	 4 );
	byte_stream_copy_from_uint32_little_endian(
	 &( image_data[ 16 ] ),
	 8 );
	byte_stream_copy_from_uint32_little_endian(
	 &( image_data[ 20 ] ),
	 64 );

	if( memory_set(
	     &( image_data[ 32 ] ),
	     0x41,
	     16 ) == NULL )
	{
		memory_free(
		 image_data );

		return( NULL );
	}
	if( memory_set(
	     &( image_data[ 64 ] ),
	     0x42,
	     8 ) == NULL )
	{
		memory_free(
		 image_data );

		return( NULL );
	}
	return( image_data );
}

/* Tests the libmdmp_io_handle_initialize function
 * Returns 1 if successful or 0 if not
 */
int mdmp_test_io_handle_initialize(
     void )
{
	libcerror_error_t *error        = NULL;
	libmdmp_io_handle_t *io_handle  = NULL;
	int result                      = 0;

#if defined( HAVE_MDMP_TEST_MEMORY )
	int number_of_malloc_fail_tests = 1;
	int number_of_memset_fail_tests = 1;
	int test_number                 = 0;
#endif

	/* Test regular cases
	 */
	result = libmdmp_io_handle_initialize(
	          &io_handle,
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

	result = libmdmp_io_handle_free(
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
	result = libmdmp_io_handle_initialize(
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

	io_handle = (libmdmp_io_handle_t *) 0x12345678UL;

	result = libmdmp_io_handle_initialize(
	          &io_handle,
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

#if defined( HAVE_MDMP_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test libmdmp_io_handle_initialize with malloc failing
		 */
		mdmp_test_malloc_attempts_before_fail = test_number;

		result = libmdmp_io_handle_initialize(
		          &io_handle,
		          &error );

		if( mdmp_test_malloc_attempts_before_fail != -1 )
		{
			mdmp_test_malloc_attempts_before_fail = -1;

			if( io_handle != NULL )
			{
				libmdmp_io_handle_free(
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
		/* Test libmdmp_io_handle_initialize with memset failing
		 */
		mdmp_test_memset_attempts_before_fail = test_number;

		result = libmdmp_io_handle_initialize(
		          &io_handle,
		          &error );

		if( mdmp_test_memset_attempts_before_fail != -1 )
		{
			mdmp_test_memset_attempts_before_fail = -1;

			if( io_handle != NULL )
			{
				libmdmp_io_handle_free(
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
		libmdmp_io_handle_free(
		 &io_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libmdmp_io_handle_free function
 * Returns 1 if successful or 0 if not
 */
int mdmp_test_io_handle_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libmdmp_io_handle_free(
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

/* Tests the libmdmp_io_handle_clear function
 * Returns 1 if successful or 0 if not
 */
int mdmp_test_io_handle_clear(
     void )
{
	libcerror_error_t *error       = NULL;
	libmdmp_io_handle_t *io_handle = NULL;
	int result                     = 0;

	/* Initialize test
	 */
	result = libmdmp_io_handle_initialize(
	          &io_handle,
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

	/* Test regular cases
	 */
	result = libmdmp_io_handle_clear(
	          io_handle,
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
	result = libmdmp_io_handle_clear(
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

	/* Test libmdmp_io_handle_clear with memset failing
	 */
	mdmp_test_memset_attempts_before_fail = 0;

	result = libmdmp_io_handle_clear(
	          io_handle,
	          &error );

	if( mdmp_test_memset_attempts_before_fail != -1 )
	{
		mdmp_test_memset_attempts_before_fail = -1;
	}
	else
	{
		MDMP_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		MDMP_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
#endif /* defined( HAVE_MDMP_TEST_MEMORY ) */

	/* Clean up
	 */
	result = libmdmp_io_handle_free(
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( io_handle != NULL )
	{
		libmdmp_io_handle_free(
		 &io_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libmdmp_io_handle_read_streams_directory function
 * Returns 1 if successful or 0 if not
 */
int mdmp_test_io_handle_read_streams_directory(
     void )
{
	libcerror_error_t *error                       = NULL;
	libmdmp_io_handle_t *io_handle                 = NULL;
	libbfio_handle_t *file_io_handle               = NULL;
	libcdata_array_t *streams_array                = NULL;
	libmdmp_stream_descriptor_t *stream_descriptor = NULL;
	libmdmp_stream_t *stream                       = NULL;
	uint8_t *image_data                            = NULL;
	uint8_t *read_buffer                           = NULL;
	ssize_t read_count                             = 0;
	int number_of_entries                          = 0;
	void *memset_result                            = NULL;
	int result                                     = 0;

#if defined( HAVE_MDMP_TEST_MEMORY )
	int test_number                                = 0;
#endif

	/* Test regular cases
	 */
	image_data = mdmp_test_io_handle_generate_image_data();

	MDMP_TEST_ASSERT_IS_NOT_NULL(
	 "image_data",
	 image_data );

	result = mdmp_test_open_file_io_handle(
	          &file_io_handle,
	          image_data,
	          72,
	          &error );

	if( result != 1 )
	{
		memory_free(
		 image_data );

		return( 0 );
	}
	result = libmdmp_io_handle_initialize(
	          &io_handle,
	          &error );

	if( result != 1 )
	{
		goto on_error;
	}
	result = libcdata_array_initialize(
	          &streams_array,
	          0,
	          &error );

	if( result != 1 )
	{
		goto on_error;
	}
	result = libmdmp_io_handle_read_streams_directory(
	          io_handle,
	          file_io_handle,
	          0,
	          2,
	          streams_array,
	          &error );

	MDMP_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MDMP_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcdata_array_get_number_of_entries(
	          streams_array,
	          &number_of_entries,
	          &error );

	MDMP_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MDMP_TEST_ASSERT_EQUAL_INT(
	 "number_of_entries",
	 number_of_entries,
	 2 );

	MDMP_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcdata_array_get_entry_by_index(
	          streams_array,
	          0,
	          (intptr_t **) &stream_descriptor,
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

	MDMP_TEST_ASSERT_EQUAL_UINT32(
	 "stream_descriptor->type",
	 stream_descriptor->type,
	 3 );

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
	          &( image_data[ 32 ] ),
	          16 );

	MDMP_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libmdmp_stream_free(
	          &stream,
	          &error );

	MDMP_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MDMP_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcdata_array_get_entry_by_index(
	          streams_array,
	          1,
	          (intptr_t **) &stream_descriptor,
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

	MDMP_TEST_ASSERT_EQUAL_UINT32(
	 "stream_descriptor->type",
	 stream_descriptor->type,
	 4 );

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
	read_count = libmdmp_stream_read_buffer(
	              stream,
	              read_buffer,
	              8,
	              &error );

	MDMP_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 8 );

	MDMP_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          read_buffer,
	          &( image_data[ 64 ] ),
	          8 );

	MDMP_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libmdmp_stream_free(
	          &stream,
	          &error );

	MDMP_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MDMP_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcdata_array_free(
	          &streams_array,
	          (int (*)(intptr_t **, libcerror_error_t **)) &libmdmp_stream_descriptor_free,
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
	result = libmdmp_io_handle_read_streams_directory(
	          NULL,
	          file_io_handle,
	          0,
	          2,
	          streams_array,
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

	result = libmdmp_io_handle_read_streams_directory(
	          io_handle,
	          file_io_handle,
	          0,
	          0,
	          streams_array,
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

	result = libmdmp_io_handle_read_streams_directory(
	          io_handle,
	          file_io_handle,
	          0,
	          ( MEMORY_MAXIMUM_ALLOCATION_SIZE / sizeof( mdmp_streams_directory_entry_t ) ) + 1,
	          streams_array,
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

	result = libmdmp_io_handle_read_streams_directory(
	          io_handle,
	          NULL,
	          0,
	          2,
	          streams_array,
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

	result = libmdmp_io_handle_read_streams_directory(
	          io_handle,
	          file_io_handle,
	          0,
	          2,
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

	result = libcdata_array_initialize(
	          &streams_array,
	          0,
	          &error );

	if( result != 1 )
	{
		goto on_error;
	}
	/* Read past end of image data fails
	 */
	result = libmdmp_io_handle_read_streams_directory(
	          io_handle,
	          file_io_handle,
	          68,
	          2,
	          streams_array,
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
	     test_number < 6;
	     test_number++ )
	{
		/* Test libmdmp_io_handle_read_streams_directory with malloc failing
		 */
		mdmp_test_malloc_attempts_before_fail = test_number;

		result = libmdmp_io_handle_read_streams_directory(
		          io_handle,
		          file_io_handle,
		          0,
		          2,
		          streams_array,
		          &error );

		if( mdmp_test_malloc_attempts_before_fail != -1 )
		{
			mdmp_test_malloc_attempts_before_fail = -1;
		}
		else
		{
			MDMP_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			MDMP_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
		if( libcdata_array_resize(
		     streams_array,
		     0,
		     (int (*)(intptr_t **, libcerror_error_t **)) &libmdmp_stream_descriptor_free,
		     &error ) != 1 )
		{
			goto on_error;
		}
	}
#endif /* defined( HAVE_MDMP_TEST_MEMORY ) */

	result = libcdata_array_free(
	          &streams_array,
	          (int (*)(intptr_t **, libcerror_error_t **)) &libmdmp_stream_descriptor_free,
	          &error );

	if( result != 1 )
	{
		goto on_error;
	}
	/* Entries that are entirely zero are skipped
	 */
	result = libcdata_array_initialize(
	          &streams_array,
	          0,
	          &error );

	if( result != 1 )
	{
		goto on_error;
	}
	memset_result = memory_set(
	                 image_data,
	                 0,
	                 24 );

	MDMP_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	result = libmdmp_io_handle_read_streams_directory(
	          io_handle,
	          file_io_handle,
	          0,
	          2,
	          streams_array,
	          &error );

	MDMP_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MDMP_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcdata_array_get_number_of_entries(
	          streams_array,
	          &number_of_entries,
	          &error );

	MDMP_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MDMP_TEST_ASSERT_EQUAL_INT(
	 "number_of_entries",
	 number_of_entries,
	 0 );

	MDMP_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcdata_array_free(
	          &streams_array,
	          NULL,
	          &error );

	MDMP_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MDMP_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	if( file_io_handle != NULL )
	{
		mdmp_test_close_file_io_handle(
		 &file_io_handle,
		 NULL );
	}
	if( io_handle != NULL )
	{
		libmdmp_io_handle_free(
		 &io_handle,
		 NULL );
	}
	if( image_data != NULL )
	{
		memory_free(
		 image_data );
	}
	if( read_buffer != NULL )
	{
		memory_free(
		 read_buffer );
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
	if( streams_array != NULL )
	{
		libcdata_array_free(
		 &streams_array,
		 (int (*)(intptr_t **, libcerror_error_t **)) &libmdmp_stream_descriptor_free,
		 NULL );
	}
	if( io_handle != NULL )
	{
		libmdmp_io_handle_free(
		 &io_handle,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		mdmp_test_close_file_io_handle(
		 &file_io_handle,
		 NULL );
	}
	if( image_data != NULL )
	{
		memory_free(
		 image_data );
	}
	if( read_buffer != NULL )
	{
		memory_free(
		 read_buffer );
	}
	return( 0 );
}

/* Tests the libmdmp_io_handle_read_segment_data function
 * Returns 1 if successful or 0 if not
 */
int mdmp_test_io_handle_read_segment_data(
     void )
{
	libcerror_error_t *error         = NULL;
	libbfio_handle_t *file_io_handle = NULL;
	uint8_t *data                    = NULL;
	uint8_t *read_buffer             = NULL;
	ssize_t read_count               = 0;
	int result                       = 0;

	/* Test regular cases
	 */
	data = mdmp_test_generate_sequential_data(
	        16 );

	MDMP_TEST_ASSERT_IS_NOT_NULL(
	 "data",
	 data );

	read_buffer = (uint8_t *) memory_allocate(
	                           16 );

	MDMP_TEST_ASSERT_IS_NOT_NULL(
	 "read_buffer",
	 read_buffer );

	result = mdmp_test_open_file_io_handle(
	          &file_io_handle,
	          data,
	          16,
	          &error );

	if( result != 1 )
	{
		memory_free(
		 read_buffer );
		memory_free(
		 data );

		return( 0 );
	}
	read_count = libmdmp_io_handle_read_segment_data(
	              NULL,
	              file_io_handle,
	              0,
	              0,
	              read_buffer,
	              8,
	              0,
	              0,
	              &error );

	MDMP_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 8 );

	MDMP_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          read_buffer,
	          data,
	          8 );

	MDMP_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	read_count = libmdmp_io_handle_read_segment_data(
	              NULL,
	              file_io_handle,
	              0,
	              0,
	              read_buffer,
	              8,
	              0,
	              0,
	              &error );

	MDMP_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 8 );

	MDMP_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          read_buffer,
	          &( data[ 8 ] ),
	          8 );

	MDMP_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test error cases
	 */
	read_count = libmdmp_io_handle_read_segment_data(
	              NULL,
	              NULL,
	              0,
	              0,
	              read_buffer,
	              8,
	              0,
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

	/* Reading at the end of the file fails
	 */
	read_count = libmdmp_io_handle_read_segment_data(
	              NULL,
	              file_io_handle,
	              0,
	              0,
	              read_buffer,
	              4,
	              0,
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

	if( file_io_handle != NULL )
	{
		mdmp_test_close_file_io_handle(
		 &file_io_handle,
		 NULL );
	}
	memory_free(
	 read_buffer );
	memory_free(
	 data );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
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

/* Tests the libmdmp_io_handle_seek_segment_offset function
 * Returns 1 if successful or 0 if not
 */
int mdmp_test_io_handle_seek_segment_offset(
     void )
{
	libcerror_error_t *error         = NULL;
	libbfio_handle_t *file_io_handle = NULL;
	uint8_t *data                    = NULL;
	uint8_t *read_buffer             = NULL;
	off64_t offset                   = 0;
	ssize_t read_count               = 0;
	int result                       = 0;

	/* Test regular cases
	 */
	data = mdmp_test_generate_sequential_data(
	        16 );

	MDMP_TEST_ASSERT_IS_NOT_NULL(
	 "data",
	 data );

	read_buffer = (uint8_t *) memory_allocate(
	                           4 );

	MDMP_TEST_ASSERT_IS_NOT_NULL(
	 "read_buffer",
	 read_buffer );

	result = mdmp_test_open_file_io_handle(
	          &file_io_handle,
	          data,
	          16,
	          &error );

	if( result != 1 )
	{
		memory_free(
		 read_buffer );
		memory_free(
		 data );

		return( 0 );
	}
	offset = libmdmp_io_handle_seek_segment_offset(
	          NULL,
	          file_io_handle,
	          0,
	          0,
	          4,
	          &error );

	MDMP_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) 4 );

	MDMP_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	read_count = libmdmp_io_handle_read_segment_data(
	              NULL,
	              file_io_handle,
	              0,
	              0,
	              read_buffer,
	              4,
	              0,
	              0,
	              &error );

	MDMP_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 4 );

	MDMP_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          read_buffer,
	          &( data[ 4 ] ),
	          4 );

	MDMP_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	offset = libmdmp_io_handle_seek_segment_offset(
	          NULL,
	          file_io_handle,
	          0,
	          0,
	          0,
	          &error );

	MDMP_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) 0 );

	MDMP_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	read_count = libmdmp_io_handle_read_segment_data(
	              NULL,
	              file_io_handle,
	              0,
	              0,
	              read_buffer,
	              4,
	              0,
	              0,
	              &error );

	MDMP_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 4 );

	MDMP_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          read_buffer,
	          data,
	          4 );

	MDMP_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Seeking beyond the end of the file succeeds,
	 * but reading the data fails
	 */
	offset = libmdmp_io_handle_seek_segment_offset(
	          NULL,
	          file_io_handle,
	          0,
	          0,
	          32,
	          &error );

	MDMP_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) 32 );

	MDMP_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	read_count = libmdmp_io_handle_read_segment_data(
	              NULL,
	              file_io_handle,
	              0,
	              0,
	              read_buffer,
	              4,
	              0,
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

	/* Test error cases
	 */
	offset = libmdmp_io_handle_seek_segment_offset(
	          NULL,
	          NULL,
	          0,
	          0,
	          4,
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

	offset = libmdmp_io_handle_seek_segment_offset(
	          NULL,
	          file_io_handle,
	          0,
	          0,
	          -1,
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

	if( file_io_handle != NULL )
	{
		mdmp_test_close_file_io_handle(
		 &file_io_handle,
		 NULL );
	}
	memory_free(
	 read_buffer );
	memory_free(
	 data );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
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
	 "libmdmp_io_handle_initialize",
	 mdmp_test_io_handle_initialize );

	MDMP_TEST_RUN(
	 "libmdmp_io_handle_free",
	 mdmp_test_io_handle_free );

	MDMP_TEST_RUN(
	 "libmdmp_io_handle_clear",
	 mdmp_test_io_handle_clear );

	MDMP_TEST_RUN(
	 "libmdmp_io_handle_read_streams_directory",
	 mdmp_test_io_handle_read_streams_directory );

	MDMP_TEST_RUN(
	 "libmdmp_io_handle_read_segment_data",
	 mdmp_test_io_handle_read_segment_data );

	MDMP_TEST_RUN(
	 "libmdmp_io_handle_seek_segment_offset",
	 mdmp_test_io_handle_seek_segment_offset );

#endif /* defined( __GNUC__ ) && !defined( LIBMDMP_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBMDMP_DLL_IMPORT )
on_error:
	return( EXIT_FAILURE );
#endif
}

