
cmake_minimum_required(VERSION 3.13) #Minimalna wersja Cmake

set(PICO_BOARD pico2) # Ustawiam PICO_BOARD na pico2 które posiadam
set(CMAKE_C_STANDARD 11) #C w standardzie C11
set(CMAKE_CXX_STANDARD 23) # C++ w standardzie C++23
set(CMAKE_CXX_STANDARD_REQUIRED ON) # Ma użyć w tym standardzie a nie starszego

include(pico_sdk_import.cmake) # Dołączam PicoSDK

project(MF_RP2350-Hardware C CXX ASM) # Definicje projektu Nazwa Dołączamy C, c++, i asemblerra

set(PICO_CXX_ENABLE_EXCEPTIONS 1) # Włączam obsługe wyjątków
pico_sdk_init() # Inicjalizacja konfiguracji SDK

add_executable(MF_RP2350-Hardware # Zbuduj program wykonywalny o nazwie MF_RP2350-Hardware
    src/main.cpp
)

pico_enable_stdio_usb(MF_RP2350-Hardware 1)
pico_enable_stdio_uart(MF_RP2350-Hardware 0)

target_include_directories(MF_RP2350-Hardware PRIVATE # Szukaj plików nagłówkowych
    ${CMAKE_CURRENT_LIST_DIR}/include
)

target_link_libraries(MF_RP2350-Hardware # Łącz pliki obiektowe i potrzebne biblioteki w jeden program
    pico_stdlib
    hardware_gpio
    hardware_clocks
    hardware_adc
)

pico_add_extra_outputs(MF_RP2350-Hardware) # Generuj dodatkowe formaty plików wynikowych takie jak .urf2 .bin .hex
