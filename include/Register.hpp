#pragma once
#include <cstdint>

namespace mf{
    namespace hardware{
        constexpr uintptr_t MF_SIO_BASE = 0xd0000000;
        constexpr uintptr_t MF_GPIO_OUT = 0xd0000010;
        constexpr uintptr_t MF_GPIO_IN = 0xd0000004;
        constexpr uintptr_t MF_GPIO_OUT_SET = 0xd0000018;
        constexpr uintptr_t MF_GPIO_OUT_CLR = 0xd0000020;
        constexpr uintptr_t MF_GPIO_OE = 0xd0000030;
        constexpr uintptr_t MF_GPIO_OE_SET = 0xd0000038;
        constexpr uintptr_t MF_GPIO_OE_CLR = 0xd0000040;
        constexpr uintptr_t MF_PWM_BASE = 0x400A8000;
        constexpr uintptr_t MF_PWM_CSR = 0x00;
        constexpr uintptr_t MF_PWM_DIV = 0x04;
        constexpr uintptr_t MF_PWM_CTR = 0x08;
        constexpr uintptr_t MF_PWM_CC = 0x0C;
        constexpr uintptr_t MF_PWM_TOP = 0x10;
        constexpr uintptr_t MF_ADC_BASE = 0x400a0000;
        constexpr uintptr_t MF_ADC_CS = 0x00;
        constexpr uintptr_t MF_ADC_RESULT = 0x04;
        class Register {
        private:
            uintptr_t address {};

        public:
            Register() : address(0){}
            Register(uintptr_t addr) : address(addr){}
            uint32_t read(){
                if (address == 0){
                    return 0;
                }
                volatile uint32_t *reg = reinterpret_cast <volatile uint32_t*>(address);
                return *reg;
            }
            bool write(uint32_t value){
                if (address == 0){
                    return false;
                }
                volatile uint32_t *reg = reinterpret_cast <volatile uint32_t*>(address);
                *reg = value;
                return true;
            }
            bool pwmaddr(uint8_t slice_num, uint32_t offset){
                if (slice_num >7){
                    return false;
                }
                if (offset != MF_PWM_CSR && offset != MF_PWM_DIV && offset != MF_PWM_CTR && offset != MF_PWM_CC && offset != MF_PWM_TOP ){
                    return false;
                }
                address = MF_PWM_BASE + slice_num*0x14 + offset;
                return true;
            }
            bool adcaddr(uint32_t offset){
                if (offset != MF_ADC_CS && offset != MF_ADC_RESULT){
                    return false;
                }
                address = MF_ADC_BASE + offset;
                return true;
            }
        };
    }
}