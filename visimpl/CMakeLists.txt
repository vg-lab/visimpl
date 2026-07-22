# Define headers
set(VISIMPL_HEADERS
  OpenGLWidget.h
  MainWindow.h

  VisualGroup.h
  DomainManager.h
  SaveScreenshotDialog.h

  SelectionManagerWidget.h
  SubsetImporter.h

  GlewInitializer.h

  particlelab/ParticleLabShaders.h
  particlelab/NeuronParticle.h
  particlelab/StaticGradientModel.h

  render/Plane.h
)

# Define source files
set(VISIMPL_SOURCES
  visimpl.ui
  SaveScreenshotDialog.ui
  resources.qrc

  visimpl.cpp
  MainWindow.cpp
  OpenGLWidget.cpp
  SaveScreenshotDialog.cpp

  VisualGroup.cpp
  DomainManager.cpp

  SelectionManagerWidget.cpp
  SubsetImporter.cpp

  GlewInitializer.cpp

  particlelab/NeuronParticle.cpp
  particlelab/StaticGradientModel.cpp

  render/Plane.cpp
)

# # Create the includes strings
# set(HEADER_INCLUDES "")
# foreach(header ${VISIMPL_PUBLIC_HEADERS})
#   string(APPEND HEADER_INCLUDES "#include <${PROJECT_NAME_LOWER}/${header}>\n")
# endforeach()

# # Generate the unified header
# configure_file(
#   "${PROJECT_SOURCE_DIR}/cmake/unified_header.h.in"
#   "${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME_LOWER}.h"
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
    message(STATUS "Last ${PROJECT_NAME} Git commit: ${GIT_COMMIT_HASH}")
  endif()
endif()

# Generate the version header
configure_file (
  "${PROJECT_SOURCE_DIR}/cmake/version.h.in"
  "${PROJECT_BINARY_DIR}/${PROJECT_NAME_LOWER}/version.h"
)

# Enable Qt generators
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)

# Create the target
add_executable(${PROJECT_NAME})

# set_target_properties(${PROJECT_NAME} PROPERTIES
#   VERSION ${PROJECT_VERSION}
#   SOVERSION ${PROJECT_VERSION_MAJOR}
# )

# Add sources to the target
target_sources(${PROJECT_NAME}
  PRIVATE
    ${VISIMPL_SOURCES}
  PRIVATE
    FILE_SET public_headers
      TYPE HEADERS
      BASE_DIRS
        ${PROJECT_SOURCE_DIR}
      FILES
        ${VISIMPL_HEADERS}
)

# Add generated sources to the target
target_sources(${PROJECT_NAME}
  PRIVATE
    FILE_SET public_headers_generated
      TYPE HEADERS
      BASE_DIRS
        ${PROJECT_BINARY_DIR}
      FILES
        # Generated headers
        # ${PROJECT_BINARY_DIR}/${PROJECT_NAME_LOWER}/${PROJECT_NAME_LOWER}.h
        # ${PROJECT_BINARY_DIR}/${PROJECT_NAME_LOWER}/${PROJECT_NAME_LOWER}_export.h
        ${PROJECT_BINARY_DIR}/${PROJECT_NAME_LOWER}/version.h
)

# Add compile definitions 
target_compile_definitions(${PROJECT_NAME}
  PUBLIC
  PRIVATE
    DEFAULT_CONTEXT_OPENGL_MAJOR=${DEFAULT_CONTEXT_OPENGL_MAJOR}
    DEFAULT_CONTEXT_OPENGL_MINOR=${DEFAULT_CONTEXT_OPENGL_MINOR}
    $<$<STREQUAL:${CMAKE_BUILD_TYPE},Debug>:DEBUG>
    $<$<BOOL:${VISIMPL_USE_SIMIL}>:VISIMPL_USE_SIMIL>
    $<$<BOOL:${SIMIL_USE_BRION}>:SIMIL_USE_BRION>
)

# Link libraries
target_link_libraries(${PROJECT_NAME}
  PUBLIC
  PRIVATE
    Qt5::Core
    Qt5::Widgets
    Qt5::OpenGL
    Threads::Threads
    # glm::glm
    ReTo::ReTo
    plab::plab
    SimIL::SimIL
    scoop::scoop
    acuterecorder::acuterecorder
    visimpl::sumrice
    GLEW::GLEW
)

# Define installation directory variables
include(GNUInstallDirs)

# Create an export
install(TARGETS ${PROJECT_NAME}
  LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
  ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
  RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)