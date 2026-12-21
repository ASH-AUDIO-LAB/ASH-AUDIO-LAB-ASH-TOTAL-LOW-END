# ASH TOTAL LOW-END

ASH Audio Lab — low-end instrument/effect for Ableton Live 12.

## Implemented in the current source
- Synthesized kick with pitch drop, body, transient/noise click and adjustable decay.
- Independent sub, bass, low-rumble, mid-rumble and high-rumble voices.
- Internal kick-triggered ducking.
- Dedicated stereo external sidechain input with peak detection and adjustable duck release.
- Drive/saturation and output control.
- AU and VST3 targets for macOS.
- APVTS parameter state persistence for DAW project recall.

## Development roadmap
- Sample-accurate host-tempo kick triggering and transport edge-case handling.
- Per-layer filters, EQ, envelopes, reverb, delay, feedback and modulation.
- Kick analysis and bass-generation workflow for imported audio.
- Presets, A/B, randomization with locks and saved variations.
- Editable processing-chain generator and low-CPU modes.
- Automated DSP tests, plugin validation and CPU profiling at multiple instances.

The sonic direction is dark, hypnotic, deep and controlled: original ASH sound design, not copies of other artists' presets or recordings.

## Build
Requirements: macOS, Xcode Command Line Tools, CMake 3.22+, and internet access on first configure to fetch JUCE.

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
```

## Verification
GitHub Actions builds the AU and VST3 bundles on macOS 15 and uploads them as a workflow artifact when the build and bundle checks pass. A source commit is not a verified installer; use the artifact from a successful run.
