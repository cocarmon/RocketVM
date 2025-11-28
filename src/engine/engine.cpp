#include <string>
#include <cstdio>
#include <cstdint>
#include <cstdlib>
#include <iostream>
#include <signal.h>
#include <fstream>
#include <filesystem>

#include "engine/memory.h"
#include "engine/opcodes.h"
#include "engine/trap_codes.h"
#include "engine/memory_access.h"
#include "engine/condition_flags.h"
#include "engine/bit_manipulation.h"
#include "engine/registers.h"
#include "windows_platform.h"

void engine()
{

    signal(SIGINT, handle_interrupt);
    disable_input_buffering();
    int running = 1;
    reg[R_PC] = 0x3000;
    reg[R_COND] = FL_ZRO;

    while (running)
    {

        uint16_t instr = mem_read(reg[R_PC]++);
        uint8_t op_code = instr >> 12;
        switch (op_code)
        {
        case OP_ADD:
        {
            uint8_t register0 = extract_bits(instr, 9, 3);
            uint8_t register1 = extract_bits(instr, 6, 3);
            uint8_t immediate_flag = extract_bits(instr, 5, 1);

            if (immediate_flag)
            {
                int16_t imm5 = sign_extend(extract_bits(instr, 0, 5), 5);
                reg[register0] = static_cast<uint16_t>(reg[register1] + imm5);
            }
            else
            {
                uint8_t register2 = extract_bits(instr, 0, 3);
                reg[register0] = static_cast<uint16_t>(reg[register1] + reg[register2]);
            }
            update_flags(register0);
        }
        break;
        case OP_AND:
        {

            uint8_t register0 = extract_bits(instr, 9, 3);
            uint8_t register1 = extract_bits(instr, 6, 3);
            uint8_t immediate_flag = extract_bits(instr, 5, 1);

            if (immediate_flag)
            {
                int16_t imm5 = sign_extend(extract_bits(instr, 0, 5), 5);
                reg[register0] = static_cast<uint16_t>(reg[register1] & imm5);
            }
            else
            {
                uint8_t register2 = extract_bits(instr, 0, 3);
                reg[register0] = static_cast<uint16_t>(reg[register1] & reg[register2]);
            }
            update_flags(register0);
        }
        break;
        case OP_NOT:
        {
            uint8_t dr = extract_bits(instr, 9, 3);             // bits 11..9
            uint8_t sr = extract_bits(instr, 6, 3);             // bits 8..6
            reg[dr] = static_cast<uint16_t>(~reg[sr]) & 0xFFFF; // 16-bit complement
            update_flags(dr);                                   // set N/Z/P from reg[dr]
        }
        break;
        case OP_BR:
        {

            uint8_t n = extract_bits(instr, 11, 1);
            uint8_t z = extract_bits(instr, 10, 1);
            uint8_t p = extract_bits(instr, 9, 1);

            uint8_t allow =
                (n ? FL_NEG : 0) |
                (z ? FL_ZRO : 0) |
                (p ? FL_POS : 0);

            if (reg[R_COND] & allow)
            {
                uint16_t pc_offset = sign_extend(extract_bits(instr, 0, 9), 9);
                reg[R_PC] = reg[R_PC] + pc_offset;
            }
        }
        break;
        case OP_JMP:
        {

            uint8_t register0 = extract_bits(instr, 6, 3);
            reg[R_PC] = reg[register0];
        }
        break;
        case OP_JSR:
        {
            reg[R_R7] = reg[R_PC];
            uint8_t mode = extract_bits(instr, 11, 1);

            if (mode)
            {
                uint16_t pc_offset = sign_extend(extract_bits(instr, 0, 11), 11);
                reg[R_PC] = reg[R_PC] + pc_offset;
            }
            else
            {
                uint16_t register0 = extract_bits(instr, 6, 3);
                reg[R_PC] = reg[register0];
            }
        }
        break;
        case OP_LD:
        {

            uint8_t register0 = extract_bits(instr, 9, 3);
            uint16_t pc_offset = sign_extend(extract_bits(instr, 0, 9), 9);
            reg[register0] = mem_read(reg[R_PC] + pc_offset);
            update_flags(register0);
        }
        break;
        case OP_LDI:
        {

            uint8_t register0 = extract_bits(instr, 9, 3);
            uint16_t pc_offset = sign_extend(extract_bits(instr, 0, 9), 9);

            reg[register0] = mem_read(mem_read(reg[R_PC] + pc_offset));
            update_flags(register0);
        }

        break;
        case OP_LDR:
        {
            uint8_t register0 = extract_bits(instr, 9, 3);
            uint8_t registerb = extract_bits(instr, 6, 3);
            uint16_t offset = sign_extend(extract_bits(instr, 0, 6), 6);

            reg[register0] = mem_read(reg[registerb] + offset);
            update_flags(register0);
        }
        break;
        case OP_LEA:
        {
            uint8_t register0 = extract_bits(instr, 9, 3);
            uint16_t pc_offset = sign_extend(extract_bits(instr, 0, 9), 9);
            reg[register0] = reg[R_PC] + pc_offset;
            update_flags(register0);
        }
        break;
        case OP_ST:
        {
            uint8_t register0 = extract_bits(instr, 9, 3);
            uint16_t pc_offset = sign_extend(extract_bits(instr, 0, 9), 9);
            mem_write(reg[R_PC] + pc_offset, reg[register0]);
        }
        break;
        case OP_STI:
        {
            uint8_t register0 = extract_bits(instr, 9, 3);
            uint16_t pc_offset = sign_extend(extract_bits(instr, 0, 9), 9);
            mem_write(mem_read(reg[R_PC] + pc_offset), reg[register0]);
        }
        break;
        case OP_STR:
        {
            uint8_t register0 = extract_bits(instr, 9, 3);
            uint8_t register1 = extract_bits(instr, 6, 3);
            uint16_t offset = sign_extend(extract_bits(instr, 0, 6), 6);
            mem_write(reg[register1] + offset, reg[register0]);
        }
        break;
        case OP_TRAP:
        {
            reg[R_R7] = reg[R_PC];
            switch (instr & 0xFF)
            {
            case TRAP_GETC:
            {
                while ((mem_read(MR_KBSR) & 0x8000) == 0)
                { /* spin */
                };
                reg[R_R0] = mem_read(MR_KBDR) & 0x00FF;
                update_flags(R_R0);
                break;
            }
            case TRAP_IN:
            {
                std::cout << "Enter a character : ";
                while ((mem_read(MR_KBSR) & 0x8000) == 0)
                {
                }
                uint16_t v = mem_read(MR_KBDR) & 0x00FF;
                std::cout.put(static_cast<char>(v));
                std::cout.flush();
                reg[R_R0] = v;
                update_flags(R_R0);
                break;
            }
            case TRAP_OUT:
            {
                char c = static_cast<char>(extract_bits(reg[R_R0], 0, 8));
                std::cout.put(c);
                std::cout.flush();
            }
            break;
            case TRAP_PUTS:
            {
                uint16_t *c = memory + reg[R_R0];
                while (*c)
                {
                    std::cout << static_cast<char>(*c);
                    c++;
                }
                std::cout.flush();
            }
            break;
            // Not in spect, but allows for 2 chars per word = more efficient memory usage
            case TRAP_PUTSP:
            {
                uint16_t *c = memory + reg[R_R0];
                while (*c)
                {
                    char char1 = extract_bits(*c, 0, 8);
                    std::cout.put(char1);

                    char char2 = extract_bits(*c, 8, 8);
                    if (char2)
                    {
                        std::cout.put(char2);
                    }
                    c++;
                }
                std::cout.flush();
            }
            break;
            case TRAP_LOAD:
            { // x40
                // --- helpers (kept inline like your original) ---
                auto read_guest_string = [&](uint16_t p) -> std::string
                {
                    std::string s;
                    for (;;)
                    {
                        uint16_t w = mem_read(p++);
                        if (w == 0)
                            break;
                        s.push_back(char(w & 0xFF));
                    }
                    return s;
                };
                auto read_be16 = [](std::ifstream &f, uint16_t &out) -> bool
                {
                    unsigned char b[2];
                    if (!f.read(reinterpret_cast<char *>(b), 2))
                        return false;
                    out = (uint16_t(b[0]) << 8) | uint16_t(b[1]);
                    return true;
                };

                // --- 1) path from guest ---
                std::string path = read_guest_string(reg[R_R0]);

                // --- status we will return in R0 (0=OK, >0 error) ---
                uint16_t status = 0;
                uint16_t origin = 0;

                // scope for early breaks without partial register writes
                do
                {
                    // --- 2) open file ---
                    std::ifstream f(path, std::ios::binary);
                    if (!f)
                    {
                        status = 1;
                        break;
                    } // couldn't open

                    // --- 3) read origin (big-endian) ---
                    if (!read_be16(f, origin))
                    {
                        status = 2;
                        break;
                    } // missing origin

                    // --- 4) stream words into RAM until EOF (block MMIO) ---
                    constexpr uint16_t IO_BASE = 0xFE00;
                    if (origin >= IO_BASE)
                    {
                        status = 3;
                        break;
                    }

                    uint16_t addr = origin, w = 0;
                    while (read_be16(f, w))
                    {
                        if (addr >= IO_BASE)
                        {
                            status = 3;
                            break;
                        }
                        mem_write(addr, w);
                        addr = uint16_t(addr + 1);
                    }
                    if (status != 0)
                        break; // bail from while error

                    if (!f.eof() && f.fail())
                    {
                        status = 4;
                        break;
                    } // read error

                    // success path falls through with status==0
                } while (false);

                // --- 5) finalize: set R1 only on success; R0=status; update flags from R0 ---
                if (status == 0)
                {
                    reg[R_R1] = origin; // entry point for caller
                }
                reg[R_R0] = status; // 0 on success => Z flag set; >0 on error => P flag set
                update_flags(R_R0); // make BRp/BRz behave as intended
                std::printf("after TRAP: PC=%04X next=%04X R0=%u R1=%04X R_COND=%u\n",
                            (unsigned)reg[R_PC],
                            (unsigned)mem_read(reg[R_PC]),
                            (unsigned)reg[R_R0],
                            (unsigned)reg[R_R1],
                            (unsigned)reg[R_COND]);
            }
            break;
            case TRAP_HALT:
            {
                std::cout << "HALT";
                std::cout.flush();
                running = 0;
            }
            break;
            }
            // more traps: PUTSP,
        }
        break;
        case OP_RES:
        case OP_RTI:
        default:
            restore_input_buffering();
            std::cout << "Invalid opcode" << std::endl;
            break;
        }
    }
}
