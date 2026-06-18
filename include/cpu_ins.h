#ifndef CPU_INS_H
#define CPU_INS_H

// Control
#define NIL    0x00
#define HLT    0xFF
#define SKP    0xEE

// IO
#define LDA_IM 0xA1
#define LDA_ZP 0xA2

#define LDX_IM 0xB1
#define LDX_ZP 0xB2

#define LDY_IM 0xC1
#define LDY_ZP 0xC2

#define STA_IM 0xA3
#define STA_ZP 0xA4

#define STX_IM 0xB3
#define STX_ZP 0xB4

#define STY_IM 0xC3
#define STY_ZP 0xC4

#define TAX    0xAB
#define TXA    0xBA

#define TAY    0xAC
#define TYA    0xCA

// Arithmetic
#define ADC_IM 0xA5
#define ADC_ZP 0xA7

#define SBC_IM 0xA6
#define SBC_ZP 0xA8

#define INA    0xA9
#define INX    0xB9
#define INY    0xC9

#endif
