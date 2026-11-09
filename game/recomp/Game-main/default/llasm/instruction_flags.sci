; The CRT's argument loaders hand their caller the zero flag: ZF=0 for a finite argument, ZF=1 for
; an infinity or a NaN, and the caller's "jz" takes the special path on it. The cmp (or the test)
; has to leave it in the flags (without it __CIacos took the NaN branch at random and the bots'
; sight test looped forever on the NaN angle):
loc_4B5B26,0x08,0x00 ; jz     0x4b5b29 (after cmp eax,0x7ff00000): loader of acos 0x4AE780 and asin 0x4AED8D
loc_4B5AE6,0x08,0x00 ; ret (after cmp eax,0x7ff00000): the caller at 0x4AF60C reads it at 0x4AF611
loc_4B5B17,0x08,0x00 ; ret (after test eax,0x0): the same loader, the infinity/NaN path

; Region starts that read flags SRW cannot ask for from a predecessor (the region is entered through
; a jump table, or the flags come from a callee): <addr>,<to_set>,<to_clear>, the start reads them.
loc_4AE79D,0x00,0x8
loc_4AED8D,0x00,0x8
loc_4AF611,0x00,0x8
