# 1. 查找依赖包 (vcpkg 会自动处理这里的路径)
find_package(gRPC CONFIG REQUIRED NAMES grpc gRPC)
find_package(protobuf CONFIG REQUIRED)

# 2. 定义 Protobuf 编译生成逻辑
# 获取 protoc 编译器和 grpc 插件
get_target_property(gRPC_CPP_PLUGIN_EXECUTABLE gRPC::grpc_cpp_plugin IMPORTED_LOCATION_RELEASE)

# 如果找不到 release 版，尝试 debug 版 (防止有些环境只装了 debug)
if(NOT gRPC_CPP_PLUGIN_EXECUTABLE)
    get_target_property(gRPC_CPP_PLUGIN_EXECUTABLE gRPC::grpc_cpp_plugin IMPORTED_LOCATION_DEBUG)
endif()

# 定义生成 .pb.h 和 .grpc.pb.h 的函数
function(protobuf_generate_grpc_cpp TARGET_SRCS TARGET_HDRS PROTO_FILE)
    get_filename_component(PROTO_NAME ${PROTO_FILE} NAME_WE)
    
    # 定义输出文件
    set(PROTO_SRC "${CMAKE_CURRENT_BINARY_DIR}/${PROTO_NAME}.pb.cc")
    set(PROTO_HDR "${CMAKE_CURRENT_BINARY_DIR}/${PROTO_NAME}.pb.h")
    set(GRPC_SRC "${CMAKE_CURRENT_BINARY_DIR}/${PROTO_NAME}.grpc.pb.cc")
    set(GRPC_HDR "${CMAKE_CURRENT_BINARY_DIR}/${PROTO_NAME}.grpc.pb.h")

    add_custom_command(
      OUTPUT "${PROTO_SRC}" "${PROTO_HDR}" "${GRPC_SRC}" "${GRPC_HDR}"
      COMMAND protobuf::protoc
      ARGS --grpc_out="${CMAKE_CURRENT_BINARY_DIR}"
           --cpp_out="${CMAKE_CURRENT_BINARY_DIR}"
           -I "${CMAKE_CURRENT_SOURCE_DIR}"
           --plugin=protoc-gen-grpc="${gRPC_CPP_PLUGIN_EXECUTABLE}"
           "${PROTO_FILE}"
      DEPENDS "${PROTO_FILE}"
    )

    set(${TARGET_SRCS} "${PROTO_SRC}" "${GRPC_SRC}" PARENT_SCOPE)
    set(${TARGET_HDRS} "${PROTO_HDR}" "${GRPC_HDR}" PARENT_SCOPE)
endfunction()

# 3. 调用生成函数
protobuf_generate_grpc_cpp(PROTO_SRCS PROTO_HDRS helloworld.proto)

# 4. 编译 Server
add_executable(greeter_server server.cpp ${PROTO_SRCS} ${PROTO_HDRS})
target_link_libraries(greeter_server PRIVATE gRPC::grpc++ protobuf::libprotobuf)
target_include_directories(greeter_server PRIVATE "${CMAKE_CURRENT_BINARY_DIR}")

# 5. 编译 Client
add_executable(greeter_client client.cpp ${PROTO_SRCS} ${PROTO_HDRS})
target_link_libraries(greeter_client PRIVATE gRPC::grpc++ protobuf::libprotobuf)
target_include_directories(greeter_client PRIVATE "${CMAKE_CURRENT_BINARY_DIR}")

# add_executable(boost_test boost_test.cpp)
# add_executable(json_test jsoncpp_test.cpp)

# target_link_libraries(boost_test PRIVATE ${Boost_LIBRARIES})
# target_link_libraries(json_test PRIVATE jsoncpp_lib)


