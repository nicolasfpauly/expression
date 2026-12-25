# Expression

OP-1 original · Hundekraft 3.4 beta 25 · NFP 4.9.0 · 3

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

Use a synth with the standard T2 envelope page. Custom T2 pages may handle these controls themselves. This is the Expression 3 build from the NFP keyboard experiments, rebuilt against the beta 25 tree.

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

## Credits

Nicolas Franck Pauly · NFP. Based on Hundekraft and pcppcp’s op1r work. Independent project for the Teenage Engineering OP-1. See [LICENSE](LICENSE) and [NOTICE](NOTICE).
