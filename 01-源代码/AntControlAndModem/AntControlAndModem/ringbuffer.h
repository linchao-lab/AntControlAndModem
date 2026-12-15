#ifndef RINGBUFFER_H
#define RINGBUFFER_H

#include <QRecursiveMutex>
#include <QByteArray>
#include <cstdint>

class RingBuffer
{
public:
    explicit RingBuffer(uint32_t capacity = 1024 * 1024); // 默认1MB缓冲区
    ~RingBuffer();

    // 写入数据到环形缓冲区
    uint32_t write(const uint8_t *data, uint32_t len);
    // 从环形缓冲区读取数据
    uint32_t read(uint8_t *data, uint32_t maxLen);

    // 清空缓冲区
    void clear();
    // 获取当前已使用字节数
    uint32_t usedSize() const;
    // 获取缓冲区总容量
    uint32_t capacity() const;
    // 判断缓冲区是否为空
    bool isEmpty() const;
    // 判断缓冲区是否已满
    bool isFull() const;

private:
    const uint32_t m_capacity;  // 缓冲区总容量（固定，初始化后不可改）
    uint8_t *m_buffer=nullptr;          // 实际存储数据的数组
    volatile uint32_t m_head=0;   // 读取指针（下一个要读取的位置）
    volatile uint32_t m_tail=0;   // 写入指针（下一个要写入的位置）
    mutable QRecursiveMutex m_mutex;             // 线程安全互斥锁
};

#endif // RINGBUFFER_H
