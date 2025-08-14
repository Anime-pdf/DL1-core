set_extra_dirs_lib(MINHOOK minhook)
find_library(MINHOOK_LIBRARY
        NAMES MinHook
        HINTS ${HINTS_MINHOOK_LIBDIR}
)

set_extra_dirs_include(MINHOOK minhook)
find_path(MINHOOK_INCLUDEDIR
        NAMES MinHook.h
        HINTS ${HINTS_MINHOOK_INCLUDEDIR}
)

include(FindPackageHandleStandardArgs)
find_package_handle_standard_args(MINHOOK DEFAULT_MSG MINHOOK_LIBRARY MINHOOK_INCLUDEDIR)

mark_as_advanced(MINHOOK_LIBRARY MINHOOK_INCLUDEDIR)

if(MINHOOK_FOUND)
    set(MINHOOK_LIBRARIES ${MINHOOK_LIBRARY})
    set(MINHOOK_INCLUDE_DIRS ${MINHOOK_INCLUDEDIR})
    set(MINHOOK_COPY_FILES)
    is_bundled(MINHOOK_BUNDLED "${MINHOOK_LIBRARY}")

    if(WIN32)
        list(APPEND MINHOOK_COPY_FILES
                "${EXTRA_MINHOOK_LIBDIR}/MinHook.dll"
        )
    endif()
endif()
