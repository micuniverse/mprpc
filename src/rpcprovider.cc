#include "rpcprovider.h"
#include "mprpcapplication.h"
#include "rpcheader.pb.h"
#include "logger.h"
#include "zookeeperutil.h"

//  注册 RPC 服务到框架中
//  这里是框架提供给外部使用的，可以发布rpc方法的函数接口,将自己的方法发布为rpc方法
void RpcProvider::NotifyService(google::protobuf::Service *service)
{
    ServiceInfo service_info;

    //如何向rpc上发布服务
    //获取了服务对象的描述信息
    const google::protobuf::ServiceDescriptor *pserviceDesc = service->GetDescriptor();
    
    //获取服务的名字
    std::string service_name = pserviceDesc->name();
    //获取服务对象service的方法的数量
    int methodCnt=pserviceDesc->method_count();

    //打印一下日志信息
    LOG_INFO("service_name:%s",service_name.c_str());
    //std::cout<<"service_name:"<<service_name<<std::endl;
    for(int i=0 ; i<methodCnt ; i++)
    {
        //获取了服务对象指定下标的服务方法的描述（抽象描述）
        //可以通过调用pmethodDesc，来调用方法
        const google::protobuf::MethodDescriptor* pmethodDesc = pserviceDesc->method(i);
        std::string method_name = pmethodDesc->name();
        service_info.m_methodMap.insert({method_name,pmethodDesc});
        std::cout<<"method_name:"<<method_name<<std::endl;
    }
    service_info.m_service = service;//service是具体的类指针
    m_serviceMap.insert({service_name,service_info});//service_name这个是类名字，只是名字
}

// 启动网络服务，开始监听客户端请求
void RpcProvider::Run()
{
    std::string ip = MprpcApplication::GetInstance().GetConfig().Load("rpcserverip");
    uint16_t port = atoi(MprpcApplication::GetInstance().GetConfig().Load("rpcserverport").c_str());
    muduo::net::InetAddress address(ip, port);

    // 创建TcpServer对象
    muduo::net::TcpServer server(&m_eventLoop, address, "RpcProvider");
    // 绑定连接回调和信息读写回调方法， muduo分离了网络代码和业务代码
    server.setConnectionCallback(std::bind(&RpcProvider::OnConnection, this, std::placeholders::_1));
    server.setMessageCallback(std::bind(&RpcProvider::OnMessage, this, std::placeholders:: _1,
                                        std::placeholders::_2, std::placeholders::_3));
    //设置muduo库的线程数量
    server.setThreadNum(4);

    //把当前rpc节点上要发布的服务全部注册到zk上面，让rpc client可以从zk上发现服务
    ZkClient zkCli;
    zkCli.Start();//连接zkserver
    //service_name就是节点路径  /UserServiceRpc/Login
    //service_name为永久性节点  method_name为临时性节点
    for(auto &sp : m_serviceMap)
    {
        // /service_name
        std::string service_path = "/"+sp.first;
        zkCli.Create(service_path.c_str(),nullptr,0);
        for(auto &mp:sp.second.m_methodMap)
        {
            // /service_name/method_name
            std::string method_path = service_path + "/" + mp.first;
            char method_path_data[128] = {0};
            // ip:port,存储当前这个rpc服务节点的主机ip地址和端口号
            sprintf(method_path_data,"%s:%d",ip.c_str(),port);
            //临时性节点ZOO_EPHEMERAL表示znode是一个临时性节点
            zkCli.Create(method_path.c_str(),method_path_data,strlen(method_path_data),ZOO_EPHEMERAL);
        }
    }

    std::cout<<"RpcProvider start service at ip:"<<ip<<" port:"<<port<<std::endl;
    //启动网络服务
    server.start();
    m_eventLoop.loop();
}

