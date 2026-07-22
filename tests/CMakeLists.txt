if(VISIMPL_WITH_TESTS)

  # Function to add a test
  function(add_project_test)
    set(options)
    set(oneValueArgs TARGET_NAME)
    set(multiValueArgs SOURCES LINK_LIBRARIES)
    cmake_parse_arguments(PARSE_ARGV 0 ARG "${options}" "${oneValueArgs}" "${multiValueArgs}")

    if(NOT ARG_TARGET_NAME OR NOT ARG_SOURCES)
      message(FATAL_ERROR "TARGET_NAME and SOURCES are required arguments")
    endif()

    add_executable(${ARG_TARGET_NAME} ${ARG_SOURCES})
    # target_include_directories(${ARG_TARGET_NAME}
    #   PRIVATE
    #     ${CMAKE_CURRENT_SOURCE_DIR}
    #     ${CMAKE_CURRENT_BINARY_DIR}
    #     # ${PROJECT_SOURCE_DIR}/tests
    # )
    target_link_libraries(${ARG_TARGET_NAME} PRIVATE Boost::unit_test_framework ${ARG_LINK_LIBRARIES})
    add_test(NAME ${ARG_TARGET_NAME} COMMAND ${ARG_TARGET_NAME})

    # Create all tests target
    if(NOT TARGET ${PROJECT_NAME}_all_tests)
      add_custom_target(${PROJECT_NAME}_all_tests)
    endif()

    # Add test to global tests target
    add_dependencies(${PROJECT_NAME}_all_tests ${ARG_TARGET_NAME})
  endfunction()

  # Dependencies
  find_package(FreeGLUT REQUIRED)

  # Create the visimpl test target
  add_library(VisimplTesting)
  add_library(${PROJECT_NAME}::VisimplTesting ALIAS VisimplTesting)

  # Add sources to the visimpl test target
  target_sources(VisimplTesting
    PRIVATE
      visimpl_test_utils.cpp
    PUBLIC
      FILE_SET public_headers
      TYPE HEADERS
      # BASE_DIRS
      #   ${CMAKE_CURRENT_SOURCE_DIR}
      FILES
        visimpl_test_utils.h
  )

  # # Include visimpl sources
  # target_include_directories(VisimplTesting
  #   INTERFACE
  #     $<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}>
  # )

  # Link libraries
  target_link_libraries(VisimplTesting
    PUBLIC
    PRIVATE
      GLEW::GLEW
      FreeGLUT::freeglut
  )

  add_subdirectory(plab)
  add_subdirectory(ReTo)
  add_subdirectory(scoop)
  add_subdirectory(sumrice)
  add_subdirectory(visimpl)
  # add_subdirectory(SimIL)
  # add_subdirectory(stackviz)

endif()