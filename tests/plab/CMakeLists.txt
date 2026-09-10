# ParticleLab tests

if(UNIX AND NOT APPLE AND DEFINED ENV{DISPLAY} AND NOT "$ENV{DISPLAY}" STREQUAL "")
  add_project_test(
    TARGET_NAME test_plab_cluster
    SOURCES
      cluster.cpp
    LINK_LIBRARIES
      visimpl::VisimplTesting
      plab::plab
  )
else()
  message(WARNING "GLUT tests disabled: DISPLAY environment variable is not available")
endif()
