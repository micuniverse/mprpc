#include "mprpcchannel.h"
#include "rpcheader.pb.h"
#include <string>
#include <sys/types.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <unistd.h>
#include <error.h>
#include "mprpcapplication.h"
#include "mprpccontroller.h"
#include "zookeeperutil.h"

/*
数据格式:
header_size + service_name method_name + args_size + args
*/
//所有通过stub调用的rpc方法，最终都会走到这里，统一做rpc方法调用的数据序列化和网络发送
void MprpcChannel::CallMethod(const google::protobuf::MethodDescriptor* method,
                    google::protobuf::RpcController* controller,
                    const google::protobuf::Message* request,
                    google::protobuf::Message*response,
                    google::protobuf::Closure* done) 
{
    //通过 MethodDescriptor（方法描述类）获取它所属的服务描述器
    const google::protobuf::ServiceDescriptor* sd=method->service();
    //获取该服务的名称（即你在 .proto 文件中定义的 service 名称）。UserServiceRpc
    std::string service_name=sd->name();//serviece_name名字
    std::string method_name = method->name();//method_name名字

    //获取请求参数的序列化字符串长度 args_size
    uint32_t args_size = 0;
    std::string args_str;
    if(request->SerializeToString(&args_str))
    {
        args_size=args_str.size();
    }
    else
    {
        //序列化请求参数失败
        controller->SetFailed("serialize request error!");
        return;
    }

    //定义rpc请求的header
    mprpc::RpcHeader rpcHeader;
    rpcHeader.set_service_name(service_name);
    rpcHeader.set_method_name(method_name);
    rpcHeader.set_args_size(args_size);

    //序列化rpc请求的header
    uint32_t header_size = 0;
    std::string rpc_header_str;
    if(rpcHeader.SerializeToString(&rpc_header_str))
    {
        header_size=rpc_header_str.size();
    }
    else
    {
        //序列化请求参数失败
        controller->SetFailed("serialize rpc header error!");
        return;
    }

    //组织最终待发送的rpc请求字符串
    std::string send_rpc_str;
    send_rpc_str.insert(0,std::string((char*)&header_size,4));//header_size
    send_rpc_str+=rpc_header_str;//rpc_header_str
    send_rpc_str+=args_str;///args_str

    //打印调试信息
    std::cout<<"----------------------------------------"<<std::endl;
    std::cout<<"header_size: "<<header_size<<std::endl;
    std::cout<<"rpc_header_str: "<<rpc_header_str<<std::endl;
    std::cout<<"service_name: "<<service_name<<std::endl;
    std::cout<<"method_name: "<<method_name<<std::endl;
    std::cout<<"args_str: "<<args_str<<std::endl;
    std::cout<<"----------------------------------------"<<std::endl;

    //使用TcpClient对象的连接，发送rpc请求数据给rpc服务节点
    int clientfd = socket(AF_INET,SOCK_STREAM,0);
    if(clientfd == -1)
    {
        char errtxt[512]={0};
        sprintf(errtxt,"create socket error!errno:%d",errno);
        controller->SetFailed(errtxt);
        exit(EXIT_FAILURE);
    }
    
    //读取配置文件rpcserver的信息
    //std::string ip = MprpcApplication::GetInstance().GetConfig().Load("rpcserverip");
    //uint16_t port = atoi(MprpcApplication::GetInstance().GetConfig().Load("rpcserverport").c_str());


    //rpc调用方想调用service_name的method_name服务，需要查询zk上该服务所在的host信息
    ZkClient zkCli;
    zkCli.Start();
    // /UserServiceRpc/Login
    std::string method_path = "/"+service_name + "/"+method_name;
    //格式为127.0.0.1:8000
    std::string host_data = zkCli.GetData(method_path.c_str());
    if(host_data == "")
    {
        controller->SetFailed(method_path + "is not exist!");
        return;
    }
    int idx = host_data.find(":");
    if(idx==-1)
    {
        controller->SetFailed(method_path+" address is invaild!");
        return;
    }
    std::string ip=host_data.substr(0,idx);
    uint16_t port = atoi(host_data.substr(idx+1,host_data.size()-idx).c_str());
    
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port=htons(port);
    server_addr.sin_addr.s_addr=inet_addr(ip.c_str());

    //连接rpc服务节点
    if(-1==connect(clientfd,(struct sockaddr*)&server_addr,sizeof(server_addr)))
    {
        close(clientfd);
        char errtxt[512]={0};
        sprintf(errtxt,"connect error!errno:%d",errno);
        controller->SetFailed(errtxt);
        return;
    }

    //向rpc服务节点发送rpc请求数据
    if(-1==send(clientfd,send_rpc_str.c_str(),send_rpc_str.size(),0))
    {
        close(clientfd);
        char errtxt[512]={0};
        sprintf(errtxt,"send error!errno:%d",errno);
        controller->SetFailed(errtxt);
        return;
    }

    //接受rpc服务节点发送的响应数据
    char recv_buf[1024]={0};
    int recv_size=0;
    if(-1==(recv_size=recv(clientfd,recv_buf,1024,0)))//从clientfd里读数据
    {
        close(clientfd);
        char errtxt[512]={0};
        sprintf(errtxt,"recv error!errno:%d",errno);
        controller->SetFailed(errtxt);
        return;
    }

    //反序列化rpc响应数据
    //bug出现问题，recv_buf中遇到\0string的构造函数就停止构造，导致反序列化失败
    //std::string response_str(recv_buf,0,recv_size);
    //if(!response->ParseFromString(response_str))
    if(!response->ParseFromArray(recv_buf,recv_size))
    {
        close(clientfd);
        char errtxt[1060]={0};//如果还是512可能会造成缓冲区溢出
        sprintf(errtxt,"parse error! response_str:%s",recv_buf);
        controller->SetFailed(errtxt);
        return;
    }
    close(clientfd);
}