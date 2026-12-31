#include <iostream>
#include <cstdint>
#include "GPIO.hpp"
#include "PWM.hpp"
#include "ADC.hpp"
#include "pico/stdlib.h"

int main(){
    std::cout << 0xd000000 + 0x00000010 << std::endl;
    std::cout << 0xd000000 + 0x00000010 << std::endl;
    return 0;
}