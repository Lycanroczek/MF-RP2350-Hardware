#pragma once
#include <cstdint>
#include "Register.hpp"
#include "PIN.hpp"
#include "hardware/gpio.h"

namespace mf{
    enum class Direction {
        INPUT = 0,
        OUTPUT = 1,
    };
    enum class Level {
        LOW = 0,
        HIGH = 1,
    };
    enum class Resistor {
        NONE = 0,
        PULL_UP = 1,
        PULL_DOWN = 2,
    };
    class GPIO : public Pin{
    public:
        GPIO() : Pin(0){}
        GPIO(uint8_t pin) : Pin(pin){
            gpio_set_function(pin, GPIO_FUNC_SIO);
        }
        bool GPIO_SetDirection(Direction direction){
            if (direction != Direction::INPUT && direction != Direction::OUTPUT){
                return false;
            }
            if (direction == Direction::INPUT){
                mf::hardware::Register input(mf::hardware::MF_GPIO_OE_CLR);
                if(!input.write(1u<<pin_number)){
                    return false;
                }
            }else if(direction == Direction::OUTPUT){
                mf::hardware::Register output(mf::hardware::MF_GPIO_OE_SET);
                if(!output.write(1u<<pin_number)){
                    return false;
                }
            }
            return true;
            }
        bool GPIO_SetLevel(Level level){
            if (level != Level::HIGH && level != Level::LOW){
                return false;
            }
            if (level == Level::LOW){
                mf::hardware::Register low(mf::hardware::MF_GPIO_OUT_CLR);
                if(!low.write(1u<<pin_number)){
                    return false;
                }
            }else if(level == Level::HIGH){
                mf::hardware::Register high(mf::hardware::MF_GPIO_OUT_SET);
                if(!high.write(1u<<pin_number)){
                    return false;
                }
            }
                return true;
        }
        bool GPIO_SetPull(Resistor pull){
            if(pull != Resistor::NONE && pull != Resistor::PULL_DOWN && pull != Resistor::PULL_UP){
                return false;
            }
            if (pull == Resistor::PULL_UP){
                gpio_pull_up(pin_number);
            }else if(pull == Resistor::PULL_DOWN){
                gpio_pull_down(pin_number);
            }else{
                gpio_disable_pulls(pin_number);
            }
            return true;
        }
    };
}