; the CRT's argument loader (0x4B5B18, called by acos 0x4AE780 and asin) hands its caller
; the zero flag: ZF=0 for a finite argument, ZF=1 for an infinity or a NaN, and the caller's
; "jz" takes the special path on it. The cmp has to leave it in the flags.
loc_4B5B26,0x08,0x00 ; jz     0x4b5b29 (after cmp eax,0x7ff00000)

; Region starts that read flags SRW cannot ask for from a predecessor (the region is entered through
; a jump table, or the flags come from a callee): <addr>,<to_set>,<to_clear>, the start reads them.
loc_4AE79D,0x00,0x8
loc_4AED8D,0x00,0x8
