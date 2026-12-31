/*
 * OSS-Fuzz target for libfsapfs key bag functions
 *
 * Copyright (C) 2018-2026, Joachim Metz <joachim.metz@gmail.com>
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

#include <stddef.h>
#include <stdint.h>

/* Note that some of the OSS-Fuzz engines use C++
 */
extern "C" {

#include "ossfuzz_libfsapfs.h"

#include "../libfsapfs/libfsapfs_container_key_bag.h"
#include "../libfsapfs/libfsapfs_key_bag_entry.h"
#include "../libfsapfs/libfsapfs_key_bag_header.h"
#include "../libfsapfs/libfsapfs_key_bag_value.h"
#include "../libfsapfs/libfsapfs_key_encrypted_key.h"
#include "../libfsapfs/libfsapfs_password.h"
#include "../libfsapfs/libfsapfs_volume_key_bag.h"

#define LIBFSAPFS_FUZZER_MAXIMUM_PBKDF2_ITERATIONS	1000

/* Exercises the container key bag type
 */
static void key_bag_fuzzer_exercise_container_key_bag(
             const uint8_t *data,
             size_t size )
{
	uint8_t key[ 256 ];

	libfsapfs_container_key_bag_t *container_key_bag = NULL;
	uint64_t volume_key_bag_block_number             = 0;
	uint64_t volume_key_bag_number_of_blocks         = 0;

	if( libfsapfs_container_key_bag_initialize(
	     &container_key_bag,
	     NULL ) != 1 )
	{
		return;
	}
	if( libfsapfs_container_key_bag_read_data(
	     container_key_bag,
	     data,
	     size,
	     NULL ) == 1 )
	{
		if( size >= 16 )
		{
			libfsapfs_container_key_bag_get_volume_key_bag_extent_by_identifier(
			 container_key_bag,
			 data,
			 &volume_key_bag_block_number,
			 &volume_key_bag_number_of_blocks,
			 NULL );
		}
		if( size >= 32 )
		{
			libfsapfs_container_key_bag_get_volume_master_key_by_identifier(
			 container_key_bag,
			 data,
			 &( data[ 16 ] ),
			 size - 16,
			 key,
			 sizeof( key ),
			 NULL );
		}
	}
	libfsapfs_container_key_bag_free(
	 &container_key_bag,
	 NULL );
}

/* Exercises the key bag entry type
 */
static void key_bag_fuzzer_exercise_key_bag_entry(
             const uint8_t *data,
             size_t size )
{
	libfsapfs_key_bag_entry_t *key_bag_entry = NULL;

	if( libfsapfs_key_bag_entry_initialize(
	     &key_bag_entry,
	     NULL ) == 1 )
	{
		libfsapfs_key_bag_entry_read_data(
		 key_bag_entry,
		 data,
		 size,
		 NULL );

		libfsapfs_key_bag_entry_free(
		 &key_bag_entry,
		 NULL );
	}
}

/* Exercises the key bag header type
 */
static void key_bag_fuzzer_exercise_key_bag_header(
             const uint8_t *data,
             size_t size )
{
	libfsapfs_key_bag_header_t *key_bag_header = NULL;

	if( libfsapfs_key_bag_header_initialize(
	     &key_bag_header,
	     NULL ) == 1 )
	{
		libfsapfs_key_bag_header_read_data(
		 key_bag_header,
		 data,
		 size,
		 NULL );

		libfsapfs_key_bag_header_free(
		 &key_bag_header,
		 NULL );
	}
}

/* Exercises the key bag value type
 */
static void key_bag_fuzzer_exercise_key_bag_value(
             const uint8_t *data,
             size_t size )
{
	libfsapfs_key_bag_value_t *key_bag_value = NULL;

	if( libfsapfs_key_bag_value_initialize(
	     &key_bag_value,
	     NULL ) == 1 )
	{
		libfsapfs_key_bag_value_read_data(
		 key_bag_value,
		 data,
		 size,
		 NULL );

		libfsapfs_key_bag_value_free(
		 &key_bag_value,
		 NULL );
	}
}

/* Exercises the key encrypted key type
 */
static void key_bag_fuzzer_exercise_key_encrypted_key(
             const uint8_t *data,
             size_t size )
{
	uint8_t unlocked_key[ 256 ];

	libfsapfs_key_encrypted_key_t *key_encrypted_key = NULL;

	if( libfsapfs_key_encrypted_key_initialize(
	     &key_encrypted_key,
	     NULL ) == 1 )
	{
		if( libfsapfs_key_encrypted_key_read_data(
		     key_encrypted_key,
		     data,
		     size,
		     NULL ) == 1 )
		{
			/* The number of PBKDF2 iterations is derived from the fuzzed
			 * data limit it to keep the execution time bounded
			 */
			if( key_encrypted_key->number_of_iterations > LIBFSAPFS_FUZZER_MAXIMUM_PBKDF2_ITERATIONS )
			{
				key_encrypted_key->number_of_iterations = LIBFSAPFS_FUZZER_MAXIMUM_PBKDF2_ITERATIONS;
			}
			libfsapfs_key_encrypted_key_unlock_with_key(
			 key_encrypted_key,
			 data,
			 size,
			 unlocked_key,
			 sizeof( unlocked_key ),
			 NULL );

			libfsapfs_key_encrypted_key_unlock_with_password(
			 key_encrypted_key,
			 data,
			 size,
			 unlocked_key,
			 sizeof( unlocked_key ),
			 NULL );
		}
		libfsapfs_key_encrypted_key_free(
		 &key_encrypted_key,
		 NULL );
	}
}

/* Exercises the password functions
 */
static void key_bag_fuzzer_exercise_password(
             const uint8_t *data,
             size_t size )
{
	uint8_t output_data[ 256 ];

	size_t salt_size              = 0;
	uint32_t number_of_iterations = 0;

	/* Limit the number of PBKDF2 iterations derived from the input
	 * to keep the execution time bounded
	 */
	number_of_iterations = 1 + ( (uint32_t) size % LIBFSAPFS_FUZZER_MAXIMUM_PBKDF2_ITERATIONS );
	salt_size            = size / 2;

	libfsapfs_password_pbkdf2(
	 data,
	 size,
	 &( data[ salt_size ] ),
	 salt_size,
	 number_of_iterations,
	 output_data,
	 sizeof( output_data ),
	 NULL );
}

/* Exercises the volume key bag type
 */
static void key_bag_fuzzer_exercise_volume_key_bag(
             const uint8_t *data,
             size_t size )
{
	uint8_t key[ 256 ];

	libfsapfs_volume_key_bag_t *volume_key_bag = NULL;

	if( libfsapfs_volume_key_bag_initialize(
	     &volume_key_bag,
	     NULL ) == 1 )
	{
		if( libfsapfs_volume_key_bag_read_data(
		     volume_key_bag,
		     data,
		     size,
		     NULL ) == 1 )
		{
			/* Note that the passwords are intentionally not provided, since
			 * the number of PBKDF2 iterations is derived from the fuzzed data
			 * and cannot be limited from the harness
			 */
			libfsapfs_volume_key_bag_get_volume_key(
			 volume_key_bag,
			 NULL,
			 0,
			 NULL,
			 0,
			 key,
			 sizeof( key ),
			 NULL );
		}
		libfsapfs_volume_key_bag_free(
		 &volume_key_bag,
		 NULL );
	}
}

int LLVMFuzzerTestOneInput(
     const uint8_t *data,
     size_t size )
{
	if( size == 0 )
	{
		return( 0 );
	}
	key_bag_fuzzer_exercise_container_key_bag(
	 data,
	 size );

	key_bag_fuzzer_exercise_key_bag_entry(
	 data,
	 size );

	key_bag_fuzzer_exercise_key_bag_header(
	 data,
	 size );

	key_bag_fuzzer_exercise_key_bag_value(
	 data,
	 size );

	key_bag_fuzzer_exercise_key_encrypted_key(
	 data,
	 size );

	key_bag_fuzzer_exercise_password(
	 data,
	 size );

	key_bag_fuzzer_exercise_volume_key_bag(
	 data,
	 size );

	return( 0 );
}

} /* extern "C" */