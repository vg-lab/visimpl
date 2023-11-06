# # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # #
#   ViSimpl
#   2015-2019 (c) ViSimpl / Universidad Rey Juan Carlos
#   sergio.galindo@urjc.es
#
# # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # #

set(PROJECT_VERSION_ABI ${${PROJECT_NAME}_VERSION_ABI})

add_definitions(-DVISIMPL_SKIP_GLEW_INCLUDE -DPLAB_SKIP_GLEW_INCLUDE)

set(Name Visimpl)
set(NAME VISIMPL)
set(namespace visimpl)
set(NAMESPACE VISIMPL)
set(INCLUDE_NAME visimpl)
configure_file(${CMAKE_SOURCE_DIR}/CMake/common/cpp/api.h
  ${PROJECT_BINARY_DIR}/include/visimpl/api.h @ONLY)
configure_file(${CMAKE_SOURCE_DIR}/CMake/common/cpp/version.h
  ${PROJECT_BINARY_DIR}/include/visimpl/version.h @ONLY)
configure_file(${CMAKE_SOURCE_DIR}/CMake/common/cpp/version.cpp
  ${PROJECT_BINARY_DIR}/src/visimpl/version.cpp @ONLY)

set(UIDIR ${PROJECT_SOURCE_DIR}/ui)
set(QRCDIR ${PROJECT_SOURCE_DIR}/qrc)

#set(CMAKE_AUTOMOC ON)
#set(CMAKE_AUTOUIC ON)

set(VISIMPL_SOURCES
  ${PROJECT_BINARY_DIR}/src/visimpl/version.cpp

  visimpl.cpp
  visimpl.ui
  resources.qrc
  MainWindow.cpp
  VisualGroup.cpp
  SelectionManagerWidget.cpp
  SubsetImporter.cpp
  GlewInitializer.cpp
  Dialogs.cpp
  ViSimplModel.cpp
  EventContainer.cpp
  ParticleSystem.cpp
  CameraPosition.cpp
  PlaneSystem.cpp

  particlelab/NeuronParticle.cpp
  particlelab/StaticGradientModel.cpp

  render/Plane.cpp


  neon/NeonUtils.cpp
  neon/NeonModel.cpp
  neon/ParticleDomainManager.cpp
  neon/component/GlobalUpdaterComponent.cpp
  neon/component/ParticleClusterComponent.cpp
  neon/component/PlayerComponent.cpp
  neon/component/CameraControllerComponent.cpp
  neon/component/PerformanceComponent.cpp
  neon/component/EventContainerComponent.cpp
  neon/component/PlaneSystemComponent.cpp
  neon/component/PlanesControllerComponent.cpp
)

set(VISIMPL_HEADERS
  ${PROJECT_BINARY_DIR}/include/visimpl/version.h
  MainWindow.h
  VisualGroup.h
  SelectionManagerWidget.h
  SubsetImporter.h
  GlewInitializer.h
  Dialogs.h
  ViSimplModel.h
  EventContainer.h
  ParticleSystem.h
  CameraPosition.h
  PlaneSystem.h

  particlelab/ParticleLabShaders.h
  particlelab/NeuronParticle.h
  particlelab/StaticGradientModel.h

  render/Plane.h


  neon/NeonUtils.h
  neon/NeonModel.h
  neon/ParticleDomainManager.h
  neon/component/GlobalUpdaterComponent.h
  neon/component/ParticleClusterComponent.h
  neon/component/PlayerComponent.h
  neon/component/CameraControllerComponent.h
  neon/component/PerformanceComponent.h
  neon/component/EventContainerComponent.h
  neon/component/PlaneSystemComponent.h
  neon/component/PlanesControllerComponent.h
)

include_directories(${CMAKE_CURRENT_BINARY_DIR})

file(GLOB_RECURSE SHADERS shaders/*)

cmrc_add_resource_library(
        visimpl_shaders
        NAMESPACE shaders
        WHENCE shaders
        ${SHADERS}
)

set(VISIMPL_LINK_LIBRARIES
  Qt5::Core
  Qt5::Widgets
  Qt5::OpenGL
  ReTo
  SimIL
  plab
  sumrice
  scoop
  acuterecorder
  rush
  neon
  visimpl_shaders
)

if(WIN32)
  if(MINGW)
  	set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -mwindows")
  endif(MINGW)
  configure_file("${PROJECT_SOURCE_DIR}/visimpl/visimplWinProps.rc.in" "${PROJECT_BINARY_DIR}/visimplWinProps.rc")
  set( VISIMPL_SOURCES ${VISIMPL_SOURCES} "${PROJECT_BINARY_DIR}/visimplWinProps.rc")
  add_definitions("-DVISIMPL_STATIC")
endif(WIN32)

if ( NOT DEFAULT_CONTEXT_OPENGL_MAJOR )
  set( DEFAULT_CONTEXT_OPENGL_MAJOR 4 )
endif( )
if ( NOT DEFAULT_CONTEXT_OPENGL_MINOR )
  set( DEFAULT_CONTEXT_OPENGL_MINOR 4 )
endif( )

add_definitions( "-DDEFAULT_CONTEXT_OPENGL_MAJOR=${DEFAULT_CONTEXT_OPENGL_MAJOR}" )
add_definitions( "-DDEFAULT_CONTEXT_OPENGL_MINOR=${DEFAULT_CONTEXT_OPENGL_MINOR}" )

if (ZEROEQ_FOUND)
  list(APPEND VISIMPL_LINK_LIBRARIES ZeroEQ ${CMAKE_THREAD_LIBS_INIT})
endif()

if (GMRVLEX_FOUND)
  list( APPEND VISIMPL_LINK_LIBRARIES gmrvlex )
endif()

if (LEXIS_FOUND)
  list( APPEND VISIMPL_LINK_LIBRARIES Lexis )
endif()

if (DEFLECT_FOUND)
  list(APPEND VISIMPL_LINK_LIBRARIES Deflect)
endif()

if (BRION_FOUND)
  list(APPEND VISIMPL_LINK_LIBRARIES Brion Brain)
endif()

if (APPLE)
  set(VISIMPL_ICON visimpl.icns)
endif()

if (UNIX AND NOT APPLE)
  set(VISIMPL_ICON visimpl.png )
endif()

common_application( visimpl GUI ${COMMON_APP_ARGS})
