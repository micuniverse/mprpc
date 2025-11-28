#include "zookeeperutil.h"
#include "mprpcapplication.h"
#include <iostream>
#include <semaphore.h>
extern "C" {
    #include <zookeeper/zookeeper.h>
}

//全局的watcher观察者回调函数，zkserver有变化会通知该函数(客户端)
void global_watcher(zhandle_t *zh,int type,
                    int state,const char*path,void *watcherCtx)
{
    if(type == ZOO_SESSION_EVENT)//回调的消息类型是会话相关的消息
    {
        if(state == ZOO_CONNECTED_STATE)//zkclient连接上了zkserver
        {
            sem_t *sem = (sem_t *)zoo_get_context(zh);
            sem_post(sem);//给信号量+1，解除阻塞
        }
    }
}

ZkClient::ZkClient():m_zhandle(nullptr)
{
    
}

ZkClient::~ZkClient()
{
    if(m_zhandle != nullptr)
    {
        zookeeper_close(m_zhandle);
    }
}

//连接zkserver
void ZkClient::Start()
{
    std::string host = MprpcApplication::GetInstance().GetConfig().Load("zookeeperip");
    std::string port = MprpcApplication::GetInstance().GetConfig().Load("zookeeperport");
    std::string connstr = host + ":" +port;

    /*
    zookeeper_mt: 多线程版本的zookeeper客户端库
    zookeeper的API客户端程序提供了三个线程
    API调用线程: 用户程序调用zookeeper API的线程
    网络I/O线程（poll）: 负责网络通信收发数据   init会在底层调用pthread_create创建该线程
    watcher回调线程: 负责触发各种watcher回调函数
    */
    m_zhandle = zookeeper_init(connstr.c_str(),global_watcher,30000,nullptr,nullptr,0);
    if(nullptr == m_zhandle)
    {
        std::cout << "zookeeper_init error!" <<std::endl;
        exit(EXIT_FAILURE);
    }

    //创建信号量
    sem_t sem;
    //信号量对象指针，共享范围，初始值
    sem_init(&sem,0,0);
    zoo_set_context(m_zhandle,&sem);//给指定的句柄设置信号量

    //阻塞等待连接成功的信号
    sem_wait(&sem);
    std::cout<<"zookeeper_init success!" <<std::endl;
}

//节点路径，节点上的数据，数据长度，节点状态(临时/永久)
void ZkClient::Create(const char *path, const char *data, int datalen, int state)
{
    char path_buffer[128];
    int bufferlen = sizeof(path_buffer);
    int flag;

    //先判断path表示的znode节点是否存在，如果存在，就不在重复创建了
    flag=zoo_exists(m_zhandle,path,0,nullptr);
    if(ZNONODE == flag)//要创建的节点不存在
    {
        //创建指定path的znode节点
        flag=zoo_create(m_zhandle,path,data,datalen,
                        &ZOO_OPEN_ACL_UNSAFE,
                        state,//0-永久节点，ZOO_EPHEMERAL-临时节点
                        path_buffer,
                        bufferlen);
        if(flag == ZOK)
        {
            std::cout<<"znode create success...path:"<<path<<std::endl;
        }
        else
        {
            std::cout<<"flag:"<<flag<<std::endl;
            std::cout<<"znode create error...path:"<<path<<std::endl;
            exit(EXIT_FAILURE);
        }
    }
}

//根据指定的path获取znode节点的值，或者znode节点路径
std::string ZkClient::GetData(const char *path)
{
    char buffer[64];
    int bufferlen = sizeof(buffer);
    int flag;

    //获取path路径对应的znode节点的数据
    flag = zoo_get(m_zhandle,path,0,buffer,&bufferlen,nullptr);
    if(flag != ZOK)
    {
        std::cout<<"get znode data error...path:"<<path<<std::endl;
        return "";
    }
    else
    {
        return buffer;
    }
}