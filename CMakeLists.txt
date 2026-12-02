cmake_minimum_required(VERSION 3.24)
project(
  cruzr-y1
  VERSION 0.1.0
  LANGUAGES CXX)

include(GNUInstallDirs)
include(CMakePackageConfigHelpers)

option(CRUZRY1_INSTALL "Install the cruzr-y1 SDK" ${PROJECT_IS_TOP_LEVEL})

option(CRUZRY1_USE_INSTALLED_ROSA "Use an installed ROSA package" OFF)
if(NOT TARGET rosa::rosa AND CRUZRY1_USE_INSTALLED_ROSA)
  find_package(rosa CONFIG REQUIRED)
endif()
if(NOT TARGET rosa::rosa)
  if(CRUZRY1_INSTALL)
    set(ROSA_INSTALL ON)
  endif()
  include(FetchContent)
  FetchContent_Declare(
    rosa
    GIT_REPOSITORY "https://github.com/ubtech-industrial/rosa-cpp.git"
    GIT_TAG "7160b2a3bc9a9e74d7088acb456098ff20dc4b6c")
  FetchContent_MakeAvailable(rosa)
endif()

set(product_source "${CMAKE_CURRENT_SOURCE_DIR}")
file(GLOB_RECURSE product_headers CONFIGURE_DEPENDS
     "${product_source}/cruzry1/*.h" "${product_source}/cruzry1/*.hpp")
file(GLOB_RECURSE product_sources CONFIGURE_DEPENDS
     "${product_source}/cruzry1/*.cc" "${product_source}/cruzry1/*.cpp")
if(product_sources)
  add_library(cruzry1 ${product_sources})
  set(usage PUBLIC)
else()
  add_library(cruzry1 INTERFACE)
  set(usage INTERFACE)
endif()
add_library(cruzry1::cruzry1 ALIAS cruzry1)
target_compile_features(cruzry1 ${usage} cxx_std_17)
target_sources(
  cruzry1
  ${usage}
  FILE_SET
  HEADERS
  BASE_DIRS
  "${product_source}"
  FILES
  ${product_headers})
target_link_libraries(cruzry1 ${usage} rosa::rosa)

if(CRUZRY1_INSTALL)
  set(package_dir "${CMAKE_INSTALL_LIBDIR}/cmake/cruzry1")
  install(
    TARGETS cruzry1
    EXPORT cruzry1Targets
    FILE_SET HEADERS
    DESTINATION "${CMAKE_INSTALL_INCLUDEDIR}")
  install(
    EXPORT cruzry1Targets
    NAMESPACE cruzry1::
    DESTINATION "${package_dir}")
  configure_package_config_file(cmake/cruzry1Config.cmake.in cruzry1Config.cmake
                                INSTALL_DESTINATION "${package_dir}")
  write_basic_package_version_file(cruzry1ConfigVersion.cmake
                                   COMPATIBILITY SameMajorVersion)
  install(FILES "${CMAKE_CURRENT_BINARY_DIR}/cruzry1Config.cmake"
                "${CMAKE_CURRENT_BINARY_DIR}/cruzry1ConfigVersion.cmake"
          DESTINATION "${package_dir}")
endif()
