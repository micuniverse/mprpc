MPRPC - 基于 Muduo、Protobuf 和 ZooKeeper 的分布式 RPC 框架
MPRPC 是一个基于 C++ 开发的高性能分布式 RPC（远程过程调用）通信框架。
它利用 Muduo 网络库实现高性能的网络收发，使用 Protocol Buffers 进行高效的数据序列化与反序列化，并引入 ZooKeeper 作为服务配置中心，实现分布式的服务发现与注册。

主要特性
高性能网络通信：底层基于 Muduo 网络库（Epoll + 线程池），支持高并发连接。
高效序列化：使用 Google Protocol Buffers 进行消息的序列化和反序列化，传输效率高，跨语言支持好。
服务注册与发现：集成 ZooKeeper 客户端，自动管理服务提供者的注册与服务消费者的发现。
异步日志：内置高性能异步日志系统，方便系统追踪与调试。
配置简单：通过配置文件即可管理 RPC 服务与 ZooKeeper 的连接信息。
🛠 开发环境依赖
在编译和运行本项目之前，请确保你的 Linux 环境安装了以下依赖库：
C++ 编译器：支持 C++11 及以上 (g++)。
CMake：构建工具。
Muduo：高性能 C++ 网络库。
Protocol Buffers：Google 的序列化工具。
ZooKeeper：分布式协调服务（需要安装 C 客户端库）。

项目目录结构
mprpc/
├── bin/            # 编译生成的可执行文件 (如 provider, consumer)
├── build/          # CMake 构建中间文件
├── lib/            # 编译生成的静态库/动态库 (libmprpc.a)
├── src/            # 框架核心源代码
│   ├── include/    # 头文件
│   └── ...
├── example/        # 使用示例代码
│   ├── callee/     # RPC 服务提供端 (Provider)
│   │   ├── friendservice.cc
│   │   └── userservice.cc
│   ├── caller/     # RPC 服务消费端 (Consumer)
│   │   ├── callfriendservice.cc
│   │   └── calluserservice.cc
│   └── CMakeLists.txt
├── test/           # 测试代码
├── autobuild.sh    # 自动编译脚本
├── CMakeLists.txt  # 顶层 CMake 构建文件
└── README.md       # 项目说明文档

编译与安装
项目提供了一个自动编译脚本 autobuild.sh，可以一键完成清理、编译和库文件生成。

# 给脚本添加执行权限
chmod +x autobuild.sh
# 运行编译脚本
./autobuild.sh