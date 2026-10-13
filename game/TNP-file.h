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

#ifndef TNP_FILE_H
#define TNP_FILE_H

#include <stddef.h>
#include <stdint.h>
#include <stdio.h>

/* An open DOS file: a host file (the game directory and the write root), or
 * a file on the CD (TNP-cdrom.c), which is read out of the image sector by
 * sector.  The calls mirror the stdio ones the file I/O replacements need. */
typedef struct tnp_file tnp_file;

#ifdef __cplusplus
extern "C" {
#endif

tnp_file *tnp_file_host(FILE *file);
tnp_file *tnp_file_cd(uint32_t lba, uint32_t size);

size_t tnp_fread(void *buffer, size_t length, tnp_file *file);
size_t tnp_fwrite(const void *buffer, size_t length, tnp_file *file);
int tnp_fseek(tnp_file *file, long offset, int origin);
long tnp_ftell(tnp_file *file);
int tnp_fgetc(tnp_file *file);
int tnp_fungetc(int character, tnp_file *file);
int tnp_fputc(int character, tnp_file *file);
/* Cuts or extends the file to its current position, as DOS's zero-byte
 * write does; -1 on a CD file or a failure. */
int tnp_ftruncate(tnp_file *file);
int tnp_feof(tnp_file *file);
int tnp_ferror(tnp_file *file);
void tnp_clearerr(tnp_file *file);
void tnp_setbuf(tnp_file *file, int buffered);
int tnp_fclose(tnp_file *file);

#ifdef __cplusplus
}
#endif

#endif
