# Float USART3 pins on PB10/PB11 (STM32F1)
set $crh = *(unsigned int*)0x40010C04
set *(unsigned int*)0x40010C04 = ($crh & ~(0xFu<<8) & ~(0xFu<<12))