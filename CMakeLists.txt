# SPDX-License-Identifier: LGPL-2.1-or-later

cmake_minimum_required(VERSION 3.20...4.0)
project(flatmesh VERSION 0.1.0 LANGUAGES CXX)

include(GNUInstallDirs)

option(FLATMESH_BUILD_PYTHON "Build the Python extension" ON)
option(FLATMESH_INSTALL_CPP "Install the C++ library, headers, and CMake package" OFF)

find_package(Eigen3 3.4 CONFIG QUIET NO_MODULE)
if(NOT Eigen3_FOUND)
    include(FetchContent)
    FetchContent_Declare(
        Eigen3
        GIT_REPOSITORY https://gitlab.com/libeigen/eigen.git
        GIT_TAG 3.4.0
        GIT_SHALLOW TRUE
    )
    FetchContent_MakeAvailable(Eigen3)
endif()

add_library(
    flatmesh_core STATIC
    src/MeshFlattening.cpp
    src/MeshFlatteningLscmRelax.cpp
)
add_library(Flatmesh::core ALIAS flatmesh_core)

set_target_properties(flatmesh_core PROPERTIES
    EXPORT_NAME core
    POSITION_INDEPENDENT_CODE ON
)
target_compile_features(flatmesh_core PUBLIC cxx_std_17)
target_include_directories(flatmesh_core
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/src>
        $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}/flatmesh>
)
target_link_libraries(flatmesh_core PUBLIC Eigen3::Eigen)

if(FLATMESH_BUILD_PYTHON)
    find_package(Python COMPONENTS Interpreter Development.Module REQUIRED)
    find_package(pybind11 CONFIG REQUIRED)
    pybind11_add_module(_flatmesh MODULE NO_EXTRAS src/python_module.cpp)
    target_compile_definitions(_flatmesh PRIVATE FLATMESH_VERSION="${PROJECT_VERSION}")
    target_link_libraries(_flatmesh PRIVATE Flatmesh::core)
    install(TARGETS _flatmesh LIBRARY DESTINATION flatmesh RUNTIME DESTINATION flatmesh)
endif()

if(MSVC)
    target_compile_options(flatmesh_core PRIVATE /W4 /permissive-)
else()
    target_compile_options(flatmesh_core PRIVATE -Wall -Wextra -Wpedantic)
endif()

if(FLATMESH_INSTALL_CPP)
    include(CMakePackageConfigHelpers)
    install(
        TARGETS flatmesh_core
        EXPORT FlatmeshTargets
        ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
        LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
        INCLUDES DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
    )
    install(
        FILES src/MeshFlattening.h src/MeshFlatteningLscmRelax.h
        DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/flatmesh
    )
    install(
        EXPORT FlatmeshTargets
        FILE FlatmeshTargets.cmake
        NAMESPACE Flatmesh::
        DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/Flatmesh
    )
    configure_package_config_file(
        cmake/FlatmeshConfig.cmake.in
        ${CMAKE_CURRENT_BINARY_DIR}/FlatmeshConfig.cmake
        INSTALL_DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/Flatmesh
    )
    write_basic_package_version_file(
        ${CMAKE_CURRENT_BINARY_DIR}/FlatmeshConfigVersion.cmake
        VERSION ${PROJECT_VERSION}
        COMPATIBILITY SameMajorVersion
    )
    install(
        FILES
            ${CMAKE_CURRENT_BINARY_DIR}/FlatmeshConfig.cmake
            ${CMAKE_CURRENT_BINARY_DIR}/FlatmeshConfigVersion.cmake
        DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/Flatmesh
    )
endif()
