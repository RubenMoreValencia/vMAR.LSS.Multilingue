cmake_minimum_required(VERSION 3.21)
project(vmar_lss_multilingue VERSION 0.1.0 LANGUAGES C)
include(CTest)
include(GNUInstallDirs)
include(CMakePackageConfigHelpers)
set(VMAR_LSS_SOURCE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../vMAR.LSS" CACHE PATH "Local H02 core")
if(EXISTS "${VMAR_LSS_SOURCE_DIR}/include/vmar_lss/infra.h")
 function(add_lss)
  set(BUILD_TESTING OFF)
  add_subdirectory("${VMAR_LSS_SOURCE_DIR}" "${CMAKE_CURRENT_BINARY_DIR}/lss_dependency" EXCLUDE_FROM_ALL)
 endfunction()
 add_lss()
 set(LSS_TARGET vmar_lss)
else()
 find_package(vmar_lss 0.2 CONFIG REQUIRED)
 set(LSS_TARGET vmar_lss::vmar_lss)
endif()
add_library(vmar_lss_multilingue src/multilingue.c)
set_target_properties(vmar_lss_multilingue PROPERTIES C_STANDARD 23 C_STANDARD_REQUIRED YES C_EXTENSIONS NO)
target_include_directories(vmar_lss_multilingue PUBLIC
 $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
 $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>)
target_link_libraries(vmar_lss_multilingue PUBLIC ${LSS_TARGET})
if(BUILD_TESTING)
 add_executable(lss_mlng_test tests/test.c)
 target_link_libraries(lss_mlng_test PRIVATE vmar_lss_multilingue)
 add_test(NAME multilingue_contracts COMMAND lss_mlng_test)
endif()

install(TARGETS vmar_lss_multilingue EXPORT vmar_lss_multilingueTargets
 ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR} LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
 RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})
install(DIRECTORY include/ DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})
install(EXPORT vmar_lss_multilingueTargets NAMESPACE vmar_lss_multilingue::
 DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/vmar_lss_multilingue)
write_basic_package_version_file("${CMAKE_CURRENT_BINARY_DIR}/vmar_lss_multilingueConfigVersion.cmake"
 VERSION ${PROJECT_VERSION} COMPATIBILITY SameMinorVersion)
install(FILES cmake/vmar_lss_multilingueConfig.cmake
 "${CMAKE_CURRENT_BINARY_DIR}/vmar_lss_multilingueConfigVersion.cmake"
 DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/vmar_lss_multilingue)
