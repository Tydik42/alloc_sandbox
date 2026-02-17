add_library(threadpool INTERFACE)

target_include_directories(threadpool INTERFACE 
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>
)

target_compile_features(threadpool INTERFACE cxx_std_20)
