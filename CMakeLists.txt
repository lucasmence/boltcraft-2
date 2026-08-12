cmake_minimum_required(VERSION 3.5)

# Keep using the classic FindBoost module on modern CMake (CMP0167) and the
# old behaviour for other new policies, so older toolchains keep working.
if(POLICY CMP0167)
    cmake_policy(SET CMP0167 OLD)
endif()

project(boltcraft-2
    VERSION 2.44
    DESCRIPTION "Boltcraft II - action roguelike"
    LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Default to a Release build when no build type is given (e.g. single-config
# generators like "Unix Makefiles" on Linux or "Ninja" on Windows).
if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
endif()

# ---------------------------------------------------------------------------
# Dependencies
# ---------------------------------------------------------------------------

# On Windows, SFML can be provided in two ways (no MSYS2 needed for the first):
#   1. scripts/setup-windows-vs.bat: downloads the official prebuilt SFML
#      package - which already ships the runtime DLLs - into libs/SFML-2.6.1
#      and builds with Visual Studio 2022.
#   2. scripts/setup-windows.bat: builds SFML 2.5.1 from source into
#      libs/SFML-2.5.1-install (MSYS2/MinGW).
# Point SFML_DIR at whichever is present under libs/, so a plain
# `cmake -S . -B build` works without extra flags. Packages built for the
# other toolchain are skipped (MinGW-built SFML cannot link with MSVC and
# vice-versa), and a toolchain-specific package is preferred when found.
if(WIN32 AND NOT SFML_DIR)
    file(GLOB _boltcraft_sfml_candidates
        "${CMAKE_SOURCE_DIR}/libs/*/lib/cmake/SFML/SFMLConfig.cmake")
    set(_boltcraft_sfml_best "")
    foreach(_candidate IN LISTS _boltcraft_sfml_candidates)
        get_filename_component(_prefix "${_candidate}" DIRECTORY)
        get_filename_component(_prefix "${_prefix}" DIRECTORY)
        get_filename_component(_prefix "${_prefix}" DIRECTORY)
        get_filename_component(_prefix "${_prefix}" DIRECTORY)
        get_filename_component(_name "${_prefix}" NAME)
        string(TOLOWER "${_name}" _name_lower)

        set(_sfml_mingw_build FALSE)
        set(_sfml_vc_build FALSE)
        if(_name_lower MATCHES "sfml-2.5.1-install|mingw|gcc")
            set(_sfml_mingw_build TRUE)
        elseif(_name_lower MATCHES "vc[0-9]+|windows-vc")
            set(_sfml_vc_build TRUE)
        endif()
        if(MSVC AND _sfml_mingw_build)
            continue()
        endif()
        if(MINGW AND _sfml_vc_build)
            continue()
        endif()
        # Prefer a toolchain-specific package over a generic one, otherwise
        # keep the first match.
        if(NOT _boltcraft_sfml_best OR (MSVC AND _sfml_vc_build) OR (MINGW AND _sfml_mingw_build))
            set(_boltcraft_sfml_best "${_candidate}")
        endif()
    endforeach()

    if(_boltcraft_sfml_best)
        get_filename_component(_prefix "${_boltcraft_sfml_best}" DIRECTORY)
        get_filename_component(_prefix "${_prefix}" DIRECTORY)
        get_filename_component(_prefix "${_prefix}" DIRECTORY)
        get_filename_component(_prefix "${_prefix}" DIRECTORY)
        set(SFML_DIR "${_prefix}/lib/cmake/SFML"
            CACHE PATH "SFML package found under libs/" FORCE)
    endif()

    unset(_boltcraft_sfml_candidates)
    unset(_boltcraft_sfml_best)
    unset(_candidate)
    unset(_prefix)
    unset(_name)
    unset(_name_lower)
    unset(_sfml_mingw_build)
    unset(_sfml_vc_build)
endif()

# SFML 2 (graphics, window, audio, network, system).
# Prefer the official CMake package (SFMLConfig.cmake); on Linux fall back to
# pkg-config (common for distro packages and custom SFML installs).
# Note: pkg_check_modules must use its own prefix, otherwise it would also set
# SFML_FOUND and wrongly select the official-package code paths below.
find_package(SFML 2.5 COMPONENTS graphics window audio network system QUIET)
if(NOT SFML_FOUND)
    if(WIN32)
        message(FATAL_ERROR "SFML 2.5+ was not found.\n"
            "On Windows, either:\n"
            "  - run scripts\\setup-windows-vs.bat to download the official prebuilt SFML\n"
            "    package (which includes the runtime DLLs) and build with Visual Studio 2022, or\n"
            "  - run scripts\\setup-windows.bat (MSYS2/MinGW) to build SFML from source.\n"
            "Alternatively point SFML_DIR at your SFML install (PREFIX/lib/cmake/SFML).")
    else()
        find_package(PkgConfig REQUIRED)
        pkg_check_modules(SFML_PKGCONFIG REQUIRED IMPORTED_TARGET
            sfml-graphics sfml-window sfml-audio sfml-network sfml-system)
    endif()
endif()

# The project targets the SFML 2.x API (plain targets such as sfml-graphics).
# SFML 3 changed the target names and broke compatibility, so reject it early.
if(SFML_FOUND AND SFML_VERSION VERSION_GREATER_EQUAL "3")
    message(FATAL_ERROR "Boltcraft II requires SFML 2.x, but SFML ${SFML_VERSION} was found.")
endif()

# Boost (boost::lexical_cast, boost::algorithm, boost::geometry and
# boost::filesystem are used across the engine).
find_package(Boost 1.65 REQUIRED COMPONENTS filesystem)

# Threads (SFML + Boost on some platforms).
find_package(Threads REQUIRED)

# ---------------------------------------------------------------------------
# Sources
# ---------------------------------------------------------------------------

file(GLOB_RECURSE BOLTCRAFT_SOURCES CONFIGURE_DEPENDS "${CMAKE_SOURCE_DIR}/source/*.cpp")

# In-source builds (cmake -S . -B .) put the executable directly in the project
# root. The game resolves data/, resources/ and saves/ relative to the current
# working directory, so having the .exe in the root means it finds them even
# when double-clicked in Explorer.
if(CMAKE_SOURCE_DIR STREQUAL CMAKE_BINARY_DIR)
    # The Visual Studio generator appends a per-configuration subfolder (\Release,
    # \Debug, ...) to the output directory unless the value contains a generator
    # expression, so append an empty $<0:> to keep the exe in the root itself.
    set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_SOURCE_DIR}/$<0:>")
endif()

add_executable(boltcraft-2 ${BOLTCRAFT_SOURCES})

target_include_directories(boltcraft-2 PRIVATE
    "${CMAKE_SOURCE_DIR}/source"
    "${CMAKE_SOURCE_DIR}/source/engine/external"
    "${CMAKE_SOURCE_DIR}/source/engine/external/Candle/include"
)

target_link_libraries(boltcraft-2 PRIVATE
    Boost::filesystem
    Threads::Threads
)

if(SFML_FOUND)
    # Official SFML CMake package: plain targets (sfml-graphics, ...).
    target_link_libraries(boltcraft-2 PRIVATE
        sfml-graphics sfml-window sfml-audio sfml-network sfml-system)
else()
    # pkg-config fallback (Linux distro packages, custom installs).
    target_link_libraries(boltcraft-2 PRIVATE PkgConfig::SFML_PKGCONFIG)
endif()

# ---------------------------------------------------------------------------
# Platform tweaks
# ---------------------------------------------------------------------------

if(WIN32)
    # WinSock (SFML network), multimedia and OpenGL system libraries.
    target_link_libraries(boltcraft-2 PRIVATE ws2_32 winmm opengl32 gdi32)

    if(SFML_FOUND AND SFML_DIR)
        # Derive the SFML prefix (<prefix>/lib/cmake/SFML -> <prefix>) so the
        # runtime DLLs in <prefix>/bin and sfml-main in <prefix>/lib can be
        # located (works for prebuilt packages and source builds alike).
        get_filename_component(_sfml_cmake_dir "${SFML_DIR}" DIRECTORY)
        get_filename_component(_sfml_prefix "${_sfml_cmake_dir}" DIRECTORY)
        get_filename_component(_sfml_prefix "${_sfml_prefix}" DIRECTORY)

        find_library(SFML_MAIN_LIBRARY NAMES sfml-main
            PATHS "${_sfml_prefix}/lib" NO_DEFAULT_PATH)
        if(SFML_MAIN_LIBRARY)
            # GUI application without a console window: SFML's sfml-main
            # library provides the WinMain entry point that calls our
            # portable main().
            if(MSVC)
                set_target_properties(boltcraft-2 PROPERTIES WIN32_EXECUTABLE TRUE)
            elseif(MINGW)
                target_link_options(boltcraft-2 PRIVATE -mwindows)
            endif()
            target_link_libraries(boltcraft-2 PRIVATE "${SFML_MAIN_LIBRARY}")
        else()
            message(WARNING "sfml-main was not found under ${_sfml_prefix}/lib - "
                "the game will be built as a console application.")
        endif()

        # Copy the runtime DLLs next to the executable so the game runs
        # straight from the build folder: SFML modules + OpenAL (shipped in
        # the prebuilt package's bin/) and, for MinGW, the runtime DLLs found
        # next to the compiler.
        foreach(SFML_MODULE graphics window audio network system)
            foreach(_sfml_dll
                    "${_sfml_prefix}/bin/sfml-${SFML_MODULE}-2.dll"
                    "${_sfml_prefix}/bin/sfml-${SFML_MODULE}.dll")
                if(EXISTS "${_sfml_dll}")
                    add_custom_command(TARGET boltcraft-2 POST_BUILD
                        COMMAND ${CMAKE_COMMAND} -E copy_if_different
                            "${_sfml_dll}" "$<TARGET_FILE_DIR:boltcraft-2>")
                    break()
                endif()
            endforeach()
        endforeach()

        foreach(_sfml_extra openal32.dll)
            if(EXISTS "${_sfml_prefix}/bin/${_sfml_extra}")
                add_custom_command(TARGET boltcraft-2 POST_BUILD
                    COMMAND ${CMAKE_COMMAND} -E copy_if_different
                        "${_sfml_prefix}/bin/${_sfml_extra}" "$<TARGET_FILE_DIR:boltcraft-2>")
            endif()
        endforeach()

        if(MINGW)
            get_filename_component(_mingw_bin "${CMAKE_CXX_COMPILER}" DIRECTORY)
            foreach(_runtime_dll
                    libstdc++-6.dll
                    libgcc_s_seh-1.dll libgcc_s_dw2-1.dll libgcc_s_sjlj-1.dll
                    libwinpthread-1.dll)
                if(EXISTS "${_mingw_bin}/${_runtime_dll}")
                    add_custom_command(TARGET boltcraft-2 POST_BUILD
                        COMMAND ${CMAKE_COMMAND} -E copy_if_different
                            "${_mingw_bin}/${_runtime_dll}" "$<TARGET_FILE_DIR:boltcraft-2>")
                endif()
            endforeach()
        endif()
    endif()
endif()

message(STATUS "Boltcraft II: run the executable from the project root so the data/ and resources/ folders are found.")
