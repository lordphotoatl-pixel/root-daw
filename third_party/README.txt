Other people's code that Root is built with, besides JUCE. Each folder is a copy of the released source, unchanged except where noted.

lame    LAME 3.100, https://lame.sourceforge.io. Makes MP3 files. GNU LGPL 2 or later, see lame/COPYING.
        Only libmp3lame. config.h is Root's own, in place of the one its configure script writes.
alac    Apple Lossless Audio Codec, https://github.com/macosforge/alac at c38887c. Makes and reads ALAC. Apache 2.0, see alac/LICENSE.
        ALACDecoder.cpp has two lines of Root's own, so a damaged file can't make it write past its buffers.

opus    CMake fetches Opus 1.5.2, https://opus-codec.org, for Opus files. Only its licence is kept here. BSD, see opus/COPYING.

faad2   FAAD2, https://github.com/knik0/faad2 at a335040. Reads AAC, for damaged files and where the computer can't. GNU GPL 2 or later, see faad2/COPYING.
        Only libfaad. "Code from FAAD2 is copyright (c) Nero AG, www.nero.com"
minimp3 https://github.com/lieff/minimp3. Reads damaged MP3 files. Public domain (CC0), see minimp3/LICENSE. minimp3.c is Root's own.
dr_libs dr_wav 0.14, https://github.com/mackron/dr_libs. Reads the rarer kinds of WAV. Public domain or MIT-0, see the end of dr_wav.h. dr_wav.c is Root's own.

The licences go into the "Licences" folder next to Root.exe, and on the Mac download. AAC files are made by the encoder that's part of Windows or macOS.
