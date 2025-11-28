#pragma once
#include <string>
#include "lockqueue.h"
// 日志有两种，一个是普通信息，一个是错误信息
enum LogLevel
{
    INFO,
    ERROR
};

// Mprpc框架提供的日志系统
class Logger
{
public:
    //获取日志的单例
    static Logger &GetInstance();
    // 设置日志级别
    void SetLogLevel(LogLevel level);
    // 写日志
    void Log(std::string msg);

private:
    int m_logLevel;                       // 日志级别
    LockQueue<std::string> m_lockQueue; // 日志消息队列

    Logger();
    // 单例模式，将和拷贝构造相关的都delete掉，//保证只能有一个实例
    Logger(const Logger &) = delete;
    Logger(Logger &&) = delete; 
};


//定义日志宏
#define LOG_INFO(logmsgformat,...) \
do \
{  \
    Logger &logger = Logger::GetInstance(); \
    logger.SetLogLevel(INFO); \
    char logmsg[1024] = {0}; \
    snprintf(logmsg,1024,logmsgformat,##__VA_ARGS__); \
    logger.Log(logmsg); \
}while(0);

#define LOG_ERR(logmsgformat,...) \
do \
{  \
    Logger &logger = Logger::GetInstance(); \
    logger.SetLogLevel(ERROR); \
    char logmsg[1024] = {0}; \
    snprintf(logmsg,1024,logmsgformat,##__VA_ARGS__); \
    logger.Log(logmsg); \
}while(0);
