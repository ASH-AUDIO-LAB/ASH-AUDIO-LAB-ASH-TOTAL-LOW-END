# ASH TOTAL LOW-END

ASH Audio Lab — low-end instrument/effect for Ableton Live 12.

## Project status
Early development scaffold. This repository is the source of truth; no ZIP handoffs are required.

## Planned architecture
- Kick synthesis: pitch envelope, body, transient/click, decay and saturation.
- Independent sub, bass, low-rumble, mid-rumble and high-rumble layers.
- Per-layer filtering, EQ, envelopes and effects.
- Internal kick-to-layer ducking plus an external sidechain input path.
- Presets, randomization with parameter locks, A/B and editable processing chains.
- Low-CPU modes and profiling for multiple instances.
- macOS AU and VST3 builds.

## Build
Requirements: macOS, Xcode Command Line Tools, CMake 3.22+, and internet access on first configure to fetch JUCE.

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
```

## Verification
GitHub Actions builds AU and VST3 on macOS. A successful build artifact is a development build, not yet a release installer. Audio behaviour, latency, CPU and Ableton Live 12 compatibility still require testing.

## Audio design note
The initial DSP milestone is intentionally conservative. External-track sidechain cannot be inferred magically: Ableton must route a sidechain signal to the plugin's dedicated input bus. Internal ducking can operate on the plugin's own generated kick.
