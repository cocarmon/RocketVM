#pragma once
#include <cstdint>

uint16_t sign_extend(uint16_t bits, int bit_count);
uint16_t swap16(uint16_t x);

uint16_t extract_bits(uint16_t instr, int start_bit, int num_bits);
void update_flags(uint16_t r);
