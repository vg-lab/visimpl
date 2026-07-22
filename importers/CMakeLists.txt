if(VISIMPL_WITH_IMPORTERS)

  find_package(Qt5 REQUIRED COMPONENTS Core)
  find_package(HDF5 REQUIRED COMPONENTS C CXX)

  # Function to create and install an example application
  function(add_project_example)
    set(options)
    set(oneValueArgs TARGET_NAME)
    set(multiValueArgs SOURCES LINK_LIBRARIES)
    cmake_parse_arguments(PARSE_ARGV 0 ARG "${options}" "${oneValueArgs}" "${multiValueArgs}")

    if(NOT ARG_TARGET_NAME OR NOT ARG_SOURCES)
      message(FATAL_ERROR "TARGET_NAME and SOURCES are required arguments")
    endif()

    add_executable(${ARG_TARGET_NAME} ${ARG_SOURCES})
    target_link_libraries(${ARG_TARGET_NAME} PRIVATE ${ARG_LINK_LIBRARIES})

    # Get current parent scope value and create a local copy
    set(PROJECT_EXAMPLES_FILES_VAR "${${PROJECT_NAME}_EXAMPLES_FILES}")
    set(current_examples ${PROJECT_EXAMPLES_FILES_VAR})
    
    # Convert to CMake list and append new sources
    list(APPEND current_examples ${ARG_SOURCES})
    
    # Remove duplicates and update parent scope
    list(REMOVE_DUPLICATES current_examples)
    set(${PROJECT_NAME}_EXAMPLES_FILES "${current_examples}" PARENT_SCOPE)

    # Create all examples target
    if(NOT TARGET ${PROJECT_NAME}_all_examples)
      add_custom_target(${PROJECT_NAME}_all_examples)
    endif()

    # Add example to global examples target
    add_dependencies(${PROJECT_NAME}_all_examples ${ARG_TARGET_NAME})
  endfunction()

  add_project_example(
    TARGET_NAME gdf2csv
    SOURCES
      gdf2csv.cpp
    LINK_LIBRARIES
      Qt5::Core
  )

  add_project_example(
    TARGET_NAME hdf52csv
    SOURCES
      hdf52csv.cpp
    LINK_LIBRARIES
      HDF5::HDF5
  )


  add_project_example(
    TARGET_NAME hdf52hdf5
    SOURCES
      hdf52hdf5.cpp
    LINK_LIBRARIES
      HDF5::HDF5
  )

  add_project_example(
    TARGET_NAME txt2csv
    SOURCES
      txt2csv.cpp
    LINK_LIBRARIES
      Qt5::Core
  )

  # Define installation directory variables
  include(GNUInstallDirs)

  # Install examples source files
  install(FILES ${${PROJECT_NAME}_EXAMPLES_FILES}
    DESTINATION ${CMAKE_INSTALL_DATADIR}/${PROJECT_NAME_LOWER}/examples
    COMPONENT ${PROJECT_NAME}_examples
  )

endif()