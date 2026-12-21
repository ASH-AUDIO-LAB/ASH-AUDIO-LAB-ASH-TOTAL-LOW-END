# ASH TOTAL LOW-END

ASH Audio Lab — low-end instrument/effect for Ableton Live 12.

## Current implementation

- Synthesized kick with pitch drop, body, transient/noise click, decay and tuning.
- Independent sub, bass, low-rumble, mid-rumble and high-rumble voices.
- Independent high-pass and low-pass controls for the kick and each generated layer.
- Stereo four-band parametric master EQ (low, low-mid, high-mid, high).
- Internal kick-triggered ducking and dedicated stereo external sidechain input.
- Adjustable sidechain release, drive/saturation, output and dry/wet blend.
- Eight factory sound profiles plus controlled randomization.\n- Save/load user presets as portable `.ashpreset` files.\n- In-session A/B snapshots for fast sound comparison.\n- Independent saturation controls for kick, sub, bass, low rumble, mid rumble and high rumble.
- Host transport/tempo synchronization with PPQ-based sample-position triggering.
- APVTS state persistence for DAW project recall.
- macOS AU and VST3 targets.

## Sound direction

Dark, hypnotic, deep and controlled low-end for underground techno. The sound design is original ASH Audio Lab material, not copies of other artists' recordings or presets.

## Next development blocks

- Save/load user presets and A/B snapshots.
- Per-layer envelopes, saturation, reverb, delay and modulation.
- Audio analysis workflow: analyse an imported kick and generate complementary bass/rumble.
- Editable chain generator and locked random variations.
- CPU modes, oversampling options, automated DSP tests and multi-instance profiling.
- Final AU/VST3 validation in Ableton Live 12.

## Build

Requirements: macOS, Xcode Command Line Tools, CMake 3.22+, and internet access on first configure to fetch JUCE.

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
```

## Verification

GitHub Actions builds the AU and VST3 bundles on macOS 15, checks that both bundles exist, and uploads them as an artifact when the build succeeds. A source commit is not a verified installer; use only the artifact from a successful run.
