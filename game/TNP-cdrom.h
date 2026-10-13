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

#ifndef TNP_CDROM_H
#define TNP_CDROM_H

#include <stdint.h>

#include "TNP-file.h"

/* The game's CD, drive D: (TNP-cdrom.c): an image from a cue sheet, or the
 * game directory itself when it is a copy of the disc. */

#define TNP_CD_SECTOR_DATA 2048
#define TNP_CD_MAX_TRACKS 99

typedef struct {
    char dos_name[13];      /* upper case, no ";1" */
    uint32_t lba;
    uint32_t size;
    int directory;
} tnp_cd_entry;

/* An audio track's source. `compressed`: a whole file SDL_mixer decodes
 * (ogg, wav, ...), starting `start_frames` CD frames (1/75 s) in. Otherwise
 * raw CDDA, 2352-byte sectors of 44.1 kHz 16-bit stereo, at byte `offset`,
 * big-endian when `swap`. */
typedef struct {
    const char *path;
    int compressed;
    int swap;
    int64_t offset;
    int32_t start_frames;
} tnp_cd_audio;

#ifdef __cplusplus
extern "C" {
#endif

/* Finds the disc: $TNP_CD_IMAGE (a cue sheet), else <game_dir>/CD. 0 when
 * there is one. */
int TNP_CdInit(const char *game_dir);
void TNP_CdDeinit(void);
int TNP_CdPresent(void);
const char *TNP_CdCue(void);

/* `path` is relative to the CD's root, '\' or '/' separated, any case. */
int TNP_CdFind(const char *path, tnp_cd_entry *entry);
/* Opens a file for reading; NULL when it is not there. */
tnp_file *TNP_CdOpen(const char *path);
/* Calls `visit` for each entry of the directory `path` ("" = root), '.' and
 * '..' left out. */
int TNP_CdList(const char *path, void (*visit)(const tnp_cd_entry *entry, void *arg), void *arg);
/* The 2048 data bytes of sector `lba` of an image's data track. */
int TNP_CdReadSector(uint32_t lba, uint8_t *data);

int TNP_CdAudioTrack(int track, tnp_cd_audio *audio);
/* The highest track number of the disc (0: none), whether a track is audio,
 * and its length in sectors (up to the next track of the same file, or the
 * end of the file; 0 when that is not known, for a compressed track). */
int TNP_CdLastTrack(void);
int TNP_CdTrackIsAudio(int track);
int32_t TNP_CdTrackSectors(int track);

/* Returns the disc directory path (for D:\ redirection), or empty string. */
const char *TNP_CdDiscDir(void);

#ifdef __cplusplus
}
#endif

#endif
