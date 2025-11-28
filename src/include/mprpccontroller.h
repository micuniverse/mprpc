#pragma once
#include <google/protobuf/service.h>
#include <string>

class MprpcController : public google::protobuf::RpcController
{
public:
    MprpcController();

    // 重置
    void Reset();
    // 是否失败
    bool Failed() const;
    // 返回错误文本信息
    std::string ErrorText() const;
    // 设置失败状态
    void SetFailed(const std::string &reason);


    //具体未实现的功能
    // 是否已经取消
    bool IsCanceled() const;//承诺该函数不会修改当前对象的任何成员变量。
    // 设置失败状态
    void StartCancel();
    // 设置失败状态的回调函数
    void NotifyOnCancel(google::protobuf::Closure *callback);

private:
    bool m_failed = false; // 是否失败
    std::string m_errText; // 错误信息描述
};