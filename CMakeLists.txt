cmake_minimum_required(VERSION 3.18)

project(expr)

set(CMAKE_C_STANDARD 99)
set(CMAKE_CXX_STANDARD 17)

set(EXECUTABLE_OUTPUT_PATH ${CMAKE_SOURCE_DIR}/bin)

### LLVM_DIR=
find_package(LLVM REQUIRED CONFIG)
list(APPEND CMAKE_MODULE_PATH ${LLVM_CMAKE_DIR})

include(AddLLVM)

include_directories("${LLVM_BINARY_DIR}/include" "${LLVM_INCLUDE_DIR}")
add_definitions(${LLVM_DEFINITIONS})



if (NOT ${LLVM_ENABLE_RTTI})
    # For non-MSVC compilers
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -fno-rtti")
endif()

set(LLVM_LINK_COMPONENTS Support Core)
llvm_map_components_to_libnames(llvm_libs Support Core)

add_executable(${PROJECT_NAME} main.cc lexer.cc parser.cc printVistor.cc codegen.cc type.cc)
target_link_libraries(${PROJECT_NAME} ${llvm_libs})

