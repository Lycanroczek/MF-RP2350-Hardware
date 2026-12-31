#pragma once
#include <cstdint>

namespace mf{
    class Pin{
    protected:
        uint8_t pin_number;
        bool valid = false;
    public:
        Pin(): pin_number(0){
            valid = false;
        }
        Pin(uint8_t pin): pin_number(pin){
            if (pin > 29){
                valid = false;
            } 
            else{
                valid = true;
            }
        }
        virtual ~Pin() = default;
    };
}