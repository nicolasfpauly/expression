# Expression

## Beta 35 review

Original OP-1 · HK 3.4 beta 35 · Blackfin GCC 7.3.0. Local SDK checks only. Hardware testing pending.

- [expression.knl](dist/expression.knl?raw=true) · 11,074 bytes of RAM


Pitch bend for synths and choke groups for drums.

v7 · HK 3.4 beta 35 · OP-1 original

[Download expression.knl](dist/expression.knl?raw=true) · [Guide](https://nicolasfpauly.github.io/Qennel/knl/#expression)

<img src="images/pitch.png" alt="Synth with a 12-semitone pitch range" width="640">

## Controls

### Synth

Hold **Shift** on T2. Turn white to choose Pitch or Octave for the arrows. Shift + arrows gives the other function. Turn orange for 1–24 semitones. Click white while holding Shift to reset to 12.

### Drum

Hold **Shift** on T2 with a sampled kit. Play a pad or turn blue to select it. Turn green to assign a group. Pads in the same group cut each other off over 50 ms.

Click blue to clear or restore a pad. Click green to bypass or resume its group.

A 2 px coloured outline shows the choke group. Thin grey outlines mark unassigned pads. The outer rectangle selects one pad. Bypassed groups dim.

<img src="images/drum.png" alt="Expression Drum with four outlined choke groups and F3 selected" width="640">

## Install

Install once for both pages. DBox and synthesised drums are excluded. Replace KeyVel v8 if present to avoid duplicate choke handlers. Hardware testing pending.

## Credits

Nicolas Franck Pauly · Hundekraft · [Licence](LICENSE) · [Notice](NOTICE)
