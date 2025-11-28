#pragma once

#include "mprpcchannel.h"
#include "mprpccontroller.h"
#include "mprpcconfig.h"
//RPC 框架的全局配置和管理类
/*
作为单例，它负责管理框架的全局配置：
配置文件路径
服务端端口号
注册中心地址
超时设置等
*/
// mprpc框架的基础类，负责框架的一些初始化操作，只需要一个，所以设置为单例模式
class MprpcApplication
{
public:
    static void Init(int argc, char **argv);
    // 对象的单例化
    static MprpcApplication &GetInstance();
    static MprpcConfig& GetConfig();
private:
    static MprpcConfig m_config;  

    MprpcApplication() {}//空构造函数
    MprpcApplication(const MprpcApplication &) = delete;
    //MprpcApplication && - 右值引用参数，表示移动构造函数
    //列如：MprpcApplication app2 = std::move(app1);  // 编译错误！移动构造函数被删除
    MprpcApplication(MprpcApplication &&) = delete;
};