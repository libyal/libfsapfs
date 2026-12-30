AUTOMAKE_OPTIONS = subdir-objects

AM_CPPFLAGS = \
	-I../include -I$(top_srcdir)/include \
	-I../common -I$(top_srcdir)/common \
	@LIBCERROR_CPPFLAGS@ \
	@LIBCTHREADS_CPPFLAGS@ \
	@LIBCDATA_CPPFLAGS@ \
	@LIBCLOCALE_CPPFLAGS@ \
	@LIBCNOTIFY_CPPFLAGS@ \
	@LIBCSPLIT_CPPFLAGS@ \
	@LIBUNA_CPPFLAGS@ \
	@LIBCFILE_CPPFLAGS@ \
	@LIBCPATH_CPPFLAGS@ \
	@LIBBFIO_CPPFLAGS@ \
	@LIBFCACHE_CPPFLAGS@ \
	@LIBFDATA_CPPFLAGS@ \
	@LIBFDATETIME_CPPFLAGS@ \
	@LIBFGUID_CPPFLAGS@ \
	@LIBFMOS_CPPFLAGS@ \
	@LIBCRYPTO_CPPFLAGS@ \
	@LIBHMAC_CPPFLAGS@ \
	@LIBCAES_CPPFLAGS@ \
	@ZLIB_CPPFLAGS@ \
	@PTHREAD_CPPFLAGS@ \
	@LIBFSAPFS_DLL_IMPORT@

BUILT_SOURCES = package.m4

check_AUTOTESTS = \
	test_library \
	test_manpages \
	test_tools

if HAVE_PYTHON_TESTS
check_AUTOTESTS += test_python_module
endif

check_SCRIPTS = \
	pyfsapfs_test_container.py \
	pyfsapfs_test_support.py \
	pyfsapfs_test_volume.py

check_PROGRAMS = \
	fsapfs_test_attribute_values \
	fsapfs_test_attributes \
	fsapfs_test_bit_stream \
	fsapfs_test_btree_entry \
	fsapfs_test_btree_footer \
	fsapfs_test_btree_node \
	fsapfs_test_btree_node_header \
	fsapfs_test_buffer_data_handle \
	fsapfs_test_checkpoint_map \
	fsapfs_test_checkpoint_map_entry \
	fsapfs_test_checksum \
	fsapfs_test_chunk_information_block \
	fsapfs_test_compressed_data_handle \
	fsapfs_test_compressed_data_header \
	fsapfs_test_compression \
	fsapfs_test_container \
	fsapfs_test_container_data_handle \
	fsapfs_test_container_key_bag \
	fsapfs_test_container_reaper \
	fsapfs_test_container_superblock \
	fsapfs_test_data_block \
	fsapfs_test_data_block_data_handle \
	fsapfs_test_data_block_vector \
	fsapfs_test_data_stream \
	fsapfs_test_debug \
	fsapfs_test_deflate \
	fsapfs_test_directory_record \
	fsapfs_test_encryption_context \
	fsapfs_test_error \
	fsapfs_test_extended_attribute \
	fsapfs_test_extent_reference_tree \
	fsapfs_test_file_entry \
	fsapfs_test_file_extent \
	fsapfs_test_file_system \
	fsapfs_test_file_system_btree \
	fsapfs_test_file_system_data_handle \
	fsapfs_test_fusion_middle_tree \
	fsapfs_test_huffman_tree \
	fsapfs_test_inode \
	fsapfs_test_io_handle \
	fsapfs_test_key_bag_entry \
	fsapfs_test_key_bag_header \
	fsapfs_test_key_bag_value \
	fsapfs_test_key_encrypted_key \
	fsapfs_test_name \
	fsapfs_test_name_hash \
	fsapfs_test_notify \
	fsapfs_test_object \
	fsapfs_test_object_map \
	fsapfs_test_object_map_btree \
	fsapfs_test_object_map_descriptor \
	fsapfs_test_password \
	fsapfs_test_profiler \
	fsapfs_test_snapshot \
	fsapfs_test_snapshot_metadata \
	fsapfs_test_snapshot_metadata_tree \
	fsapfs_test_space_manager \
	fsapfs_test_support \
	fsapfs_test_tools_bodyfile \
	fsapfs_test_tools_digest_hash \
	fsapfs_test_tools_getopt \
	fsapfs_test_tools_info_handle \
	fsapfs_test_tools_mount_file_entry \
	fsapfs_test_tools_mount_file_system \
	fsapfs_test_tools_mount_handle \
	fsapfs_test_tools_mount_path_string \
	fsapfs_test_tools_output \
	fsapfs_test_tools_path_string \
	fsapfs_test_tools_signal \
	fsapfs_test_volume \
	fsapfs_test_volume_key_bag \
	fsapfs_test_volume_superblock

fsapfs_test_attribute_values_SOURCES = \
	fsapfs_test_attribute_values.c \
	fsapfs_test_libcerror.h \
	fsapfs_test_libfsapfs.h \
	fsapfs_test_libuna.h \
	fsapfs_test_macros.h \
	fsapfs_test_memory.c fsapfs_test_memory.h \
	fsapfs_test_unused.h

fsapfs_test_attribute_values_LDADD = \
	../libfsapfs/libfsapfs.la \
	@LIBCERROR_LIBADD@

fsapfs_test_attributes_SOURCES = \
	fsapfs_test_attributes.c \
	fsapfs_test_libcerror.h \
	fsapfs_test_libfsapfs.h \
	fsapfs_test_macros.h \
	fsapfs_test_memory.c fsapfs_test_memory.h \
	fsapfs_test_unused.h

fsapfs_test_attributes_LDADD = \
	@LIBFDATA_LIBADD@ \
	@LIBCNOTIFY_LIBADD@ \
	../libfsapfs/libfsapfs.la \
	@LIBCERROR_LIBADD@

fsapfs_test_bit_stream_SOURCES = \
	fsapfs_test_bit_stream.c \
	fsapfs_test_libcerror.h \
	fsapfs_test_libfsapfs.h \
	fsapfs_test_macros.h \
	fsapfs_test_memory.c fsapfs_test_memory.h \
	fsapfs_test_unused.h

fsapfs_test_bit_stream_LDADD = \
	@LIBCNOTIFY_LIBADD@ \
	../libfsapfs/libfsapfs.la \
	@LIBCERROR_LIBADD@

fsapfs_test_btree_entry_SOURCES = \
	fsapfs_test_btree_entry.c \
	fsapfs_test_libcerror.h \
	fsapfs_test_libfsapfs.h \
	fsapfs_test_macros.h \
	fsapfs_test_memory.c fsapfs_test_memory.h \
	fsapfs_test_unused.h

fsapfs_test_btree_entry_LDADD = \
	../libfsapfs/libfsapfs.la \
	@LIBCERROR_LIBADD@

fsapfs_test_btree_footer_SOURCES = \
	fsapfs_test_btree_footer.c \
	fsapfs_test_libcerror.h \
	fsapfs_test_libfsapfs.h \
	fsapfs_test_macros.h \
	fsapfs_test_memory.c fsapfs_test_memory.h \
	fsapfs_test_unused.h

fsapfs_test_btree_footer_LDADD = \
	../libfsapfs/libfsapfs.la \
	@LIBCERROR_LIBADD@

fsapfs_test_btree_node_SOURCES = \
	fsapfs_test_btree_node.c \
	fsapfs_test_libcerror.h \
	fsapfs_test_libfsapfs.h \
	fsapfs_test_macros.h \
	fsapfs_test_memory.c fsapfs_test_memory.h \
	fsapfs_test_unused.h

fsapfs_test_btree_node_LDADD = \
	../libfsapfs/libfsapfs.la \
	@LIBCERROR_LIBADD@

fsapfs_test_btree_node_header_SOURCES = \
	fsapfs_test_btree_node_header.c \
	fsapfs_test_libcerror.h \
	fsapfs_test_libfsapfs.h \
	fsapfs_test_macros.h \
	fsapfs_test_memory.c fsapfs_test_memory.h \
	fsapfs_test_unused.h

