cmake_minimum_required(VERSION 3.26)
project(SDLEngine VERSION 1.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
# compile_commands.json for editors (VS Code IntelliSense, clangd).
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
	set(CMAKE_BUILD_TYPE Debug CACHE STRING "Build type" FORCE)
endif()

# Game and SDL libraries side by side, so the executable finds the DLLs.
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

option(SDL_ENGINE_FETCH_SDL "Download and build SDL3 when it is not installed" ON)

# --- SDL3 ---------------------------------------------------------------------
# Uses an installed SDL3 if CMake finds one (e.g. -DCMAKE_PREFIX_PATH=C:/SDL3),
# otherwise downloads the sources and builds them with the project.

find_package(SDL3 3.2 CONFIG QUIET)
find_package(SDL3_image CONFIG QUIET)
find_package(SDL3_ttf CONFIG QUIET)
find_package(SDL3_mixer CONFIG QUIET)

if(SDL3_FOUND AND SDL3_image_FOUND AND SDL3_ttf_FOUND AND SDL3_mixer_FOUND)
	message(STATUS "Using installed SDL3 ${SDL3_VERSION} from ${SDL3_DIR}")
elseif(SDL_ENGINE_FETCH_SDL)
	message(STATUS "SDL3 not found: downloading and building it")
	include(FetchContent)

	if(MINGW)
		# Do not make the SDL DLLs depend on the MinGW runtime DLLs.
		string(APPEND CMAKE_SHARED_LINKER_FLAGS " -static-libgcc")
	endif()

	set(SDL_TESTS OFF CACHE BOOL "" FORCE)
	set(SDL_TEST_LIBRARY OFF CACHE BOOL "" FORCE)
	set(SDL_EXAMPLES OFF CACHE BOOL "" FORCE)

	# SDL_image: common formats through the built-in stb backend, no external libraries.
	set(SDLIMAGE_VENDORED OFF CACHE BOOL "" FORCE)
	set(SDLIMAGE_BACKEND_STB ON CACHE BOOL "" FORCE)
	set(SDLIMAGE_PNG_LIBPNG OFF CACHE BOOL "" FORCE)
	foreach(format AVIF JXL TIF WEBP)
		set(SDLIMAGE_${format} OFF CACHE BOOL "" FORCE)
	endforeach()
	set(SDLIMAGE_SAMPLES OFF CACHE BOOL "" FORCE)
	set(SDLIMAGE_TESTS OFF CACHE BOOL "" FORCE)

	# SDL_ttf: FreeType only (built from the bundled copy).
	set(SDLTTF_VENDORED ON CACHE BOOL "" FORCE)
	set(SDLTTF_HARFBUZZ OFF CACHE BOOL "" FORCE)
	set(SDLTTF_PLUTOSVG OFF CACHE BOOL "" FORCE)
	set(SDLTTF_SAMPLES OFF CACHE BOOL "" FORCE)

	# SDL_mixer: WAV, OGG, MP3 and FLAC are built in; skip formats needing external libraries.
	set(SDLMIXER_VENDORED OFF CACHE BOOL "" FORCE)
	foreach(format OPUS MOD GME WAVPACK MIDI_FLUIDSYNTH VORBIS_VORBISFILE VORBIS_TREMOR MP3_MPG123 FLAC_LIBFLAC)
		set(SDLMIXER_${format} OFF CACHE BOOL "" FORCE)
	endforeach()
	set(SDLMIXER_EXAMPLES OFF CACHE BOOL "" FORCE)
	set(SDLMIXER_TESTS OFF CACHE BOOL "" FORCE)

	FetchContent_Declare(SDL3
		GIT_REPOSITORY https://github.com/libsdl-org/SDL.git
		GIT_TAG release-3.4.22
		GIT_SHALLOW TRUE)
	FetchContent_Declare(SDL3_image
		GIT_REPOSITORY https://github.com/libsdl-org/SDL_image.git
		GIT_TAG release-3.4.10
		GIT_SHALLOW TRUE
		GIT_SUBMODULES "")
	FetchContent_Declare(SDL3_ttf
		GIT_REPOSITORY https://github.com/libsdl-org/SDL_ttf.git
		GIT_TAG release-3.2.2
		GIT_SHALLOW TRUE
		GIT_SUBMODULES external/freetype)
	FetchContent_Declare(SDL3_mixer
		GIT_REPOSITORY https://github.com/libsdl-org/SDL_mixer.git
		GIT_TAG release-3.2.6
		GIT_SHALLOW TRUE
		GIT_SUBMODULES "")
	FetchContent_MakeAvailable(SDL3 SDL3_image SDL3_ttf SDL3_mixer)
else()
	message(FATAL_ERROR "SDL3 not found. Set CMAKE_PREFIX_PATH to an SDL3 install "
	                    "or turn SDL_ENGINE_FETCH_SDL on.")
endif()

# --- Engine -------------------------------------------------------------------

file(GLOB ENGINE_SOURCES CONFIGURE_DEPENDS engine/*.cpp)
add_library(engine STATIC ${ENGINE_SOURCES})
target_link_libraries(engine PUBLIC
	SDL3::SDL3 SDL3_image::SDL3_image SDL3_ttf::SDL3_ttf SDL3_mixer::SDL3_mixer)
target_compile_options(engine PUBLIC
	$<$<CXX_COMPILER_ID:GNU,Clang>:-Wall>
	$<$<CXX_COMPILER_ID:MSVC>:/W3>)
# Bounds-checked standard containers in debug builds (aborts on a bad index).
target_compile_definitions(engine PUBLIC $<$<AND:$<CONFIG:Debug>,$<CXX_COMPILER_ID:GNU>>:_GLIBCXX_ASSERTIONS>)

# --- Game ---------------------------------------------------------------------

file(GLOB GAME_SOURCES CONFIGURE_DEPENDS game/*.cpp)
add_executable(hexsum ${GAME_SOURCES})
set_target_properties(hexsum PROPERTIES OUTPUT_NAME HexSum
	# Release: a window-only program on Windows (no console window next to
	# the game). Debug builds keep the console for SDL_Log output.
	WIN32_EXECUTABLE $<CONFIG:Release>)
target_link_libraries(hexsum PRIVATE engine)
if(MINGW)
	# Bundle the GCC runtime instead of shipping its DLLs.
	target_link_options(hexsum PRIVATE -static)
endif()

# Assets next to the executable (the engine loads them relative to it).
foreach(asset_dir font img music sounds)
	add_custom_command(TARGET hexsum POST_BUILD
		COMMAND ${CMAKE_COMMAND} -E copy_directory_if_different
			${CMAKE_SOURCE_DIR}/${asset_dir} $<TARGET_FILE_DIR:hexsum>/${asset_dir}
		VERBATIM)
endforeach()
if(WIN32)
	# SDL DLLs next to the executable.
	add_custom_command(TARGET hexsum POST_BUILD
		COMMAND ${CMAKE_COMMAND} -E copy_if_different
			$<TARGET_RUNTIME_DLLS:hexsum> $<TARGET_FILE_DIR:hexsum>
		COMMAND_EXPAND_LISTS)
endif()

add_custom_target(run
	COMMAND hexsum
	DEPENDS hexsum
	USES_TERMINAL)