// 新的socket连接回调
void RpcProvider::OnConnection(const muduo::net::TcpConnectionPtr &conn)
{
    if(!conn->connected())
    {
        //和rpcclient的连接断开了
        conn->shutdown();
    }
}
/*
在框架内部，PrcProvider和RpcConsumer协商好之间通信用的protobuf数据类型
定义proto的message类型，进行数据头的序列化和反序列化 在文件rpcheader里定义数据类型
header_size4字节,数据头表示service_name和method_name的大小 + header_str(服务名字和方法名字) + args_str(参数)
为了防止粘包问题，还要加一个参数长度args_size
*/
// 已建立连接用户的读写事件回调,如果远程有一个rpc服务的调用请求，那么OnMessage方法就会响应
void RpcProvider::OnMessage(const muduo::net::TcpConnectionPtr &conn, muduo::net::Buffer *buffer, muduo::Timestamp)
{
    //网络上接收到的远程rpc调用请求的字符流 Login args
    std::string recv_buf = buffer->retrieveAllAsString();

    //从字符流中读取前四个字节
    uint32_t header_size=0;
    //从0位置开始读取四个字节的数据到第一个参数里
    recv_buf.copy((char*)&header_size,4,0);

    //根据header_size读取数据头的原始字符流，反序列化数据，得到rpc请求的详细信息
    std::string rpc_header_str = recv_buf.substr(4,header_size);
    mprpc::RpcHeader rpcHeader;
    std::string service_name;
    std::string method_name;
    uint32_t args_size;
    if(rpcHeader.ParseFromString(rpc_header_str))
    {
        //数据头反序列化成功,装到定义的数据类型里
        service_name=rpcHeader.service_name();
        method_name = rpcHeader.method_name();
        args_size=rpcHeader.args_size();
    }
    else
    {
        //数据头反序列化失败
        std::cout<<"rpc_head_str: "<<rpc_header_str<<" parse error!"<<std::endl;
        return;
    }

    //获取rpc方法的参数的字符流数据
    std::string args_str = recv_buf.substr(4+header_size,args_size);

    //打印调试信息
    std::cout<<"----------------------------------------"<<std::endl;
    std::cout<<"header_size: "<<header_size<<std::endl;
    std::cout<<"rpc_header_str: "<<rpc_header_str<<std::endl;
    std::cout<<"service_name: "<<service_name<<std::endl;
    std::cout<<"method_name: "<<method_name<<std::endl;
    std::cout<<"args_str: "<<args_str<<std::endl;
    std::cout<<"----------------------------------------"<<std::endl;


    //获取service对象和method对象
    auto it = m_serviceMap.find(service_name);
    if(it == m_serviceMap.end())
    {
        std::cout<< service_name << " is not exist!" <<std::endl;
    }
    auto mit = it->second.m_methodMap.find(method_name);//it->second是ServiceInfo
    if(mit==it->second.m_methodMap.end())
    {
        std::cout<<service_name << ":"<<method_name <<" is not exist!"<<std::endl;
    }

    google::protobuf::Service *service = it->second.m_service;//获取service对象 new UserService
    const google::protobuf::MethodDescriptor* method = mit->second;//获取method对象 Login


    //生成rpc方法调用的请求request和响应response参数
    google::protobuf::Message*request = service->GetRequestPrototype(method).New();
    //请求是从远端发来的
    if(!request->ParseFromString(args_str))
    {
        std::cout<<"request parse error,content: "<<args_str <<std::endl;
    }
    google::protobuf::Message *response = service->GetResponsePrototype(method).New();

    //给下面method调用方法，绑定一个Closure的回调函数
    google::protobuf::Closure *done 
            = google::protobuf::NewCallback<RpcProvider,
            const muduo::net::TcpConnectionPtr&,google::protobuf::Message*>
            (this,&RpcProvider::SendRpcResponse,conn,response);

    //在框架上根据远端rpc请求，调用当前rpc节点上发布的方法(函数)
    //相当于调用UserService调用Login(controller,request,reponse,done)对象,包括四个参数（重写的）
    service->CallMethod(method,nullptr,request,response,done);

}

//Closure（done）的回调操作，用于序列化rpc的响应和网络发送
void RpcProvider::SendRpcResponse(const muduo::net::TcpConnectionPtr& conn,google::protobuf::Message*response)
{
    std::string response_str;
    if(response->SerializeToString(&response_str))//response进行序列化
    {
        //序列化成功,通过网络把rpc方法执行的结果发送给rpc的调用方
        conn->send(response_str);
    }
    else
    {
        std::cout<<"serialize response_str error!"<<std::endl;
    }
    conn->shutdown();//模拟http的短连接服务，由rpcprovider主动断开连接
}