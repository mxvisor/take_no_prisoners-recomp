Take No Prisoners for Linux (x64)
Development version

Original Windows Take No Prisoners CD version is required for playing:
the installed game and an image of its CD.

This is a static recompilation of the game's tnp.exe; it replaces it.
The port is not finished: expect bugs.

Libraries
---------

The game needs the 64-bit library SDL2 (on debian based distributions the
package libsdl2-2.0-0). SDL2_mixer is in the archive, beside the program
(libSDL2_mixer-2.0.so.0); the program takes it before the system's.

The binary needs glibc @GLIBC_MAX@ or newer.


Installation
------------

Put files from this archive into the installed game's directory
(the directory with tnp.exe).

1) install Take No Prisoners on your PC (or copy the installed game from another computer)
2) copy the files from this archive into the game's directory
3) put an image of the CD into the directory CD in the game's directory
   (see "The CD")
4) run the game: take-no-prisoners-x64 in the game's directory


The CD
------

The game reads its CD as drive D:. The CD is an image of it: a cue sheet and
its image file (TNP.cue and its image), in the directory CD in the game's
directory; the environment variable TNP_CD_IMAGE (the cue sheet) takes it
from elsewhere.


Saved games
-----------

The game writes its files into the game's directory. The environment
variable TNP_WRITE_ROOT (an absolute path) puts them elsewhere; the game
then reads its own files from there first.


Configuration
-------------

The port's settings are in take-no-prisoners.cfg in the game's directory; the file
describes them. Another file can be given with --config-file=FILE. Without
the file the game plays with sound and music.

The environment variables are:
TNP_CD_IMAGE    the CD's cue sheet (see "The CD")
TNP_DATA_DIR    the game's directory, when it is not the program's own
TNP_WRITE_ROOT  where the files the game writes go (see "Saved games")
TNP_NOSOUND=1   no digital sound (=0: sound, whatever the file says)
TNP_NOMUSIC=1   no music (=0: music, whatever the file says)


Misc
----

The window can be resized.

The game is recompiled with SR, the static recompiler: https://github.com/M-HT/SR
