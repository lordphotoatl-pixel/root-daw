Other people's code that Root is built with, besides JUCE. Each folder is a copy of the released source, unchanged except where noted.

lame    LAME 3.100, https://lame.sourceforge.io. Makes MP3 files. GNU LGPL 2 or later, see lame/COPYING.
        Only libmp3lame. config.h is Root's own, in place of the one its configure script writes.
alac    Apple Lossless Audio Codec, https://github.com/macosforge/alac at c38887c. Makes and reads ALAC. Apache 2.0, see alac/LICENSE.

opus    CMake fetches Opus 1.5.2, https://opus-codec.org, for Opus files. Only its licence is kept here. BSD, see opus/COPYING.

All three licences go into the "Licences" folder next to Root.exe, and on the Mac download. AAC files are made by the encoder that's part of Windows or macOS.