fsapfs_test_btree_node_header_LDADD = \
	../libfsapfs/libfsapfs.la \
	@LIBCERROR_LIBADD@

fsapfs_test_buffer_data_handle_SOURCES = \
	fsapfs_test_buffer_data_handle.c \
	fsapfs_test_libcerror.h \
	fsapfs_test_libfsapfs.h \
	fsapfs_test_macros.h \
	fsapfs_test_memory.c fsapfs_test_memory.h \
	fsapfs_test_unused.h

fsapfs_test_buffer_data_handle_LDADD = \
	../libfsapfs/libfsapfs.la \
	@LIBCERROR_LIBADD@

fsapfs_test_checkpoint_map_SOURCES = \
	fsapfs_test_checkpoint_map.c \
	fsapfs_test_functions.c fsapfs_test_functions.h \
	fsapfs_test_libbfio.h \
	fsapfs_test_libcerror.h \
	fsapfs_test_libfsapfs.h \
	fsapfs_test_macros.h \
	fsapfs_test_memory.c fsapfs_test_memory.h \
	fsapfs_test_unused.h

fsapfs_test_checkpoint_map_LDADD = \
	@LIBBFIO_LIBADD@ \
	@LIBCPATH_LIBADD@ \
	@LIBCFILE_LIBADD@ \
	@LIBUNA_LIBADD@ \
	@LIBCSPLIT_LIBADD@ \
	@LIBCNOTIFY_LIBADD@ \
	@LIBCLOCALE_LIBADD@ \
	@LIBCDATA_LIBADD@ \
	../libfsapfs/libfsapfs.la \
	@LIBCERROR_LIBADD@

fsapfs_test_checkpoint_map_entry_SOURCES = \
	fsapfs_test_checkpoint_map_entry.c \
	fsapfs_test_libcerror.h \
	fsapfs_test_libfsapfs.h \
	fsapfs_test_macros.h \
	fsapfs_test_memory.c fsapfs_test_memory.h \
	fsapfs_test_unused.h

fsapfs_test_checkpoint_map_entry_LDADD = \
	../libfsapfs/libfsapfs.la \
	@LIBCERROR_LIBADD@

fsapfs_test_checksum_SOURCES = \
	fsapfs_test_checksum.c \
	fsapfs_test_libcerror.h \
	fsapfs_test_libfsapfs.h \
	fsapfs_test_memory.c fsapfs_test_memory.h \
	fsapfs_test_unused.h

fsapfs_test_checksum_LDADD = \
	../libfsapfs/libfsapfs.la \
	@LIBCERROR_LIBADD@

fsapfs_test_chunk_information_block_SOURCES = \
	fsapfs_test_chunk_information_block.c \
	fsapfs_test_functions.c fsapfs_test_functions.h \
	fsapfs_test_libbfio.h \
	fsapfs_test_libcerror.h \
	fsapfs_test_libfsapfs.h \
	fsapfs_test_macros.h \
	fsapfs_test_memory.c fsapfs_test_memory.h \
	fsapfs_test_unused.h

fsapfs_test_chunk_information_block_LDADD = \
	@LIBBFIO_LIBADD@ \
	@LIBCPATH_LIBADD@ \
	@LIBCFILE_LIBADD@ \
	@LIBUNA_LIBADD@ \
	@LIBCSPLIT_LIBADD@ \
	@LIBCNOTIFY_LIBADD@ \
	@LIBCLOCALE_LIBADD@ \
	@LIBCDATA_LIBADD@ \
	../libfsapfs/libfsapfs.la \
	@LIBCERROR_LIBADD@

fsapfs_test_compressed_data_handle_SOURCES = \
	fsapfs_test_compressed_data_handle.c \
	fsapfs_test_libcerror.h \
	fsapfs_test_libfdata.h \
	fsapfs_test_libfsapfs.h \
	fsapfs_test_macros.h \
	fsapfs_test_memory.c fsapfs_test_memory.h \
	fsapfs_test_unused.h

fsapfs_test_compressed_data_handle_LDADD = \
	@LIBFDATA_LIBADD@ \
	@LIBCNOTIFY_LIBADD@ \
	@LIBCDATA_LIBADD@ \
	../libfsapfs/libfsapfs.la \
	@LIBCERROR_LIBADD@

fsapfs_test_compressed_data_header_SOURCES = \
	fsapfs_test_compressed_data_header.c \
	fsapfs_test_libcerror.h \
	fsapfs_test_libfsapfs.h \
	fsapfs_test_macros.h \
	fsapfs_test_memory.c fsapfs_test_memory.h \
	fsapfs_test_unused.h

fsapfs_test_compressed_data_header_LDADD = \
	../libfsapfs/libfsapfs.la \
	@LIBCERROR_LIBADD@

fsapfs_test_compression_SOURCES = \
	fsapfs_test_compression.c \
	fsapfs_test_libcerror.h \
	fsapfs_test_libfsapfs.h \
	fsapfs_test_macros.h \
	fsapfs_test_memory.c fsapfs_test_memory.h \
	fsapfs_test_unused.h

fsapfs_test_compression_LDADD = \
	../libfsapfs/libfsapfs.la \
	@LIBCERROR_LIBADD@

fsapfs_test_container_SOURCES = \
	fsapfs_test_container.c \
	fsapfs_test_extern.h \
	fsapfs_test_functions.c fsapfs_test_functions.h \
	fsapfs_test_getopt.c fsapfs_test_getopt.h \
	fsapfs_test_libbfio.h \
	fsapfs_test_libcerror.h \
	fsapfs_test_libclocale.h \
	fsapfs_test_libcnotify.h \
	fsapfs_test_libfsapfs.h \
	fsapfs_test_libuna.h \
	fsapfs_test_macros.h \
	fsapfs_test_memory.c fsapfs_test_memory.h \
	fsapfs_test_rwlock.c fsapfs_test_rwlock.h \
	fsapfs_test_synthetic_image.c fsapfs_test_synthetic_image.h \
	fsapfs_test_unused.h

fsapfs_test_container_LDADD = \
	@LIBBFIO_LIBADD@ \
	@LIBCPATH_LIBADD@ \
	@LIBCFILE_LIBADD@ \
	@LIBUNA_LIBADD@ \
	@LIBCSPLIT_LIBADD@ \
	@LIBCNOTIFY_LIBADD@ \
	@LIBCLOCALE_LIBADD@ \
	@LIBCDATA_LIBADD@ \
	../libfsapfs/libfsapfs.la \
	@LIBCTHREADS_LIBADD@ \
	@LIBCERROR_LIBADD@ \
	@PTHREAD_LIBADD@

fsapfs_test_container_data_handle_SOURCES = \
	fsapfs_test_container_data_handle.c \
	fsapfs_test_libcerror.h \
	fsapfs_test_libfsapfs.h \
	fsapfs_test_macros.h \
	fsapfs_test_memory.c fsapfs_test_memory.h \
	fsapfs_test_unused.h

fsapfs_test_container_data_handle_LDADD = \
	../libfsapfs/libfsapfs.la \
	@LIBCERROR_LIBADD@

fsapfs_test_container_key_bag_SOURCES = \
	fsapfs_test_container_key_bag.c \
	fsapfs_test_functions.c fsapfs_test_functions.h \
	fsapfs_test_libbfio.h \
	fsapfs_test_libcerror.h \
	fsapfs_test_libfsapfs.h \
	fsapfs_test_macros.h \
	fsapfs_test_memory.c fsapfs_test_memory.h \
	fsapfs_test_unused.h

