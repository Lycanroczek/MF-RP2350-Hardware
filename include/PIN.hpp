#pragma once
#include <cstdint>
#include <stdexcept>

namespace mf{
    class Pin{
    protected:
        uint8_t pin_number;
    public:
        Pin(): pin_number(0){}
        Pin(uint8_t pin): pin_number(pin){
            if (pin > 29){
                throw std::invalid_argument("Invalid Pin number\n");
            } 
        }
        virtual ~Pin() = default;
    };
}