# ASH per-layer reverb engine

The reverb section provides six independent sends: kick, sub, bass, low rumble, mid rumble and high rumble.

## Controls
- **Layer sends:** determine how much of each source enters the shared reverb return.
- **Room size:** controls the perceived room scale.
- **Damping:** controls high-frequency decay.
- **Stereo width:** controls the width of the stereo return.

## DSP design
The six sources feed one shared JUCE reverb instance. This keeps the per-layer send workflow while avoiding six full reverb engines running simultaneously. The return is mixed back into the generated signal and the plug-in reports a five-second tail to the host.

Keep sub and kick sends conservative when protecting mono compatibility and low-frequency definition. Use the mid/high rumble sends for more audible space and texture.

The layer sends are part of preset state and are included in randomization; the existing layer lock groups protect the corresponding sends when randomizing.
