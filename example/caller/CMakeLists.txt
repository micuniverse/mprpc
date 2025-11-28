#包含源文件
#set(SRC_LIST calluserservice.cc ../user.pb.cc)
set(SRC_LIST callfriendservice.cc ../friend.pb.cc)

#可执行文件
add_executable(consumer ${SRC_LIST})

#链接动态库,这里是使用rpc的代码
#provider依赖了mprpc和protobuf库,所以要先生成mprpc库
#在src的CMakeLists里生成mprpc
target_link_libraries(consumer mprpc protobuf)
