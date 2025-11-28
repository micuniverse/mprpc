#include <iostream>
#include <string>
#include "friend.pb.h"//camkelist回到指定的地方找
#include "mprpcapplication.h"
#include "rpcprovider.h"
#include <vector>
#include "logger.h"

class FriendService:public fixbug::FriendServiceRpc//使用在rpc服务发布端（rpc服务提供者）
{
public:
    std::vector<std::string> GetFriendsList(uint32_t userid)
    {
        std::cout<<"do GetFriendsList service userid!"<<userid<<std::endl;
        std::cout<<"do GetFriendsList service userid!";
        std::vector<std::string> friendslist;
        friendslist.push_back("friend1");
        friendslist.push_back("friend2");
        friendslist.push_back("friend3");
        return friendslist;
    }

    //重写基类FriendServiceRpc的虚函数，下面这些方法都是框架直接调用的
    //远端发来的调用函数请求，先被框架接收到，框架根据函数名和参数调用函数，
    //在Response将结果返回给请求者
    void GetFriendsList(::google::protobuf::RpcController* controller,
                       const ::fixbug::GetFriendsListRequest* request,
                       ::fixbug::GetFriendsListResponse* response,
                       ::google::protobuf::Closure* done)
    {
        //取数据
        uint32_t userid = request->userid();  
        std::vector<std::string> friendslist = GetFriendsList(userid);
        response->mutable_result()->set_errcode(0);
        response->mutable_result()->set_errmsg("");
        for(std::string &name:friendslist)
        {
            std::string *p=response->add_friends();
            *p=name;
        }
        done->Run();
    }
};

int main(int argc,char **argv)
{

    LOG_INFO("first log message!");
    LOG_ERR("%s:%s:%d",__FILE__,__FUNCTION__,__LINE__);
    //调用框架的初始化操作,传入这两个参数，是因为启动的时候要启动配置文件config
    //因为是远程，需要知道ip和端口号，也要知道zookeeper的ip和port
    MprpcApplication::Init(argc,argv);

    FriendService us;
    //provider是一个网络服务对象，专门在框架上发布服务,把UserService对象发布到rpc节点上
    RpcProvider provider;
    //发布服务
    provider.NotifyService(new FriendService());

    //启动一个rpc服务发布节点，Run之后，进程进入阻塞状态，等待远程的rpc调用请求
    provider.Run();
    return 0;
}