fsapfs_test_container_key_bag_LDADD = \
	@LIBCAES_LIBADD@ \
	@LIBBFIO_LIBADD@ \
	@LIBCPATH_LIBADD@ \
	@LIBCFILE_LIBADD@ \
	@LIBUNA_LIBADD@ \
	@LIBCSPLIT_LIBADD@ \
	@LIBCNOTIFY_LIBADD@ \
	@LIBCLOCALE_LIBADD@ \
	@LIBCDATA_LIBADD@ \
	../libfsapfs/libfsapfs.la \
	@LIBCERROR_LIBADD@ \
	@LIBCRYPTO_LIBADD@

fsapfs_test_container_reaper_SOURCES = \
	fsapfs_test_container_reaper.c \
	fsapfs_test_functions.c fsapfs_test_functions.h \
	fsapfs_test_libbfio.h \
	fsapfs_test_libcerror.h \
	fsapfs_test_libfsapfs.h \
	fsapfs_test_macros.h \
	fsapfs_test_memory.c fsapfs_test_memory.h \
	fsapfs_test_unused.h

fsapfs_test_container_reaper_LDADD = \
	@LIBBFIO_LIBADD@ \
	@LIBCPATH_LIBADD@ \
	@LIBCFILE_LIBADD@ \
	@LIBUNA_LIBADD@ \
	@LIBCSPLIT_LIBADD@ \
	@LIBCNOTIFY_LIBADD@ \
	@LIBCLOCALE_LIBADD@ \
	@LIBCDATA_LIBADD@ \
	../libfsapfs/libfsapfs.la \
	@LIBCERROR_LIBADD@

fsapfs_test_container_superblock_SOURCES = \
	fsapfs_test_container_superblock.c \
	fsapfs_test_functions.c fsapfs_test_functions.h \
	fsapfs_test_libbfio.h \
	fsapfs_test_libcerror.h \
	fsapfs_test_libfsapfs.h \
	fsapfs_test_macros.h \
	fsapfs_test_memory.c fsapfs_test_memory.h \
	fsapfs_test_unused.h

fsapfs_test_container_superblock_LDADD = \
	@LIBBFIO_LIBADD@ \
	@LIBCPATH_LIBADD@ \
	@LIBCFILE_LIBADD@ \
	@LIBUNA_LIBADD@ \
	@LIBCSPLIT_LIBADD@ \
	@LIBCNOTIFY_LIBADD@ \
	@LIBCLOCALE_LIBADD@ \
	@LIBCDATA_LIBADD@ \
	../libfsapfs/libfsapfs.la \
	@LIBCERROR_LIBADD@

fsapfs_test_data_block_SOURCES = \
	fsapfs_test_data_block.c \
	fsapfs_test_functions.c fsapfs_test_functions.h \
	fsapfs_test_libbfio.h \
	fsapfs_test_libcerror.h \
	fsapfs_test_libfsapfs.h \
	fsapfs_test_macros.h \
	fsapfs_test_memory.c fsapfs_test_memory.h \
	fsapfs_test_unused.h

fsapfs_test_data_block_LDADD = \
	@LIBBFIO_LIBADD@ \
	@LIBCPATH_LIBADD@ \
	@LIBCFILE_LIBADD@ \
	@LIBUNA_LIBADD@ \
	@LIBCSPLIT_LIBADD@ \
	@LIBCNOTIFY_LIBADD@ \
	@LIBCLOCALE_LIBADD@ \
	@LIBCDATA_LIBADD@ \
	../libfsapfs/libfsapfs.la \
	@LIBCERROR_LIBADD@

fsapfs_test_data_block_data_handle_SOURCES = \
	fsapfs_test_data_block_data_handle.c \
	fsapfs_test_functions.c fsapfs_test_functions.h \
	fsapfs_test_libbfio.h \
	fsapfs_test_libcdata.h \
	fsapfs_test_libcerror.h \
	fsapfs_test_libfsapfs.h \
	fsapfs_test_macros.h \
	fsapfs_test_memory.c fsapfs_test_memory.h \
	fsapfs_test_unused.h

fsapfs_test_data_block_data_handle_LDADD = \
	@LIBBFIO_LIBADD@ \
	@LIBCPATH_LIBADD@ \
	@LIBCFILE_LIBADD@ \
	@LIBUNA_LIBADD@ \
	@LIBCSPLIT_LIBADD@ \
	@LIBCNOTIFY_LIBADD@ \
	@LIBCLOCALE_LIBADD@ \
	@LIBCDATA_LIBADD@ \
	../libfsapfs/libfsapfs.la \
	@LIBCERROR_LIBADD@

fsapfs_test_data_block_vector_SOURCES = \
	fsapfs_test_data_block_vector.c \
	fsapfs_test_libcdata.h \
	fsapfs_test_libcerror.h \
	fsapfs_test_libfdata.h \
	fsapfs_test_libfsapfs.h \
	fsapfs_test_macros.h \
	fsapfs_test_memory.c fsapfs_test_memory.h \
	fsapfs_test_unused.h

fsapfs_test_data_block_vector_LDADD = \
	@LIBFDATA_LIBADD@ \
	@LIBCNOTIFY_LIBADD@ \
	@LIBCDATA_LIBADD@ \
	../libfsapfs/libfsapfs.la \
	@LIBCERROR_LIBADD@

fsapfs_test_data_stream_SOURCES = \
	fsapfs_test_data_stream.c \
	fsapfs_test_libcdata.h \
	fsapfs_test_libcerror.h \
	fsapfs_test_libfdata.h \
	fsapfs_test_libfsapfs.h \
	fsapfs_test_macros.h \
	fsapfs_test_memory.c fsapfs_test_memory.h \
	fsapfs_test_unused.h

fsapfs_test_data_stream_LDADD = \
	@LIBFDATA_LIBADD@ \
	@LIBCNOTIFY_LIBADD@ \
	@LIBCDATA_LIBADD@ \
	../libfsapfs/libfsapfs.la \
	@LIBCERROR_LIBADD@

fsapfs_test_debug_SOURCES = \
	fsapfs_test_debug.c \
	fsapfs_test_functions.c fsapfs_test_functions.h \
	fsapfs_test_libbfio.h \
	fsapfs_test_libcerror.h \
	fsapfs_test_libfsapfs.h \
	fsapfs_test_macros.h \
	fsapfs_test_unused.h

fsapfs_test_debug_LDADD = \
	@LIBBFIO_LIBADD@ \
	@LIBCPATH_LIBADD@ \
	@LIBCFILE_LIBADD@ \
	@LIBUNA_LIBADD@ \
	@LIBCSPLIT_LIBADD@ \
	@LIBCNOTIFY_LIBADD@ \
	@LIBCLOCALE_LIBADD@ \
	@LIBCDATA_LIBADD@ \
	../libfsapfs/libfsapfs.la \
	@LIBCERROR_LIBADD@

fsapfs_test_deflate_SOURCES = \
	fsapfs_test_deflate.c \
	fsapfs_test_libcerror.h \
	fsapfs_test_libcnotify.h \
	fsapfs_test_libfsapfs.h \
	fsapfs_test_macros.h \
	fsapfs_test_memory.c fsapfs_test_memory.h \
	fsapfs_test_unused.h

fsapfs_test_deflate_LDADD = \
	@LIBCNOTIFY_LIBADD@ \
	../libfsapfs/libfsapfs.la \
	@LIBCERROR_LIBADD@

fsapfs_test_directory_record_SOURCES = \
	fsapfs_test_directory_record.c \
	fsapfs_test_libcerror.h \
	fsapfs_test_libfsapfs.h \
	fsapfs_test_libuna.h \
	fsapfs_test_macros.h \
	fsapfs_test_memory.c fsapfs_test_memory.h \
	fsapfs_test_unused.h

fsapfs_test_directory_record_LDADD = \
	../libfsapfs/libfsapfs.la \
	@LIBCERROR_LIBADD@

fsapfs_test_encryption_context_SOURCES = \
	fsapfs_test_encryption_context.c \
	fsapfs_test_libcerror.h \
	fsapfs_test_libfsapfs.h \
	fsapfs_test_macros.h \
	fsapfs_test_memory.c fsapfs_test_memory.h \
	fsapfs_test_unused.h

