/**
 *
 *  Copyright (C) 2026 mxvisor
 *
 *  Permission is hereby granted, free of charge, to any person obtaining a copy of
 *  this software and associated documentation files (the "Software"), to deal in
 *  the Software without restriction, including without limitation the rights to
 *  use, copy, modify, merge, publish, distribute, sublicense, and/or sell copies
 *  of the Software, and to permit persons to whom the Software is furnished to do
 *  so, subject to the following conditions:
 *
 *  The above copyright notice and this permission notice shall be included in all
 *  copies or substantial portions of the Software.
 *
 *  THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 *  IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 *  FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 *  AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 *  LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 *  OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
 *  SOFTWARE.
 *
 */

/* Real behaviour for the Take No Prisoners Win32 imports that the copied
 * Septerra shim does not provide.  The SDK (WinApi-stubs.c) holds weak
 * stubs; every strong definition here overrides its stub.  Functions are
 * added as runtime testing demands.
 *
 * Guest pointers: the recompiled code stores 32-bit addresses (host value
 * minus pointer_offset).  Arguments arrive as raw uint32_t, so convert with
 * GUEST_PTR / GUEST_VAL. */

#include "WinApi-game.h"
#include "WinApi.h"
#include "Game_memory.h"
#include "CLIB.h"

