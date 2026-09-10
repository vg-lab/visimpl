# ViSimpl tests

# include_directories(
#         ${PROJECT_SOURCE_DIR}/visimpl/
# )

if(UNIX AND NOT APPLE AND DEFINED ENV{DISPLAY} AND NOT "$ENV{DISPLAY}" STREQUAL "")
  add_project_test(
    TARGET_NAME test_visimpl_domain_manager
    SOURCES
      domain_manager.cpp
      ${PROJECT_SOURCE_DIR}/visimpl/DomainManager.h
      ${PROJECT_SOURCE_DIR}/visimpl/DomainManager.cpp
      ${PROJECT_SOURCE_DIR}/visimpl/VisualGroup.h
      ${PROJECT_SOURCE_DIR}/visimpl/VisualGroup.cpp
      ${PROJECT_SOURCE_DIR}/visimpl/particlelab/StaticGradientModel.h
      ${PROJECT_SOURCE_DIR}/visimpl/particlelab/StaticGradientModel.cpp
      ${PROJECT_SOURCE_DIR}/visimpl/particlelab/NeuronParticle.h
      ${PROJECT_SOURCE_DIR}/visimpl/particlelab/NeuronParticle.cpp
    LINK_LIBRARIES
      visimpl::VisimplTesting
      visimpl::sumrice
      plab::plab

      Qt5::Core
      Qt5::Widgets
      Qt5::OpenGL
      Threads::Threads
      glm::glm
      ReTo::ReTo
  #     plab::plab
      SimIL::SimIL
      scoop::scoop
      acuterecorder::acuterecorder
  #     visimpl::sumrice
      GLEW::GLEW
  #     Boost::system
  #     Boost::filesystem
  )
else()
  message(WARNING "GLUT tests disabled: DISPLAY environment variable is not available")
endif()
