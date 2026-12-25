# uFx Tuner

Chromatic tuner with an adjustable reference pitch (A = 430 to 444 Hz), THRU or MUTE while tuning. An Umberfield plugin, built as a VST3 and a standalone app with JUCE 8.

## Presets
The bar at the top of the window lists the reference presets (A = 440, 442, 444, 432, 430 Hz) and **Your presets**. **<** and **>** step through them. **Save** asks for
a name and stores all the current settings in `Documents / Umberfield Presets / uFxTuner` (a small `.ufxpreset` file, safe to copy to another
computer); **Delete** moves one of your presets to the trash, and **Open the presets folder** shows them. The same presets appear in
the uFxTuner built into The Workshop.

## Build

```
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release --parallel
ctest --test-dir build -C Release --output-on-failure
```

The VST3 and the standalone app end up in `build/uFxTuner_artefacts/Release`. On every push, GitHub Actions builds Windows,
macOS and Linux, runs the DSP test and makes the Windows installer (`uFxTuner-Setup.exe`, under the run's artifacts).
The installer always installs the VST3, optionally the standalone app, and can put a shortcut on the desktop.

## Audio settings in the standalone app
**Options > Audio/MIDI Settings** picks the audio device. On Windows, set **Audio device type** to **ASIO** to use your interface's own
driver. Untick **Mute audio input** there if the tuner doesn't react. The ASIO headers come with JUCE (8.0.11 or later) under GPLv3 or
Steinberg's proprietary licence: a closed-source release needs Steinberg's signed agreement.

## Installing (Windows, Mac and Linux)

Every push builds all three on GitHub. Open the run under **Actions** and download from its artifacts:

- **uFxTuner-Windows** (from *Build*): run `uFxTuner-Setup.exe`. The VST3 goes to `C:\Program Files\Common Files\VST3\Umberfield Audio`, the app to
  `C:\Program Files\Umberfield Audio`, with a Desktop shortcut if you want one.
  A copy from before the Umberfield Audio folder is removed. The bare VST3 is in the download too.
- **uFxTuner-Mac** (from *Build Mac*): open `uFxTuner-Mac.pkg`, for Intel and Apple Silicon, macOS 11 or later. It installs the VST3, the Audio
  Unit (Logic, GarageBand), and the app in *Applications / Umberfield Audio* with a Desktop shortcut if you want one. It is not signed with an Apple developer account, so the first time macOS
  blocks it: open *System Settings > Privacy & Security* and click *Open Anyway*.
- **uFxTuner-Linux** (from *Build*): unpack `uFxTuner-Linux.tar.gz` and run `./install.sh`. The VST3 goes to `~/.vst3/Umberfield Audio`, the app to
  the applications menu, with a Desktop shortcut if you want one.
  `./install.sh --uninstall` removes it. Built on Ubuntu 24.04 (needs glibc 2.39 or later).
