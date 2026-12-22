# Media Player DSP

Windhawk mod. Brings the sound of AudioBurst FX / AudiophileX, QO Labs' Winamp plugin from 2008, to the new Windows 11 Media Player and classic Windows Media Player. The amps are rebuilt from the original's own preset data.

- **The original's sounds:** the four AudiophileX amps (Natural, Reference, Euphonic, Dynamic-XSPL), nine PowerFX presets and Studio Sound FX, on one 64-bit engine: 23-band EQ, 7-band crossover with per-band compression, transient shaping and limiting, a global compressor and lookahead limiter, stereo width and room reverb
- **Loudness matched** to normal playback as you listen (K-weighted, like LUFS): 1 dB louder by default, never quieter
- **Power button**, the Windhawk logo (lit when on), in the new Media Player's control bar and in classic Windows Media Player right of the volume slider. Right-click it for quick settings: active FX, amp, loudness, HQ, the frequency curve (new Media Player), crossfader, beeps and the output limiter, remembered until you change the same setting in Windhawk. Switching it, or changing any setting while music plays, crossfades over 40 ms
- **Output:** bit depth with dither, mono or stereo fold-down, fade-ins on open, play, seek or skip, beeps on playback events, and a frequency curve (the new Media Player only: a strip above the playback controls in the player's own colours, with the pages and Now playing ending above it)
- **Exact** (single rate, like the original) or **HQ** (4x oversampled saturation) processing. With Main power off the audio passes through bit for bit

![The power button in Media Player's control bar, switched off and on, in the dark and then the light theme](https://raw.githubusercontent.com/akilluminati47/windhawk-mods/81ebac996942f2e27c1d522ac1cb6958c2a107f7/power-button.gif)

![The power button's quick settings menu, with the Amp selection and Loudness submenus](https://raw.githubusercontent.com/akilluminati47/windhawk-mods/81ebac996942f2e27c1d522ac1cb6958c2a107f7/quick-settings.gif)

Install: paste `media-player-dsp.wh.cpp` into Windhawk → Create a new mod → Compile.

## Play queue shortcut

The new Media Player has no link to its Play queue page. `play-queue/` has a small helper, `PlayQueue.exe`, that opens Media Player and asks the mod to go to the Play queue (without the mod it just opens Media Player):

1. Build it: `bash build.sh` in Git Bash (uses Windhawk's compiler).
2. Make its icon, Media Player's own: `python make-icon.py (Get-AppxPackage Microsoft.ZuneMusic).InstallLocation` in PowerShell (needs Pillow).
3. Put a "Media Player Queue" shortcut on the desktop: `.\make-shortcut.ps1`. Right-click it and pick Pin to taskbar to have it there too.

## Status

Tested in the new Media Player (11.2610) and in classic Windows Media Player (the 32-bit `wmplayer.exe` the Start menu opens). Builds for x64, ARM64 and 32-bit x86.

Not affiliated with or endorsed by QO Labs.
