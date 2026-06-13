cmake_minimum_required(VERSION 3.5)

project (BUILD)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
add_compile_definitions(_HAS_STD_BYTE=0)

if(MSVC)
  string(REPLACE "/MDd" "/MTd" CMAKE_CXX_FLAGS_DEBUG "${CMAKE_CXX_FLAGS_DEBUG}")
  string(REPLACE "/MD" "/MT" CMAKE_CXX_FLAGS_RELEASE "${CMAKE_CXX_FLAGS_RELEASE}")
  string(REPLACE "/MDd" "/MTd" CMAKE_C_FLAGS_DEBUG "${CMAKE_C_FLAGS_DEBUG}")
  string(REPLACE "/MD" "/MT" CMAKE_C_FLAGS_RELEASE "${CMAKE_C_FLAGS_RELEASE}")
endif()

IF(CMAKE_CL_64)
     SET(CMAKE_MSVC_ARCH amd64)
   ELSE(CMAKE_CL_64)
     SET(CMAKE_MSVC_ARCH x86)
ENDIF(CMAKE_CL_64)


IF (WIN32)
ADD_DEFINITIONS ( -D_CRT_SECURE_NO_WARNINGS )
ADD_DEFINITIONS ( -DWIN32 )
ADD_DEFINITIONS ( "-DEXPORT=__declspec(dllexport)" )
ELSE (WIN32)
ADD_DEFINITIONS ( -DLINUX )
ADD_DEFINITIONS ( "-DEXPORT=" )
ENDIF (WIN32)

IF (WIN32)
SET ( DIRECTX9 "C:/devtools/DirectX_Jun10" )
SET ( MSDEV_LIB kernel32 user32 gdi32 winspool comdlg32 winmm advapi32 shell32 ole32 oleaut32 uuid odbc32 odbccp32 )
SET ( ROOT_DIR "C:/Users/Waqqas/dev/roadfighter" )
SET ( RESOURCES_DIR "${ROOT_DIR}/resources" )
SET ( PREBUILD_DIR "${ROOT_DIR}/prebuild" )
set( EXECUTABLE_OUTPUT_PATH ${PROJECT_BINARY_DIR}/bin )
set( LIBRARY_OUTPUT_PATH ${PROJECT_BINARY_DIR}/bin )
set(CMAKE_INSTALL_PREFIX ${PROJECT_BINARY_DIR}/bin )
ENDIF (WIN32)

INCLUDE("modules.cmake")

ADD_SUBDIRECTORY ( src )
#ADD_SUBDIRECTORY ( unittest/cppunittest )

MESSAGE( "Copying images, maps and sounds" )
configure_files ( "${RESOURCES_DIR}/maps" "${CMAKE_INSTALL_PREFIX}/Debug/maps")
configure_files ( "${RESOURCES_DIR}/images" "${CMAKE_INSTALL_PREFIX}/Debug/images")
configure_files ( "${RESOURCES_DIR}/sounds" "${CMAKE_INSTALL_PREFIX}/Debug/sounds")

configure_files ( "${RESOURCES_DIR}/maps" "${CMAKE_INSTALL_PREFIX}/Release/maps")
configure_files ( "${RESOURCES_DIR}/images" "${CMAKE_INSTALL_PREFIX}/Release/images")
configure_files ( "${RESOURCES_DIR}/sounds" "${CMAKE_INSTALL_PREFIX}/Release/sounds")

MESSAGE( "Copying libogg.dll" )
configure_files ( "${PREBUILD_DIR}/ogg/1.2.1/lib/Release" "${CMAKE_INSTALL_PREFIX}/Debug")
configure_files ( "${PREBUILD_DIR}/ogg/1.2.1/lib/Release" "${CMAKE_INSTALL_PREFIX}/Release")

MESSAGE( "Copying libvorbis.dll and libvorbisfile.dll" )
configure_files ( "${PREBUILD_DIR}/vorbis/1.3.2/lib/Release" "${CMAKE_INSTALL_PREFIX}/Debug")
configure_files ( "${PREBUILD_DIR}/vorbis/1.3.2/lib/Release" "${CMAKE_INSTALL_PREFIX}/Release")

MESSAGE( "Copying resources done" )

IF(MSVC90)
	FIND_PROGRAM(OGG_REDIST NAMES "ogg/1.2.1/lib/Release/libogg.dll" PATHS "${PREBUILD_DIR}")
    GET_FILENAME_COMPONENT(oggredist_name "${OGG_REDIST}" NAME)
    INSTALL(PROGRAMS ${OGG_REDIST} COMPONENT Runtime DESTINATION .)
	MESSAGE( "ogg redist copied" )
ENDIF(MSVC90)

IF(MSVC90)
	FIND_PROGRAM(VORBIS_REDIST NAMES "vorbis/1.3.2/lib/Release/libvorbis.dll" PATHS "${PREBUILD_DIR}")
    GET_FILENAME_COMPONENT(vorbisredist_name "${VORBIS_REDIST}" NAME)
    INSTALL(PROGRAMS ${VORBIS_REDIST} COMPONENT Runtime DESTINATION .)
	MESSAGE( "vorbis redist copied" )
ENDIF(MSVC90)

IF(MSVC90)
	FIND_PROGRAM(VORBISFILE_REDIST NAMES "vorbis/1.3.2/lib/Release/libvorbisfile.dll" PATHS "${PREBUILD_DIR}")
    GET_FILENAME_COMPONENT(vorbisfileredist_name "${VORBISFILE_REDIST}" NAME)
    INSTALL(PROGRAMS ${VORBISFILE_REDIST} COMPONENT Runtime DESTINATION .)
	MESSAGE( "vorbisfile redist copied" )
ENDIF(MSVC90)	

INCLUDE(CPack)