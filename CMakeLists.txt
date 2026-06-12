cmake_minimum_required(VERSION 3.15)
project(am-duong-lich VERSION 1.0.0)

option(BUILD_EXAMPLES "Build examples" ON)
option(BUILD_SHARED_LIBS "Build shared library" OFF)
option(BUILD_PYTHON "Build Python extension" OFF)

set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/out)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/out)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/out)

add_library(am-duong-lich include/am-duong-lich.h src/am-duong-lich.cpp)

if(BUILD_SHARED_LIBS)
    message(STATUS "Build shared lib for extended api")
    if (WIN32)
        target_compile_definitions(am-duong-lich
                                   PRIVATE $<BUILD_INTERFACE:BUILD_LIBTYPE_SHARED>
                                   INTERFACE $<INSTALL_INTERFACE:USE_LIBTYPE_SHARED>
                                   )
    endif ()
    set_property(TARGET am-duong-lich PROPERTY POSITION_INDEPENDENT_CODE ON)
else()
    message(STATUS "Build static lib for extended api")
endif()

target_include_directories(am-duong-lich
    PUBLIC 
        $<INSTALL_INTERFACE:include>
        $<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/include>

)

if(${BUILD_EXAMPLES} )
    add_subdirectory(examples)
endif()

if(BUILD_PYTHON)
    set(PYBIND11_FINDPYTHON NEW)
    add_subdirectory(vendors/pybind11-3.0.4 EXCLUDE_FROM_ALL)
    pybind11_add_module(am_duong_lich python/bindings.cpp)
    target_link_libraries(am_duong_lich PRIVATE am-duong-lich)
endif()