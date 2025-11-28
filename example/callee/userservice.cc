#include <iostream>
#include <string>
#include "user.pb.h"//camkelist回到指定的地方找
#include "mprpcapplication.h"
#include "rpcprovider.h"


//example是框架的使用实例代码
//callee发布为rpc方法的演示,caller是rpc调用者


using namespace fixbug;
/*
rpc主要是将本地方法，不仅能在本地调用，也可以在同台机器的其他进程调用，也可以在其他机器上调用
UserService原本是一个本地服务，提供了两个进程的本地方法，Login和GetFriendLists
*/

// 继承生成的 UserServiceRpc 类 - 实现 RPC 服务端
// 重写虚函数 - 处理 RPC 调用请求
// 用户实现的服务类
class UserService : public UserServiceRpc//使用在rpc服务发布端（rpc服务提供者）
{
public:
    // 实现 RPC 方法...
    // 本地业务方法
    bool Login(std::string name,std::string pwd)//怎么实现其他进程能调用这个类的成员方法,可以把login设置为一个RPC的方法
    {
        std::cout<<"doing local service: Login"<<std::endl;
        std::cout<<"name:"<<name<<" pwd:"<<pwd<<std::endl;
        return true;
    }
    //这两个方法只是实例，具体的业务实现不重要
    bool Register(std::uint32_t id,std::string name,std::string pwd)
    {
        std::cout<<"doing local service: Register"<<std::endl;
        std::cout<<"id:"<<id<<" name:"<<name<<" pwd:"<<pwd<<std::endl;
        return true;
    }

    // RPC 框架调用的方法
    //重写基类UserServiceRpc的虚函数，下面这些方法都是框架直接调用的
    //远端发来的调用函数请求，先被框架接收到，框架根据函数名和参数调用函数，
    //在Response将结果返回给请求者
    //1.caller请求 ==> Login(LoginRequest) ==> muduo ==> callee
    //2.callee回复 ==> Login(LoginRequest) ==> 交到下面重写的这个Login方法上
    void Login(::google::protobuf::RpcController*  controller,// 重写虚函数 - 处理 RPC 调用请求
                        const ::fixbug::LoginRequest*  request,
                        ::fixbug::LoginResponse*  response,
                        ::google::protobuf::Closure*  done)
    {
        // 步骤1：从请求中提取参数（框架自动反序列化）
        //序列化和反序列化protobuf会自动完成
        //框架给业务上报了请求参数LoginRequest，应用获取相应数据做本地业务
        std::string name=request->name();// 从 protobuf 请求中获取
        std::string pwd = request->pwd();

        //步骤2：调用本地业务
        bool login_result = Login(name,pwd);

        //步骤3：设置响应（框架会自动序列化并发送）
        //把响应写入，包括错误码,错误消息，返回值,通过Response返回给调用方
        fixbug::ResultCode *code=response->mutable_result();
        code->set_errcode(0);
        code->set_errmsg("");
        response->set_success(login_result);//发送返回值

        // 步骤4：通知框架处理完成
        //执行回调操作,执行响应对象数据的序列化和网络发送（都是由框架完成的）
        done->Run();
    }

    //重写user.pb.h中UserServiceRpc的虚函数
    void Register(::google::protobuf::RpcController* controller,
                       const ::fixbug::RegisterRequest* request,
                       ::fixbug::RegisterResponse* response,
                       ::google::protobuf::Closure* done)
    {
        uint32_t id = request->id();
        std::string name = request->name();
        std::string pwd = request->pwd();

        //调用本地业务，完成注册
        bool register_result = Register(id,name,pwd);

        response->mutable_result()->set_errcode(0);
        response->mutable_result()->set_errmsg("");
        response->set_success(register_result);

        done->Run();
    }
};

int main(int argc,char **argv)
{
    //调用框架的初始化操作,传入这两个参数，是因为启动的时候要启动配置文件config
    //因为是远程，需要知道ip和端口号，也要知道zookeeper的ip和port
    MprpcApplication::Init(argc,argv);

    UserService us;
    //provider是一个网络服务对象，专门在框架上发布服务,把UserService对象发布到rpc节点上
    RpcProvider provider;
    //发布服务
    provider.NotifyService(new UserService());

    //启动一个rpc服务发布节点，Run之后，进程进入阻塞状态，等待远程的rpc调用请求
    provider.Run();
    return 0;
}