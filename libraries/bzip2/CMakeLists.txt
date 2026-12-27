make_release_only()

if (MSVC)
	set( CMAKE_C_FLAGS "${CMAKE_C_FLAGS} /wd4244" )
endif()

add_definitions( -DBZ_NO_STDIO )
add_library( bz2 STATIC
    blocksort.c
    bzlib.c
    compress.c
    crctable.c
    decompress.c
    huffman.c
    randtable.c )
target_include_directories( bz2 INTERFACE "${CMAKE_CURRENT_SOURCE_DIR}" )
# find_package(BZip2) users (FreeType) link BZip2::BZip2; point it at this target
# so FindBZip2 does not create an imported target whose location is just "bz2".
add_library( BZip2::BZip2 ALIAS bz2 )
link_libraries("-static")
target_link_libraries( bz2 )