fsapfs_test_encryption_context_LDADD = \
	../libfsapfs/libfsapfs.la \
	@LIBCERROR_LIBADD@

fsapfs_test_error_SOURCES = \
	fsapfs_test_error.c \
	fsapfs_test_libfsapfs.h \
	fsapfs_test_macros.h \
	fsapfs_test_unused.h

fsapfs_test_error_LDADD = \
	../libfsapfs/libfsapfs.la

fsapfs_test_extended_attribute_SOURCES = \
	fsapfs_test_extended_attribute.c \
	fsapfs_test_functions.c fsapfs_test_functions.h \
	fsapfs_test_libbfio.h \
	fsapfs_test_libcerror.h \
	fsapfs_test_libfdata.h \
	fsapfs_test_libfsapfs.h \
	fsapfs_test_macros.h \
	fsapfs_test_memory.c fsapfs_test_memory.h \
	fsapfs_test_unused.h

fsapfs_test_extended_attribute_LDADD = \
	@LIBFDATA_LIBADD@ \
	@LIBBFIO_LIBADD@ \
	@LIBCPATH_LIBADD@ \
	@LIBCFILE_LIBADD@ \
	@LIBUNA_LIBADD@ \
	@LIBCSPLIT_LIBADD@ \
	@LIBCNOTIFY_LIBADD@ \
	@LIBCLOCALE_LIBADD@ \
	@LIBCDATA_LIBADD@ \
	../libfsapfs/libfsapfs.la \
	@LIBCERROR_LIBADD@

fsapfs_test_extent_reference_tree_SOURCES = \
	fsapfs_test_extent_reference_tree.c \
	fsapfs_test_functions.c fsapfs_test_functions.h \
	fsapfs_test_libbfio.h \
	fsapfs_test_libcerror.h \
	fsapfs_test_libfsapfs.h \
	fsapfs_test_macros.h \
	fsapfs_test_memory.c fsapfs_test_memory.h \
	fsapfs_test_unused.h

fsapfs_test_extent_reference_tree_LDADD = \
	@LIBBFIO_LIBADD@ \
	@LIBCPATH_LIBADD@ \
	@LIBCFILE_LIBADD@ \
	@LIBUNA_LIBADD@ \
	@LIBCSPLIT_LIBADD@ \
	@LIBCNOTIFY_LIBADD@ \
	@LIBCLOCALE_LIBADD@ \
	@LIBCDATA_LIBADD@ \
	../libfsapfs/libfsapfs.la \
	@LIBCERROR_LIBADD@

fsapfs_test_file_entry_SOURCES = \
	fsapfs_test_extern.h \
	fsapfs_test_file_entry.c \
	fsapfs_test_functions.c fsapfs_test_functions.h \
	fsapfs_test_libbfio.h \
	fsapfs_test_libcerror.h \
	fsapfs_test_libfsapfs.h \
	fsapfs_test_macros.h \
	fsapfs_test_memory.c fsapfs_test_memory.h \
	fsapfs_test_rwlock.c fsapfs_test_rwlock.h \
	fsapfs_test_synthetic_image.c fsapfs_test_synthetic_image.h \
	fsapfs_test_unused.h

fsapfs_test_file_entry_LDADD = \
	@LIBBFIO_LIBADD@ \
	@LIBCPATH_LIBADD@ \
	@LIBCFILE_LIBADD@ \
	@LIBUNA_LIBADD@ \
	@LIBCSPLIT_LIBADD@ \
	@LIBCNOTIFY_LIBADD@ \
	@LIBCLOCALE_LIBADD@ \
	@LIBCDATA_LIBADD@ \
	../libfsapfs/libfsapfs.la \
	@LIBCTHREADS_LIBADD@ \
	@LIBCERROR_LIBADD@ \
	@PTHREAD_LIBADD@

fsapfs_test_file_extent_SOURCES = \
	fsapfs_test_file_extent.c \
	fsapfs_test_libcerror.h \
	fsapfs_test_libfsapfs.h \
	fsapfs_test_macros.h \
	fsapfs_test_memory.c fsapfs_test_memory.h \
	fsapfs_test_unused.h

fsapfs_test_file_extent_LDADD = \
	../libfsapfs/libfsapfs.la \
	@LIBCERROR_LIBADD@

fsapfs_test_file_system_SOURCES = \
	fsapfs_test_file_system.c \
	fsapfs_test_libcerror.h \
	fsapfs_test_libfsapfs.h \
	fsapfs_test_macros.h \
	fsapfs_test_memory.c fsapfs_test_memory.h \
	fsapfs_test_unused.h

fsapfs_test_file_system_LDADD = \
	../libfsapfs/libfsapfs.la \
	@LIBCERROR_LIBADD@

fsapfs_test_file_system_btree_SOURCES = \
	fsapfs_test_file_system_btree.c \
	fsapfs_test_functions.c fsapfs_test_functions.h \
	fsapfs_test_libbfio.h \
	fsapfs_test_libcdata.h \
	fsapfs_test_libcerror.h \
	fsapfs_test_libfdata.h \
	fsapfs_test_libfsapfs.h \
	fsapfs_test_macros.h \
	fsapfs_test_memory.c fsapfs_test_memory.h \
	fsapfs_test_synthetic_image.c fsapfs_test_synthetic_image.h \
	fsapfs_test_unused.h

fsapfs_test_file_system_btree_LDADD = \
	@LIBFDATA_LIBADD@ \
	@LIBFCACHE_LIBADD@ \
	@LIBBFIO_LIBADD@ \
	@LIBCPATH_LIBADD@ \
	@LIBCFILE_LIBADD@ \
	@LIBUNA_LIBADD@ \
	@LIBCSPLIT_LIBADD@ \
	@LIBCNOTIFY_LIBADD@ \
	@LIBCLOCALE_LIBADD@ \
	@LIBCDATA_LIBADD@ \
	../libfsapfs/libfsapfs.la \
	@LIBCERROR_LIBADD@

fsapfs_test_file_system_data_handle_SOURCES = \
	fsapfs_test_file_system_data_handle.c \
	fsapfs_test_functions.c fsapfs_test_functions.h \
	fsapfs_test_libbfio.h \
	fsapfs_test_libcdata.h \
	fsapfs_test_libcerror.h \
	fsapfs_test_libfdata.h \
	fsapfs_test_libfsapfs.h \
	fsapfs_test_macros.h \
	fsapfs_test_memory.c fsapfs_test_memory.h \
	fsapfs_test_unused.h

fsapfs_test_file_system_data_handle_LDADD = \
	@LIBFDATA_LIBADD@ \
	@LIBFCACHE_LIBADD@ \
	@LIBBFIO_LIBADD@ \
	@LIBCPATH_LIBADD@ \
	@LIBCFILE_LIBADD@ \
	@LIBUNA_LIBADD@ \
	@LIBCSPLIT_LIBADD@ \
	@LIBCNOTIFY_LIBADD@ \
	@LIBCLOCALE_LIBADD@ \
	@LIBCDATA_LIBADD@ \
	../libfsapfs/libfsapfs.la \
	@LIBCERROR_LIBADD@

fsapfs_test_fusion_middle_tree_SOURCES = \
	fsapfs_test_functions.c fsapfs_test_functions.h \
	fsapfs_test_fusion_middle_tree.c \
	fsapfs_test_libbfio.h \
	fsapfs_test_libcerror.h \
	fsapfs_test_libfsapfs.h \
	fsapfs_test_macros.h \
	fsapfs_test_memory.c fsapfs_test_memory.h \
	fsapfs_test_unused.h

fsapfs_test_fusion_middle_tree_LDADD = \
	@LIBBFIO_LIBADD@ \
	@LIBCPATH_LIBADD@ \
	@LIBCFILE_LIBADD@ \
	@LIBUNA_LIBADD@ \
	@LIBCSPLIT_LIBADD@ \
	@LIBCNOTIFY_LIBADD@ \
	@LIBCLOCALE_LIBADD@ \
	@LIBCDATA_LIBADD@ \
	../libfsapfs/libfsapfs.la \
	@LIBCERROR_LIBADD@

