#pragma once
#include<cstdint>
#include"ring_buffer.h"

extern "C" void USART1_IRQHandler(void) noexcept;

class uart{
    friend void ::USART1_IRQHandler(void);
    public:
        static void init(uint32_t baudrate = 115200) noexcept;
        static void writeByte(uint8_t byte) noexcept;
        static void write(const char* str) noexcept;
        static void writeInt(int32_t val) noexcept;
        static bool available() noexcept;
        static bool lineReady() noexcept;
        static void read(RingBuffer& str) noexcept;
        static int32_t parseInt() noexcept;
    private:
        static inline RingBuffer buff{};
        static inline volatile bool lineFlag = false;
};
