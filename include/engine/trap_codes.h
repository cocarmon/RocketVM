#pragma once

// defined here:https://hwang.lasierra.edu/~enoch/CPTG%20245/LC-3/LC-3%20Instructions.pdf

enum
{
    TRAP_GETC = 0x20,
    TRAP_OUT = 0x21,
    TRAP_PUTS = 0x22,
    TRAP_IN = 0x23,
    TRAP_PUTSP = 0x24,
    TRAP_HALT = 0x25,
    TRAP_LOAD = 0x40
};
