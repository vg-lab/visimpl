# Set the target name
set(CURRENT_TARGET_NAME stackviz)
string(TOLOWER ${CURRENT_TARGET_NAME} CURRENT_TARGET_NAME_LOWER)
string(TOUPPER ${CURRENT_TARGET_NAME} CURRENT_TARGET_NAME_UPPER)

# Define headers
set(STACKVIZ_HEADERS
  MainWindow.h
  log.h
)

# Define source files
set(STACKVIZ_SOURCES
  stackviz.ui
  resources.qrc
  stackviz.cpp
  MainWindow.cpp
)


# # Create the includes strings
# set(HEADER_INCLUDES "")
# foreach(header ${STACKVIZ_PUBLIC_HEADERS})
#   string(APPEND HEADER_INCLUDES "#include <${CURRENT_TARGET_NAME_LOWER}/${header}>\n")
# endforeach()

# # Generate the unified header
# configure_file(
#   "${PROJECT_SOURCE_DIR}/cmake/unified_header-component.h.in"
#   "${CMAKE_CURRENT_BINARY_DIR}/${CURRENT_TARGET_NAME_LOWER}.h"
# )

# Get the current Git commit for the version header
find_package(Git)
if(Git_FOUND)
  execute_process(
    COMMAND ${GIT_EXECUTABLE} --no-pager log -n 1 HEAD "--pretty=format:%h"
    OUTPUT_VARIABLE GIT_COMMIT_HASH
    RESULT_VARIABLE git_result
    ERROR_QUIET
    OUTPUT_STRIP_TRAILING_WHITESPACE
  )
  if(git_result EQUAL 0)
    message(STATUS "Last ${PROJECT_NAME}::${CURRENT_TARGET_NAME} Git commit: ${GIT_COMMIT_HASH}")
  endif()
endif()

# Generate the version header
configure_file (
  "${PROJECT_SOURCE_DIR}/cmake/version-component.h.in"
  "${PROJECT_BINARY_DIR}/${CURRENT_TARGET_NAME_LOWER}/version.h"
)

# Enable Qt generators
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)

# Create the target
add_executable(${CURRENT_TARGET_NAME})

# set_target_properties(${CURRENT_TARGET_NAME} PROPERTIES
#   VERSION ${PROJECT_VERSION}
#   SOVERSION ${PROJECT_VERSION_MAJOR}
# )

# Add sources to the target
target_sources(${CURRENT_TARGET_NAME}
  PRIVATE
    ${STACKVIZ_SOURCES}
  PRIVATE
    FILE_SET public_headers
      TYPE HEADERS
      BASE_DIRS
        ${PROJECT_SOURCE_DIR}
      FILES
        ${STACKVIZ_HEADERS}
)

# Add generated sources to the target
target_sources(${CURRENT_TARGET_NAME}
  PRIVATE
    FILE_SET public_headers_generated
      TYPE HEADERS
      BASE_DIRS
        ${PROJECT_BINARY_DIR}
      FILES
        # Generated headers
        # ${PROJECT_BINARY_DIR}/${CURRENT_TARGET_NAME_LOWER}/${CURRENT_TARGET_NAME_LOWER}.h
        # ${PROJECT_BINARY_DIR}/${CURRENT_TARGET_NAME_LOWER}/${CURRENT_TARGET_NAME_LOWER}_export.h
        ${PROJECT_BINARY_DIR}/${CURRENT_TARGET_NAME_LOWER}/version.h
)

# Add compile definitions 
target_compile_definitions(${CURRENT_TARGET_NAME}
  PUBLIC
  PRIVATE
    DEFAULT_CONTEXT_OPENGL_MAJOR=${DEFAULT_CONTEXT_OPENGL_MAJOR}
    DEFAULT_CONTEXT_OPENGL_MINOR=${DEFAULT_CONTEXT_OPENGL_MINOR}
    $<$<STREQUAL:${CMAKE_BUILD_TYPE},Debug>:DEBUG>
    $<$<BOOL:${VISIMPL_USE_SIMIL}>:VISIMPL_USE_SIMIL>
)

# Link libraries
target_link_libraries(${CURRENT_TARGET_NAME}
  PUBLIC
  PRIVATE
    Qt5::Core
    Qt5::Widgets
    Qt5::OpenGL
    Threads::Threads
    scoop::scoop
    acuterecorder::acuterecorder
    visimpl::sumrice
)

# Define installation directory variables
include(GNUInstallDirs)

# Create an export
install(TARGETS ${CURRENT_TARGET_NAME}
  LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
  ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
  RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)