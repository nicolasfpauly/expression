# Expression

OP-1 original · Hundekraft 3.4 beta 25 · NFP 4.9.0 Classic · v5

## Drum expression

Select **T2** on a classic sampled drum kit and hold **Shift**. Play a pad to select it. The keyboard uses [Qatsi’s 24-key artwork](https://github.com/nicolasfpauly/qatsi/blob/2e71e51d27babf8c98d53f74ed466e9750899a5e/art/source.json), redrawn with native shapes. The white outline follows the selected pad. A centre dot marks every key in its choke group, including the selected key.

<img src="images/drum.png" alt="One Shot, Mono, choke group 2, 24 ms fade. Pad 08 is outlined and pads 04, 08 and 11 share a dot." width="640">

| Encoder | Turn | Press |
| --- | --- | --- |
| Blue · Mode | Gate, One Shot, Loop | Cycle mode |
| Green · Polyphony | Poly or Mono | Toggle same-pad retrigger behaviour |
| White · Choke | Off or group 1–4 | Cycle groups |
| Orange · Choke Time | 0–100 ms | Reset to 0 ms |

Put open and closed hi-hats in the same group. Set 24 ms on the open hat to give it a short tail when the closed hat plays. The time belongs to the pad being cut. Mono uses the same fade when a pad retriggers itself. Zero uses the native gate release. Timing is approximate, in 64-sample blocks at 44.1 kHz. Simultaneous hits in one group favour the highest voice index.

Mode changes the original OP-1 kit’s playback mode. The Mono / Poly switch is an Expression addition for repeated hits on the same pad. It does not set the voice count for the whole kit. Polyphony, group and time are local to each of the 24 pads in each of the eight slots. They stay when you replace a kit in the same slot and do not travel with an exported preset. Designed for classic sampled kits, without Drum+ or Sampler+. DBox and synthesised kits are excluded.

**Upgrading** · Replace Keyvel v8 with [Keyvel v9](https://github.com/nicolasfpauly/keyvel) before installing Expression v5 to avoid two choke handlers. The existing v8 group settings are reused. Expression also works without Keyvel. Host tests cover group logic and fade steps. Audio timing and gestures still need verification on the OP-1.

## Synth expression

Hold **Shift on T2** to choose what the arrow keys do. On a compatible synth, set Arrows to Pitch for bends without holding Shift. Shift + arrows then changes octave.

<br>

<img src="images/pitch.png" alt="Polyphonic mode with arrows set to pitch and a twelve-semitone range" width="640">

<br>

## Keep your octave keys

Turn white back to Octave for the usual arrow behaviour. Hold Shift while playing to bend instead. The arrow assignment also works after leaving the T2 screen.

<br>

<img src="images/octave.png" alt="Mono play mode with portamento and the arrows set to octave" width="640">

<br>

While holding Shift on T2, turn orange to set the bend range from 1 to 24 semitones. Press the white encoder with Shift held to reset the range to 12.

Host previews use example settings and OG UI Rounded V5 on a 320 × 160 grid.

## Install

[expression.knl](dist/expression.knl)

For synth controls use the standard T2 envelope page. Custom T2 pages may handle these controls themselves.

These are experimental builds for the original OP-1. Keep a copy of your previous plugin before replacing it. In [Qennel](https://github.com/nicolasfpauly/Qennel), apply the selected file or files, restart and check that each one is loaded. Compatibility with unmodified Hundekraft is unverified.

## Build

Use the matching SDK and Blackfin toolchain. The source in `src/` is an overlay. The script works on a temporary copy and writes the binaries to `dist/`.

```sh
export KENNEL=/path/to/ext/kennel
export TC=/path/to/blackfin-toolchain
export PYTHON=python3.14
./build.sh
shasum -a 256 -c SHA256SUMS
```

## Host test

`cc -Isrc tests/choke.c -o /tmp/expression-test && /tmp/expression-test`

## Credits

Nicolas Franck Pauly · NFP. Based on Hundekraft and pcppcp’s op1r work. Independent project for the Teenage Engineering OP-1. See [LICENSE](LICENSE) and [NOTICE](NOTICE).
