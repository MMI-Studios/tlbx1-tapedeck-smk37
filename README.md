# TLBX-1 Tape-Deck for SMK-37 Pro

![Static Badge](https://img.shields.io/badge/Version-0.1.1-orange)

## Switching SMK instruments

All seven instruments share one hardware bank. Compatible updates preserve it. Before switching or migrating, use **Back up saved data** with the original firmware running. A `-complete-` file includes all persistent user audio for Animate, SynDRM, HexR or Tape-Deck. Other instruments save patches and settings only. Unsaved edits, live Tape-Deck recordings and browser projects are excluded. Confirming a switch erases previous banks, settings and user audio.

Use the [updater](web/update.html) with one keyboard connected. After restart, use **Finish storage setup** if needed. Restore a matching backup with the updated browser and firmware. The updater checks the file and restores the bank, then restores and verifies audio in the original slots. Empty slots in a complete backup clear the corresponding overrides. Older patch-only files leave audio untouched. If interrupted, keep the file and retry the full restore. Restart to reload settings.

Experimental single-engine firmware, product SMK-37_987. Each note has a pitched tape head and stereo Granulator. Both paths have their own filter and amplitude envelope before the blend and shared FX. Synthesized demo audio is ready at startup. This adaptation uses a two-second mono tape at 22.05 kHz and grain playback at 44.1 kHz. It does not implement the full desktop session, multi-track routing or sample library.

## Play

Run `python -m http.server 8799 --bind 127.0.0.1` in this directory after building WASM. Open [the simulator](http://127.0.0.1:8799/web/), enable audio and play C4. Select **Replace tape** to use the first two seconds of a local audio file. Loading a file stops playback. Reload to restore the demo.

- Home shows a tape overview. PARA opens the tape controls. Left and Right cycle through three pages. Hold Shift while turning a continuous encoder for finer adjustment.
- Tape K1–8 control signed speed, rotation, trigger position, loop start, length, glide, overdub retention and edge fade. Positions are fractions of the tape, with trigger relative to loop length. Negative speed and Reverse each invert direction.
- Playback K1–8 control loop mode, reverse, freeze, attack, release, root note, level and sequencer probability. Bounce changes direction at the ends. Once plays to the edge. Random varies the start per note. Jump chooses a new position at each wrap.
- Shift + PARA opens Granulator. K1–8 control pitch in semitones, rate, size, contour, warp, spray, pattern spacing and detune. Try raising mix, freezing the tape and increasing spray while holding a note.
- Grain Bus K1–8 control timing jitter, size variation, stereo width, feedback, mix, source, bus hold and clock division. Tape reads directly from the loop. Input reads a rolling buffer of tape playback per voice before filters, envelopes and mix. Feedback and bus hold affect this buffer. Fill it before enabling hold. Sync quantizes rate to tempo multiples with straight, dotted and triplet timing.
- The mod wheel and MIDI CC1 sweep tape cutoff by default and grain cutoff on all three Granulator pages. Both filters start in low-pass mode at 18 kHz. A saved filter set to Off stays bypassed until you select a mode. FX retains distortion, chorus, delay, reverb, level, pan and glide.

| Page            | F1              | F2             | F3      | F4          |
| --------------- | --------------- | -------------- | ------- | ----------- |
| Tape            | Speed           | Length         | Rotate  | Trigger     |
| Playback        | Attack          | Release        | Level   | Probability |
| Granulator      | Pitch           | Rate           | Size    | Contour     |
| Grain Bus       | Rate randomness | Size variation | Space   | Feedback    |
| Either Amp/Filt | Attack          | Decay          | Sustain | Release     |

Mixer F1 controls level. No fader changes the tape/grain blend.
- PATCH then Pad 4 opens banks. Pads 1–4 select Originals, Industrial, Ambient or Techno/Trance. Pads 9–12 select user banks. Browse with arrows or K1. Pad 1 loads, Pad 2 goes home and Pad 3 saves. Factory loads recall sound, FX, tempo, notes and locks while keeping your tape and voice limit. User sounds exclude the sequence and tape.
- PLAY starts transport. In SEQ, pads toggle steps and holding a pad while turning K1 edits the pitch. Arrows page through 128 steps. Shift + Repeat latches notes. Shift + GLOBE returns home.

## G8 rhythmic gate

Press Shift + FX or FX then Right. Press FX to return to the usual effects.
G8 follows the sequencer during playback and runs at the current tempo when
you play keys with transport stopped.

| Control      | Action                                                   |
| ------------ | -------------------------------------------------------- |
| K1           | Enable or bypass G8                                      |
| K2           | Set 1, 2, 4, 8 or 16 gate steps per sequencer step       |
| K3           | Smooth gain changes over 0–100 ms                        |
| K4           | Select step 1–64 without changing its level              |
| K5           | Set the selected step from 0 (closed) to 15 (fully open) |
| Left / Right | Move between four pages of 16 steps                      |
| Pads         | Select and toggle a step between closed and fully open   |

GLOBE → Audio K4 sets **G8 POSITION**. PRE FX gates the tape and grain mix
before the effects so delay and reverb can ring out. POST FX gates the entire
processed output. Switch during playback without clearing the effects.
At startup G8 is bypassed and set to PRE FX. Factory sounds recall their own
patterns and routing. User patches and browser projects include G8 settings
and all 64 levels. Older sounds load with G8 bypassed.

## First listens

Start with the built-in tape. Load a patch and press PLAY. Let it run through all eight bars to hear the answer phrases, breaks and fills. Then try the same pattern on a recording of your own.

| Bank            | Try                                                | Listen for                                                        |
| --------------- | -------------------------------------------------- | ----------------------------------------------------------------- |
| Originals       | 01 Pocket Gamelan, 03 Shrimp Radio, 16 End Of Reel | Tuned chimes, tiny cut-up loops and a slowing reel                |
| Industrial      | 01 Cold Press, 09 Breaker Trip                     | One tape playing the low drum, metal strikes and scattered hats   |
| Ambient         | 07 Folded Light, 16 Last Window                    | Frozen grains moving through different positions and filter bands |
| Techno / Trance | 01 Acid Transit, 11 Helix Rise                     | Filter accents and shifting pitches across the loop               |

## Step locks and motion recording

In SEQ, tap a pad to toggle its note on release. Hold the pad while editing, including during playback. You can prepare locks on a rest without enabling it. In the simulator, focus a pad and hold Space while dragging a knob.

| Held pad control | Action                                                                                |
| ---------------- | ------------------------------------------------------------------------------------- |
| K1               | Set note                                                                              |
| K2               | Select a playback parameter                                                           |
| K3               | Write its value. Hold Shift for fine adjustments                                      |
| K4 left          | Clear that parameter on this step                                                     |
| K5 left          | Clear all locks on this step                                                          |
| F1–4             | Lock tape ADSR when a tape parameter is selected, or grain ADSR for a grain parameter |

Press REC and start playback. Move a sound knob, fader or mod wheel to record on the current step. Each touched control continues writing its last value to subsequent steps until REC is switched off or transport stops. Stop clears touched controls and leaves REC armed. The last movement in a step wins. Pad 16 on a tape page still controls USB audio capture independently.

All 45 playback parameters can be locked. USB overdub retention, shared FX and global settings are excluded. Locks apply to the triggered sequencer voice. Released tails keep their locks, and keys played by hand use the base sound. Trigger position and probability take effect at note start.

Export project saves notes and locks in version 3 JSON. Earlier projects open with empty locks. User patch saves exclude automation. Loading a factory patch replaces existing locks with the new phrase’s locks. Power-off loses hardware sequence edits and motion.

## Blend and shape each path

Shift + PARA → Right opens Grain Bus. K5 defaults to 0.50 on boot. Turn fully left for tape alone or fully right for grains alone. The grain source continues running even with the tape output muted. Factory sounds recall their own mix.

From PARA press Left for Tape Amp/Filt. From Shift + PARA press Left for Grain Amp/Filt. Both pages use the same controls.

| Controls     | Function                                                           |
| ------------ | ------------------------------------------------------------------ |
| K1–4 or F1–4 | Attack, decay, sustain and release                                 |
| K5           | AMNT blends a plain key gate at zero with the full envelope at one |
| K6           | Off, low-pass, high-pass, band-pass or notch                       |
| K7 / K8      | Cutoff in Hz and resonance                                         |

Gate mode cuts that path at key-up. Shared delay and reverb can still ring out. The attack and release controls on Playback also edit the tape envelope.

GLOBE → Audio K2 sets 1–8 voices (default 4). The limit survives patch changes and is saved in browser projects. A new note takes a free voice, then a releasing voice, then the oldest held voice. Output headroom depends on the limit. 

GLOBE → Audio K3 selects a grain budget of 8, 12 (boot default), 16 or 24 during playback. Patch changes preserve it. Browser projects save it and older projects default to 12. Each active voice gets the budget divided by the active voice count, rounded down with a minimum of two slots. Existing grains finish their windows. This is a solo limit, so a large chord can exceed a low budget. Watch LATE BUFFERS when trying dense sounds at 16 or 24.

The Input buffer holds 8192 frames per voice at limits 1–2, 4096 at 3–4 and 2048 at 5–8. Changing between these ranges clears the grain capture buffers, including held audio. The recorded tape stays intact.

## Hardware recording and storage

On either PARA tape page, press Pad 16 to arm recording from the host USB audio playback stream. Send audio to the SMK from the computer. The Record LED lights while armed. The first audible input starts overwriting tape from the beginning. Press Pad 16 again to finish early, or let recording finish after two seconds. Overdub at zero replaces old samples. Higher values blend them back in. USB playback is also monitored at the output. Avoid routing the monitored signal back into the input.

The Library Manager transfers individual hardware user patches and one
mono tape over USB MIDI. The uploaded tape persists across restarts
(128–44,100 samples at 22.05 kHz, signed 16-bit PCM). Deleting it restores
the demo. Live recordings and overdubs remain volatile. Keep the audio
separately from your patch backup before changing instruments.
Simulator user sounds use browser storage. Browser project JSON excludes recorded audio.

## Build and verify

Use Python 3, a native C compiler, Zig 0.13 for WASM, the JieLi PI32v2 toolchain for SMK and Node for offline packaging. Set ZIG to the Zig executable and JIELI_TOOLCHAIN to the toolchain root in the build shell.

```sh
python3 tools/build.py test
python3 tools/build.py wasm
node tests/worklet_test.mjs
python3 tools/build.py smk
node tools/package.mjs --stock "/path/to/SMK-37 Pro_016.fwsc"
```

Supply the official M-VAVE V016 file separately. Packaging verifies the stock hash. The [local updater](http://127.0.0.1:8799/web/update.html) accepts only the matching `build/smk/tapedeck-update.bin` on a compatible custom installation. Interrupted programming can require hardware recovery.

On December 17, 2026, the owner confirmed manual testing passed on the polyphonic SMK-37_987 build with revised mix, wheel and fader controls (package SHA-256 prefix `08703203`).

GPL-3.0-only. Derived from the TLBX-1 MonoMI platform, desktop Tape-Deck and Granulator designs and the preserved Melodee SMK platform by ChanceTheMaker. See LICENSE and vendor source notices.

## Release version

Run `npm run version:sync` to increment the patch version or
`npm run version:sync -- X.Y.Z` to set a specific version. The command
updates package.json, the README badge and, inside the TLBX-1 workspace,
the expected docs release version. Run `npm run version:sync -- --check`
to check these values without changing them.

The hardware and WASM builds read package.json for **GLOBE → About**.
Rebuild both after a version change, then package the firmware and refresh
the docs snapshot. The hosted installer checks the downloaded version.
Use matching `release/X.Y.Z` and `vX.Y.Z` refs for release builds.
Set the SMK37_V016_URL Actions variable to the official V016 HTTPS download before running the workflow.
