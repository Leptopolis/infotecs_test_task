cmake_minimum_required(VERSION 3.10)
project(stm32_tests)

# Путь к Google Test (подмодуль)
set(GTEST_ROOT ${CMAKE_SOURCE_DIR}/googletest)
add_subdirectory(${GTEST_ROOT} ${CMAKE_BINARY_DIR}/googletest_build)

# Пути к исходникам тестируемых модулей
set(SRC_DIR ${CMAKE_SOURCE_DIR}/../Src)
set(INC_DIR ${CMAKE_SOURCE_DIR}/../Inc)

# Тестируемые модули (чистая логика)
set(TEST_SRCS
    ${SRC_DIR}/crc.c
    ${SRC_DIR}/data_buffer.c
    ${SRC_DIR}/protocol.c
)

# Моки
set(MOCK_SRCS
    ${CMAKE_SOURCE_DIR}/mock_spi_comm.cpp
    ${CMAKE_SOURCE_DIR}/mock_freertos.cpp
)

# Тестовые файлы
set(TEST_CPPS
    ${CMAKE_SOURCE_DIR}/test_crc.cpp
    ${CMAKE_SOURCE_DIR}/test_data_buffer.cpp
)

# Исполняемый файл
add_executable(stm32_tests
    ${TEST_SRCS}
    ${MOCK_SRCS}
    ${TEST_CPPS}
)

# Подключаем заголовки
target_include_directories(stm32_tests PRIVATE ${INC_DIR})
target_include_directories(stm32_tests PRIVATE ${CMAKE_SOURCE_DIR})

# Линкуем Google Test (собранный из подмодуля)
target_link_libraries(stm32_tests gtest gtest_main)

# Для C++11 (нужен для Google Test)
set_target_properties(stm32_tests PROPERTIES CXX_STANDARD 11)

# Включаем поддержку потока (для pthread, если используется)
find_package(Threads REQUIRED)
target_link_libraries(stm32_tests Threads::Threads)