#include <ctype.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#ifdef __cplusplus
extern "C" {
#endif

#if defined(PTROFS_64BIT)
/* pointer_offset: Game_memory.h */
#define GUEST_MEM(a) ((void *)(uintptr_t)((a) ? ((uint64_t)(a) + pointer_offset) : 0))
#define GUEST_ADDR(p) ((uint32_t)((p) ? ((uintptr_t)(p) - pointer_offset) : 0))
#else
#define GUEST_MEM(a) ((void *)(uintptr_t)(a))
#define GUEST_ADDR(p) ((uint32_t)(uintptr_t)(p))
#endif

/* One delay-loaded user32 API is resolved at game start; the thunk is a
 * guest addressable llasm proc. */
extern void MessageBoxA_asm2c(void);

/* ---------------------------------------------------------------- version */

uint32_t CCALL GetVersion_c(void)
{
    /* Windows 95, version 4.0; the high bit marks 9x for IsWin9x checks. */
    return 0x80000004u;
}

/* -------------------------------------------------------- module / process */

uint32_t CCALL GetModuleHandleA_c(uint32_t a0)
{
    (void)a0;
    /* The original ImageBase; only ever compared for equality/passed to the
     * window class, so any stable non-null value works. */
    return 0x00400000u;
}

uint32_t CCALL GetModuleFileNameA_c(uint32_t a0, uint32_t a1, uint32_t a2)
{
    char path[4096];
    char *dst;
    size_t length;

    (void)a0;
    if (a1 == 0 || a2 == 0) return 0;
    if (getcwd(path, sizeof(path)) != NULL)
    {
        size_t used = strlen(path);
        if (used + 9 < sizeof(path)) strcat(path, "/tnp.exe");
    }
    else
    {
        strcpy(path, "tnp.exe");
    }
    dst = (char *)GUEST_MEM(a1);
    length = strlen(path);
    if (length >= a2) length = a2 - 1;
    memcpy(dst, path, length);
    dst[length] = 0;
    return (uint32_t)length;
}

static char *game_command_line;
static int game_argc;
static char **game_argv;

/* main.c hands over the port's arguments (its own options already taken out);
 * the game reads its switches (-nointro, -nosound, -windowed, +map ...) from
 * the command line the CRT gets here. */
void Winapi_SetCommandLine(int argc, char *argv[])
{
    game_argc = argc;
    game_argv = argv;
}

uint32_t CCALL GetCommandLineA_c(void)
{
    if (game_command_line == NULL)
    {
        static const char program[] = "\"tnp.exe\"";
        size_t length = sizeof(program);
        int index;
        char *text;

        for (index = 1; index < game_argc; index++) length += strlen(game_argv[index]) + 3;
        game_command_line = (char *)x86_malloc((unsigned int)length);
        if (game_command_line == NULL) return 0;

        text = game_command_line;
        strcpy(text, program);
        for (index = 1; index < game_argc; index++)
        {
            /* the CRT splits at blanks; quote an argument that has one */
            int quote = (strchr(game_argv[index], ' ') != NULL) || (strchr(game_argv[index], '\t') != NULL);
            text += strlen(text);
            sprintf(text, quote ? " \"%s\"" : " %s", game_argv[index]);
        }
    }
    return GUEST_ADDR(game_command_line);
}

uint32_t CCALL GetStartupInfoA_c(uint32_t a0)
{
    if (a0 != 0)
    {
        /* STARTUPINFOA is 68 bytes on Win32; cb must be its size. */
        memset(GUEST_MEM(a0), 0, 68);
        *(uint32_t *)GUEST_MEM(a0) = 68;
    }
    return 0;
}

/* ------------------------------------------------------------ library load */

uint32_t CCALL LoadLibraryA_c(uint32_t a0)
{
    (void)a0;
    /* Pseudo handle; GetProcAddress ignores it.  Never 0 so a delay-load
     * helper sees success. */
    return 0x00060000u;
}

struct game_proc { const char *name; void (*proc)(void); };

static const struct game_proc game_proc_table[] = {
    { "MessageBoxA", MessageBoxA_asm2c },
};

uint32_t CCALL GetProcAddress_c(uint32_t a0, uint32_t a1)
{
    const char *name;

    (void)a0;
    if (a1 == 0) return 0;
    name = (const char *)GUEST_MEM(a1);
    for (unsigned int i = 0; i < sizeof(game_proc_table) / sizeof(game_proc_table[0]); i++)
    {
        if (strcmp(name, game_proc_table[i].name) == 0)
        {
            return GUEST_ADDR((void *)game_proc_table[i].proc);
        }
    }
    return 0;
}

/* ------------------------------------------------------------- exceptions */

static uint32_t game_prev_filter;

uint32_t CCALL SetUnhandledExceptionFilter_c(uint32_t a0)
{
    uint32_t old = game_prev_filter;
    game_prev_filter = a0;
    return old;
}

uint32_t CCALL UnhandledExceptionFilter_c(uint32_t a0)
{
    (void)a0;
    return 1; /* EXCEPTION_EXECUTE_HANDLER */
}

/* -------------------------------------------------------------- heap/alloc */

#define GAME_HEAP_MAGIC  0x544e5048u
#define GAME_HEAP_ZERO   0x00000008u

typedef struct { uint32_t magic; uint32_t size; } game_alloc_hdr;

static int game_heaps[8];

static uint32_t game_alloc(uint32_t flags, uint32_t size)
{
    uint32_t alloc_size = size;
    if (alloc_size == 0) alloc_size = 1;
    game_alloc_hdr *block = (game_alloc_hdr *)x86_malloc(alloc_size + sizeof(game_alloc_hdr));
    if (block == NULL) { fprintf(stderr, "[game_alloc FAIL size=%x]\n", size); return 0; }
    /* Always zeroed: Windows hands out fresh zero pages for most early allocations
       and the game's C++ code (e.g. the display mode list) relies on that. */
    (void)flags;
    memset(block + 1, 0, alloc_size);
    block->magic = GAME_HEAP_MAGIC;
    block->size = size;
    return GUEST_ADDR(block + 1);
}

static int game_release(uint32_t address)
{
    game_alloc_hdr *block;
    if (address == 0) return 1;
    void *host = GUEST_MEM(address);
    block = (game_alloc_hdr *)((char *)host - sizeof(game_alloc_hdr));
    /* Basic sanity check */
    if ((uintptr_t)block < 0x1000) return 0;
    if (block->magic != GAME_HEAP_MAGIC) return 0;
    block->magic = 0;
    x86_free(block);
    return 1;
}

uint32_t CCALL HeapCreate_c(uint32_t a0, uint32_t a1, uint32_t a2)
{
    (void)a0; (void)a1; (void)a2;
    for (int i = 0; i < 8; i++)
    {
        if (!game_heaps[i]) { game_heaps[i] = 1; return 0x70000000u + (uint32_t)i; }
    }
    return 0;
}

uint32_t CCALL HeapDestroy_c(uint32_t a0)
{
    (void)a0;
    return 1;
}

uint32_t CCALL HeapAlloc_c(uint32_t a0, uint32_t a1, uint32_t a2)
{
    uint32_t r;
    (void)a0;
    r = game_alloc(a1, a2);
    return r;
}

uint32_t CCALL HeapFree_c(uint32_t a0, uint32_t a1, uint32_t a2)
{
    uint32_t r;
    (void)a0; (void)a1;
    r = (uint32_t)game_release(a2);
    if (r == 0)
    {
        fprintf(stderr, "[HeapFree FAIL h=%x p=%x] pool_head=%08x base=%08x end=%08x\n",
            a0, a2,
            *(uint32_t *)GUEST_MEM(0x51C508),
            *(uint32_t *)GUEST_MEM(0x51C518),
            *(uint32_t *)GUEST_MEM(0x51C51C));
    }
    return r;
}

uint32_t CCALL HeapSize_c(uint32_t a0, uint32_t a1, uint32_t a2)
{
    game_alloc_hdr *block;
    (void)a0; (void)a1;
    if (a2 == 0) return (uint32_t)-1;
    block = (game_alloc_hdr *)GUEST_MEM(a2) - 1;
    if (block->magic != GAME_HEAP_MAGIC) { fprintf(stderr, "[HeapSize p=%x -> BADMAGIC]\n", a2); return (uint32_t)-1; }
    return block->size;
}

uint32_t CCALL HeapReAlloc_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    game_alloc_hdr *block, *grown;
    uint32_t old_size;

    (void)a0;
    if (a2 == 0) return game_alloc(a1, a3);
    block = (game_alloc_hdr *)GUEST_MEM(a2) - 1;
    if (block->magic != GAME_HEAP_MAGIC) return 0;
    old_size = block->size;
    grown = (game_alloc_hdr *)x86_realloc(block, a3 + sizeof(game_alloc_hdr));
    if (grown == NULL) return 0;
    grown->magic = GAME_HEAP_MAGIC;
    grown->size = a3;
    if ((a1 & GAME_HEAP_ZERO) && a3 > old_size) memset((uint8_t *)(grown + 1) + old_size, 0, a3 - old_size);
    return GUEST_ADDR(grown + 1);
}

uint32_t CCALL GlobalAlloc_c(uint32_t a0, uint32_t a1)
{
    /* GMEM_ZEROINIT (0x40) must zero the block; MOVEABLE/other flags are
     * treated as a plain fixed allocation. */
    return game_alloc((a0 & 0x0040u) ? GAME_HEAP_ZERO : 0, a1);
}

uint32_t CCALL GlobalFree_c(uint32_t a0)
{
    game_release(a0);
    return 0;
}

uint32_t CCALL GlobalSize_c(uint32_t a0)
{
    game_alloc_hdr *block;
    if (a0 == 0) return 0;
    block = (game_alloc_hdr *)GUEST_MEM(a0) - 1;
    if (block->magic != GAME_HEAP_MAGIC) return 0;
    return block->size;
}

