
#include <conio.h>
#include "engine/registers.h"
#include "engine/memory.h"

void mem_write(uint16_t address, uint16_t val)
{
    memory[address] = val;
}

uint16_t mem_read(uint16_t address)
{
    if (address == MR_KBSR)
    {
        memory[MR_KBSR] = _kbhit() ? 0x8000 : 0x0000;
        return memory[MR_KBSR];
    }
    if (address == MR_KBDR)
    {
        if (_kbhit())
        {
            int ch = _getch();
            uint16_t v = static_cast<uint16_t>(static_cast<unsigned char>(ch)) & 0x00FF;
            memory[MR_KBDR] = v;
            memory[MR_KBSR] = 0x0000;
            return v;
        }
        return memory[MR_KBDR];
    }
    return memory[address];
}