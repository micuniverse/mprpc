#include <iostream>
#include "mprpcapplication.h"
#include "friend.pb.h"


int main(int argc, char** argv)
{
    //整个程序启动以后，想使用mprpc框架来享受rpc服务调用，一定需要先调用框架的初始化函数，
    //且只初始化一次，mprpc框架的初始化工作
    MprpcApplication::Init(argc,argv);

    //演示调用远程的rpc方法Login
    fixbug::FriendServiceRpc_Stub stub(new MprpcChannel());//rpc的客户端调用过程stub对象

    //定义rpc方法的请求参数
    fixbug::GetFriendsListRequest request;
    request.set_userid(1000);

    //定义rpc方法的响应参数
    fixbug::GetFriendsListResponse response;

    //发起rpc方法的调用，同步的rpc调用过程
    //RpcChannel->Rpcchannel::callMethod 集中来做所有rpc方法调用的参数序列化和网络发送
    MprpcController controller;
    stub.GetFriendsList(&controller,&request,&response,nullptr);

    //一次rpc调用完成，读调用结果
    if(controller.Failed())
    {
        std::cout<<"rpc GetFriendsList error:"<<controller.ErrorText()<<std::endl;
        return 0;
    }
    else
    {
        if(0==response.result().errcode())
        {
            std::cout<<"rpc GetFriendsList response success!"<<std::endl;
            for(int i=0;i<response.friends_size();++i)
            {
                std::cout<<"index"<<(i+1)<<" name:"<<response.friends(i)<<std::endl;
            }
        }
        else
        {
            std::cout<<"rpc GetFriendsList response failed!"<<response.result().errmsg()<<std::endl;
        }
    }


    return 0;
}