fsapfs_test_huffman_tree_SOURCES = \
	fsapfs_test_huffman_tree.c \
	fsapfs_test_libcerror.h \
	fsapfs_test_libfsapfs.h \
	fsapfs_test_macros.h \
	fsapfs_test_memory.c fsapfs_test_memory.h \
	fsapfs_test_unused.h

fsapfs_test_huffman_tree_LDADD = \
	../libfsapfs/libfsapfs.la \
	@LIBCERROR_LIBADD@

fsapfs_test_inode_SOURCES = \
	fsapfs_test_inode.c \
	fsapfs_test_libcerror.h \
	fsapfs_test_libfsapfs.h \
	fsapfs_test_macros.h \
	fsapfs_test_memory.c fsapfs_test_memory.h \
	fsapfs_test_unused.h

fsapfs_test_inode_LDADD = \
	../libfsapfs/libfsapfs.la \
	@LIBCERROR_LIBADD@

fsapfs_test_io_handle_SOURCES = \
	fsapfs_test_io_handle.c \
	fsapfs_test_libcerror.h \
	fsapfs_test_libfsapfs.h \
	fsapfs_test_macros.h \
	fsapfs_test_memory.c fsapfs_test_memory.h \
	fsapfs_test_unused.h

fsapfs_test_io_handle_LDADD = \
	../libfsapfs/libfsapfs.la \
	@LIBCERROR_LIBADD@

fsapfs_test_key_bag_entry_SOURCES = \
	fsapfs_test_key_bag_entry.c \
	fsapfs_test_libcerror.h \
	fsapfs_test_libfsapfs.h \
	fsapfs_test_macros.h \
	fsapfs_test_memory.c fsapfs_test_memory.h \
	fsapfs_test_unused.h

fsapfs_test_key_bag_entry_LDADD = \
	../libfsapfs/libfsapfs.la \
	@LIBCERROR_LIBADD@

fsapfs_test_key_bag_header_SOURCES = \
	fsapfs_test_key_bag_header.c \
	fsapfs_test_libcerror.h \
	fsapfs_test_libfsapfs.h \
	fsapfs_test_macros.h \
	fsapfs_test_memory.c fsapfs_test_memory.h \
	fsapfs_test_unused.h

fsapfs_test_key_bag_header_LDADD = \
	../libfsapfs/libfsapfs.la \
	@LIBCERROR_LIBADD@

fsapfs_test_key_bag_value_SOURCES = \
	fsapfs_test_key_bag_value.c \
	fsapfs_test_libcerror.h \
	fsapfs_test_libfsapfs.h \
	fsapfs_test_macros.h \
	fsapfs_test_memory.c fsapfs_test_memory.h \
	fsapfs_test_unused.h

fsapfs_test_key_bag_value_LDADD = \
	../libfsapfs/libfsapfs.la \
	@LIBCERROR_LIBADD@

fsapfs_test_key_encrypted_key_SOURCES = \
	fsapfs_test_key_encrypted_key.c \
	fsapfs_test_libcerror.h \
	fsapfs_test_libfsapfs.h \
	fsapfs_test_macros.h \
	fsapfs_test_memory.c fsapfs_test_memory.h \
	fsapfs_test_unused.h

fsapfs_test_key_encrypted_key_LDADD = \
	../libfsapfs/libfsapfs.la \
	@LIBCERROR_LIBADD@

fsapfs_test_name_SOURCES = \
	fsapfs_test_libcerror.h \
	fsapfs_test_libfsapfs.h \
	fsapfs_test_libuna.h \
	fsapfs_test_memory.c fsapfs_test_memory.h \
	fsapfs_test_name.c \
	fsapfs_test_types.h \
	fsapfs_test_unicode_case_folding_mappings.h \
	fsapfs_test_unicode_decomposition_mappings.h \
	fsapfs_test_unused.h

fsapfs_test_name_LDADD = \
	../libfsapfs/libfsapfs.la \
	@LIBCERROR_LIBADD@

fsapfs_test_name_hash_SOURCES = \
	fsapfs_test_libcerror.h \
	fsapfs_test_libfsapfs.h \
	fsapfs_test_memory.c fsapfs_test_memory.h \
	fsapfs_test_name_hash.c \
	fsapfs_test_unused.h

fsapfs_test_name_hash_LDADD = \
	../libfsapfs/libfsapfs.la \
	@LIBCERROR_LIBADD@

fsapfs_test_notify_SOURCES = \
	fsapfs_test_function_hooks.c fsapfs_test_function_hooks.h \
	fsapfs_test_libcerror.h \
	fsapfs_test_libfsapfs.h \
	fsapfs_test_macros.h \
	fsapfs_test_notify.c \
	fsapfs_test_unused.h

fsapfs_test_notify_LDADD = \
	../libfsapfs/libfsapfs.la \
	@LIBCERROR_LIBADD@

fsapfs_test_object_SOURCES = \
	fsapfs_test_functions.c fsapfs_test_functions.h \
	fsapfs_test_libbfio.h \
	fsapfs_test_libcerror.h \
	fsapfs_test_libfsapfs.h \
	fsapfs_test_macros.h \
	fsapfs_test_memory.c fsapfs_test_memory.h \
	fsapfs_test_object.c \
	fsapfs_test_unused.h

fsapfs_test_object_LDADD = \
	@LIBBFIO_LIBADD@ \
	@LIBCPATH_LIBADD@ \
	@LIBCFILE_LIBADD@ \
	@LIBUNA_LIBADD@ \
	@LIBCSPLIT_LIBADD@ \
	@LIBCNOTIFY_LIBADD@ \
	@LIBCLOCALE_LIBADD@ \
	@LIBCDATA_LIBADD@ \
	../libfsapfs/libfsapfs.la \
	@LIBCERROR_LIBADD@

fsapfs_test_object_map_SOURCES = \
	fsapfs_test_functions.c fsapfs_test_functions.h \
	fsapfs_test_libbfio.h \
	fsapfs_test_libcerror.h \
	fsapfs_test_libfsapfs.h \
	fsapfs_test_macros.h \
	fsapfs_test_memory.c fsapfs_test_memory.h \
	fsapfs_test_object_map.c \
	fsapfs_test_unused.h

fsapfs_test_object_map_LDADD = \
	@LIBBFIO_LIBADD@ \
	@LIBCPATH_LIBADD@ \
	@LIBCFILE_LIBADD@ \
	@LIBUNA_LIBADD@ \
	@LIBCSPLIT_LIBADD@ \
	@LIBCNOTIFY_LIBADD@ \
	@LIBCLOCALE_LIBADD@ \
	@LIBCDATA_LIBADD@ \
	../libfsapfs/libfsapfs.la \
	@LIBCERROR_LIBADD@

fsapfs_test_object_map_btree_SOURCES = \
	fsapfs_test_functions.c fsapfs_test_functions.h \
	fsapfs_test_libbfio.h \
	fsapfs_test_libcerror.h \
	fsapfs_test_libfdata.h \
	fsapfs_test_libfsapfs.h \
	fsapfs_test_macros.h \
	fsapfs_test_memory.c fsapfs_test_memory.h \
	fsapfs_test_object_map_btree.c \
	fsapfs_test_synthetic_image.c fsapfs_test_synthetic_image.h \
	fsapfs_test_unused.h

fsapfs_test_object_map_btree_LDADD = \
	@LIBFDATA_LIBADD@ \
	@LIBFCACHE_LIBADD@ \
	@LIBBFIO_LIBADD@ \
	@LIBCPATH_LIBADD@ \
	@LIBCFILE_LIBADD@ \
	@LIBUNA_LIBADD@ \
	@LIBCSPLIT_LIBADD@ \
	@LIBCNOTIFY_LIBADD@ \
	@LIBCLOCALE_LIBADD@ \
	@LIBCDATA_LIBADD@ \
	../libfsapfs/libfsapfs.la \
	@LIBCERROR_LIBADD@

