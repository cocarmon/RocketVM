; hello.asm — minimal LC-3 Hello World
        .ORIG x3000

        LEA   R0, HELLO_MSG   ; R0 -> NUL-terminated string
        PUTS                   ; print it
        HALT                   ; stop

HELLO_MSG .STRINGZ "Hello, world!\n"
        .END
