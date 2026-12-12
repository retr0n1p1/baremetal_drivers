#pragma once
#include<cstdint>
#include<cstddef>
class RingBuffer{
    public:
        bool push(uint8_t byte);
        bool pop(uint8_t& out);
        bool isEmpty() const noexcept;
        bool contains(uint8_t byte) const noexcept;
        void clear() noexcept;
    private:
        static constexpr size_t cap = 64;
        uint8_t buffer[cap];
        volatile size_t begin = 0;
        volatile size_t end = 0;
};
