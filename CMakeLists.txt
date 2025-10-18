cmake_minimum_required(VERSION 3.20)

project(uuid VERSION 0.1.0 LANGUAGES CXX)

add_library(uuid INTERFACE)
add_library(uuid::uuid ALIAS uuid)

include(CTest)

target_include_directories(
    uuid
    INTERFACE
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:include>
)

target_compile_features(uuid INTERFACE cxx_std_23)

option(UUID_BUILD_EXAMPLES "Build example programs" ON)

if(UUID_BUILD_EXAMPLES)
    add_executable(uuid_example examples/basic_usage.cpp)
    target_compile_features(uuid_example PRIVATE cxx_std_23)
    target_link_libraries(uuid_example PRIVATE uuid::uuid)
endif()

if(BUILD_TESTING)
    add_executable(uuid_tests tests/uuid_tests.cpp)
    target_compile_features(uuid_tests PRIVATE cxx_std_23)
    target_link_libraries(uuid_tests PRIVATE uuid::uuid)
    add_test(NAME uuid_tests COMMAND uuid_tests)
endif()

include(GNUInstallDirs)

install(
    TARGETS uuid
    EXPORT uuidTargets
)

install(
    DIRECTORY include/
    DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
)

install(
    EXPORT uuidTargets
    NAMESPACE uuid::
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/uuid
)

include(CMakePackageConfigHelpers)

write_basic_package_version_file(
    "${CMAKE_CURRENT_BINARY_DIR}/uuidConfigVersion.cmake"
    VERSION ${PROJECT_VERSION}
    COMPATIBILITY SameMajorVersion
)

configure_file(
    ${CMAKE_CURRENT_SOURCE_DIR}/cmake/uuidConfig.cmake.in
    ${CMAKE_CURRENT_BINARY_DIR}/uuidConfig.cmake
    @ONLY
)

install(
    FILES
        "${CMAKE_CURRENT_BINARY_DIR}/uuidConfig.cmake"
        "${CMAKE_CURRENT_BINARY_DIR}/uuidConfigVersion.cmake"
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/uuid
)
