#include "mprpcapplication.h"
#include <iostream>
#include <unistd.h>
#include <string>


MprpcConfig MprpcApplication::m_config;

void ShowArgHelp()
{
    //读取配置文件出错
    std::cout<<"format: command -i <configfile>"<< std::endl;
}

//类外实现静态方法不用加static
void MprpcApplication::Init(int argc, char **argv)
{
    if(argc<2)
    {
        ShowArgHelp();
        exit(EXIT_FAILURE);
    }

    //读取成功
    int c=0;
    std::string config_file;
    while((c=getopt(argc,argv,"i:"))!=-1)//参数列表必须有i
    {
        switch (c)
        {
        case 'i':
            config_file = optarg;
            break;
        case '?'://表示出现了错误参数不是i等等
            ShowArgHelp();
            exit(EXIT_FAILURE);
        case ':'://表示有i没参数
            ShowArgHelp();
            exit(EXIT_FAILURE);
        default:
            break;
        }
    }

    //开始加载配置文件,新建一个config文件专门处理config加载
    m_config.LoadConfigFile(config_file.c_str());
    // std::string str="rpcserverip";
    // std::cout<<"rpcserverip:"<<m_config.Load(str)<<std::endl;
    // str="rpcserverport";
    // std::cout<<"rpcserverport:"<<m_config.Load(str)<<std::endl;
    // str="zookeeperip";
    // std::cout<<"zookeeperip:"<<m_config.Load(str)<<std::endl;
    // str="zookeeperport";
    // std::cout<<"zookeeperport:"<<m_config.Load(str)<<std::endl;
}
// 对象的单例化
MprpcApplication &MprpcApplication::GetInstance()
{
    static MprpcApplication app;
    return app;
}

MprpcConfig& MprpcApplication::GetConfig()
{
    return m_config;
}