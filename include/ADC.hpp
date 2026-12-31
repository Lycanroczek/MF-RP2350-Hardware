#pragma once
#include <cstdint>
#include "PIN.hpp"
#include "Register.hpp"
#include "hardware/adc.h"
#include "pico/time.h"
#include <ostream>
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
    public:
        ADC() : Pin(26){
            valid = false;
        }
        ADC(uint8_t pin): Pin(pin){
            if(valid && pin >= 26){
                channel = static_cast<ADC_channel>(pin - 26);
                adc_gpio_init(pin_number);
            }else{
                valid = false;
            }
        }
        bool ADC_Init(){
            if(valid){
                adc_init();
                return true;
            }else{
                return false;
            }
        }
        bool ADC_SelectChannel(){
            if (valid){
                mf::hardware::Register adc(0);
                adc.adcaddr(mf::hardware::MF_ADC_CS);
                adc.write((adc.read() & ~(0b1111<<12))| (static_cast<uint32_t>(channel) << 12));
                return true;
            }else{
                return false;
            }
        }
        bool ADC_StartConversion(){
            if(valid){
                mf::hardware::Register adc(0);
                adc.adcaddr(mf::hardware::MF_ADC_CS);
                adc.write(adc.read() | 1u<<2);
                return true;
            }else{
                return false;
            }
        }
        bool ADC_WaitForConversion(){
            if(!valid){
                return false;
            }
            uint32_t start = time_us_32();
            mf::hardware::Register adc(0);
            adc.adcaddr(mf::hardware::MF_ADC_CS);
            while ((time_us_32() - start) < 1000){
                if ((adc.read()>>8 & 1) == 0){
                    break;
                }
            }
                
            if (((adc.read()>>8 & 1) != 0)){
                return false;
            }
                
            while ((time_us_32()-start) < 1000){
                if((adc.read()>>8 & 1) != 0){
                    return true;
                }
            }
            return false;
        }
        float ADC_Read() const{
            if (!valid){
                return 0;
            }
            mf::hardware::Register adc(0);
            adc.adcaddr(mf::hardware::MF_ADC_RESULT);
            uint32_t result = adc.read() & 0b111111111111;
            return (result*3.3/4095);
        }
        friend std::ostream& operator<<(std::ostream& os, const ADC& adc){
            if (adc.valid){
                os << adc.ADC_Read() << " V" << std::endl;
            }   
            return os;
        }
    };
}