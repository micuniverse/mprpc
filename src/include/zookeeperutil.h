#pragma once

// zookeeper提供的是C语言的API接口，C++程序员使用起来不方便
// 我们自己封装一层C++的API接口
#include <zookeeper/zookeeper.h>
#include <string>



//封装一个ZkClient客户端类，专门负责和zookeeper服务器交互
class ZkClient
{
public:
    ZkClient();
    ~ZkClient();
    //zkclient启动连接zkserver
    void Start();
    //在zk服务器上根据指定的path创建znode节点
    void Create(const char *path, const char *data, int datalen, int state = 0);
    //根据指定的path获取znode节点的值，或者znode节点路径
    std::string GetData(const char *path);

private:
    // zk的客户端句柄
    zhandle_t *m_zhandle;
};