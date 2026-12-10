#pragma once
#include<cstdint>

class i2c{
    public:
        static void init() noexcept;
        static bool writeReg(uint8_t dev_addr, uint8_t reg_addr, uint8_t data) noexcept;
        static bool readReg(uint8_t dev_addr, uint8_t reg_addr, uint8_t* data, uint8_t len) noexcept; 
};

class mpu{
    public:
        struct RawImuData{
            int16_t ax, ay, az;
            int16_t temp;
            int16_t gx, gy, gz;
        };
        static bool init() noexcept;
        static bool readRaw(RawImuData& out) noexcept;
};
