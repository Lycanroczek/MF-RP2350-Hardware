#pragma once
#include <cstdint>
#include "PIN.hpp"
#include "Register.hpp"
#include "hardware/adc.h"
#include "pico/time.h"
#include <stdexcept>

/*

*/
namespace mf{
    enum class ADC_channel{
        ADC0 = 0,
        ADC1 = 1,
        ADC2 = 2,
        ADC3 = 3,
    };

    class ADC : public Pin{
    private:
    ADC_channel channel{};
    bool initialized = false;
    public:
        ADC() : ADC(26){}
        ADC(uint8_t pin): Pin(pin){
            if(pin >= 26){
                channel = static_cast<ADC_channel>(pin - 26);
            }else{
                throw std::invalid_argument("ADC Pin invalid\n");
            }
        }
        bool ADC_Init(){
            adc_init();
            adc_gpio_init(pin_number);
            initialized = true;
            return true;
        }
        bool ADC_SelectChannel(){
            if (initialized){
                mf::hardware::Register adc(0);
                if (adc.adcaddr(mf::hardware::MF_ADC_CS)){
                    if(adc.write((adc.read() & ~(0b1111 << 12))| (static_cast<uint32_t>(channel) << 12))){
                        return true;
                    }else{
                        return false;
                    }
                }else{
                    return false;
                }
            }else{
                return false;
            }
        }
        bool ADC_StartConversion(){
            if (initialized){
                mf::hardware::Register adc(0);
                if(adc.adcaddr(mf::hardware::MF_ADC_CS)){
                    if(adc.write(adc.read() | 1u << 2)){
                        return true;
                    }else{
                        return false;
                    }
                }else{
                    return false;
                }
            }else{
                return false;
            }
        }
        bool ADC_WaitForConversion(){
            if(initialized){
                uint32_t start = time_us_32();
                mf::hardware::Register adc(0);
                if(!adc.adcaddr(mf::hardware::MF_ADC_CS)){
                    return false;
                }
                while((time_us_32() - start) < 1000){
                    if((adc.read() & (1u << 8)) != 0){
                        return true;
                    }
                }
                return false;
            }else{
                return false;
            }
        }
        float ADC_Read() const{
            if(initialized){
                mf::hardware::Register adc(0);
                if(!adc.adcaddr(mf::hardware::MF_ADC_RESULT)){
                    return 10000;
                }
                uint32_t result = adc.read() & 0b111111111111;
                return (result*3.3/4095);
            }else{
                return 10000;
            }
        }
    };
}