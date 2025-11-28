
#include "engine/registers.h"
#include "engine/condition_flags.h"

void update_flags(uint16_t r)
{
    if (reg[r] == 0)
    {
        reg[R_COND] = FL_ZRO;
    }
    else if (reg[r] >> 15)
    {
        reg[R_COND] = FL_NEG;
    }
    else
    {
        reg[R_COND] = FL_POS;
    }
}
uint8_t extract_bits(uint8_t instr, int start_bit, int num_bits);
uint16_t extract_bits(uint16_t instr, int start_bit, int num_bits)
{
    return (instr >> start_bit) & ((1 << num_bits) - 1);
}

uint16_t sign_extend(uint16_t bits, int bit_count)
{
    // grabs first bit | sign extends if negative | uint16 coerces it to 16 if pos
    return ((bits >> (bit_count - 1)) & 1) ? bits | (0xFFFF << bit_count) : bits;
}

uint16_t swap16(uint16_t x)
{
    return static_cast<uint16_t>((x << 8) | (x >> 8));
}