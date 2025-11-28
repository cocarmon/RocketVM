#pragma once
#include <cstdint>

void handle_interrupt(int /*signal*/);
void restore_input_buffering();
void disable_input_buffering();

uint16_t check_key();
