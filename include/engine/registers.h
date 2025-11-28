#pragma once
#include <cstdint>

// general purpose registers
enum
{
    R_R0 = 0,
    R_R1,
    R_R2,
    R_R3,
    R_R4,
    R_R5,
    R_R6,
    R_R7,
    R_PC,
    R_COND,
    R_COUNT,
};
// memory specific registers
// kbsr=key has been pressed, kbdr=key that was pressed
enum
{
    VRAM_START = 0xBE00,
    VRAM_END = 0xFE00
};
enum
{
    MR_KBSR = 0xFE00,
    MR_KBDR = 0xFE02
};
extern uint16_t reg[R_COUNT];