fsapfs_test_object_map_descriptor_SOURCES = \
	fsapfs_test_libcerror.h \
	fsapfs_test_libfsapfs.h \
	fsapfs_test_macros.h \
	fsapfs_test_memory.c fsapfs_test_memory.h \
	fsapfs_test_object_map_descriptor.c \
	fsapfs_test_unused.h

fsapfs_test_object_map_descriptor_LDADD = \
	../libfsapfs/libfsapfs.la \
	@LIBCERROR_LIBADD@

fsapfs_test_password_SOURCES = \
	fsapfs_test_libcerror.h \
	fsapfs_test_libfsapfs.h \
	fsapfs_test_macros.h \
	fsapfs_test_memory.c fsapfs_test_memory.h \
	fsapfs_test_password.c \
	fsapfs_test_unused.h

fsapfs_test_password_LDADD = \
	../libfsapfs/libfsapfs.la \
	@LIBCERROR_LIBADD@

fsapfs_test_profiler_SOURCES = \
	fsapfs_test_libcerror.h \
	fsapfs_test_libfsapfs.h \
	fsapfs_test_macros.h \
	fsapfs_test_memory.c fsapfs_test_memory.h \
	fsapfs_test_profiler.c \
	fsapfs_test_unused.h

fsapfs_test_profiler_LDADD = \
	../libfsapfs/libfsapfs.la \
	@LIBCERROR_LIBADD@

fsapfs_test_snapshot_SOURCES = \
	fsapfs_test_functions.c fsapfs_test_functions.h \
	fsapfs_test_libbfio.h \
	fsapfs_test_libcerror.h \
	fsapfs_test_libfsapfs.h \
	fsapfs_test_macros.h \
	fsapfs_test_memory.c fsapfs_test_memory.h \
	fsapfs_test_snapshot.c \
	fsapfs_test_unused.h

fsapfs_test_snapshot_LDADD = \
	@LIBBFIO_LIBADD@ \
	@LIBCPATH_LIBADD@ \
	@LIBCFILE_LIBADD@ \
	@LIBUNA_LIBADD@ \
	@LIBCSPLIT_LIBADD@ \
	@LIBCNOTIFY_LIBADD@ \
	@LIBCLOCALE_LIBADD@ \
	@LIBCDATA_LIBADD@ \
	../libfsapfs/libfsapfs.la \
	@LIBCERROR_LIBADD@

fsapfs_test_snapshot_metadata_SOURCES = \
	fsapfs_test_libcerror.h \
	fsapfs_test_libfsapfs.h \
	fsapfs_test_macros.h \
	fsapfs_test_memory.c fsapfs_test_memory.h \
	fsapfs_test_snapshot_metadata.c \
	fsapfs_test_unused.h

fsapfs_test_snapshot_metadata_LDADD = \
	../libfsapfs/libfsapfs.la \
	@LIBCERROR_LIBADD@

fsapfs_test_snapshot_metadata_tree_SOURCES = \
	fsapfs_test_functions.c fsapfs_test_functions.h \
	fsapfs_test_libbfio.h \
	fsapfs_test_libcdata.h \
	fsapfs_test_libcerror.h \
	fsapfs_test_libfdata.h \
	fsapfs_test_libfsapfs.h \
	fsapfs_test_macros.h \
	fsapfs_test_memory.c fsapfs_test_memory.h \
	fsapfs_test_snapshot_metadata_tree.c \
	fsapfs_test_synthetic_image.c fsapfs_test_synthetic_image.h \
	fsapfs_test_unused.h

fsapfs_test_snapshot_metadata_tree_LDADD = \
	@LIBFDATA_LIBADD@ \
	@LIBFCACHE_LIBADD@ \
	@LIBBFIO_LIBADD@ \
	@LIBCPATH_LIBADD@ \
	@LIBCFILE_LIBADD@ \
	@LIBUNA_LIBADD@ \
	@LIBCSPLIT_LIBADD@ \
	@LIBCNOTIFY_LIBADD@ \
	@LIBCLOCALE_LIBADD@ \
	@LIBCDATA_LIBADD@ \
	../libfsapfs/libfsapfs.la \
	@LIBCERROR_LIBADD@

fsapfs_test_space_manager_SOURCES = \
	fsapfs_test_functions.c fsapfs_test_functions.h \
	fsapfs_test_libbfio.h \
	fsapfs_test_libcerror.h \
	fsapfs_test_libfsapfs.h \
	fsapfs_test_macros.h \
	fsapfs_test_memory.c fsapfs_test_memory.h \
	fsapfs_test_space_manager.c \
	fsapfs_test_unused.h

fsapfs_test_space_manager_LDADD = \
	@LIBBFIO_LIBADD@ \
	@LIBCPATH_LIBADD@ \
	@LIBCFILE_LIBADD@ \
	@LIBUNA_LIBADD@ \
	@LIBCSPLIT_LIBADD@ \
	@LIBCNOTIFY_LIBADD@ \
	@LIBCLOCALE_LIBADD@ \
	@LIBCDATA_LIBADD@ \
	../libfsapfs/libfsapfs.la \
	@LIBCERROR_LIBADD@

fsapfs_test_support_SOURCES = \
	fsapfs_test_functions.c fsapfs_test_functions.h \
	fsapfs_test_getopt.c fsapfs_test_getopt.h \
	fsapfs_test_libbfio.h \
	fsapfs_test_libcerror.h \
	fsapfs_test_libclocale.h \
	fsapfs_test_libcnotify.h \
	fsapfs_test_libfsapfs.h \
	fsapfs_test_libuna.h \
	fsapfs_test_macros.h \
	fsapfs_test_memory.c fsapfs_test_memory.h \
	fsapfs_test_support.c \
	fsapfs_test_synthetic_image.c fsapfs_test_synthetic_image.h \
	fsapfs_test_unused.h

fsapfs_test_support_LDADD = \
	@LIBBFIO_LIBADD@ \
	@LIBCPATH_LIBADD@ \
	@LIBCFILE_LIBADD@ \
	@LIBUNA_LIBADD@ \
	@LIBCSPLIT_LIBADD@ \
	@LIBCNOTIFY_LIBADD@ \
	@LIBCLOCALE_LIBADD@ \
	@LIBCDATA_LIBADD@ \
	../libfsapfs/libfsapfs.la \
	@LIBCERROR_LIBADD@

fsapfs_test_tools_bodyfile_SOURCES = \
	../fsapfstools/bodyfile.c ../fsapfstools/bodyfile.h \
	fsapfs_test_libcerror.h \
	fsapfs_test_libcpath.h \
	fsapfs_test_macros.h \
	fsapfs_test_memory.c fsapfs_test_memory.h \
	fsapfs_test_tools_bodyfile.c \
	fsapfs_test_unused.h

fsapfs_test_tools_bodyfile_LDADD = \
	@LIBUNA_LIBADD@ \
	../libfsapfs/libfsapfs.la \
	@LIBCERROR_LIBADD@ \
	@LIBDL_LIBADD@

fsapfs_test_tools_digest_hash_SOURCES = \
	../fsapfstools/digest_hash.c ../fsapfstools/digest_hash.h \
	fsapfs_test_libcerror.h \
	fsapfs_test_macros.h \
	fsapfs_test_tools_digest_hash.c \
	fsapfs_test_unused.h

fsapfs_test_tools_digest_hash_LDADD = \
	@LIBCERROR_LIBADD@

fsapfs_test_tools_getopt_SOURCES = \
	../fsapfstools/fsapfstools_getopt.c ../fsapfstools/fsapfstools_getopt.h \
	fsapfs_test_libcnotify.h \
	fsapfs_test_macros.h \
	fsapfs_test_tools_getopt.c \
	fsapfs_test_unused.h

