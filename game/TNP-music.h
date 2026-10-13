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

#ifndef TNP_MUSIC_H
#define TNP_MUSIC_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* CD audio for MSCDEX PLAY/STOP/RESUME AUDIO (TNP-runtime.c's handle_mscdex).
 * data_root is the directory with MASSD.EXE; the music sources are looked up
 * relative to it (TNP-music.c). */
void TNP_MusicInit(void);
void TNP_MusicDeinit(void);
/* Play `sectors` sectors (1/75 s each) of Red Book track `track`, starting
 * `offset` sectors into it. */
void TNP_MusicPlay(int track, uint32_t offset, uint32_t sectors);
/* MSCDEX semantics: the first STOP pauses, a second one ends play. */
void TNP_MusicStop(void);
void TNP_MusicResume(void);
/* For an MCI CD audio device (WinApi-mci.c): stop at once, pause, whether a
 * track is still playing (not paused, not finished), the music volume
 * (0..128, kept for the next tracks). */
int TNP_MusicEnabled(void);
void TNP_MusicHalt(void);
void TNP_MusicPause(void);
int TNP_MusicPlaying(void);
void TNP_MusicVolume(int volume);

#ifdef __cplusplus
}
#endif

#endif
