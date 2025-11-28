#包含源文件
#set(SRC_LIST userservice.cc ../user.pb.cc)
set(SRC_LIST friendservice.cc ../friend.pb.cc)
#可执行文件
add_executable(provider ${SRC_LIST})

#链接动态库,这里是使用rpc的代码
#provider依赖了mprpc和protobuf库,所以要先生成mprpc库
#在src的CMakeLists里生成mprpc
target_link_libraries(provider mprpc protobuf)
