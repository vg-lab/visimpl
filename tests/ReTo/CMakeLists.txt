# ReTo tests
configure_file(
  reto_test_data.in
  ${CMAKE_CURRENT_BINARY_DIR}/reto_test_data.h
)

include_directories(${CMAKE_CURRENT_BINARY_DIR})

add_project_test(
  TARGET_NAME test_reto_camera
  SOURCES
    camera.cpp
  LINK_LIBRARIES
    ReTo::ReTo
)

add_project_test(
  TARGET_NAME test_reto_model
  SOURCES
    model.cpp
  LINK_LIBRARIES
    visimpl::VisimplTesting
    ReTo::ReTo
)

add_project_test(
  TARGET_NAME test_reto_spline
  SOURCES
    spline.cpp
  LINK_LIBRARIES
    ReTo::ReTo
    GLEW::GLEW
    FreeGLUT::freeglut
)

if(UNIX AND NOT APPLE AND DEFINED ENV{DISPLAY} AND NOT "$ENV{DISPLAY}" STREQUAL "")
  add_project_test(
    TARGET_NAME test_reto_shader_program
    SOURCES
      shader_program.cpp
    LINK_LIBRARIES
      visimpl::VisimplTesting
      ReTo::ReTo
  )
else()
  message(WARNING "GLUT tests disabled: DISPLAY environment variable is not available")
endif()
