cmake_minimum_required(VERSION 3.10)
project(blink C CXX ASM)

add_library(timer STATIC src/timer.cpp)
target_include_directories(timer PUBLIC ./src/)
target_compile_options(timer PRIVATE -Wall -Wextra -Werror)
target_include_directories(timer PRIVATE cmsis/)

add_library(uart STATIC src/uart.cpp)
target_include_directories(uart PUBLIC ./src/)
target_compile_options(uart PRIVATE -Wall -Wextra -Werror)
target_include_directories(uart PRIVATE cmsis/)

add_library(i2c STATIC src/i2c.cpp)
target_include_directories(i2c PUBLIC ./src/)
target_compile_options(i2c PRIVATE -Wall -Wextra -Werror)
target_include_directories(i2c PRIVATE cmsis/)

add_library(ring_buffer STATIC src/ring_buffer.cpp)
target_include_directories(ring_buffer PUBLIC ./src/)
target_compile_options(ring_buffer PRIVATE -Wall -Wextra -Werror)

add_executable(test src/main.cpp cmsis/startup_stm32f303xc.s cmsis/system_stm32f3xx.c)
target_compile_options(test PRIVATE -Wall -Wextra -Werror)
target_include_directories(test PRIVATE cmsis/)
target_link_libraries(test timer uart i2c ring_buffer)

if(NOT CMAKE_CROSSCOMPILING)
    target_compile_options(test PRIVATE -fsanitize=address,undefined)
    target_link_options(test PRIVATE -fsanitize=address,undefined)
else()
    target_link_options(test PRIVATE -T${CMAKE_SOURCE_DIR}/cmsis/stm32f303.ld)
endif()