fsapfs_test_tools_getopt_LDADD = \
	@LIBCNOTIFY_LIBADD@

fsapfs_test_tools_info_handle_SOURCES = \
	../fsapfstools/bodyfile.c ../fsapfstools/bodyfile.h \
	../fsapfstools/digest_hash.c ../fsapfstools/digest_hash.h \
	../fsapfstools/info_handle.c ../fsapfstools/info_handle.h \
	../fsapfstools/path_string.c ../fsapfstools/path_string.h \
	fsapfs_test_function_hooks.c fsapfs_test_function_hooks.h \
	fsapfs_test_libcerror.h \
	fsapfs_test_macros.h \
	fsapfs_test_memory.c fsapfs_test_memory.h \
	fsapfs_test_rwlock.c fsapfs_test_rwlock.h \
	fsapfs_test_synthetic_image.c fsapfs_test_synthetic_image.h \
	fsapfs_test_tools_info_handle.c \
	fsapfs_test_unused.h

fsapfs_test_tools_info_handle_LDADD = \
	@LIBHMAC_LIBADD@ \
	@LIBFGUID_LIBADD@ \
	@LIBFDATETIME_LIBADD@ \
	@LIBBFIO_LIBADD@ \
	@LIBCPATH_LIBADD@ \
	@LIBCFILE_LIBADD@ \
	@LIBUNA_LIBADD@ \
	@LIBCSPLIT_LIBADD@ \
	@LIBCNOTIFY_LIBADD@ \
	@LIBCLOCALE_LIBADD@ \
	@LIBCDATA_LIBADD@ \
	../libfsapfs/libfsapfs.la \
	@LIBCTHREADS_LIBADD@ \
	@LIBCERROR_LIBADD@ \
	@LIBCRYPTO_LIBADD@ \
	@LIBDL_LIBADD@ \
	@PTHREAD_LIBADD@

fsapfs_test_tools_mount_file_entry_SOURCES = \
	../fsapfstools/mount_file_entry.c ../fsapfstools/mount_file_entry.h \
	../fsapfstools/mount_file_system.c ../fsapfstools/mount_file_system.h \
	../fsapfstools/mount_path_string.c ../fsapfstools/mount_path_string.h \
	fsapfs_test_functions.c fsapfs_test_functions.h \
	fsapfs_test_libbfio.h \
	fsapfs_test_libcerror.h \
	fsapfs_test_libcpath.h \
	fsapfs_test_libfsapfs.h \
	fsapfs_test_macros.h \
	fsapfs_test_memory.c fsapfs_test_memory.h \
	fsapfs_test_synthetic_image.c fsapfs_test_synthetic_image.h \
	fsapfs_test_tools_mount_file_entry.c \
	fsapfs_test_unused.h

fsapfs_test_tools_mount_file_entry_LDADD = \
	@LIBBFIO_LIBADD@ \
	@LIBCPATH_LIBADD@ \
	@LIBCFILE_LIBADD@ \
	@LIBUNA_LIBADD@ \
	@LIBCSPLIT_LIBADD@ \
	@LIBCNOTIFY_LIBADD@ \
	@LIBCLOCALE_LIBADD@ \
	@LIBCDATA_LIBADD@ \
	../libfsapfs/libfsapfs.la \
	@LIBCERROR_LIBADD@ \
	@LIBDL_LIBADD@

fsapfs_test_tools_mount_file_system_SOURCES = \
	../fsapfstools/mount_file_system.c ../fsapfstools/mount_file_system.h \
	../fsapfstools/mount_path_string.c ../fsapfstools/mount_path_string.h \
	fsapfs_test_functions.c fsapfs_test_functions.h \
	fsapfs_test_libbfio.h \
	fsapfs_test_libcerror.h \
	fsapfs_test_libcpath.h \
	fsapfs_test_libfsapfs.h \
	fsapfs_test_macros.h \
	fsapfs_test_memory.c fsapfs_test_memory.h \
	fsapfs_test_synthetic_image.c fsapfs_test_synthetic_image.h \
	fsapfs_test_tools_mount_file_system.c \
	fsapfs_test_unused.h

fsapfs_test_tools_mount_file_system_LDADD = \
	@LIBBFIO_LIBADD@ \
	@LIBCPATH_LIBADD@ \
	@LIBCFILE_LIBADD@ \
	@LIBUNA_LIBADD@ \
	@LIBCSPLIT_LIBADD@ \
	@LIBCNOTIFY_LIBADD@ \
	@LIBCLOCALE_LIBADD@ \
	@LIBCDATA_LIBADD@ \
	../libfsapfs/libfsapfs.la \
	@LIBCERROR_LIBADD@ \
	@LIBDL_LIBADD@

fsapfs_test_tools_mount_handle_SOURCES = \
	../fsapfstools/mount_file_entry.c ../fsapfstools/mount_file_entry.h \
	../fsapfstools/mount_file_system.c ../fsapfstools/mount_file_system.h \
	../fsapfstools/mount_handle.c ../fsapfstools/mount_handle.h \
	../fsapfstools/mount_path_string.c ../fsapfstools/mount_path_string.h \
	fsapfs_test_libbfio.h \
	fsapfs_test_libcerror.h \
	fsapfs_test_libcpath.h \
	fsapfs_test_libfsapfs.h \
	fsapfs_test_macros.h \
	fsapfs_test_memory.c fsapfs_test_memory.h \
	fsapfs_test_synthetic_image.c fsapfs_test_synthetic_image.h \
	fsapfs_test_tools_mount_handle.c \
	fsapfs_test_unused.h

fsapfs_test_tools_mount_handle_LDADD = \
	@LIBBFIO_LIBADD@ \
	@LIBCPATH_LIBADD@ \
	@LIBCFILE_LIBADD@ \
	@LIBUNA_LIBADD@ \
	@LIBCSPLIT_LIBADD@ \
	@LIBCNOTIFY_LIBADD@ \
	@LIBCLOCALE_LIBADD@ \
	@LIBCDATA_LIBADD@ \
	../libfsapfs/libfsapfs.la \
	@LIBCERROR_LIBADD@ \
	@LIBDL_LIBADD@

fsapfs_test_tools_mount_path_string_SOURCES = \
	../fsapfstools/mount_path_string.c ../fsapfstools/mount_path_string.h \
	fsapfs_test_libcerror.h \
	fsapfs_test_libcpath.h \
	fsapfs_test_macros.h \
	fsapfs_test_memory.c fsapfs_test_memory.h \
	fsapfs_test_tools_mount_path_string.c \
	fsapfs_test_unused.h

fsapfs_test_tools_mount_path_string_LDADD = \
	@LIBUNA_LIBADD@ \
	../libfsapfs/libfsapfs.la \
	@LIBCERROR_LIBADD@ \
	@LIBDL_LIBADD@

fsapfs_test_tools_output_SOURCES = \
	../fsapfstools/fsapfstools_output.c ../fsapfstools/fsapfstools_output.h \
	fsapfs_test_libcerror.h \
	fsapfs_test_macros.h \
	fsapfs_test_tools_output.c \
	fsapfs_test_unused.h

fsapfs_test_tools_output_LDADD = \
	../libfsapfs/libfsapfs.la \
	@LIBCERROR_LIBADD@ \
	@LIBINTL@

fsapfs_test_tools_path_string_SOURCES = \
	../fsapfstools/path_string.c ../fsapfstools/path_string.h \
	fsapfs_test_libcerror.h \
	fsapfs_test_libcpath.h \
	fsapfs_test_macros.h \
	fsapfs_test_memory.c fsapfs_test_memory.h \
	fsapfs_test_tools_path_string.c \
	fsapfs_test_unused.h

fsapfs_test_tools_path_string_LDADD = \
	@LIBUNA_LIBADD@ \
	../libfsapfs/libfsapfs.la \
	@LIBCERROR_LIBADD@ \
	@LIBDL_LIBADD@