uint32_t CCALL GlobalMemoryStatus_c(uint32_t a0)
{
    if (a0 != 0)
    {
        uint32_t *out = (uint32_t *)GUEST_MEM(a0);
        memset(out, 0, 32);
        out[0] = 32;          /* dwLength */
        out[1] = 50;          /* dwMemoryLoad */
        out[2] = 0x40000000u; /* dwTotalPhys  (1 GB, saturated) */
        out[3] = 0x20000000u; /* dwAvailPhys */
        out[4] = 0x40000000u; /* dwTotalPageFile */
        out[5] = 0x20000000u; /* dwAvailPageFile */
        out[6] = 0x7fffffffu; /* dwTotalVirtual */
        out[7] = 0x7fffffffu; /* dwAvailVirtual */
    }
    return 0;
}

uint32_t CCALL LocalFree_c(uint32_t a0)
{
    game_release(a0);
    return 0;
}

/* The game's own pool allocator reserves a large contiguous region with
 * VirtualAlloc(MEM_RESERVE) and then commits sub-ranges inside it with
 * VirtualAlloc(addr, size, MEM_COMMIT) -- and crucially checks that the commit
 * returns the exact requested address (loc_4B5358: "cmp eax, edi").  So we map
 * the whole reserve range up front and let commits return their address. */
#define VA_MAX_RESERVE 128
typedef struct { uint32_t base; uint32_t size; void *raw; } va_reserve_t;
static va_reserve_t va_res[VA_MAX_RESERVE];
static int va_res_n = 0;

uint32_t CCALL VirtualAlloc_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    void *mem;
    uint32_t r;
    (void)a3;
    if (a2 & 0x00001000u) /* MEM_COMMIT */
    {
        if (a0 != 0)
        {
            /* Commit at a specific address inside a previously reserved (and
             * therefore already mapped) range. */
            if (a1 != 0) memset(GUEST_MEM(a0), 0, a1);
            fprintf(stderr, "[VA commit addr=%x size=%x]\n", a0, a1);
            return a0;
        }
        mem = x86_malloc(a1);
        if (mem != NULL) memset(mem, 0, a1);
        r = GUEST_ADDR(mem);
        fprintf(stderr, "[VA commit addr=0 size=%x -> %x]\n", a1, r);
        return r;
    }

    /* MEM_RESERVE: map the whole range now so later commits just return their
     * address without further mapping. */
    if (a1 == 0) return 0;
    /* Windows hands out 64 KB-aligned reservations; the MSVC small-block heap
     * derives page/group indices from that alignment, so over-allocate and
     * align up (a misaligned base made free() miss its own blocks). */
    mem = x86_malloc(a1 + 0x10000u);
    if (mem == NULL) return 0;
    {
        void *raw = mem;
        uint32_t base;
        base = (GUEST_ADDR(raw) + 0xffffu) & ~0xffffu;
        mem = GUEST_MEM(base);
        memset(mem, 0, a1);
        if (va_res_n < VA_MAX_RESERVE)
        {
            va_res[va_res_n].base = base;
            va_res[va_res_n].size = a1;
            va_res[va_res_n].raw = raw;
            va_res_n++;
        }
        fprintf(stderr, "[VA reserve size=%x -> %x]\n", a1, base);
        return base;
    }
}

uint32_t CCALL VirtualFree_c(uint32_t a0, uint32_t a1, uint32_t a2)
{
    (void)a1;
    if (a0 == 0) return 1;
    if (a2 & 0x00008000u) /* MEM_RELEASE */
    {
        int i;
        for (i = 0; i < va_res_n; i++)
        {
            if (va_res[i].base == a0)
            {
                x86_free(va_res[i].raw);
                va_res[i].base = 0;
                return 1;
            }
        }
        /* not a tracked reserve base: nothing to release */
        return 1;
    }
    /* MEM_DECOMMIT: our reserve range stays mapped, so this is a no-op */
    return 1;
}

uint32_t CCALL IsBadReadPtr_c(uint32_t a0, uint32_t a1)
{
    (void)a0; (void)a1;
    return 0;
}

uint32_t CCALL IsBadWritePtr_c(uint32_t a0, uint32_t a1)
{
    (void)a0; (void)a1;
    return 0;
}

uint32_t CCALL IsBadCodePtr_c(uint32_t a0)
{
    (void)a0;
    return 0;
}

/* ----------------------------------------------------------------- codepage */

uint32_t CCALL GetACP_c(void) { return 1252; }
uint32_t CCALL GetOEMCP_c(void) { return 437; }

uint32_t CCALL IsValidCodePage_c(uint32_t a0)
{
    (void)a0;
    return 1;
}

uint32_t CCALL IsValidLocale_c(uint32_t a0, uint32_t a1)
{
    (void)a0; (void)a1;
    return 1;
}

uint32_t CCALL GetUserDefaultLCID_c(void) { return 0x0409; } /* en-US */

uint32_t CCALL GetCPInfo_c(uint32_t a0, uint32_t a1)
{
    if (a1 == 0) return 0;
    memset(GUEST_MEM(a1), 0, 20);
    return 1;
}

/* --------------------------------------------------------------- env / std */

uint32_t CCALL GetStdHandle_c(uint32_t a0)
{
    (void)a0;
    return (uint32_t)-1; /* INVALID_HANDLE_VALUE; the game is a GUI app */
}

uint32_t CCALL SetStdHandle_c(uint32_t a0, uint32_t a1)
{
    (void)a0; (void)a1;
    return 1;
}

uint32_t CCALL GetFileType_c(uint32_t a0)
{
    (void)a0;
    return 1; /* FILE_TYPE_DISK: the CRT _open() fails on FILE_TYPE_UNKNOWN */
}

