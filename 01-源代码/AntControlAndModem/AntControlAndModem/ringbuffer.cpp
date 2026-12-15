#include "ringbuffer.h"
#include <cstring>

RingBuffer::RingBuffer(uint32_t capacity)
    : m_capacity(capacity)

{
   // m_buffer = new uint8_t[capacity]; // 分配固定大小内存
    if (m_capacity == 0) {
    //  qWarning() << "RingBuffer capacity is 0, fallback to default 1MB";
           m_buffer = new uint8_t[1024 * 1024];
       } else {
           m_buffer = new uint8_t[m_capacity];
       }
}

RingBuffer::~RingBuffer()
{
    delete[] m_buffer; // 释放内存
}

uint32_t RingBuffer::write(const uint8_t *data, uint32_t len)
{   QMutexLocker  locker(&m_mutex); // 自动加锁/解锁，线程安全

       if (isEmpty()) {
           m_head = m_tail = 0; // 空缓冲区重置指针，优化判断效率
       }

       const uint32_t freeSize = m_capacity - usedSize();
       uint32_t writeLen = qMin(len, freeSize); // 实际可写入长度（不超过剩余空间）
       if (writeLen == 0) return 0;

       // 分两段写入：尾部连续空间 + 头部循环空间（环形缓冲区核心逻辑）
       const uint32_t tailToEnd = m_capacity - m_tail;
       if (writeLen <= tailToEnd) {
           memcpy(m_buffer + m_tail, data, writeLen);
           m_tail = (m_tail + writeLen) % m_capacity;
       } else {
           memcpy(m_buffer + m_tail, data, tailToEnd);
           memcpy(m_buffer, data + tailToEnd, writeLen - tailToEnd);
           m_tail = writeLen - tailToEnd;
       }

       return writeLen;
  //  QMutexLocker locker(&m_mutex);
//    if (isEmpty())
//    {
//        m_head = m_tail = 0; // 空缓冲区时重置指针
//    }

//    uint32_t writeLen = 0;
//    const uint32_t freeSize = m_capacity - usedSize();
//    writeLen = qMin(len, freeSize); // 实际可写入长度（不超过剩余空间）

//    if (writeLen == 0)
//        return 0; // 缓冲区满，写入0字节

//    // 分两种情况写入：1. 尾指针到缓冲区末尾有连续空间；2. 需循环到缓冲区开头
//    const uint32_t tailToEnd = m_capacity - m_tail;
//    if (writeLen <= tailToEnd)
//    {
//        // 情况1：连续空间足够，直接拷贝
//        memcpy(m_buffer + m_tail, data, writeLen);
//        m_tail = (m_tail + writeLen) % m_capacity; // 循环更新尾指针
//    }
//    else
//    {
//        // 情况2：先写满尾部剩余空间，再写头部
//        memcpy(m_buffer + m_tail, data, tailToEnd);
//        memcpy(m_buffer, data + tailToEnd, writeLen - tailToEnd);
//        m_tail = writeLen - tailToEnd; // 尾指针指向头部已写位置
//    }

//    return writeLen;
}

uint32_t RingBuffer::read(uint8_t *data, uint32_t maxLen)
{
    QMutexLocker locker(&m_mutex);
    if (isEmpty())
        return 0; // 缓冲区空，读取0字节

    uint32_t readLen = qMin(maxLen, usedSize()); // 实际可读取长度（不超过已用空间）
    const uint32_t headToEnd = m_capacity - m_head;

    if (readLen <= headToEnd)
    {
        // 情况1：连续空间足够，直接拷贝
        memcpy(data, m_buffer + m_head, readLen);
        m_head = (m_head + readLen) % m_capacity; // 循环更新头指针
    }
    else
    {
        // 情况2：先读满头部剩余空间，再读尾部
        memcpy(data, m_buffer + m_head, headToEnd);
        memcpy(data + headToEnd, m_buffer, readLen - headToEnd);
        m_head = readLen - headToEnd; // 头指针指向尾部已读位置
    }

    // 读取后若为空，重置指针（可选，优化判断效率）
    if (isEmpty())
        m_head = m_tail = 0;

    return readLen;
}

void RingBuffer::clear()
{
    QMutexLocker locker(&m_mutex);
    m_head = m_tail = 0; // 重置指针即清空（无需实际擦除数据）
}

uint32_t RingBuffer::usedSize() const
{
    QMutexLocker locker(const_cast<QRecursiveMutex*>(&m_mutex));
      if (m_head == m_tail)
          return isFull() ? m_capacity : 0; // 指针相等时，要么满要么空
      return (m_tail > m_head) ? (m_tail - m_head) : (m_capacity - m_head + m_tail);
}

uint32_t RingBuffer::capacity() const
{
    return m_capacity; // 容量固定，直接返回
}

bool RingBuffer::isEmpty() const
{
    QMutexLocker locker(const_cast<QRecursiveMutex*>(&m_mutex));
        return (m_head == m_tail) && !isFull();
}

bool RingBuffer::isFull() const
{
    // 关键修复：将QMutex*改为QRecursiveMutex*，与m_mutex类型匹配
       QMutexLocker locker(const_cast<QRecursiveMutex*>(&m_mutex));
       return (m_tail + 1) % m_capacity == m_head; // 尾指针+1等于头指针，视为满（留1字节区分满/空）;
}
