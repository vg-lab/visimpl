cmake_minimum_required(VERSION 3.25)

project(visimpl
  VERSION 1.8.14
  LANGUAGES CXX
  DESCRIPTION "ViSimpl"
)
string(TOLOWER ${PROJECT_NAME} PROJECT_NAME_LOWER)
string(TOUPPER ${PROJECT_NAME} PROJECT_NAME_UPPER)

# Prevent in-source builds
if(CMAKE_CURRENT_SOURCE_DIR STREQUAL CMAKE_BINARY_DIR)
  message(FATAL_ERROR "In-source builds are not allowed. Please create a separate build directory.")
endif()

# Set default build type if not specified
if(NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE Debug CACHE STRING "" FORCE)
endif()

# Include custom modules
list(APPEND CMAKE_MODULE_PATH "${PROJECT_SOURCE_DIR}/cmake")

# Options
option(BUILD_SHARED_LIBS "Build using shared libraries" ON)
option(BUILD_DOCS "Build documentation" ON)
# option(VISIMPL_WITH_EXAMPLES "Build examples" ON)
option(VISIMPL_WITH_TESTS "Build tests" ON)
option(VISIMPL_WITH_IMPORTERS "Build importers" ON)
option(VISIMPL_OPTIONALS_AS_REQUIRED "Force optional dependencies as required" OFF)

option(VISIMPL_USE_SIMIL "" ON)
option(VISIMPL_USE_OPENMP "" ON)

# Dependencies
find_package(Boost CONFIG COMPONENTS bind unit_test_framework)
find_package(Qt5 REQUIRED CONFIG COMPONENTS Core Gui Widgets OpenGL)
find_package(GLEW REQUIRED)
find_package(OpenGL REQUIRED)
find_package(Eigen3 REQUIRED NO_MODULE)
find_package(glm REQUIRED)
find_package(Threads REQUIRED)
# find_package(scoop REQUIRED)
# find_package(acuterecorder REQUIRED)

find_package(HDF5 COMPONENTS C CXX)
find_package(OpenMP)

# find_package(Lexis ${VISIMPL_OPTS_FIND_ARGS})
# find_package(ZeroEQ ${VISIMPL_OPTS_FIND_ARGS})
# find_package(gmrvlex ${VISIMPL_OPTS_FIND_ARGS})

include(FetchContent)

# FetchContent_Declare(
#     glm
#     GIT_REPOSITORY https://github.com/g-truc/glm.git
#     GIT_TAG 1.0.1
#     GIT_SHALLOW ON
#     GIT_SUBMODULES_RECURSE OFF
# )
# FetchContent_MakeAvailable(glm)

FetchContent_Declare(
    ReTo
    GIT_REPOSITORY https://github.com/vg-lab/ReTo.git
    GIT_SHALLOW ON
    FIND_PACKAGE_ARGS
)
FetchContent_MakeAvailable(ReTo)

FetchContent_Declare(
    plab
    GIT_REPOSITORY https://github.com/vg-lab/particlelab.git
    GIT_SHALLOW ON
    FIND_PACKAGE_ARGS
)
FetchContent_MakeAvailable(plab)

FetchContent_Declare(
    scoop
    GIT_REPOSITORY https://github.com/vg-lab/scoop.git
    GIT_SHALLOW ON
    FIND_PACKAGE_ARGS
)
FetchContent_MakeAvailable(scoop)

FetchContent_Declare(
    AcuteRecorder
    GIT_REPOSITORY https://github.com/vg-lab/AcuteRecorder.git
    GIT_SHALLOW ON
    FIND_PACKAGE_ARGS
)
FetchContent_MakeAvailable(AcuteRecorder)

FetchContent_Declare(
    SimIL
    GIT_REPOSITORY https://github.com/vg-lab/SimIL.git
    GIT_SHALLOW ON
    FIND_PACKAGE_ARGS
)
FetchContent_MakeAvailable(SimIL)

# Optional dependencies
set(VISIMPL_OPTS_FIND_ARGS "")
if(VISIMPL_OPTIONALS_AS_REQUIRED)
  set(VISIMPL_OPTS_FIND_ARGS REQUIRED)
endif()

# find_package(Foo ${VISIMPL_OPTS_FIND_ARGS} QUIET)

# Definitions
# option(VISIMPL_USE_Foo "" ${Foo_FOUND})

# VISIMPL_USE_ZEROEQ
# VISIMPL_USE_GMRVLEX
# VISIMPL_USE_RETO
# VISIMPL_USE_SCOOP
# VISIMPL_USE_SIMIL
# VISIMPL_USE_PREFR
# VISIMPL_USE_OPENMP
# SIMIL_USE_BRION

