#pragma once
#include <cstdint>
#include "Register.hpp"
#include "PIN.hpp"
#include "hardware/clocks.h"
#include "hardware/gpio.h"

namespace mf{
    enum class Channel{
        A = 0,
        B = 1,
    };
    class PWM : public Pin{
    private:
    uint8_t slice_num{};
    Channel channel{};
    double div = 1;
    uint16_t TOP = 0;
    bool b_freq = false;
    public:
        PWM() : Pin(0){
            valid = false;
        }
        PWM(uint8_t pin): Pin(pin){
            if(valid){
                if (pin_number%2 == 0){
                    channel = Channel::A;
                }else{
                    channel = Channel::B;
                }
                slice_num = (pin_number/2)%8;
                gpio_set_function(pin_number, GPIO_FUNC_PWM);
            }
        }
        bool PWM_Enable(){
            if (!b_freq){
                return false;
            }
            if(valid){
                mf::hardware::Register pwm(0);
                
                if(!pwm.pwmaddr(slice_num, mf::hardware::MF_PWM_CSR)){
                    return false;
                }
                if(!pwm.write(pwm.read() | (1u<<0))){
                    return false;
                }
                return true;
            }else{
                return false;
            }

        }
        bool PWM_Disable(){
            if (!b_freq){
                return false;
            }
            if(valid){
                mf::hardware::Register pwm(0);
                
                if(!pwm.pwmaddr(slice_num, mf::hardware::MF_PWM_CSR)){
                    return false;
                }
                if(!pwm.write(pwm.read() | ~(1u<<0))){
                    return false;
                }
                return true;
            }else{
                return false;
            }

        }
        bool PWM_Frequency(uint64_t frequency){
            double calc_TOP = 0.0;
            double new_div = 1.0;
            b_freq = false;
            if (!valid || frequency == 0 ){
                return false;
            }
            while(true){
                if (new_div > 255.9375){
                    break;
                }
                calc_TOP = clock_get_hz(clk_sys)/(frequency*new_div) - 1;
                if(calc_TOP > 65534){
                    new_div += 0.0625;
                    continue;
                }else{
                    break;
                }
            }
            if (new_div <= 255.9375 && calc_TOP <= 65534 && calc_TOP >= 0){
                mf::hardware::Register pwm(0);
                if(!pwm.pwmaddr(slice_num, mf::hardware::MF_PWM_DIV)){
                    return false;
                }
                if(!pwm.write(new_div*16)){
                    return false;
                }
                if(!pwm.pwmaddr(slice_num, mf::hardware::MF_PWM_TOP)){
                    return false;
                }
                uint16_t new_TOP = static_cast<uint16_t>(calc_TOP);
                if(!pwm.write(new_TOP)){
                    return false;
                }
                TOP = new_TOP;
                div = new_div;
                b_freq = true;
                return true;
            }
            b_freq = false;
            return false;
        }
        bool PWM_SetDutyCycle(uint8_t percent){
            if (!b_freq){
                return false;
            }
            if (!valid || percent > 100){
                return false;
            }
            uint16_t CC = (((TOP+1)*percent)/100);
            mf::hardware::Register pwm(0);
            if(!pwm.pwmaddr(slice_num, mf::hardware::MF_PWM_CC)){
                return false;
            }
            uint32_t value = pwm.read();
            if (channel == mf::Channel::A){
                value = (value & 0xFFFF0000u) | CC;
                if(!pwm.write(value)){
                    return false;
                }
            }else{
                value = (value & 0x0000FFFF) | (static_cast<uint32_t>(CC) << 16);
                if(!pwm.write(value)){
                    return false;
                }
            }
            return true;
        }
    };
}