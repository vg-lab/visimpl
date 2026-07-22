# sumrice tests
add_project_test(
  TARGET_NAME test_sumrice_color_interpolator
  SOURCES
    color_interpolator.cpp
  LINK_LIBRARIES
    visimpl::sumrice
)