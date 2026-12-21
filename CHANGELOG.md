# Changelog

## [0.1.1] - 2026-12-19

- Added a two-pass restore that checks the backup before writing, verifies each sector and commits bank ownership last. Retry an interrupted restore with the updated updater and matching firmware.
- Protected legacy saves during setup. The updater now saves persistent audio with the running instrument’s patches and settings. Complete restores reproduce every audio slot. Older patch-only backups leave audio unchanged.
- Improved USB MIDI recovery and updater port selection during reconnects.
- Fixed G8 smoothing so bypass returns to unity gain.
- Corrected external clock startup, shifted controls and short recording handling.

## [0.1.0] - 2026-12-19

- Added USB MIDI transfers for individual user patches and a persistent two-second tape. Removing the uploaded tape restores the demo.
- Added shared SMK-37 storage and verified backup and restore in the updater. Compatible updates keep saves. Confirming an instrument switch erases the previous banks and settings. Back up each instrument before switching.
- Skipped trailing idle grain slots per voice and calculated stereo gains at grain creation. Chords still share the grain budget.
- Added automatic vectorscope zoom up to 16× for quiet signals while preserving stereo balance and audio levels.
- Added keyboard tape playback, loop editing, USB recording and overdubbing, plus local sample import in the simulator.
- Added 1–8 voices with independent tape heads, stereo grains, feedback buffers and a default of four voices. GLOBE → Audio K3 selects 8, 12 (default), 16 or 24 overlapping grains solo. Browser projects retain this setting. Chords share the grain budget with a minimum of two slots per voice.
- Added separate Tape and Granulator ADSR amounts, gate behavior and multimode filters. The mix starts at 50/50 and keeps the grain source active at full wet.
- Reserved Grain Bus K5 for mix, routed the mod wheel and MIDI CC1 to filter cutoff and mapped faders by page in hardware and the simulator. New sounds start with both low-pass filters open.
- Preserved earlier browser sounds and projects by carrying their attack and release settings into both envelopes.
- Added live step locks and step-quantized motion recording for 45 playback parameters. Browser projects retain locks separately from the base sound.
- Added the G8 rhythmic gate with 64 editable levels, five clock rates, smoothing and live PRE/POST FX routing. Patches and browser projects recall G8 settings. Older sounds start with G8 bypassed.
- Created 64 factory sounds with eight-bar arrangements, step locks, G8 patterns, tempo and FX settings across Originals, Industrial, Ambient and Techno/Trance. Loading one preserves the current tape and voice limit.
- Added a waveform overview, shared SMK navigation and FX and 64 user slots. Saved sounds persist across power cycles. Recorded tape audio remains volatile.
- Added `npm run version:sync` for package.json, the README badge and the hosted release version. Hardware and simulator About screens, installer metadata and release assets now use the package version.
- Added automated builds for release branches and publication of versioned firmware assets for matching tags.
