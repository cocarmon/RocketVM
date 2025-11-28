; LC-3 Monitor: 1) 2048, 2) Rogue, L) load by path
; Uses TRAP x40: IN R0=ptr STRINGZ path, R1=flags(0); OUT R0=0 OK, R1=entry (.ORIG)

        .ORIG x2000 

START
        LEA   R0, MSG_TITLE
        PUTS
        LEA   R0, MSG_MENU
        PUTS

PROMPT
        LEA   R0, MSG_PROMPT
        PUTS
        GETC                    ; R0 = key (no echo)
        JSR   TOUPPER           ; normalize

; ---- if key == '1' ----
        LD    R1, ASCII_1       ; R1 = '1'
        NOT   R1, R1
        ADD   R1, R1, #1        ; R1 = -'1'
        ADD   R1, R1, R0        ; R0 - '1'
        BRz   DO_2048

; ---- if key == '2' ----
        LD    R1, ASCII_2
        NOT   R1, R1
        ADD   R1, R1, #1
        ADD   R1, R1, R0
        BRz   DO_ROGUE

; ---- if key == 'L' ----
        LD    R1, ASCII_L
        NOT   R1, R1
        ADD   R1, R1, #1
        ADD   R1, R1, R0
        BRz   DO_LOAD_PATH

; Unknown -> message and reprompt
        LEA   R0, MSG_UNKNOWN
        PUTS
        BR    PROMPT

; ---- Preinstalled: programs/2048.obj ----
DO_2048
        LEA   R0, PATH_2048
        AND   R1, R1, #0
        TRAP  x40               ; or: .FILL xF040
        .FILL x020F
        LD    R6, STACK_TOP
        JMP   R1

; ---- Preinstalled: programs/rogue.obj ----
DO_ROGUE
        LEA   R0, PATH_ROGUE
        AND   R1, R1, #0
        TRAP  x40
        .FILL x020F
        LD    R6, STACK_TOP
        JMP   R1

; ---- Prompt for arbitrary path and load ----
DO_LOAD_PATH
        LEA   R0, MSG_ASKPATH
        PUTS
        LEA   R1, BUF_PATH
RL_NEXT GETC
        LD    R2, ASCII_LF
        ADD   R3, R0, R2        ; key - LF (since R2 = -LF below)
        BRz   RL_END
        LD    R2, ASCII_CR
        ADD   R3, R0, R2        ; key - CR
        BRz   RL_END
        STR   R0, R1, #0
        ADD   R1, R1, #1
        OUT
        BR    RL_NEXT
RL_END  AND   R0, R0, #0
        STR   R0, R1, #0        ; NUL-terminate
        LEA   R0, CRLF
        PUTS

        LEA   R0, BUF_PATH
        AND   R1, R1, #0
        TRAP  x40
        .FILL x020F
        LD    R6, STACK_TOP
        JMP   R1

LOAD_FAIL
        LEA   R0, MSG_LOADERR
        PUTS
        BR    PROMPT

; ---------- helpers ----------
; TOUPPER: if 'a'..'z', subtract 32
TOUPPER ST    R7, SAV_R7_UP
        LD    R1, ASCII_a
        NOT   R1, R1
        ADD   R1, R1, #1        ; R1 = -'a'
        ADD   R1, R1, R0        ; R0 - 'a'
        BRn   TU_DONE
        LD    R2, ASCII_z
        NOT   R2, R2
        ADD   R2, R2, #1        ; R2 = -'z'
        ADD   R2, R2, R0        ; R0 - 'z'
        BRp   TU_DONE
        LD    R3, CONST_32
        NOT   R3, R3
        ADD   R3, R3, #1        ; R3 = -32
        ADD   R0, R0, R3        ; R0 -= 32
TU_DONE LD    R7, SAV_R7_UP
        RET
SAV_R7_UP .BLKW 1

; ---------- constants / data ----------
STACK_TOP  .FILL xFD00

ASCII_1    .FILL x0031
ASCII_2    .FILL x0032
ASCII_L    .FILL x004C

ASCII_a    .FILL x0061
ASCII_z    .FILL x007A
CONST_32   .FILL x0020

; For READ_LINE end checks, store negatives so we can ADD
ASCII_LF   .FILL xFFF6          ; = -x000A
ASCII_CR   .FILL xFFF3          ; = -x000D

PATH_2048  .STRINGZ "./programs/2048.obj"
PATH_ROGUE .STRINGZ "programs/rogue.obj"

MSG_TITLE  .STRINGZ "\nLC-3 Monitor\n-------------\n"
MSG_MENU   .STRINGZ "1) 2048\n2) Rogue\nL) Load image by path\n"
MSG_PROMPT .STRINGZ "> "
MSG_UNKNOWN .STRINGZ "? Unknown option\n"
MSG_ASKPATH .STRINGZ "Path: "
MSG_LOADERR .STRINGZ "Load failed\n"
CRLF       .STRINGZ "\n"

BUF_PATH   .BLKW 128

        .END