uint32_t CCALL SetHandleCount_c(uint32_t a0)
{
    return a0;
}

uint32_t CCALL FlushFileBuffers_c(uint32_t a0)
{
    (void)a0;
    return 1;
}

uint32_t CCALL SetEndOfFile_c(uint32_t a0)
{
    (void)a0;
    return 1;
}

uint32_t CCALL GetEnvironmentStrings_c(void)
{
    static char empty[2];
    return GUEST_ADDR(empty);
}

uint32_t CCALL GetEnvironmentStringsW_c(void)
{
    static uint16_t empty[2];
    return GUEST_ADDR(empty);
}

uint32_t CCALL FreeEnvironmentStringsA_c(uint32_t a0) { (void)a0; return 1; }
uint32_t CCALL FreeEnvironmentStringsW_c(uint32_t a0) { (void)a0; return 1; }

/* ------------------------------------------------------------- clib strings */

uint32_t CCALL lstrlenA_c(uint32_t a0)
{
    return (uint32_t)strlen((const char *)GUEST_MEM(a0));
}

uint32_t CCALL lstrcpyA_c(uint32_t a0, uint32_t a1)
{
    char *dst = (char *)GUEST_MEM(a0);
    const char *src = (const char *)GUEST_MEM(a1);
    strcpy(dst, src);
    return a0;
}

uint32_t CCALL OutputDebugStringA_c(uint32_t a0)
{
    (void)a0;
    return 0;
}

/* -------------------------------------------------------------- file attrs */

uint32_t CCALL GetFileAttributesA_c(uint32_t a0)
{
    char real[4096];
    if (a0 == 0 || !CLIB_FindFile((const char *)GUEST_MEM(a0), real)) return 0xffffffffu; /* INVALID_FILE_ATTRIBUTES */
    return 0x00000080u; /* FILE_ATTRIBUTE_NORMAL */
}

/* ------------------------------------------------------------------- time */

uint32_t CCALL GetSystemTime_c(uint32_t a0)
{
    time_t now;
    struct tm parts;
    uint16_t *out;

    if (a0 == 0) return 0;
    now = time(NULL);
    parts = *gmtime(&now);
    out = (uint16_t *)GUEST_MEM(a0);
    out[0] = (uint16_t)(parts.tm_year + 1900);
    out[1] = (uint16_t)(parts.tm_mon + 1);
    out[2] = (uint16_t)parts.tm_wday;
    out[3] = (uint16_t)parts.tm_mday;
    out[4] = (uint16_t)parts.tm_hour;
    out[5] = (uint16_t)parts.tm_min;
    out[6] = (uint16_t)parts.tm_sec;
    out[7] = 0;
    return 0;
}

uint32_t CCALL GetLocalTime_c(uint32_t a0)
{
    time_t now;
    struct tm parts;
    uint16_t *out;

    if (a0 == 0) return 0;
    now = time(NULL);
    parts = *localtime(&now);
    out = (uint16_t *)GUEST_MEM(a0);
    out[0] = (uint16_t)(parts.tm_year + 1900);
    out[1] = (uint16_t)(parts.tm_mon + 1);
    out[2] = (uint16_t)parts.tm_wday;
    out[3] = (uint16_t)parts.tm_mday;
    out[4] = (uint16_t)parts.tm_hour;
    out[5] = (uint16_t)parts.tm_min;
    out[6] = (uint16_t)parts.tm_sec;
    out[7] = 0;
    return 0;
}

uint32_t CCALL GetTimeZoneInformation_c(uint32_t a0)
{
    if (a0 != 0) memset(GUEST_MEM(a0), 0, 172);
    return 0; /* TIME_ZONE_ID_UNKNOWN */
}

/* ------------------------------------------------------- locale conversion */

/* Western single-byte approximation of the ANSI/OEM codepages: enough for the
 * CRT startup (command line, environment) and the game's own strings. */
uint32_t CCALL WideCharToMultiByte_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3,
                                     uint32_t a4, uint32_t a5, uint32_t a6, uint32_t a7)
{
    const uint16_t *wide = (const uint16_t *)GUEST_MEM(a2);
    char *out = (char *)GUEST_MEM(a4);

    (void)a0; (void)a1; (void)a6; (void)a7;
    if (wide == NULL) return 0;
    if (a3 == (uint32_t)-1)
    {
        a3 = 0;
        while (wide[a3] != 0) a3++;
        a3++; /* include the terminating null */
    }
    if (a5 == 0) return a3;                  /* caller asks for the size */
    if (a4 == 0 || a5 < a3) return 0;
    for (uint32_t i = 0; i < a3; i++)
    {
        uint16_t c = wide[i];
        out[i] = (c < 0x100) ? (char)c : '?';
    }
    return a3;
}

uint32_t CCALL MultiByteToWideChar_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3,
                                     uint32_t a4, uint32_t a5)
{
    const uint8_t *mb = (const uint8_t *)GUEST_MEM(a2);
    uint16_t *wide = (uint16_t *)GUEST_MEM(a4);

    (void)a0; (void)a1;
    if (mb == NULL) return 0;
    if (a3 == (uint32_t)-1) a3 = (uint32_t)strlen((const char *)mb) + 1;
    if (a5 == 0) return a3;
    if (a4 == 0 || a5 < a3) return 0;
    for (uint32_t i = 0; i < a3; i++) wide[i] = (uint16_t)mb[i];
    return a3;
}