fsapfs_test_tools_signal_SOURCES = \
	../fsapfstools/fsapfstools_signal.c ../fsapfstools/fsapfstools_signal.h \
	fsapfs_test_function_hooks.c fsapfs_test_function_hooks.h \
	fsapfs_test_libcerror.h \
	fsapfs_test_macros.h \
	fsapfs_test_tools_signal.c \
	fsapfs_test_unused.h

fsapfs_test_tools_signal_LDADD = \
	@LIBUNA_LIBADD@ \
	../libfsapfs/libfsapfs.la \
	@LIBCERROR_LIBADD@ \
	@LIBDL_LIBADD@

fsapfs_test_volume_SOURCES = \
	fsapfs_test_extern.h \
	fsapfs_test_functions.c fsapfs_test_functions.h \
	fsapfs_test_getopt.c fsapfs_test_getopt.h \
	fsapfs_test_libbfio.h \
	fsapfs_test_libcerror.h \
	fsapfs_test_libclocale.h \
	fsapfs_test_libcnotify.h \
	fsapfs_test_libfsapfs.h \
	fsapfs_test_libuna.h \
	fsapfs_test_macros.h \
	fsapfs_test_memory.c fsapfs_test_memory.h \
	fsapfs_test_rwlock.c fsapfs_test_rwlock.h \
	fsapfs_test_synthetic_image.c fsapfs_test_synthetic_image.h \
	fsapfs_test_unused.h \
	fsapfs_test_volume.c

fsapfs_test_volume_LDADD = \
	@LIBBFIO_LIBADD@ \
	@LIBCPATH_LIBADD@ \
	@LIBCFILE_LIBADD@ \
	@LIBUNA_LIBADD@ \
	@LIBCSPLIT_LIBADD@ \
	@LIBCNOTIFY_LIBADD@ \
	@LIBCLOCALE_LIBADD@ \
	@LIBCDATA_LIBADD@ \
	../libfsapfs/libfsapfs.la \
	@LIBCTHREADS_LIBADD@ \
	@LIBCERROR_LIBADD@ \
	@PTHREAD_LIBADD@

fsapfs_test_volume_key_bag_SOURCES = \
	fsapfs_test_functions.c fsapfs_test_functions.h \
	fsapfs_test_libbfio.h \
	fsapfs_test_libcerror.h \
	fsapfs_test_libfsapfs.h \
	fsapfs_test_macros.h \
	fsapfs_test_memory.c fsapfs_test_memory.h \
	fsapfs_test_unused.h \
	fsapfs_test_volume_key_bag.c

fsapfs_test_volume_key_bag_LDADD = \
	@LIBCAES_LIBADD@ \
	@LIBBFIO_LIBADD@ \
	@LIBCPATH_LIBADD@ \
	@LIBCFILE_LIBADD@ \
	@LIBUNA_LIBADD@ \
	@LIBCSPLIT_LIBADD@ \
	@LIBCNOTIFY_LIBADD@ \
	@LIBCLOCALE_LIBADD@ \
	@LIBCDATA_LIBADD@ \
	../libfsapfs/libfsapfs.la \
	@LIBCERROR_LIBADD@ \
	@LIBCRYPTO_LIBADD@

fsapfs_test_volume_superblock_SOURCES = \
	fsapfs_test_functions.c fsapfs_test_functions.h \
	fsapfs_test_libbfio.h \
	fsapfs_test_libcerror.h \
	fsapfs_test_libfsapfs.h \
	fsapfs_test_macros.h \
	fsapfs_test_memory.c fsapfs_test_memory.h \
	fsapfs_test_unused.h \
	fsapfs_test_volume_superblock.c

fsapfs_test_volume_superblock_LDADD = \
	@LIBBFIO_LIBADD@ \
	@LIBCPATH_LIBADD@ \
	@LIBCFILE_LIBADD@ \
	@LIBUNA_LIBADD@ \
	@LIBCSPLIT_LIBADD@ \
	@LIBCNOTIFY_LIBADD@ \
	@LIBCLOCALE_LIBADD@ \
	@LIBCDATA_LIBADD@ \
	../libfsapfs/libfsapfs.la \
	@LIBCERROR_LIBADD@

AUTOM4TE = autom4te
AUTOTEST = $(AUTOM4TE) --language=autotest

SUFFIXES = .at

.at:
	$(AM_V_GEN)rm -f $@ $@.tmp; \
	$(AUTOTEST) -I '$(srcdir)' -o $@.tmp $< && \
	mv $@.tmp $@

atconfig: $(top_builddir)/config.status
	cd $(top_builddir) && $(SHELL) ./config.status tests/$@

check-build: $(check_PROGRAMS)

check-local: $(check_AUTOTESTS)
	@fail=0; \
	for test_suite in $(check_AUTOTESTS); do \
		$(AM_TESTS_ENVIRONMENT) $(SHELL) "./$$test_suite" $(TESTSUITEFLAGS) || fail=1; \
		echo ""; \
	done; \
	exit $$fail

clean-local:
	for test_suite in $(check_AUTOTESTS); do \
		test ! -f "$$test_suite" || $(SHELL) "./$$test_suite" --clean; \
	done

package.m4: $(top_srcdir)/configure.ac
	$(AM_V_GEN):; \
	{ \
	  echo 'm4_define([AT_PACKAGE_NAME], [$(PACKAGE_NAME)])' ; \
	  echo 'm4_define([AT_PACKAGE_TARNAME], [$(PACKAGE_TARNAME)])' ; \
	  echo 'm4_define([AT_PACKAGE_VERSION], [$(PACKAGE_VERSION)])' ; \
	  echo 'm4_define([AT_PACKAGE_STRING], [$(PACKAGE_STRING)])' ; \
	  echo 'm4_define([AT_PACKAGE_BUGREPORT], [$(PACKAGE_BUGREPORT)])' ; \
	} > $@

test_inputs_libfsapfs.at: generate_test_inputs.sh
	$(SHELL) $(srcdir)/generate_test_inputs.sh $(PACKAGE_NAME) libfsapfs

test_inputs_pyfsapfs.at: generate_test_inputs.sh
	$(SHELL) $(srcdir)/generate_test_inputs.sh $(PACKAGE_NAME) pyfsapfs

test_inputs_fsapfsinfo.at: generate_test_inputs.sh
	$(SHELL) $(srcdir)/generate_test_inputs.sh $(PACKAGE_NAME) fsapfsinfo

test_inputs_fsapfsinfo_bodyfile_fs.at: generate_test_inputs.sh
	$(SHELL) $(srcdir)/generate_test_inputs.sh $(PACKAGE_NAME) fsapfsinfo_bodyfile_fs

test_inputs_fsapfsinfo_fs.at: generate_test_inputs.sh
	$(SHELL) $(srcdir)/generate_test_inputs.sh $(PACKAGE_NAME) fsapfsinfo_fs

test_library: \
	package.m4 \
	test_inputs_libfsapfs.at \
	test_library.at \
	test_macros.at

test_manpages: \
	package.m4 \
	test_manpages.at

test_python_module: \
	package.m4 \
	test_inputs_pyfsapfs.at \
	test_macros.at \
	test_python_module.at

test_tools: \
	package.m4 \
	test_inputs_fsapfsinfo.at \
	test_inputs_fsapfsinfo_bodyfile_fs.at \
	test_inputs_fsapfsinfo_fs.at \
	test_macros.at \
	test_tools.at

EXTRA_DIST = \
	$(check_SCRIPTS) \
	generate_test_inputs.sh \
	package.m4 \
	test_library.at \
	test_macros.at \
	test_manpages.at \
	test_python_module.at \
	test_tools.at

CLEANFILES = \
	$(check_AUTOTESTS) \
	*.exe \
	*.tmp \
	notify_stream.log \
	test_inputs_*.at

DISTCLEANFILES = \
	*.log \
	atconfig \
	Makefile \
	Makefile.in

