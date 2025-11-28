#pragma once//防止头文件被重复包含


#include <unordered_map>
#include <string>

//rpcserverip   rpcserverport  zookeeper  zookeeperport
//框架读取配置文件类
class MprpcConfig
{
public:
    //负责解析加载配置文件
    void LoadConfigFile(const char *config_file);
    //查询配置项信息，负责返回key对应的value
    std::string Load(const std::string &key);
private:
    std::unordered_map<std::string,std::string> m_configMap;
    //去掉字符串前后的空格
    void Trim(std::string &src_buf);
};