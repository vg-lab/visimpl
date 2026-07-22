# scoop tests
add_project_test(
  TARGET_NAME test_scoop_color
  SOURCES
    color.cpp
  LINK_LIBRARIES
    visimpl::VisimplTesting
    scoop::scoop
)

add_project_test(
  TARGET_NAME test_scoop_color_palette
  SOURCES
    color_palette.cpp
  LINK_LIBRARIES
    scoop::scoop
)