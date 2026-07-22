# ParticleLab tests
add_project_test(
  TARGET_NAME test_plab_cluster
  SOURCES
    cluster.cpp
  LINK_LIBRARIES
    visimpl::VisimplTesting
    plab::plab
)