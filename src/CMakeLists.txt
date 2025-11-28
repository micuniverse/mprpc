#.表示当前目录的文件放入SRC_LIST里
#aux_source_directory(. SRC_LIST)
add_definitions(-DTHREADED)

set(SRC_LIST mprpcapplication.cc 
                mprpcconfig.cc 
                rpcheader.pb.cc 
                rpcprovider.cc 
                mprpcchannel.cc 
                mprpccontroller.cc 
                logger.cc
                zookeeperutil.cc)
#创建一个静态库,mprpc为名称
add_library(mprpc ${SRC_LIST})

#设置依赖库mprpc依赖muduo,动态库链接静态库时会出现一些问题，可以将mprpc编译为静态库
target_link_libraries(mprpc muduo_net muduo_base  pthread zookeeper_mt)
#zookeeper_mt是zookeeper的多线程版本的静态库,st是单线程

##aux_source_directory(. SRC_LIST),这个命令就不会添加后添加的源文件
#只有CMakeLists改变了，build里的Makefile文件才会重新生成
#所以有时候会出现先添加文件后，却编译不到的情况
#这个时候要去build里删除所有的文件，在重新编译