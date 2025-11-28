#pragma once
#include <google/protobuf/service.h>
#include <google/protobuf/descriptor.h>
#include <google/protobuf/message.h>

//这个类主要用于重写CallMethod函数


//包含头文件是 “让编译器认识符号”，
//而添加 google::protobuf:: 命名空间是 “让编译器明确符号的归属，避免冲突”
class MprpcChannel:public google::protobuf::RpcChannel
{
public:
    //所有通过stub调用的rpc方法，最终都会走到这里，统一做rpc方法调用的数据序列化和网络发送
    void CallMethod(const google::protobuf::MethodDescriptor* method,
                    google::protobuf::RpcController* controller,
                    const google::protobuf::Message* request,
                    google::protobuf::Message*response,
                    google::protobuf::Closure* done) ;
    
};