uint32_t CCALL GetStringTypeW_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    const uint16_t *src = (const uint16_t *)GUEST_MEM(a1);
    uint16_t *out = (uint16_t *)GUEST_MEM(a3);

    (void)a0;
    if (src == NULL || out == NULL) return 0;
    if (a2 == (uint32_t)-1)
    {
        a2 = 0;
        while (src[a2] != 0) a2++;
        a2++;
    }
    for (uint32_t i = 0; i < a2 && src[i] != 0; i++)
    {
        uint16_t c = src[i], type = 0;
        if (c < 0x80)
        {
            if (c >= 'A' && c <= 'Z') type |= 0x0001;
            if (c >= 'a' && c <= 'z') type |= 0x0002;
            if (c >= '0' && c <= '9') type |= 0x0004;
            if (c == ' ' || (c >= 9 && c <= 13)) type |= 0x0008;
        }
        out[i] = type;
    }
    return 1;
}

uint32_t CCALL GetStringTypeA_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4)
{
    const uint8_t *src = (const uint8_t *)GUEST_MEM(a2);
    uint16_t *out = (uint16_t *)GUEST_MEM(a4);

    (void)a0; (void)a1;
    if (src == NULL || out == NULL) return 0;
    if (a3 == (uint32_t)-1) a3 = (uint32_t)strlen((const char *)src) + 1;
    for (uint32_t i = 0; i < a3 && src[i] != 0; i++)
    {
        uint16_t c = src[i], type = 0;
        if (c >= 'A' && c <= 'Z') type |= 0x0001;
        if (c >= 'a' && c <= 'z') type |= 0x0002;
        if (c >= '0' && c <= '9') type |= 0x0004;
        if (c == ' ' || (c >= 9 && c <= 13)) type |= 0x0008;
        out[i] = type;
    }
    return 1;
}

uint32_t CCALL GetLocaleInfoA_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a0; (void)a1;
    if (a2 != 0 && a3 != 0) *(char *)GUEST_MEM(a2) = 0;
    return 0;
}

uint32_t CCALL GetLocaleInfoW_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a0; (void)a1;
    if (a2 != 0 && a3 != 0) *(uint16_t *)GUEST_MEM(a2) = 0;
    return 0;
}

/* --------------------------------------------------------------- registry */

uint32_t CCALL RegOpenKeyExA_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4)
{
    (void)a0; (void)a2; (void)a3;
    /* The only key the game reads is its DirectPlay application key, which
     * carries PakDirs (where the CD's directories are). Any other key: absent. */
    if (a1 == 0 || a4 == 0 || strstr((const char *)GUEST_MEM(a1), "Take No Prisoners") == NULL) return 2; /* ERROR_FILE_NOT_FOUND */
    *(uint32_t *)GUEST_MEM(a4) = 0x7e600001u; /* fake HKEY */
    return 0;
}

uint32_t CCALL RegQueryValueExA_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5)
{
    const char *name = a1 ? (const char *)GUEST_MEM(a1) : "";
    const char *val;
    size_t len;
    (void)a0; (void)a2;
    if (strcmp(name, "PakDirs") != 0) return 2;
    /* Space-separated directories searched for game files (the installed
     * directory). The game also auto-registers TNP.VPK and maps.vpk.
     * GAME_PAKDIRS overrides. */
    val = getenv("GAME_PAKDIRS");
    if (val == NULL) val = "tnp tnp.vpk";
    len = strlen(val) + 1;
    if (a5 == 0) return 87; /* ERROR_INVALID_PARAMETER */
    if (a4 != 0)
    {
        if (*(uint32_t *)GUEST_MEM(a5) < len) { *(uint32_t *)GUEST_MEM(a5) = (uint32_t)len; return 234; /* ERROR_MORE_DATA */ }
        memcpy(GUEST_MEM(a4), val, len);
    }
    *(uint32_t *)GUEST_MEM(a5) = (uint32_t)len;
    if (a3 != 0) *(uint32_t *)GUEST_MEM(a3) = 1; /* REG_SZ */
    return 0;
}

uint32_t CCALL RegCloseKey_c(uint32_t a0)
{
    (void)a0;
    return 0;
}

/* The Mplayer client and the like: nothing to start here.  The command goes
 * to the log; ERROR_FILE_NOT_FOUND is what Windows returns without it. */
uint32_t CCALL WinExec_c(uint32_t a0, uint32_t a1)
{
    (void)a1;
    fprintf(stderr, "WinExec: not started: %s\n", (a0 != 0) ? (const char *)GUEST_MEM(a0) : "");
    return 2; /* ERROR_FILE_NOT_FOUND */
}

/* MIDI music (midi_active, off by default; the CD tracks are the score): no
 * MIDI output here, so opening a stream fails the way it does on a machine
 * without a MIDI device, and the game turns MIDI music off. */
uint32_t CCALL midiStreamOpen_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5)
{
    (void)a1; (void)a2; (void)a3; (void)a4; (void)a5;
    if (a0 != 0) *(uint32_t *)GUEST_MEM(a0) = 0;
    return 6; /* MMSYSERR_NODRIVER */
}

#ifdef __cplusplus
extern "C"
#endif
uint32_t Winapi_DirectDrawEnumerate(uint32_t callback, uint32_t context);  /* WinApi-ddraw.c */

uint32_t CCALL DirectDrawEnumerateA_c(uint32_t a0, uint32_t a1)
{
    return Winapi_DirectDrawEnumerate(a0, a1);
}

uint32_t CCALL GetWindowLongA_c(uint32_t a0, uint32_t a1)
{
    (void)a0; (void)a1;
    return 0;
}

uint32_t CCALL SetWindowLongA_c(uint32_t a0, uint32_t a1, uint32_t a2)
{
    (void)a0; (void)a1; (void)a2;
    return 0;
}

