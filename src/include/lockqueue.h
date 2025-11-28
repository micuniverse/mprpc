#pragma once
#include <queue>
#include <thread>
#include <mutex>              //linux里是pthread_mutex_t
#include <condition_variable> //linux里是pthread_cond_t

// 异步写日志的日志队列
//模版代码不能有.cc文件，必须全部写在.h文件中
template <typename T>
class LockQueue
{
public:
    //多个worker线程都会往队列里写数据
    void Push(const T &data)
    {
        std::lock_guard<std::mutex> lock(m_mutex);
        m_queue.push(data);
        m_condvariable.notify_one(); //通知阻塞的消费者线程
    }

    //专门的写日志线程,只有一个，从队列里读数据
    T Pop()
    {
        std::unique_lock<std::mutex> lock(m_mutex);
        //如果队列为空，阻塞等待
        while (m_queue.empty())
        {
            m_condvariable.wait(lock); //锁在unique上 
        }
        
        T data = m_queue.front();
        m_queue.pop();
        return data;
    }

private:
    std::queue<T> m_queue;                  // 队列
    std::mutex m_mutex;                     // 互斥锁
    std::condition_variable m_condvariable; // 条件变量
};
