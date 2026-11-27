# Threading and DSP

Open this folder in VS Code on macOS. The build uses CMake, Ninja, Python 3 and the Xcode command-line tools. Debugging uses Homebrew LLDB and the LLVM LLDB DAP extension.

- **Cmd+Shift+B** builds the selected Debug format.
- Choose **Standalone** or **VST3 (REAPER)** in Run and Debug, then press **F5**. The VST3 configuration builds the plugin, links it into the user VST3 folder and starts a separate REAPER instance with the lesson on a track.
- In Standalone, drop an audio file on the top bar and press **Play**. The slider seeks through the file.

The build uses the adjacent JUCE course checkout when available. Set `JUCE_DIR` to select another checkout. Otherwise CMake fetches JUCE 9.0.5. The build generates and bundles both demonstration WAVs.

## Session files

| Page | Source | Starting point |
| --- | --- | --- |
| Message Thread | `Source/Examples/MessageThreadExampleProcessor.cpp` | A button synchronously reads ten minutes of stereo WAV while the message thread drives the spinner. |
| Thread Races and Deadlocks | `Source/Examples/ThreadRacesExampleProcessor.cpp` | Two pool jobs call the same increment loop. Start resets the counter. Its unsynchronised accesses are an intentional C++ data race with undefined behaviour. The displayed total can vary or reach 20,000. |
| Audio Thread | `Source/Examples/AudioThreadExampleProcessor.cpp` | Each click loads a five-second, 24-channel, 192 kHz one-shot. Stereo playback uses the first two channels. The audio callback reads the file, renders it, and destroys the finished voice. Play a backing track and compare the displayed load time with the block duration. |
| juce dsp | `Source/Examples/DspRackExampleProcessor.cpp` | Three serial slots accept the two-parameter processors in `Source/Phaser.cpp` and `Source/Delay.cpp`. |

A fresh instance passes audio through. The host state stores the selected page, slot choices and effect parameters. In REAPER, save the lesson project to retain that state across launches.