uint32_t CCALL GetClientRect_c(uint32_t a0, uint32_t a1)
{
    (void)a0;
    if (a1 != 0)
    {
        uint32_t *r = (uint32_t*)GUEST_MEM(a1);
        r[0] = r[1] = r[4] = r[5] = 0;
        r[2] = 640; r[3] = 480;
    }
    return 1;
}

uint32_t CCALL GetWindowRect_c(uint32_t a0, uint32_t a1)
{
    (void)a0;
    if (a1 != 0)
    {
        uint32_t *r = (uint32_t*)GUEST_MEM(a1);
        r[0] = r[1] = r[4] = r[5] = 0;
        r[2] = 640; r[3] = 480;
    }
    return 1;
}

uint32_t CCALL SendMessageA_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a0; (void)a1; (void)a2; (void)a3;
    return 0;
}

uint32_t CCALL SetForegroundWindow_c(uint32_t a0)
{
    (void)a0;
    return 1;
}

/* Microseconds since the first call, plus one second.  The game keeps absolute times in
 * its own state and treats the gap to a zero-initialised "last time" as time passed, so
 * a clock that starts at the machine's uptime makes its first frame days long. */
static uint64_t game_now_us(void)
{
    static uint64_t base;
    struct timespec ts;
    uint64_t now;

    clock_gettime(CLOCK_MONOTONIC, &ts);
    now = (uint64_t)ts.tv_sec * 1000000ULL + (uint64_t)ts.tv_nsec / 1000u;
    if (base == 0) base = now;
    return now - base + 1000000ULL;
}

uint32_t CCALL SystemParametersInfoA_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a0; (void)a1; (void)a2; (void)a3;
    return 0;
}

uint32_t CCALL SetWindowTextA_c(uint32_t a0, uint32_t a1)
{
    (void)a0; (void)a1;
    return 1;
}

/* Events.  The program is single-threaded, so an event is a flag: nothing else can set it
 * while it waits, and the only caller that blocks is bounded by its timeout. */
uint32_t CCALL CreateEventA_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    handle h;

    (void)a0; (void)a3; /* security attributes, name */

    h = Winapi_AllocHandle();
    if (h == NULL) return 0;

    h->handle_type = HT_EVENT;
    h->eh.manual_reset = (a1 != 0);
    h->eh.signaled = (a2 != 0);

    return GUEST_ADDR(h);
}

uint32_t CCALL SetEvent_c(uint32_t a0)
{
    handle h = (handle)GUEST_MEM(a0);

    if (h == NULL || h->handle_type != HT_EVENT) return 0;
    h->eh.signaled = 1;
    return 1;
}

uint32_t CCALL ResetEvent_c(uint32_t a0)
{
    handle h = (handle)GUEST_MEM(a0);

    if (h == NULL || h->handle_type != HT_EVENT) return 0;
    h->eh.signaled = 0;
    return 1;
}

uint32_t CCALL WaitForSingleObject_c(uint32_t a0, uint32_t a1)
{
    handle h = (handle)GUEST_MEM(a0);
    uint64_t deadline = game_now_us() + (uint64_t)a1 * 1000;

    if (h == NULL || h->handle_type != HT_EVENT) return 0xFFFFFFFFu; /* WAIT_FAILED */

    while (!h->eh.signaled)
    {
        if (a1 != 0xFFFFFFFFu && game_now_us() >= deadline) return 0x102; /* WAIT_TIMEOUT */
        usleep(1000);
    }
    if (!h->eh.manual_reset) h->eh.signaled = 0;
    return 0; /* WAIT_OBJECT_0 */
}

uint32_t CCALL SetTimer_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a0; (void)a1; (void)a2; (void)a3;
    return 1;
}

uint32_t CCALL KillTimer_c(uint32_t a0, uint32_t a1)
{
    (void)a0; (void)a1;
    return 1;
}

uint32_t CCALL BeginPaint_c(uint32_t a0, uint32_t a1)
{
    (void)a0; (void)a1;
    return 0;
}

uint32_t CCALL EndPaint_c(uint32_t a0, uint32_t a1)
{
    (void)a0; (void)a1;
    return 1;
}

uint32_t CCALL FillRect_c(uint32_t a0, uint32_t a1, uint32_t a2)
{
    (void)a0; (void)a1; (void)a2;
    return 1;
}

uint32_t CCALL SetEnvironmentVariableA_c(uint32_t a0, uint32_t a1)
{
    (void)a0; (void)a1;
    return 1;
}

uint32_t CCALL CompareStringA_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5)
{
    (void)a0; (void)a1; (void)a2; (void)a3; (void)a4; (void)a5;
    return 2; /* CSTR_EQUAL */
}

uint32_t CCALL CompareStringW_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5)
{
    (void)a0; (void)a1; (void)a2; (void)a3; (void)a4; (void)a5;
    return 2;
}

uint32_t CCALL RaiseException_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a0; (void)a1; (void)a2; (void)a3;
    return 0;
}

uint32_t CCALL GetFileInformationByHandle_c(uint32_t a0, uint32_t a1)
{
    (void)a0;
    if (a1 != 0)
    {
        memset(GUEST_MEM(a1), 0, 52); /* BY_HANDLE_FILE_INFORMATION size approx */
    }
    return 1;
}

/* Strong definitions for Win32 imports needed by recompiled code (asm bridges).
 * These override the weak stubs in WinApi-game.c. */

uint32_t CCALL AllocConsole_c(void)
{
    return 0;
}

uint32_t CCALL ClientToScreen_c(uint32_t a0, uint32_t a1)
{
    (void)a0; (void)a1;
    return 1;
}