# Enable Qt generators
# set(CMAKE_AUTORCC ON)
# set(CMAKE_AUTOMOC ON)
# set(CMAKE_AUTOUIC ON)

set(DEFAULT_CONTEXT_OPENGL_MAJOR 4)
set(DEFAULT_CONTEXT_OPENGL_MINOR 4)

# Add subdirectories
add_subdirectory(sumrice)
add_subdirectory(${PROJECT_NAME_LOWER})
add_subdirectory(stackviz)
add_subdirectory(importers)

# Don't build tests when others include
if(CMAKE_PROJECT_NAME STREQUAL PROJECT_NAME AND VISIMPL_WITH_TESTS)
  include(CTest)
  add_subdirectory(tests)
endif()

# Define installation directory variables
include(GNUInstallDirs)

# # Create an export
# install(TARGETS ${PROJECT_NAME}
#   EXPORT ${PROJECT_NAME}Targets
#   LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
#   ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
#   RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
#   # INCLUDES DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
#   # PUBLIC_HEADER DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/${PROJECT_NAME_LOWER}
#   # FILE_SET public_headers DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
#   # FILE_SET public_headers_generated DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
# )

# # Install the project targets file
# install(EXPORT ${PROJECT_NAME}Targets
#   FILE ${PROJECT_NAME_LOWER}-targets.cmake
#   NAMESPACE ${PROJECT_NAME}::
#   DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/${PROJECT_NAME_LOWER}
# )

# # Include the CMake module that provides helpers for creating package config files
# include(CMakePackageConfigHelpers)

# # Generate the project-specific cmake config file
# configure_package_config_file(${CMAKE_CURRENT_SOURCE_DIR}/cmake/project-config.cmake.in
#   "${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME_LOWER}-config.cmake"
#   INSTALL_DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/${PROJECT_NAME_LOWER}
# )

# # Generate the project-specific cmake config version file
# write_basic_package_version_file(
#   "${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME_LOWER}-config-version.cmake"
#   VERSION ${PROJECT_VERSION}
#   COMPATIBILITY SameMajorVersion
# )

# # Install the cmake config files
# install(FILES
#   "${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME_LOWER}-config.cmake"
#   "${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME_LOWER}-config-version.cmake"
#   DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/${PROJECT_NAME_LOWER}
# )

# # Install repo data
# install(FILES
#   "${CMAKE_CURRENT_SOURCE_DIR}/README.md"
#   "${CMAKE_CURRENT_SOURCE_DIR}/LICENSE.txt"
#   DESTINATION ${CMAKE_INSTALL_DATADIR}/${PROJECT_NAME_LOWER}
# )

# # Allow the configured project-config.cmake in the build directory to be used by
# # other projects, without needing it to be installed
# export(EXPORT ${PROJECT_NAME}Targets
#   NAMESPACE ${PROJECT_NAME}::
#   FILE ${PROJECT_NAME_LOWER}-targets.cmake
# )

# Generate documentation
find_package(Doxygen)
if(DOXYGEN_FOUND AND BUILD_DOCS)
  set(DOXYGEN_OUTPUT_DIR ${CMAKE_CURRENT_BINARY_DIR}/docs_doxygen)
  set(DOXYFILE_IN ${PROJECT_SOURCE_DIR}/cmake/Doxyfile.in)
  set(DOXYFILE_OUT ${CMAKE_CURRENT_BINARY_DIR}/Doxyfile)

  configure_file(${DOXYFILE_IN} ${DOXYFILE_OUT} @ONLY)

  doxygen_add_docs(
    ${PROJECT_NAME}_doxygen
    CONFIG_FILE ${DOXYFILE_OUT}
  )

  install(DIRECTORY
    ${DOXYGEN_OUTPUT_DIR}/html
    DESTINATION ${CMAKE_INSTALL_DOCDIR}
    COMPONENT ${PROJECT_NAME}_documentation
    OPTIONAL
  )
endif()

# Packaging
set(CPACK_PACKAGE_VERSION_MAJOR ${PROJECT_VERSION_MAJOR})
set(CPACK_PACKAGE_VERSION_MINOR ${PROJECT_VERSION_MINOR})
set(CPACK_PACKAGE_VERSION_PATCH ${PROJECT_VERSION_PATCH})
set(CPACK_RESOURCE_FILE_LICENSE "${CMAKE_CURRENT_SOURCE_DIR}/LICENSE.txt")
set(CPACK_RESOURCE_FILE_README "${CMAKE_CURRENT_SOURCE_DIR}/README.md")
set(CPACK_SOURCE_GENERATOR "TGZ")
set(CPACK_SOURCE_IGNORE_FILES
  /.git
  /.cache
  /build
  /.DS_Store
  /.idea
  /.vscode
)
include(CPack)
