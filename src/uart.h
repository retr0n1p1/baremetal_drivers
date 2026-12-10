#pragma once
#include<cstdint>

class uart{
    public:
        static void init(uint32_t baudrate = 115200) noexcept;
        static void writeByte(uint8_t byte) noexcept;
        static void write(const char* str) noexcept;
        static void writeInt(int32_t val) noexcept;
        static bool available() noexcept;
        static bool readByte(uint8_t& byte) noexcept;
};