uint32_t CCALL CreateProcessA_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6, uint32_t a7, uint32_t a8, uint32_t a9)
{
    (void)a0; (void)a1; (void)a2; (void)a3; (void)a4; (void)a5; (void)a6; (void)a7; (void)a8; (void)a9;
    return 0;
}

uint32_t CCALL DirectPlayCreate_c(uint32_t a0, uint32_t a1, uint32_t a2)
{
    (void)a0; (void)a1; (void)a2;
    return 0x80004001u; /* DPERR_UNSUPPORTED */
}

uint32_t CCALL DirectPlayEnumerateA_c(uint32_t a0, uint32_t a1)
{
    (void)a0; (void)a1;
    return 0x80004001u; /* DPERR_UNSUPPORTED */
}

uint32_t CCALL DirectPlayLobbyCreateA_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4)
{
    (void)a0; (void)a1; (void)a2; (void)a3; (void)a4;
    return 0x80004001u; /* DPERR_UNSUPPORTED */
}

uint32_t CCALL FindWindowA_c(uint32_t a0, uint32_t a1)
{
    (void)a0; (void)a1;
    return 0;
}

uint32_t CCALL FormatMessageA_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6)
{
    (void)a0; (void)a1; (void)a2; (void)a3; (void)a4; (void)a5; (void)a6;
    return 0;
}

uint32_t CCALL FreeConsole_c(void)
{
    return 0;
}

uint32_t CCALL GetDC_c(uint32_t a0)
{
    (void)a0;
    return 0;
}

uint32_t CCALL GetExitCodeProcess_c(uint32_t a0, uint32_t a1)
{
    (void)a0; (void)a1;
    return 0;
}

uint32_t CCALL GetMenu_c(uint32_t a0)
{
    (void)a0;
    return 0;
}

uint32_t CCALL GetSystemPaletteEntries_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a0; (void)a1; (void)a2; (void)a3;
    return 0;
}

uint32_t CCALL joyGetDevCapsA_c(uint32_t a0, uint32_t a1, uint32_t a2)
{
    (void)a0; (void)a1; (void)a2;
    return 0;
}

uint32_t CCALL joyGetNumDevs_c(void)
{
    return 0;
}

uint32_t CCALL joyGetPosEx_c(uint32_t a0, uint32_t a1)
{
    (void)a0; (void)a1;
    return 0;
}

uint32_t CCALL LCMapStringA_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5)
{
    (void)a0; (void)a1; (void)a2; (void)a3; (void)a4; (void)a5;
    return 0;
}

uint32_t CCALL LCMapStringW_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5)
{
    (void)a0; (void)a1; (void)a2; (void)a3; (void)a4; (void)a5;
    return 0;
}

uint32_t CCALL MapViewOfFile_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4)
{
    (void)a0; (void)a1; (void)a2; (void)a3; (void)a4;
    return 0;
}

uint32_t CCALL midiOutPrepareHeader_c(uint32_t a0, uint32_t a1, uint32_t a2)
{
    (void)a0; (void)a1; (void)a2;
    return 0;
}

uint32_t CCALL midiOutReset_c(uint32_t a0)
{
    (void)a0;
    return 0;
}

uint32_t CCALL midiOutShortMsg_c(uint32_t a0, uint32_t a1)
{
    (void)a0; (void)a1;
    return 0;
}

uint32_t CCALL midiOutUnprepareHeader_c(uint32_t a0, uint32_t a1, uint32_t a2)
{
    (void)a0; (void)a1; (void)a2;
    return 0;
}

uint32_t CCALL midiStreamClose_c(uint32_t a0)
{
    (void)a0;
    return 0;
}

uint32_t CCALL midiStreamOut_c(uint32_t a0, uint32_t a1, uint32_t a2)
{
    (void)a0; (void)a1; (void)a2;
    return 0;
}

uint32_t CCALL midiStreamPause_c(uint32_t a0)
{
    (void)a0;
    return 0;
}

uint32_t CCALL midiStreamPosition_c(uint32_t a0, uint32_t a1, uint32_t a2)
{
    (void)a0; (void)a1; (void)a2;
    return 0;
}

uint32_t CCALL midiStreamProperty_c(uint32_t a0, uint32_t a1, uint32_t a2)
{
    (void)a0; (void)a1; (void)a2;
    return 0;
}

uint32_t CCALL midiStreamRestart_c(uint32_t a0)
{
    (void)a0;
    return 0;
}

uint32_t CCALL midiStreamStop_c(uint32_t a0)
{
    (void)a0;
    return 0;
}

uint32_t CCALL MoveFileA_c(uint32_t a0, uint32_t a1)
{
    (void)a0; (void)a1;
    return 0;
}

uint32_t CCALL OpenFileMappingA_c(uint32_t a0, uint32_t a1, uint32_t a2)
{
    (void)a0; (void)a1; (void)a2;
    return 0;
}

uint32_t CCALL PeekNamedPipe_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5)
{
    (void)a0; (void)a1; (void)a2; (void)a3; (void)a4; (void)a5;
    return 0;
}

uint32_t CCALL ReleaseDC_c(uint32_t a0, uint32_t a1)
{
    (void)a0; (void)a1;
    return 1;
}

uint32_t CCALL ReplyMessage_c(uint32_t a0)
{
    (void)a0;
    return 0;
}

uint32_t CCALL RtlUnwind_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a0; (void)a1; (void)a2; (void)a3;
    return 0;
}

uint32_t CCALL SetConsoleCtrlHandler_c(uint32_t a0, uint32_t a1)
{
    (void)a0; (void)a1;
    return 1;
}

