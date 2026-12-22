# ASH TOTAL LOW-END

ASH Audio Lab — low-end instrument/effect for Ableton Live 12.

## Current implementation

- Synthesized kick with pitch drop, body, transient/noise click, decay and tuning.
- Independent sub, bass, low-rumble, mid-rumble and high-rumble voices.
- Independent high-pass and low-pass controls for the kick and each generated layer.
- Stereo four-band parametric master EQ (low, low-mid, high-mid, high).
- Internal kick-triggered ducking and dedicated stereo external sidechain input.
- Adjustable sidechain release, drive/saturation, output and dry/wet blend.
- CPU-aware voice gating: layers at zero level are skipped completely, while active delay sends keep their voice running.
- 24 factory sound profiles spanning dry impact, deep sub, tribal drive, hypnotic rumble and industrial pressure.
- Save/load user presets as portable `.ashpreset` files.
- In-session A/B snapshots for fast sound comparison.
- Six randomizer lock groups (kick, sub, bass, low rumble, mid rumble and high rumble) so sound variations can preserve selected layers.
- Independent saturation and delay-send controls for kick, sub, bass, low rumble, mid rumble and high rumble.
- Six independent delay feedback paths with shared delay-time and feedback controls.
- Host transport/tempo synchronization with PPQ-based sample-position triggering.
- APVTS state persistence for DAW project recall.
- macOS AU and VST3 targets.

## Sound direction

Dark, hypnotic, deep and controlled low-end for underground techno. The sound design is original ASH Audio Lab material, not copies of other artists' recordings or presets.

## Factory library

The 24 factory profiles are original synthesis starting points, not samples or copies of third-party artists. Each profile configures kick body/decay/click, sub and bass tuning, rumble density, filtering, ducking and saturation. Use SAVE to build a personal `.ashpreset` collection; A/B snapshots are temporary within the current plug-in session.

## Integrated build status

The current `main` branch includes the per-layer envelopes, shared reverb return with independent layer sends, delay and modulation, offline kick analysis with complementary bass setup, four-slot serial chain generator, and six randomizer lock groups. These features are included in the universal AU/VST3 build produced by GitHub Actions.

## Remaining validation and roadmap

- Test the installer and plug-in loading in Ableton Live 12 on both Apple Silicon and Intel macOS systems.
- Measure CPU use at 1, 10 and 20 plug-in instances, including long reverb/delay tails.
- Add selectable ECO / NORMAL / HIGH / RENDER quality modes and real oversampling choices after profiling establishes useful CPU/quality trade-offs.
- Add automated DSP regression tests for pitch, envelope decay, filter stability, delay bounds, and sidechain response.
- Review the UI at common Ableton window sizes and verify save/load, A/B snapshots, preset switching, and sidechain routing in a real host.

## Build

Requirements: macOS, Xcode Command Line Tools, CMake 3.22+, and internet access on first configure to fetch JUCE.

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
```

## Verification

GitHub Actions builds the AU and VST3 bundles on macOS 15, checks that both bundles exist, and uploads them as an artifact when the build succeeds. A source commit is not a verified installer; use only the artifact from a successful run.


## External kick analysis and complementary bass

Use **ANALYZE KICK + BASS** to load a kick audio file (WAV, AIFF, FLAC, OGG or MP3). Offline analysis estimates dominant low-frequency pitch, transient strength and decay, then sets the kick controls and creates a complementary sub/bass starting point with frequency separation and ducking. This is an analysis-assisted starting point, not source separation or automatic stem extraction; audition and fine-tune the result in context.


## Per-layer modulation

A shared low-frequency oscillator now provides independent modulation depth for kick, sub, bass and each rumble band, with a rate control. Each layer has its own depth; leave it at zero for a static signal or raise it for controlled movement and evolving hypnotic low-end. The LFO runs in the audio engine and does not require external MIDI.


## Tempo-triggered layer envelopes

Sub, bass and all three rumble layers have independent decay controls. Their envelopes retrigger on each host-transport beat, allowing short percussive low-end shapes or long overlapping tails. At the maximum decay setting they remain close to sustained voices. Kick decay remains independently controlled by its dedicated kick envelope.


## Kick pitch-sweep design

Kick pitch-drop depth and sweep speed are now independent parameters. Shape the initial downward frequency movement from a subtle weight shift to a hard transient dive, and tune how quickly it settles on the base frequency. This complements the existing kick tuning, click and decay controls.


## Selectable saturation characters

Choose between three global saturation curves: tube-style tanh, hard clipping, and a softer rational clipper. The selected character is shared by the master drive and all per-layer saturation stages, while each layer retains its own drive amount. The choice is stored with the plug-in state and presets.


## External sidechain calibration

The external sidechain now has independent threshold and sensitivity controls. Set the threshold to ignore bleed/noise from the trigger bus, then adjust sensitivity for the desired duck depth. The external sidechain still requires an Ableton Live sidechain route into the plug-in's dedicated sidechain input; internal kick ducking remains available separately.


## Tempo-synchronised delay

Layer delay can now run free in milliseconds or synchronise to host tempo using bar, half-note, quarter, eighth, dotted-eighth, sixteenth and eighth-note triplet divisions. If the host does not provide a valid tempo, the engine falls back to the free delay-time value. Each layer retains its independent delay send and shared feedback setting.


## Editable ASH Chain Generator

The master output now includes four serial processing slots. Each slot can be set independently to **Bypass, Saturation, Low-pass, High-pass, or Echo**. The order is the order of the four slots, so moving a module means assigning it to a different slot; the audio callback executes that order on the live signal. Slot selections are saved with the host state and ASH presets. Echo uses the existing delay-time and feedback controls. The chain is applied after the generated/dry blend and before the four-band master EQ, leaving the per-layer synthesis, filtering, saturation, delay sends and reverb sends intact.

The four slots are intentionally lightweight: one-pole filters, bounded delay buffers allocated during prepareToPlay, and a simple saturator. The chain stages perform no file I/O or buffer allocation in the audio callback.

## Industrial editor layout

The editor uses a dark graphite surface with ASH amber accents and a wider 8-column control grid. Controls are visually grouped into four processing areas: Kick/Core, Filters/Master EQ, Drive/Delay, and Space/Modulation. Section accents and tooltips improve navigation without changing parameter IDs, automation mapping, or DSP behavior. The editor opens at 1240 × 980 and is resizable (1080 × 900 minimum) so the full control surface is more practical on common desktop displays.
