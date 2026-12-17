// Master volume of the default output device.
#pragma once

// False when there is no output device.
bool audio_volume_read(int &level, bool &muted); // level 0..100
bool audio_volume_write(int level);              // also unmutes above 0