uint32_t CCALL SetConsoleTitleA_c(uint32_t a0)
{
    (void)a0;
    return 1;
}

uint32_t CCALL SetRect_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4)
{
    (void)a0; (void)a1; (void)a2; (void)a3; (void)a4;
    return 1;
}

uint32_t CCALL SetWindowPos_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6)
{
    (void)a0; (void)a1; (void)a2; (void)a3; (void)a4; (void)a5; (void)a6;
    return 1;
}

uint32_t CCALL TerminateProcess_c(uint32_t a0, uint32_t a1)
{
    (void)a0; (void)a1;
    return 1;
}

uint32_t CCALL UnmapViewOfFile_c(uint32_t a0)
{
    (void)a0;
    return 1;
}

uint32_t CCALL WaitForInputIdle_c(uint32_t a0, uint32_t a1)
{
    (void)a0; (void)a1;
    return 0;
}

uint32_t CCALL WriteConsoleA_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4)
{
    (void)a0; (void)a1; (void)a2; (void)a3; (void)a4;
    return 1;
}

uint32_t CCALL ws2_32_bind_c(uint32_t a0, uint32_t a1, uint32_t a2)
{
    (void)a0; (void)a1; (void)a2;
    return 0;
}

uint32_t CCALL ws2_32_closesocket_c(uint32_t a0)
{
    (void)a0;
    return 0;
}

uint32_t CCALL ws2_32_gethostbyname_c(uint32_t a0)
{
    (void)a0;
    return 0;
}

uint32_t CCALL ws2_32_gethostname_c(uint32_t a0, uint32_t a1)
{
    (void)a0; (void)a1;
    return 0;
}

uint32_t CCALL ws2_32_getsockname_c(uint32_t a0, uint32_t a1, uint32_t a2)
{
    (void)a0; (void)a1; (void)a2;
    return 0;
}

uint32_t CCALL ws2_32_htonl_c(uint32_t a0)
{
    (void)a0;
    return 0;
}

uint32_t CCALL ws2_32_htons_c(uint32_t a0)
{
    (void)a0;
    return 0;
}

uint32_t CCALL ws2_32_inet_addr_c(uint32_t a0)
{
    (void)a0;
    return 0;
}

uint32_t CCALL ws2_32_inet_ntoa_c(uint32_t a0)
{
    (void)a0;
    return 0;
}

uint32_t CCALL ws2_32_sendto_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5)
{
    (void)a0; (void)a1; (void)a2; (void)a3; (void)a4; (void)a5;
    return 0;
}

uint32_t CCALL ws2_32_socket_c(uint32_t a0, uint32_t a1, uint32_t a2)
{
    (void)a0; (void)a1; (void)a2;
    return 0;
}

uint32_t CCALL ws2_32_WSACleanup_c(void)
{
    return 0;
}

uint32_t CCALL ws2_32_WSAStartup_c(uint32_t a0, uint32_t a1)
{
    (void)a0; (void)a1;
    return 0;
}

/* Drives: C: is the hard disk, D: the game CD */

/* GetDriveTypeA */
uint32_t CCALL GetDriveTypeA_c(uint32_t a0)
{
    const char *p = (const char *)GUEST_MEM(a0);
    fprintf(stderr, "GetDriveTypeA_c: %s\n", p ? p : "(null)");
    fprintf(stdout, ">>> GetDriveTypeA_c: '%s'\n", p ? p : "(null)");
    fflush(stdout);
    if (p == NULL) return 1;
    switch (toupper((unsigned char)p[0])) {
        case 'C': return 3; /* DRIVE_FIXED */
        case 'D': return 5; /* DRIVE_CDROM */
        default: return 1;  /* DRIVE_NO_ROOT_DIR */
    }
}

/* GetLogicalDriveStringsA */
uint32_t CCALL GetLogicalDriveStringsA_c(uint32_t a0, uint32_t a1)
{
    static const char drives[] = "C:\\\0D:\\\0";
    fprintf(stderr, "GetLogicalDriveStringsA_c: a0=%u, a1=%u\n", a0, a1);
    if (a1 == 0 || a0 < sizeof(drives)) return (uint32_t)sizeof(drives);
    memcpy(GUEST_MEM(a1), drives, sizeof(drives));
    ((char *)GUEST_MEM(a1))[sizeof(drives)] = 0;
    return (uint32_t)(sizeof(drives) - 1);
}

/* GetVolumeInformationA */
uint32_t CCALL GetVolumeInformationA_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6, uint32_t a7)
{
    const char *root = a0 ? (const char *)GUEST_MEM(a0) : "";
    fprintf(stdout, ">>> GetVolumeInformationA_c: root='%s'\n", root);
    fflush(stdout);
    fprintf(stderr, "GetVolumeInformationA_c: root='%s'\n", root);
    if (toupper((unsigned char)root[0]) != 'D') { Winapi_SetLastError(3); return 0; }
    if (a1 && a2) { strncpy((char *)GUEST_MEM(a1), "TNP", a2); ((char *)GUEST_MEM(a1))[a2 - 1] = 0; }
    if (a3) *(uint32_t *)GUEST_MEM(a3) = 0x07B20100u;  /* Original CD serial number */
    if (a4) *(uint32_t *)GUEST_MEM(a4) = 255;
    if (a5) *(uint32_t *)GUEST_MEM(a5) = 0x1; /* FS_CASE_IS_PRESERVED */
    if (a6 && a7) { strncpy((char *)GUEST_MEM(a6), "CDFS", a7); ((char *)GUEST_MEM(a6))[a7 - 1] = 0; }
    return 1;
}

#ifdef __cplusplus
}
#endif
