cmake_minimum_required(VERSION 3.16)
project(mini_infer)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(NOT DEFINED ONNX_RUNTIME_ROOT)
    set(ONNX_RUNTIME_ROOT "$ENV{ONNX_RUNTIME_ROOT}")
endif()
if(NOT ONNX_RUNTIME_ROOT)
    set(ONNX_RUNTIME_ROOT "$HOME/opt/onnxruntime")
endif()

add_executable(mini_infer src/main.cpp)
target_compile_options(mini_infer PRIVATE -Wall -Wextra)

target_include_directories(mini_infer PRIVATE
    "${ONNX_RUNTIME_ROOT}/include"
)

target_link_directories(mini_infer PRIVATE
    "${ONNX_RUNTIME_ROOT}/lib"
)

target_link_libraries(mini_infer PRIVATE onnxruntime)

set_target_properties(mini_infer PROPERTIES
    BUILD_RPATH "${ONNX_RUNTIME_ROOT}/lib"
    INSTALL_RPATH "${ONNX_RUNTIME_ROOT}/lib"
)
