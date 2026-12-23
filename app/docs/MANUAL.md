# Manual (draft)

OG Synth by Mike Johnson Beats is a custom firmware for the M-VAVE FM-1, built for sound design: 20 sound engines, an
effects chain, a sequencer with arpeggiator and MULTI mode (4 tracks at once, with a MASTER chain over the whole mix). Every
engine has full parameter pages, its own INIT sound, factory presets (all but SAMPLE), 256 USER slots and on-screen graphs.

> This is the short version, for OG Synth 3.2. The full manual: https://ogsynth.cc/manual

---

## Contents

1. Installation and backup
2. Buttons and screen
3. Engines
4. Modulation (LFO / ENV gesture, MOD page)
5. Presets and saving (LAB, SysEx, OG SYNTH MANAGER)
6. Effects and PERFORM
7. Sequencer, arpeggiator, RACK
8. MULTI: 4 tracks and MASTER
9. GLO settings
10. Troubleshooting

---

## 1. Installation and backup

- **Back up first**: the *Backup* page saves everything on the FM-1 to your computer and restores it: presets and settings, and
  (from 2.0.2) the DX7 and CZ banks, SEQ patterns with their AUTO lanes, WAVE tables and samples, in one .ogsbak file.
- **Install**: open the *Install* page in Chrome, Edge or Opera with the FM-1 connected over USB. The page reloads itself
  when the FM-1 switches to update mode. Keep it open until it shows the end. Updating from an older OG Synth keeps your
  sounds and settings. From 3.0 the install also writes OG Synth's data areas (factory presets, fonts, part of the program) next
  to the firmware: if it's cut off half-way, the FM-1 shows **OG SYNTH INSTALL / THE INSTALL IS NOT COMPLETE** instead of starting.
  USB still works then: run the install again from the same page and it starts as usual. From 3.1.0, if the page is closed or the
  cable comes out while those areas are written, the FM-1 stays on **UPDATING** instead and waits: open the install page again and
  press Install, and it finishes the install (switched off and on, it comes back to UPDATING). If THE INSTALL IS NOT COMPLETE ever
  shows, from 3.1.0 the screen also says where to install again: **OGSYNTH.CC/INSTALL**. From 3.3 the install also goes through
  m-bootloader 3.x, which refused 3.2.0 (**UPDATER REFUSED** on the FM-1), and an FM-1 that M-Flasher left on THE INSTALL IS NOT
  COMPLETE finishes on the page again; if a boot program on the FM-1 ever refuses an update, the
  page now says so (the FM-1 restarted its old firmware, nothing was written, it works as before) instead of "update mode was not found".
- **Restoring a backup** (3.0) writes in two passes. If it's interrupted, OG Synth says **HALF RESTORED / RESTORE AGAIN** at every
  start until you restore the same file again.
- **What sounds different after updating from 2.2.0** (3.0): SVF now has its filter where the CUTOFF knob says (it sat about an
  octave lower), so SVF sounds come out brighter; FM6's FILTER also sits where the knob says; DCO MODEL 60 adds saw and pulse
  instead of cancelling them, and its CUTOFF opens fully at the top; PHASE's DBL SINE and SAW-PULSE follow the original (DBL SINE
  goes from a sine an octave up at DCW 0 to a plain sine at DCW 100); WAVE keeps its high harmonics. Factory presets of these engines
  keep their loudness (WHISTLE BP in SVF is about 3 dB quieter); your own USER presets keep their settings, so one of them may sound a
  little louder or quieter. After STOP, reverb and echo fade all the way to zero. A strong, narrow EQ BELL high up keeps its shape. The tambourine in the 99 kits is cleaner (in two kits it sounds clearly different), the COMPRESSOR
  stays clean on low bass notes, and the engines' outputs have no DC offset any more; the rest of the drums are unchanged.
- **Going back to 2.2.0** keeps your sounds. 2.2.0 doesn't know favourites and edited PERFORM 2 transitions, and saving a MULTI scene
  there drops them. A sound saved with a DELAY FEEDBACK step that 2.2.0 doesn't have opens there with the default effects chain.
- **Going back to 3.2.0** keeps your sounds. 3.2.0 has one resonator per drum kit, so drum sounds with a resonator of their own
  (chapter 3) play there with the kit's settings. USER presets keep every sound's own resonator for when you come back. So does a
  factory preset you saved over, unless in 3.2.0 you save over a factory preset or change effect copies. The current kit of a drum
  engine comes back with its sounds' resonators only if nothing was changed in 3.2.0; a second MULTI track with such a kit starts
  from INIT there. 3.2.0 has one set of KEYS LAYER for all tracks: a track that is a layer of any track plays there along with
  whichever track is selected (chapter 8). An octave of -4 or +4 is 0 there. An effect chain with IMAGER (chapter 6) comes up
  empty there (the whole chain). USER 3 is empty there, and a sample from before 3.3 that reached into USER 3 plays there to the
  end of USER 2 without the fade (it may click).
- **Back to the M-VAVE firmware**: same page, section *Back to the stock firmware* (a .fwsc file from disk). It also erases
  OG Synth's data areas, so the next OG Synth install starts from the install screen.
- **No FM-1**: the browser emulator runs the same code, with sound.

## 2. Buttons and screen

| Button / knob | What it does |
|---|---|
| **HOME** | main screen (oscilloscope, preset name); **HOME on HOME = ENGINE window** (choose an engine; in MULTI: the scenes); **HOME held = switch SOLO / MULTI** |
| **EDIT / ENV / LFO** | engine page sections; short press = last page of the section, held = first page; the same button on its own section = **MORE** (rarer parameters, "+" next to the page name). **Held + K1-K4**: EDIT = the engine's quick page (usually FILTER), ENV = AMP ENV, LFO = LFO 1; back after 2 s |
| **SELECT** | pages within a section; in windows and lists: choose |
| **K1-K4** | the 4 parameters of a page; from HOME they jump straight to the engine's quick page (usually FILTER) and return after 2 s; in MULTI, on HOME: the track mixer (chapter 8) |
| **SEL** | short = the page's switch (described in the header), confirms in windows; **held + black key** = page shortcuts (OP1-OP6, PITCH, GLOBAL = VOICE, MONO / POLY; on drum engines OP4 = RES ENV / RES LFO) |
| **ALGO** | the parameters assigned in GLO > ALGO KNOB (up to 8; by default the engine's most important one); in the ENGINE window it jumps between engine groups; on the FX page it turns the pages (3.3) |
| **PRESETS** | the engine's presets, each with its own effects; **SEL held + PRESETS** = the next sound with the current effects; **HOME held + PRESETS = ALL PRESETS** (all engines) |
| **SAVE** | lit when the sound has changed; saves as a new USER preset or overwrites; **on SEQ pages: the pattern** (chapter 7); **SEL held + SAVE = LAB** (variations of the sound, chapter 5) |
| **FX** | effects chain (opens when you let go); in MULTI it starts with MASTER and the reverb / delay sends; FX held = PERFORM, in SOLO and MULTI (chapter 6) |
| **GLO** | global settings; a second GLO returns to where you came from |
| **OCT- / OCT+** | octave -4..+4 (3.3; it was -3..+3); on a drum engine it is **DRUM TUNE** in semitones, -12..+12 from 3.2.0 (the keys stay where they are), kept apart from the keyboard octave: OCT on a synth never retunes the drums. **After OCT, SELECT goes on choosing the octave** (below) |

- **OCT and SELECT** (3.3): after OCT- / OCT+ the SELECT knob goes on choosing the octave (on a drum engine: DRUM TUNE) while OCT
  is held or the OCTAVE label shows (1.3 s after the last change; hint SELECT: OCTAVE or SELECT: DRUM TUNE). Another button or knob
  closes it and does its own job. Not in the name window (OCT moves the cursor there) or in PERFORM (OCT switches between EFFECTS and CURVES there).
- **OCT lights** (3.3): at octave 0 both OCT buttons are dark; the button of that direction is half bright at ±1 (at every GLO
  LIGHTS level) and full from ±2 to ±4. On a drum engine it is full whenever DRUM TUNE isn't 0.
- **Button lights** (3.3): the button of the page you're on is fully lit (EDIT, ENV and LFO also on pages without MORE: whether a
  page has MORE shows on the screen). It **blinks quickly** on MORE and settings pages: EDIT / ENV / LFO with MORE, SEQ in its
  settings (PATTERN, SONG, FEEL, OPTIONS, RECORD), ARP on its settings page, FX in PERFORM, SAVE in LAB, HOME in the ENGINE
  window, in ALL PRESETS and in a MULTI track's engine list. **SEL is half lit** wherever it does something and **fully lit only
  when it confirms an action; HOME, which cancels it, is fully lit then too**: the SAVE window, IMPORT, COPY SOUND / COPY RESONATOR, DELETE?,
  FACTORY RESET, SURE? in the pattern TOOLS, BUFFER and USB AUDIO in GLO > AUDIO, UPDATE MODE. In the name window SAVE saves and
  HOME cancels (both full); SEL (the next letter) is half lit. **REC blinks** (half a second full, half a second half) while you
  record with PLAY on.
- **Key animations** (3.3): switching between SOLO and MULTI (both ways) sends one light from the middle of the keys outwards
  (1.5 s), and the screen shows only the word of the new mode, SOLO or MULTI, almost edge to edge on black, in the ENGINE FONT and
  the new mode's color (both words the same size in every font): it fades in from black like the logo at power-on, together with
  the light, is whole after about 0.5 s and stays until 1.5 s; a knob or button closes it. Saving a preset (NEW PRESET or OVERWRITE) sends a shorter light.
  Only the keys animate (the buttons go on showing their state), and any new key or button ends the light at once.
  GLO > DISPLAY > ANIMATIONS OFF switches them off (the word then shows whole at once); the light at power-on stays.
- **At power-on** (3.3) the OG Synth logo comes up out of black while the FM-1 loads and is at full brightness when the keys
  light up: a light runs across the keys from the left, then from the right, then from the middle outwards. As the light starts
  from the middle the logo fades back to black (3.3), so the buttons brighten on a black screen and settle at the
  GLO > DISPLAY > LIGHTS level; OCT- and OCT+ stay dark all through it. It lasts as long as the logo; a key or button ends it at once. The whole start, from power-on to
  the first page, takes about 4 seconds.
- Hints appear at the bottom of the screen (GLO > SYSTEM > HINTS). With HINTS off the pages use that space (in MULTI the
  mixer row moves down into it, on the ARP page the steps sit in the middle). Holding SEL shows what the keys do.
- Engine names are written in Knewave (brush), preset names in Sedgwick (tag); Barlow, the look before 2.0, is in
  GLO > DISPLAY (chapter 9).
- On-screen scale: 0-100 (0 = off), counts start at 1.
- SAVE glows softly when the sound differs from the saved one; settings save themselves during silence.
- **Autosave on every working page**: also FX, SEQ, ARP, PERFORM, MOD, the note card and TOOLS (up to 1.7.1 powering off there lost
  the changes); not in browsing windows (ALL PRESETS, ENGINE, SAVE, the name window, lists). GLO and ALGO KNOB save themselves while
  you stay in GLO.

## 3. Engines

ENGINE window (HOME on HOME): the engines stand on a wheel (3.3): the selected one large in the middle, two smaller ones on each
side, and the top bar shows the group (VA ENGINE, DIGI ENGINE, DRUM ENGINE) with the engine's number (n / 20). SELECT steps
through and the wheel turns smoothly, ALGO jumps by group (VA, DIGI, DRUM), PRESETS = sounds of that engine, SEL confirms (when
released), HOME goes back. With ANIMATIONS OFF (GLO > DISPLAY) the wheel jumps straight to its place. Each engine comes back with
its own sound and its own effects. **SEL held + SELECT /
ALGO / PRESETS** = the next engine or sound with the current effects (chapter 5).

Every engine with GLIDE has the same **VOICE** page: K1 MODE, K4 GLIDE, LEGATO under SEL; in its MORE K1 BEND RANGE, K2 WIDTH
(where the engine has it), K4 **GLIDE MODE**: ALWAYS (glide from the last note every time) or LEGATO (fingered glide, as on a DX7:
only a key pressed while another is still held glides); FM6 also FOLLOW. VEL > AMP is in the MORE of the AMP ENV page (on WAVE:
VOICE MORE K3).

**Polyphony** (2.1.2, for the FM-1 as a MIDI module): **8 voices** in FM6, WAVE, VECTOR, PHASE, VCO, SVF, DCO, ALPHA, LPG, 8BIT, PHYS,
FORMANT and SAMPLE (VOICES lowers it; UNISON takes several voices per note). **MINI**: MONO plays one note, PARA up to 4 (one
oscillator each, one filter). **88BASS** always plays one note (mono, with glide). The drum engines (88, 99, LN, MORPH, DUAL) play each of their sounds on its own. In MULTI (2.2.0)
each of T2-T4 keeps up to 8 held notes of its own, in every engine (T1 has no limit; up to 2.1.3 T2-T4 shared 12, fewer with
heavy sounds), and a busy processor takes held notes away only as a last resort (chapter 10).

**VA (analog)**
- **MINI**: 4 oscillators, mixer with FEEDBACK, 24 dB ladder filter (LADDER 24), DRIVE, chorus, MONO / PARA (in PARA all four
  oscillators play: turn up OSC 4's level too). DRIVE: DISTORT 0-10 fades the drive in smoothly. TUNE page at the end of EDIT
  (DETUNE, tuning of oscillators 2-4), RETRIG in the MORE of VOICE (EVERY KEY / NEW NOTE). MOD page: LFO RATE in Hz; press LFO on
  the MOD page (MORE), then K2 = **LFO MODE** FREE (default) / RETRIG (the wave restarts with a new phrase, like the envelopes) /
  SYNC (tempo).
- **SVF**: a soft 12 dB filter that sweeps LP > NOTCH > HP (or BP), POLY MOD as in VCO.
- **VCO**: 2 oscillators, POLY MOD, SYNC, a sharp 24 dB filter (REV 2 / REV 3).
- **DCO**: one steady oscillator with SUB and noise, HPF, two models with their own feel, chorus built in.
- **ALPHA**: saws with PWM, 4-segment envelope, pitch envelope, HOOVER.
- **LPG**: West Coast style: complex oscillator (FM / AM), wavefolder, low pass gate, ENV 1 / ENV 2, LOOP.
- **88BASS** (3.0): bass and kick on one voice, mono with glide. SINE / TRI wave, PUNCH (a pitch hit up to 36 semitones and its
  PUNCH TIME 3-200 ms), DROP (the tail sliding down), CLICK, DRIVE SOFT / HARD / FOLD / ASYM with its loudness evened out (DRIVE 0
  = clean), TONE (a filter after the drive), SUB (a clean low end next to the drive), AMP ENV, LFO, VINTAGE, matrix. It sits in the
  ENGINE window with the analog engines, after LPG. Mode **BASS**:
  a second note while one is held glides there without a new attack; mode **KICK**: every hit starts afresh and sounds the same,
  letting go of the key doesn't cut it, the previous one fades in 2 ms. 16 presets.

**DIGI (digital)**
- **FM6**: 6 operators (32 algorithms, classic six-operator .syx banks such as the DX7's), UNISON, FILTER (switch, off by
  default), LFO 2 page SEL = **LFO MODE** FREE / RETRIG (the old KEY SYNC OFF / ON, same sound) / SYNC (tempo); LFO RATE in Hz,
  GLIDE MODE ALWAYS / LEGATO / FOLLOW (VOICE MORE K4). FILTER shortcut: SEL + GLOBAL (VOICE > UNISON > FILTER > CONTROL > VINTAGE).
  **BRIGHT** (ALGO page K4, the level of all modulators) -100..+100: -50..+50 sounds as before, above +50 much brighter.
  **AMP ENV** (first ENV page): one envelope for the whole sound, -100..100, moves all carrier envelopes at once.
  **GLO > PLAY > FM ENGINE: CLASSIC** (2.1.2) turns FM6 into plain six-operator FM, without these extras (chapter 9).
- **PHASE**: phase distortion, 8-segment envelopes, CZ sound import (.syx).
- **WAVE**: modern wavetable: 2 oscillators, each with a WARP (30 modes) and a WARP 2 (30 modes): SYNC WIN, ASYM +, ASYM -, FLIP,
  QUANTIZE and REMAP in both, FM / RING / AM from the SUB or the NOISE in WARP; in WARP 2 (3.2.0) also FM / RING / AM from the other
  oscillator, the SUB or the NOISE, stacked on top of WARP. **COARSE** (3.2.0, EDIT on the WARP 2 page = MORE: K1 A COARSE, K3 B COARSE)
  retunes an oscillator smoothly in 1-cent steps (10 when you turn fast) up to ±36.5 semitones; it sets SEMI and FINE, and the MOD
  target A / B PITCH modulates it. Sub, noise, unison, 2 filters, 4 envelopes with
  curves and HOLD, 4 LFOs, DRAW (LFO 2-4 can each have their own: OWN DRAW), 16-slot matrix (chapter 4). When the processor is
  really full, a big unison sound with heavy POSITION or WARP modulation thins its unison a little instead of crackling.
  New in 3.2.0, all under MORE (EDIT on the page; the defaults sound as before): **VOLUME** of the whole WAVE sound (MIXER, K1:
  70 = as before, 100 = +9.3 dB, 0 = silent); **PAN A / B / SUB / NOISE** (OSC LEVEL, K1-K4: hard to one side = +4.4 dB there and
  silence on the other); **VAR** (FILTER K3, only for the filter types that use it; on LP 12 / 18 / 24, HP 12 / 18 / 24, BAND, BAND 24, PEAK,
  PEAK 24 and MG LP it sets how much the RESONANCE turns the sound down: 0 = fully, as before, 100 = not at all, louder at high RES) and **MIX** (FILTER K4: 100 = filtered, 0 =
  as with TYPE OFF); **ORDER** (FILTER 2 K2: 1 > 2 as before, or 2 > 1 = FILTER 2 first; with PARALLEL 100 both are the same);
  **SMOOTH** and **DELAY** of every LFO (LFO 1-4, K2 and K3: SMOOTH rounds the LFO with a time that doesn't follow its RATE;
  DELAY holds the LFO after the note starts, then it starts from its start phase and RISE begins); **POINTS** (LFO 1-4, K4: 8..16
  points of the DRAW shape, one value for the whole sound: DRAW and every OWN DRAW). Above 8 the pages DRAW 9-12 and DRAW 13-16
  appear after DRAW 5-8 (with OWN DRAW also L2-L4 DRAW 9-12 / 13-16). Turning POINTS up adds a point in the middle of the longest
  segment, so the shape stays the same; turning it down removes the point that matters least. **FILTER DRIVE** (FILTER K1) now
  goes up to +24 dB (it was +14 dB): the screen still reads 0-100, the old maximum is now 79 and sounds the same. The SUB has 6 shapes (SINE,
  ROUND, TRI, SAW, SQUARE, PULSE in knob order) and OCTAVE -4..+4. Presets with the new knobs keep the same size and sound
  different on firmware older than 3.2.0.
  **New FILTER 1 types** (3.2.0). Next to their relatives in the TYPE list: **LP 6 / HP 6** (a gentle 6 dB slope, no resonance),
  **LP 18 / HP 18**, **BAND 24**, **NOTCH 24**, **PEAK 24** (steeper BAND / NOTCH / PEAK) and **MG LP 6 / 12 / 18 / 24** (a ladder
  low-pass: more RESONANCE thins the bass, VAR brings it back). After DIRTY LP (OFF is now the last type): LOW EQ 6 / 12, BAND EQ 12, HIGH EQ 6 / 12 (VAR = cut below 50,
  boost above), RING MOD, RING MOD 2, S&H, S&H -, FRENCH LP, GERMAN LP, ADD BASS, BAND REJ, FORMANT 1-3 (VAR = the vowel),
  SCREAM LP / BP, D.COMB1 LP / BP and D.COMB2 LP / BP (a comb that distorts, then a filter; VAR = the comb's pitch), and three
  with memory: **COMBS**, **ALLPASSES** and **REVERB** (CUTOFF sets the length of their delay lines: lower = longer; VAR = damping,
  higher is darker). At a
  low CUTOFF these three run as **one shared filter** for all voices (full-length lines), at a high CUTOFF every voice has its
  own; when the processor is full they share too. The shared filter rests while nothing plays. The filter types you already had sound as
  before. **NOISE** (3.2.0) has 8 new types, 27 in all: **HUM** (50 Hz mains hum; RATE = more buzz), **VIOLET** (+12 dB per
  octave, brighter than BLUE), **GREY** (equally loud to the ear at every pitch), **8-BIT** (an old console's noise register:
  it plays the pitch of the note at RATE 70, RATE moves it), **ATTACK** (a burst at the start of every note; RATE = its length)
  **SHUSH** (a soft "sh"; RATE = breath), **AC HUM** (hiss with a 60 Hz mains hum; RATE = how much hum) and **CHIMES** (wind
  chimes; RATE = how often they ring). COLOR shapes them all; the older types sound exactly as before.
- **VECTOR** (3.0): vector synthesis. Four oscillators (A, B, C, D) sit on the corners of a diamond and X / Y (K1 / K2 on the VECTOR
  page) blend them; the **vector envelope** walks through 4 points (POINTS 1-2, 3-4: X and Y of each, TIME between them, ENV RATE
  for all) and loops (LOOP OFF / LOOP / BACK); LFO > X / Y and the matrix move them too. Each oscillator: TABLE (every WAVE
  table, plus three new ones of 32 waves each: VEC BASIC, VEC VOICE, VEC DIGITAL — classic vector-synth waves with their full,
  glassy top end and descriptive names such as SAW, VOX AA, CHOIR AH), POSITION, TUNE, FINE. Filter (SEL on the FILTER page: TYPE):
  LP 24 (a 4-pole ladder, the default), LP 12, BP, HP. UNISON, stereo WIDTH. The new tables are in WAVE as well. Record the movement on the sequencer's two AUTO lanes (X on one, Y on
  the other). 18 presets. In MULTI VECTOR plays on T2-T4, on one track at a time.
- **8BIT**: chip waves, bit tricks and bytebeat: BITS, GLITCH.
- **PHYS**: physical modelling: PLUCK / STRIKE / BOW excitation, STRING resonator or BAR / BELL / DRUM / TUBE (modes);
  POSITION = where the string is plucked, DECAY / DAMP / STIFF = string or material.
- **FORMANT**: voice and choir: VOICE / SAW / PULSE source + BREATH, 5 formants on every note, singers BASS / TENOR / ALTO / SOPRANO,
  VOWEL A > E > I > O > U (also on ALGO), SHIFT, CHOIR page (SPREAD, JITTER, VIBRATO), ENV 2 > VOWEL for talking basses.
- **SAMPLE** (2.0): a sound as an oscillator, played chromatically from its root note. K1 on the SAMPLE page = the source:
  **USER 1-2** (a .wav sent with the Manager, chapter 5; from 3.3 K1 goes 1, 2, REC) or **REC** (what the FM-1 itself just played). No factory presets: the
  sound is yours, and so are its presets.
  - Pages: SAMPLE (K2 START, K3 TUNE, K4 FINE; KEYBOARD under SEL: OFF plays every key at the sample's own pitch), LOOP (OFF /
    FORWARD / PING-PONG, LOOP START, LOOP END, XFADE; REVERSE under SEL), VOICE (MODE, UNISON, DETUNE, GLIDE; LEGATO under SEL),
    FILTER (LP / BP / HP under SEL), FILTER ENV, AMP ENV, LFO, LFO > (PITCH, FILTER, AMP, PAN), VINTAGE, REC, STORE.
  - **Recording**: REC page (SEL + OP3), SEL = **ARMED: PLAY** (an older recording plays until the new one starts). Then play: in
    SOLO switch to any other engine (its effects are recorded too), in MULTI play the whole mix. The recording starts with the
    first sound and stops when it's full, or with SEL on the REC page; it's taken after the output limiter, without the metronome.
    RATE (K1 on REC) = 44.1 / 22 / 11 kHz: about half a second, one or two seconds. A new recording switches SAMPLE to REC; C4
    plays it as it was, at the same level (3.0; recordings stored with older versions also play about 7 dB louder now).
  - The recording stays until power-off. **STORE** (after REC): TO SAMPLE = USER 1-2 (3.3; USER 3 is gone, see the Manager
    below), SEL saves it there for good (named REC; a full recording fits from USER 1 — USER 2 takes up to 0.37 s at 44.1 kHz,
    a longer one says TOO LONG / FAILED); CLEAR throws it away. From arming until CLEAR, the recording borrows memory from the effects: with the longest chains the last
    effect that no longer fits shows NO MEMORY (2.2.0).

**DRUM**: white keys = the sounds of the kit
- **88**: the early-eighties analog drum machine; its claps, toms, congas and cowbell are modelled after the original circuits.
- **99**: its punchier sibling, rebuilt in 2.0 after the original circuits: kick, snare, clap, rim, closed hat and toms, and an
  open hat, crash and ride that ring like real cymbals.
- **LN** (2.0): the classic early-eighties digital drum machine, synthesised, no samples inside: kick, snare, claps, rim, hats,
  cowbell, cabasa, toms, congas, tambourine; kits TIGHT, DEEP, BRIGHT. It plays like 88 and 99 (sixteen sounds on the white keys,
  the same pages, kits and saves).
- **MORPH**: each sound moves between two settings, A / B, with MORPH.
- **DUAL**: 8 parts with 2 layers each, through a resonator.
- **UPPER** (MORPH and DUAL, K4 on the KIT page): the white keys F3-F4 play the 8 sounds, the next eight white keys (G4-G5) play the
  same 8 sounds with a twist: **B** (MORPH only: the sound moved toward its B setting), **ACCENT** (louder; in MORPH also brighter),
  **PITCH** (higher, up to an octave) or **FLAM** (a quiet first hit, the main one 5-30 ms later). **AMOUNT** (KIT MORE, K1) sets how
  much: B / ACCENT 0-100, PITCH in semitones, FLAM in milliseconds.
- **CHOKE, PAN and LEVEL** of a sound sit on K2, K3, K4 in every drum engine: on MIX and in the MORE of the sound's page.
- **POGO** (per sound): from the hit the pitch slides down (left) or up (right) at a steady speed, up to 4 octaves; 0 = off. In the
  MORE of the sound's page (EDIT there): K1 on SOUND in 88, 99 and LN, on PART in DUAL, K4 on TONE in MORPH.
- **Copy a sound** (3.3): hold **SEL**, hold the key of the sound to copy and press the key of the sound to replace. A window shows
  which sound replaces which (e.g. **LT > HC**): **SEL = COPY** takes the whole sound over (its settings, LEVEL, LENGTH / FADE,
  POGO, its send and its own resonator); the target keeps its **PAN** and **CHOKE** group. On the RESONATOR, RES ENV and RES LFO
  pages the same gesture opens **COPY RESONATOR**: only the resonator and the send go over, the target sound stays as it is.
  **HOME = CANCEL**; SELECT and the knobs do nothing while the window is open. In 88, 99 and LN it copies only between sounds of
  the same kind (e.g. a tom onto another tom, a kick onto a kick); otherwise the screen says OTHER KIND OF SOUND. Up to 3.2.0 the
  question had YES / NO on SELECT and the target kept its own send.
- **Resonators** (2.0): every drum engine can send its sounds into METAL, WOOD, NATURAL, FABRIC, GLASS, VOLTAGE, PLASTIC or LASER.
  From 3.0 it all sits on its own **RESONATOR** page in the ENV section (ENV > RESONATOR > RES ENV > RES LFO); up to 2.2 these
  knobs were on MIX K1, MIX MORE K3 and KIT MORE K2 / K3 (those places are empty now). A kit without a send sounds as before.
  **SEL + OP4** = RESONATOR, again = **RES ENV** (an envelope on the resonator, open while you hold the sound's key: K1-K4 ATTACK,
  DECAY, SUSTAIN, RELEASE; a filter on the send under SEL: OFF / LP / BP / HP, its CUTOFF, RESO and ENV AMT in MORE), again = **RES
  LFO** (RATE, DEPTH, DEST: TONE / CUTOFF / LEVEL of the resonance, SHAPE). RELEASE reads 0-100 like every knob, one step at a
  time, and past 100 it is **HOLD**: the envelope doesn't close (3.3; up to 3.2.0 it showed no number or a wrong one, and outside
  DUAL it jumped from HOLD to 99 and 0).
- **A resonator for every sound** (3.3): every drum sound has its own resonator, e.g. VOLTAGE on the snare and LASER on the kick,
  in 88, 99, LN, MORPH and DUAL. The RESONATOR, RES ENV and RES LFO pages show the resonator of the sound you're on, and what you
  turn there changes only that sound: K1 = its send, named after its material (METAL ... LASER or SPRING, otherwise SEND), **K2
  MATERIAL** (OFF, METAL ... LASER), K3 MAT DECAY, K4 MAT TONE, **SEL = RESONATOR ON / OFF** of that sound (OFF: it plays without
  it, the settings stay for when you switch it back on), and its own RES ENV with the send filter and RES LFO. The graph shows the
  sends of all sounds and dims those without a resonator. **MORPH** has **SPRING** in MATERIAL too (K3 / K4 are then SPR
  DECAY / SPR TONE), **DUAL** has **TUBE** and **STRING**, and K3 WG DECAY, K4 WG TUNE, MORE K4 WG BODY for every material. SPRING
  and the waveguide stay one per kit, shared by the sounds that use them: their DECAY, TONE (DUAL: WG DECAY, WG TUNE, WG BODY), RES
  ENV and RES LFO, turned on any of these sounds, change for all of them, and a DUAL kit has either TUBE or STRING: picking one on
  a part switches every part with the waveguide to it. Sounds you haven't changed on these pages stay on the kit's settings and
  follow them: DUAL's KIT K1 / K2 WG TUNE and WG DECAY (WG DECAY is also DUAL's ALGO by default) work as in 3.2.0, and an ALGO KNOB
  or AUTO lane set up before 3.3 on the kit's resonator knobs still moves them. Of these pages GLO > ALGO KNOB and AUTO offer only
  the sends: a sound's own resonator knobs can't be assigned there. A kit whose sounds all stay on the kit's settings sounds
  exactly as in 3.2.0. To spare the processor, at most 9 resonators ring at once in SOLO and 4 on each MULTI track: above that, the
  one hit longest ago (never the kit's) fades out quickly and stays silent until one of its sounds is hit again; while two are
  fading, a new hit above the limit plays without its resonator until it's hit again. LAB rolls the resonators of the FREE sounds
  too (chapter 5).
- The drum pages show the sound you hit on the FM-1's keys (or pick with SEL + key). Sequencer notes, and by default MIDI notes,
  only play it, so the pages stay put while a pattern or a DAW plays the drums (GLO > MIDI > DRUM SELECT, chapter 9).

Every engine has a **VINTAGE** page (the last page of EDIT: deviations like an old unit). Chords on one key live in the
arpeggiator's settings (chapter 7).

## 4. Modulation

- **ENV held + K1-K4** = quick access to AMP ENV (A, D, S, R), **LFO held + K1-K4** = LFO 1; returns after 2 s.
- **LFO / ENV held + OP n key** = the **MOD page** of that source (OP n = the engine's n-th LFO / envelope; in FM6
  ENV + OP n = envelope of operator n): SELECT = target pages, K1-K4 = amount -100..100, LFO / ENV or HOME closes it.
  The targets of one oscillator stay together (A FREQ, A FINE, A PW, A LEVEL on one page, B on the next); a group that does not
  fit starts on the next page, so a knob can stay empty.
- A blue bar next to a parameter means it is being modulated.
- **LFO RATE** in every engine goes up to about 100 Hz (old sounds keep their rate: the knob simply turns further). LFO MODE SYNC
  follows the tempo; while the sequencer plays (also on external MIDI clock) the wave stays locked to the bar, so the same bar
  always sounds the same.
- Every note starts click-free: no DC offset before the VCA and a 2 ms soft start on every new note, retrigger and stolen voice.
  Drums keep their sharp hit; a drum layer with ATTACK > 0 starts (and restarts) without a click.
- Engines have a modulation matrix (4 or 16 slots); amount 0 = no connection. The drum engines have no LFOs or envelopes to route
  (their resonance has its own: RES ENV / RES LFO, chapter 3).
- **WAVE** has 16 connections (MOD 1-16: SOURCE, DEST, AMOUNT, VIA). In the MORE of a MOD page K2 = the **CURVE** of that
  connection (-7..7: plus starts slowly, minus jumps in early, 0 = straight) and K1 = CHAOS RATE. Sources include **CHAOS 1 / 2**
  (X and Y of two chaotic attractors) and (3.2) **ALT / ALT 2** (1, 0, 1, 0 … with every new note, also inside a chord; ALT 2
  the other way round); destinations include AMP TIME and ENV 2-4 TIME, UNI WIDTH, UNI BLEND, DRIVE MIX, DRV TONE,
  F ENV AMT and F2 PARAL. **OWN DRAW** (SHAPE of LFO 2-4): that LFO draws its own points (as many as POINTS; pages L2-L4 DRAW after the DRAW pages,
  SEL = STEP / CURVE for that drawing). On WAVE DRAW and L2-L4 DRAW (3.0) **MORE = Q** and **SEL held + knob = X** of a point
  (it was the other way round).
- **LFO / ENV -> effects (WAVE, 3.2)**: **LFO or ENV held + F#4 / G#4 / A#4 / C#5** (the OP6, PITCH, GLOBAL and MONO keys) = the
  effect targets of source 1-4 (LFO 1-4, or AMP ENV and ENV 2-4); the hint line shows `OP: MOD   F#4-C#5: FX`. It works like a
  MOD page: the title shows the source and the effect (MOD  LFO 1 > FILTER), SELECT = target pages, K1-K4 = amount -100..100,
  LFO / ENV or HOME closes it. The targets are the smooth knobs of every effect in the chain (switches such as TYPE, MODE or SYNC
  are not), each effect from a new page. Amount 100 moves the knob over its whole range around its setting; an envelope moves it
  one way (plus up, minus down). Amount 0 removes the connection and the knob plays its setting again. Up to **8 connections** per
  sound (then MOD FULL); a connection that would take the chain over the processor limit says CPU LIMIT. After the last note an
  LFO stays where it was, an envelope goes back to the knob. Changing the effect in a slot removes its connections, moving
  effects takes them along. The connections are saved with the sound (USER presets, OG SYNTH MANAGER, .ogsp files). In MULTI
  every WAVE track has its own; REVERB and DELAY there are sends and are not modulated. NO FX = the chain is empty.

## 5. Presets and saving

- Order: INIT, USER presets, factory, FM-1 sounds (in FM6, DX7 banks 1-4), imported DX7 / CZ banks. SAMPLE has only INIT and
  your own presets. On HOME a sound from the DX7 or CZ banks or the FM-1 sounds shows its place among all the loaded sounds of
  that section and how many there are (2.1.0; deleted sounds don't count).
- **USER presets: 256 slots** (from 2.1.0; 128 before), shared by all engines. The SAVE window shows how many are used and how
  much preset memory is free (USER 40 / 256 USED   FREE 71%; also GLO > SYSTEM > INFO); if the memory fills up first,
  SAVE says MEMORY FULL and nothing is overwritten. Presets from older versions move to the new layout by themselves at the first
  start (same numbers, names and sound); an older OG Synth (2.0.x) after that no longer sees USER presets, so keep the backup you
  make before updating if you may go back.
- **SAVE**: on INIT and on a bank sound always a new USER preset; otherwise an OVERWRITE / NEW window, then the name
  (12 characters: **SELECT = cursor**, **K1 = letter**, OCT- / OCT+ = cursor too, **SEL = next letter** (3.0), **SAVE saves**, HOME
  cancels; from 3.0 SAVE confirms in the OVERWRITE / NEW window too, so SAVE, SAVE, SAVE stores a new preset; turning the first letter
  of a suggested USER nn clears the rest of it, other letters keep the name). On FM6 the window also has **SEND AS DX7** (the sound
  goes out over USB as a single DX7 voice).
- **LAB** (2.1.2): new variations of the sound you're on. **SEL held + SAVE** on the main screen or an engine page opens it: any
  engine (on a drum engine the whole kit), in MULTI the selected track (on the main screen press SAVE before SEL opens the engine
  list). The sound you had when you opened it is **A**, and every roll starts from A again. The knobs set up the roll; **SEL = ROLL**,
  **SEL held = BACK TO A**, **HOME** = back to the page you came from with the sound as it is now: SAVE lights, save it as usual (SAVE
  does nothing inside LAB). To roll on from a variation, leave and open LAB again: it becomes the new A. A roll while notes play comes
  in like a preset change, without a click. LAB never touches how the sound plays: MONO / POLY, VOICES, UNISON, GLIDE, BEND,
  LEGATO, PRIORITY. Another preset or engine (PRESETS, Program Change, MIDI) closes LAB, like leaving it. The LAB knobs keep
  their settings until power-off. On FM6 with **GLO > PLAY > FM ENGINE: CLASSIC** LAB doesn't roll OG Synth's extras either: they
  stay as in A. SELECT goes between its two pages (1/2 and 2/2 in the corner; drum engines have a third, SOUNDS):
  - **LAB page**: K1 **AMOUNT** (how far the parameters move, 0-100; 30 to begin with), K2 **SHARE** (how many of them change, in %;
    50), K3 **PRESET B** (another preset of the same engine to blend in; it starts as A), K4 **MIX** (how much of B goes into a roll;
    0; at 100 the free parameters start from B).
  - **LOCKS** (SELECT): K1 **TYPES** (every list: ALGO, waves, tables, filter types, modes), K2 **LEVELS** (names with LEVEL or VOL),
    K3 **PITCH** (names with TUNE, FINE, COARSE, RATIO, DETUNE, FREQ, OCT, SEMI, PITCH or TRANSPOSE), K4 **RES**. **LOCK** = they stay
    as in A (MIX doesn't move them either); **FREE** = they roll. To begin with TYPES and PITCH are locked, LEVELS and RES free.
  - **SOUNDS** (3.1.1, drum engines only, page 3/3): which drum sounds roll — e.g. keep your kick and roll only the snare. **Press a
    key** to switch its sound between **FREE** (rolls, key lit) and **LOCK** (stays as in A, key dimmed); the key still plays. On MORPH
    and DUAL the upper keys (UPPER) switch the same 8 sounds. K1 **SOUNDS**: right = ALL, left = NONE; K2 **KIT** (what the whole kit
    shares: TUNE, DRIVE, ACCENT, DECAY, modes, MORPH's SPRING and DUAL's waveguide): LOCK / FREE. From 3.3 a FREE sound rolls its own
    resonator too, knob by knob as on the RES pages and under the same LOCKS (MATERIAL and ON / OFF are lists: TYPES); a LOCKed sound
    keeps it as in A. Every time you open LAB all sounds and the kit are FREE (a roll changes the whole kit, as before). Everything
    locked: SEL says **ALL LOCKED**.
- **SysEx from other gear and apps** (2.1.2; Dexed, KQ Dixie, a DX7, a CZ, over USB or into the **TRS MIDI IN**): a single DX7
  voice plays at once in FM6 **with its name** (HOME, SAVE suggests it; until another FM6 preset replaces that sound or you save it
  — after a power-off the sound stays, the name doesn't, so save it), a CZ tone plays at once in PHASE (CZ data has no names: INIT).
  In MULTI they go to the FM6 / PHASE track; with none on a track nothing changes (**NO FM6 TRACK** / **NO PHASE TRACK**). A whole **DX7
  bank (32 voices)** opens the DX7 BANK window (import) like one from the Manager: SELECT = slot 1-8, SEL saves, HOME cancels. From the jack
  only Yamaha and Casio dumps are taken (nothing else in SysEx).
- **Browsing** (PRESETS, ALL PRESETS, ENGINE window, MULTI tracks): a sound comes with its own effects (the chain saved with
  it, the built-in chain of a factory preset that has one, otherwise an empty chain). **Hold SEL while you turn** to keep the
  current effects and hear the next sound through them: the preset itself doesn't change, SAVE lights.
- **ALL PRESETS** (HOME held + PRESETS): all engines, sections USER / FACTORY / IMPORTED. SELECT = section, ALGO = engine,
  SEL = OK (when released); SEL held without turning on a USER preset = DELETE? (SEL = yes, HOME = no); on a sound of a DX7 or CZ
  bank under IMPORTED the same DELETE? takes just that one sound out of its bank (when its last sound goes, the bank's slot is free;
  factory presets and the FM-1's original sounds stay; a whole DX7 bank: OG SYNTH MANAGER).
- **Favourites** (3.0): in ALL PRESETS, **SAVE** on the highlighted preset makes it a favourite (**FAVORITE**) or takes it off
  (**REMOVED**); the sound itself isn't saved by this. A favourite has a heart at the end of its row, and on HOME next to PRESET n / m.
  The **FAVORITES** group at the top of the list holds all your favourites, and every engine has its own FAVORITES right after INIT;
  the PRESETS knob outside the window goes from INIT through that engine's favourites first. A favourite stays in its usual place
  too. The heart belongs to the preset: deleting a USER preset or a bank takes it off. Favourites are added in SOLO; MULTI shows
  the hearts. Without favourites everything works as before.
- **OG SYNTH MANAGER** (the Studio page of ogsynth.cc, Chrome, Edge or Opera, over USB): DX7 sounds and banks (.syx) for FM6,
  CZ sounds (.syx) for PHASE, deleting DX7 banks, WAVE tables (.wav, up to 63 frames) into USER 1-2 and the table editor,
  **samples (.wav) for SAMPLE** into the same USER 1-2 (a longer sample takes USER 2 too: from USER 1 about 0.74 s at 44.1 kHz,
  down to 11 kHz for about 2.9 s; from USER 2 about 0.37 s; made mono, trimmed and normalised, root note and loop from the file or
  found for you; **from 3.3 there is no USER 3**: its memory holds the new features. The TABLE list and SAMPLE's K1 skip it; an
  older preset that used it shows USER 3 as empty until you turn the knob. A table or sample you had there is gone after the
  update (send its .wav again into USER 1 or 2), and an older sample that reached into USER 3 plays to the end of USER 2 and
  fades out there without a click), **classic .fxp synth presets translated into WAVE** (one or a whole folder, with a list of what was approximated;
  from 3.2.0 onto the new WAVE knobs and filter types, and a sample's name picks
  a matching new NOISE) and **back** (3.2.0: a WAVE sound from the preset editor saved as a classic .fxp preset, with its table
  of 48 frames, LFOs and matrix), the **preset editor** (every
  parameter of every engine: play it in the browser or live on the FM-1, save it as a USER preset or as a file), the FM-1's
  original 128 sounds back into DX7 banks 1-4, and the preset pack (128 sounds; from 3.0 also 10 VECTOR and 3 88BASS sounds at the end
  of the list, which need OG Synth 3.0). From 2.1.0 the pack and the editor keep effect
  copies with their own settings (a pack with copies needs OG Synth 2.1.0; one without them loads on any OG Synth from 1.8.0), the
  editor's .ogsp file holds the whole sound with its effects chain (older .ogsp files still open), and a backup tab gives the same
  full backup as the *Backup* page. From 3.3 the editor also keeps every drum sound's own resonator (the RESONATOR, RES ENV and RES
  LFO pages of 88, 99, LN, MORPH and DUAL, chapter 3) in the USER preset on the FM-1 and in the .ogsp file, and live on the FM-1
  these knobs play at once like the others; an older .ogsp without them opens as before, with every sound on the kit's settings. A
  preset with a sound's own resonator needs OG Synth 3.3: an FM-1 with an older one saves nothing, and the Manager tells you to
  update the firmware; presets without one load on any OG Synth as before. IMAGER (3.3) stays in the chain too: the editor keeps
  it in the USER preset and the .ogsp file.

## 6. Effects and PERFORM

- **FX**: 8-slot chain (empty by default): SELECT = slot, SEL short = ON / OFF (on an empty slot: the list), SEL held + SELECT
  = move it, SEL held longer = effects list, FX on FX = MORE. **ALGO turns the pages too** (3.3): right = next (like FX), left =
  back, in a loop. Turning ALGO no longer changes the effect: pick it from the list.
- **Several of the same effect (2.1.0)**: the 16 light effects marked **+** in the list (DISTORTION, SATURATION, DISTORTION HQ,
  SATURATION HQ, BITCRUSHER, EQ, SIDECHAIN, TRANSIENT, FILTER, AUTO WAH, VOWEL, PHASER, TREMOLO, RING MOD, OCTAVER, SUB) can sit in
  the chain up to 8 times, e.g.
  a DISTORTION and a FUZZ after it, or an EQ before and after the drive. Each copy is a separate effect with all its own settings
  (knobs, MORE pages, SYNC). The heavier effects (DELAY, REVERB, CHORUS, SHIMMER...) stay once per chain. On the right of the list:
  **HERE** = in the slot you edit, **SLOT 2** / **SLOT 1,4** = where it already is; under the cursor **ADD** = a new copy here,
  **MOVE** = it comes here (empty slot), **SWAP** = it trades places with the effect in this slot.
  Moving or swapping effects takes each one's settings with it. MULTI tracks play
  the copies of their presets too, and MASTER can hold copies as well (chapter 8); each copy counts in the effects' CPU limit (below). 31 effects in seven groups: drive, dynamics, filter, mod, pitch, time and space (DISTORTION,
  SATURATION, DISTORTION HQ, SATURATION HQ, CHORUS, REVERB, DELAY, COMPRESSOR, EQ, PHASER, FLANGER, MULTIBAND / OTT, AUTO WAH, SUB, VOWEL, COMB, STUTTER, GRAIN,
  SHIMMER, IMAGER, OCTAVER, FREQ SHIFT, LO-FI and more). DELAY and REVERB at MIX 100 play only the effect.
- **Effect settings come back**: an edited effect you swap for another (in the list, also EMPTY) returns with its settings when
  you pick it again in the same sound. The last 4 edited effects are kept; a preset change or switching off forgets them.
- **Memory**: the effects share one memory. When it runs out, an effect plays in 16 bits: its name, its slot and a DELAY TIME or
  STUTTER DIV past full quality turn **pale orange** (FX MEMORY FULL: ORANGE FX = 16-BIT; from 3.0 that message shows only when you
  add an effect or lengthen a DELAY on the FX page, not while you browse presets or change BUFFER). **Red** = the effect doesn't play,
  with the reason: NO MEMORY, CPU LIMIT or SOLO ONLY (MULTI, chapter 8).
- **CPU limit (2.2.0)**: effects have a share of the FM-1's processor, and the rest is kept for the notes. Each effect costs what
  it really costs at its current knobs (more HYPER VOICES, a denser GRAIN, an EQ band away from 0 dB, a heavier TYPE all cost
  more). A change that would go over the limit doesn't happen, and the screen says so at once: an effect you add doesn't go in
  (**CPU LIMIT / SHIMMER DOESN'T FIT**), a knob stops at the highest value that still fits (**VOICES STOPS HERE**), a heavier TYPE
  stays as it was, and in SOLO an effect you move stays where it is if the new order would cost
  more (**CAN'T MOVE HERE**). A change that makes the effects lighter, or costs the same, always works (turning a knob down isn't
  always lighter: an EQ GAIN going below 0 dB or a HIGH CUT leaving its top switches a filter on). In SOLO the limit depends on
  the engine (a heavy engine like WAVE leaves less for effects than PHYS or 8BIT). While you play nothing switches off: an effect that plays keeps playing, and there is
  no NO CPU any more. A preset, scene or older project that needs more than the limit plays its slots in order (SOLO: slot 1
  onwards; MULTI: MASTER, then T1 to T4; a scene counts as a whole, once all its sounds are in) until the power runs out; the rest
  shows **CPU LIMIT** in red from the start and doesn't play (**RED FX DON'T PLAY**). Nothing in the preset changes, and they play
  as soon as there's room after your next effect change. An effect you add or change gets its share before the red ones try again,
  and an effect you move takes its state along (playing stays playing, red stays red).
- **Lighter effects (2.2.0)**: REVERB, DELAY, EQ, FILTER, SATURATION, LO-FI, GRAIN, FREQ SHIFT, TONE SHIFT, COMB and SHIMMER do the
  same work in fewer steps, and so do SIDECHAIN, COMPRESSOR, MULTIBAND and HYPER when they have little to do; the sound is the same,
  sample for sample (DISTORTION, CHORUS and STUTTER work as before). The one exception is the **COMPRESSOR** (3.0): it holds its gain reduction
  for at least a quarter of RELEASE (25 ms at most) before it lets go, so low notes (50-100 Hz) with 3-6 dB of reduction stay clean (PUMP
  works as before); on bass it compresses a little more exactly as THRESH and RATIO say (up to about 1 dB quieter).
- **DISTORTION HQ and SATURATION HQ (3.0)**: two more effects in the DRIVE group (up to 3.2 DISTORTION HQ was called DRIVE HQ; on
  the slot DIST HQ, like SAT HQ). DISTORTION HQ is DISTORTION (TYPE SOFT, HARD, TUBE, FUZZ,
  FOLD, RECT) and SATURATION HQ is SATURATION (TAPE, TUBE, OG) with the same knobs, MORE pages and loudness, computed so that high
  DRIVE and high notes make far fewer mirrored overtones (aliasing): the top end stays cleaner, most of all in HARD, FOLD, RECT and
  FUZZ. They cost more processor than the originals and count in the CPU limit like any effect; DISTORTION and SATURATION sound
  exactly as before. A sound, scene or MASTER that uses them loads without its effects (an empty chain) on 2.2.0 or older.
- **HIGH CUT of DISTORTION and DISTORTION HQ (3.3)** works after the drive: it cuts the top end the distortion makes. Up to 3.2.0 it
  filtered the sound going in, and the drive grew the highs back, so the knob did almost nothing. LOW CUT stays before the drive.
  A sound with HIGH CUT OFF (every factory preset) sounds as before.
- **IMAGER (3.3)**: stereo width, at the end of the SPACE group; it works in the SOLO chain, on every MULTI track and in MASTER FX.
  **K1 WIDTH** 0..100: 50 leaves the sound as it is, 0 = mono, 100 = the sides twice as wide. The sum in mono never changes.
  **K2 STEREOIZE** (OFF, 1-20 ms) widens even a mono sound once WIDTH is above 50 (the more WIDTH, the more of it). **K3 FROM**
  and **K4 TO** set the band WIDTH and STEREOIZE work in; outside it the stereo stays as it is. TO alone with WIDTH 0 puts the
  bass in mono; FROM alone changes only what is above it. **MORE**: K1 **TYPE** of STEREOIZE (**I** one short echo on the sides,
  **II**, to begin with, many small reflections, smoother), K2 FROM SLOPE and K3 TO SLOPE, 12 or 24 dB. SEL switches IMAGER on
  and off like any effect (on, the slot shows I or II). On the left the page draws the width across 20 Hz - 20 kHz like the EQ
  curve (the middle line = as it is, up = wider, down = towards mono; grey while IMAGER is off). On the right, while IMAGER is on
  and the sound plays (like the EQ spectrum), a live POLAR picture of the stereo (straight up = mono, a wider fan = wider stereo)
  and under it the correlation, -1..+1 (+1 = mono, 0 = very wide, below 0, in red, = the sides louder than the middle). At
  WIDTH 50 with STEREOIZE OFF the sound passes sample for sample. A wider image gives higher left / right peaks for the same
  sound, so the output limiter (GLO > AUDIO > LIMIT) may turn it down a little sooner. A sound, scene or MASTER with IMAGER loads without its effects
  (an empty chain) on 3.2.0 or older.
- SATURATION TYPE **OG** = the output stage used up to 1.7.0, as an effect: DRIVE 0.0DB + TONE OFF + MIX 100 + LEVEL 0 sounds
  exactly like it (put it last in the chain; switching TYPE to OG sets an untouched DRIVE / TONE to these values). LO-FI MORE: SATURATE, TONE, LEVEL (a new LO-FI starts as loud as the dry sound).
  EQ: 4 bands, GAIN -24..+24 dB, LOW CUT / HIGH CUT across 20 Hz - 20 kHz (an EQ from older presets switches to these ranges the
  first time you turn a GAIN or CUT knob, without a jump), SEL held + knob = that band's Q. Effect LFO RATE goes up to about
  100 Hz; FREQ SHIFT has SYNC on MORE K4. CHORUS FEEDBACK no longer runs away by itself (same sound up to 75, above that it rings
  but fades).
- **DELAY FEEDBACK 0-200** (3.0): **100 is the border**. Below it the echo fades (each step makes the tail a little longer), above
  it the echo grows (each step a little faster; 200 grows fastest, the old maximum is 176). The screen shows the step. Older
  presets move to the nearest step and sound the same. REVERB doesn't change. At long DELAY TIME settings the echoes are a touch
  darker and no longer carry a faint ring-mod tone (3.0).
- **DELAY modes** (3.0): four modes with four characters. **TAPE** cuts lows and highs like tape (the longer the TIME, the darker),
  saturates at normal levels, and MOD adds wow and flutter that stay the same at any TIME. **HIFI** keeps the first echo full range
  and only thins the bass of later repeats. **BBD** is dark and steep (a wall around 1.7 kHz), its echoes 5.5 dB lower. **DIGITAL**
  is the cleanest: flat to 4 kHz, gently cut above; CHARACTER only reduces the bits from halfway up. GHOST, PITCH and REVERSE are as
  before. The four new modes cost a little more processor, and the CPU limit counts that.
- **REVERB modes** (3.0): with HIGH CUT at the top the highs ring as long as the middle; ATTACK 0 is full stereo and WIDTH 0 is mono;
  each mode has its own attack, build-up and early reflections; COLOR 70s / 80s narrows the input band instead of shortening the
  tail; MOD depth is set per mode; DIRTY PLATE saturates. Decay times and loudness of the modes are as before.
- **EQ** (3.0): a narrow BELL low down boosts or cuts exactly as much as GAIN says, and the curve shows the real response for every
  pixel column (shelf points sit on the curve; FREQ 2 and the CUT frequencies are rounded: 3.0K). In a new EQ, FREQ 2 covers
  20 Hz - 20 kHz like the other bands (an older EQ moves to that range the first time you turn a knob). Knobs: **MORE = Q 1-4**,
  **MORE 2 = FREQ 1-4**, SEL held + knob = FREQ. On a MULTI track the ANALYZER shows the track after its effects (on MASTER: the
  whole output); when the output limiter turns the sound down by more than 0.5 dB the graph says so in its corner (LIMIT -3.2DB).
- **SIDECHAIN graph** (3.0): under the knobs, one cycle of the ducking (BEAT: one DIV; KICK: LENGTH from the hit), drawn from the
  same maths as the sound; while it plays a line runs along the cycle and a dot shows how far it's turning the sound down.
- **OCTAVER TYPE** (MORE K1): **PEDAL** (as before: follows one note, like a pedal) or **VOICE**: the engine plays the two lowest
  notes again an octave (OCT -1) and two octaves (OCT -2) lower, with the same filters and LFO, no delay. Only free voices are
  used: your notes always come first (6 notes in all at most; none on a MONO sound, fewer with low VOICES or with
  UNISON). Not on MINI, the drum engines or a MULTI track.
- **PERFORM** (FX held + key; in SOLO too from 3.3, after the effects chain): live effects on the whole mix (repeats, gates, tape
  stops, rewinds, filter sweeps, LATCH). Without a key K1-K4 = FILTER, CRUSH, THROW, DEPTH; an effect key held + knob = its settings (K1 SYNC, K2 START,
  K3 LENGTH; SCRATCH: SYNC, RATE 1/32-1/2). OCT+ / OCT- = CURVES (GATE, PUMP, REPEAT, HALF on F3-B3). A short FX press opens the
  FX page when you let go (in SOLO up to 3.2 it opened right on press). The page is called **PERFORM 1** (3.3) and shows 1/2 at the top right (PERFORM 2 shows
  2/2); NO DRUMS, CURVES and LATCH are small at the top right, with 1/16 GRID under them while the SEQ plays.
- **PERFORM stays open**: hold FX and release it without touching a key or knob - the keys are now effects without FX (held,
  or on / off with LATCH = SEL). A single short FX click or HOME goes back to the page you came from; latched effects keep
  playing until you switch them off in PERFORM or turn LATCH off. The old way still works: FX held + key (or knob), release FX
  and PERFORM closes. A red REWIND LENGTH = not enough memory for full speed (it rewinds slower).
- **PERFORM ON / OFF** (3.0, moved here from GLO > AUDIO): on the PERFORM page **hold SEL for 0.8 s** (without a knob or key).
  OFF: the page stays open and dimmed (OFF, PERFORM 1 OFF, HOLD SEL: ON), the effect keys and knobs do nothing, SEL + K1-K4
  (track volumes) still work, and MULTI's effects get the processor share and memory PERFORM keeps for itself. A short SEL is
  LATCH as before. Saved at once. One setting for SOLO and MULTI; a new FM-1 (or FACTORY RESET EVERYTHING) starts with PERFORM 1
  and PERFORM 2 OFF (3.3).
- **PERFORM 2** (3.0; in SOLO too from 3.3): a second PERFORM page with **25 transitions** — builds, risers and drops over the whole mix.
  **SELECT** right = PERFORM 2, left = PERFORM 1 (remembered; SELECT no longer leaves PERFORM). **Hold SEL 0.8 s** = PERFORM 2
  ON / OFF (OFF by default). Keys **F3-F5** = transitions 1-25: held, it plays; let go = **DROP** (back to the dry mix right on the
  bar). Short SEL = LATCH (its own, apart from PERFORM 1). **ALGO** = macro knob of the playing transition (0-100 %; in AUTO it
  takes over from where the transition is). SEL + K1-K4 = track volumes as on PERFORM 1.
- **PERFORM 2 key settings**: hold a transition key + **K1 MODE** (AUTO: runs with the tempo / MANUAL: follows ALGO), **K2 BARS**
  (1 / 2 / 4), **K3 END** (DROP / SWING: there and back / HOLD). You hear it at once; it's saved when you let go of the key.
- **Editing a transition**: hold its key + **EDIT**. The editor works like the FX page: **SETTINGS** and up to 8 tracks, each one
  a parameter that moves during the transition (K1 FROM, K2 TO, K3 CURVE, K4 START; SEL on a track = **JUMP** instead of a curve).
  **+ ADD** picks one of 26 parameters (one already used says IN USE); **SEL held on a track** = the same list with **REMOVE
  TRACK** (another parameter replaces it). A new track starts neutral, so the sound doesn't change until you turn it. SEL on
  SETTINGS: **COPY TO KEY** (this transition onto another key) and **FACTORY SETTINGS** (the transition as it came). HOME or EDIT
  saves. Only changed transitions are stored (with the MULTI scenes' MASTER); FACTORY RESET EVERYTHING brings back the factory
  ones, PRESETS doesn't touch them. When the effects leave PERFORM no memory, the page says NO MEMORY: FREEZE, FLANGE, LOOP OFF
  and those parts of a transition don't play (the rest does).
- **PERFORM in SOLO** (3.3): the same pages, keys and settings, on the sound after its effects chain; it keeps no processor share
  or memory for itself, so no preset loses an effect. With a very heavy chain a PERFORM key or knob says **CPU LIMIT / PERFORM
  DOESN'T FIT** and plays nothing; with a DELAY in the chain PERFORM has no memory (only GATE, LPF, HPF and CRUSH play).
  PERFORM 2 uses the preset's own REVERB and DELAY: a transition's REVERB, DELAY and DRY parts turn their MIX up (less DRY = more
  reverb and echo, less dry sound), REV DECAY and DELAY FDBK their DECAY and FEEDBACK. Without a REVERB or DELAY in the chain those
  parts are dimmed in the transition editor and silent; the rest of the transition plays. After the DROP the dry sound comes back
  at once and the reverb and echo fall back to the preset's MIX over a quarter note (a preset with MIX above 50 % goes straight
  back to its own MIX). SEL + K1-K4 (track volumes) and NO DRUMS are MULTI only.

## 7. Sequencer, arpeggiator, RACK

- **SEQ**: NOTES (piano roll), PATTERN, FEEL; 16 patterns, any length from 1 to 256 steps (odd meters too): PATTERN K2 = STEPS, SEL + K2 = by bar, SEL + ALGO = STEPS; SWING, GLIDE, RATCHET, CHANCE (below).
- **CHANCE** (RACK K2 on a drum step, the CHANCE row of the note card in NOTES, also on a range): 0-100 % in steps of 5 rolls the
  dice on every pass, as before. Past 100 % (2.2.0) come **A:B** values, 1:2, 2:2, 1:3, 2:3, 3:3, 1:4 ... 8:8: the note plays on
  pass A and then on every B-th pass (1:2 = passes 1, 3, 5 ...; 2:4 = passes 2, 6, 10 ...), without randomness. Passes of the pattern
  (or of its LOOP) count from PLAY, like COND on drum steps (SEL held + K2 in RACK); turning left from 1:2 goes back to 100 %. An
  older OG Synth plays A:B notes on every pass.
- **NOTES**: K1 = which note of the step (left = up), also long notes still sounding from earlier steps (the step still counts as
  empty: K2 adds a note, keys enter notes), **K2 = pitch**, **K3 = move** the note, **SEL + K3 = length**, K4 = velocity (2.2.0;
  up to 2.1.3 K3 was the length and MOVE sat in the note card). SEL + K4 = undo (left) / redo (right). SEL + SELECT = range (notes
  that start in it); **K2 on a range** moves that slice of time up / down with its glides, and a note that goes on past the range
  gets a glide back to its old pitch at the range end. Note card (SEL; it opens on its first row): DUPLICATE knob = **HERE**
  (an identical copy in the same place; K1 switches between the copies) / NEXT STEP. **SEL, SEL** does the card's first row: glide
  edit on a note, FLAM ON / OFF on a drum hit, LOOP on a range. Shortening a note that cuts its glides says GLIDES CUT (SEL + K4 =
  undo). Notes of the same pitch that overlap play side by side when one of them has glides (without glides the later one cuts the
  earlier, as before; MINI always cuts).
- **K3 = MOVE** (2.2.0): the highlighted note moves by GRID (a note off the grid keeps its offset), with GRID NONE by one tick
  (faster when you turn fast); its glides go with it and the cursor follows. No wrap at the pattern ends (PATTERN START / PATTERN
  END); a glide that would land past the end is removed (GLIDES CUT, SEL + K4 = undo). On a range K3 moves the notes the range had
  at the first turn (it doesn't pick up notes it passes) and the range goes with them, until the selection (SELECT, SEL + SELECT)
  or the track changes; pushed against a pattern end it is shown shorter but keeps its width. The K3 chip shows MOVE and how many
  ticks the note sits off the grid (MOVE 0 = on the grid). One turn of K3 (pauses under 1.5 s) is one undo step; an undo or redo of it keeps the range with
  its notes. K3 turned while PLAY runs keeps the view at the note until you move the cursor, turn another knob, change page or stop.
- **SEL + K3 = LENGTH** (2.2.0): by GRID (to the next multiple, then by a step), with GRID NONE by one tick; while SEL is held the K3
  chip shows LEN with the note's length. On a range it changes the length of every note in it by the same rule, their starts stay
  (with STRETCH, below, it stretches the range instead).
- **GRID** = ALGO in NOTES and AUTO: 1/1, 1/2, 1/4 ... 1/32, **1/64, NONE** (2.2.0; right = finer). With NONE, K3 and SEL + K3 go
  by one tick, while the cursor, new notes and QUANTIZE work as at 1/32 (in NOTES the cursor turns the theme color). A GRID change
  keeps the highlighted note and the range; on a coarser GRID a range is shown at least one cell wide, but K3, the knobs and the card
  still change only the notes you selected (LOOP, DUPLICATE, STRETCH and K2 use the range as shown). For an exact edit set GRID to
  NONE and fine-tune with K3 / SEL + K3. An older OG Synth shows a pattern saved at 1/64 or NONE at 1/16 and plays it the same.
  Moving the cursor to a step highlights the note nearest in pitch to the one you had (equal distance: the lower one). During PLAY
  the view follows the playhead only 2 s after you last moved the cursor or turned a knob (in glide edit, AUTO MOVE and after K3 it
  stays) and keeps the note nearest in pitch.
- A note that runs past the pattern end stops there (what you see is what you hear; up to 1.7.1 it rang on into the next pass); a
  drum hit without its own length rings out.
- **Glide edit** (note card > GLIDE, SEL; on drums this row is FLAM ON / OFF): the note bends to other pitches. SELECT = step along the
  note, **K1 = the note sounding at the cursor** (left = up), K2 = target pitch of the glide at the cursor (no glide there: a new one;
  on the note's **first step: the start pitch only**), **SEL + K2 on the first step = the whole note with its glides** (elsewhere ZOOM H),
  K3 = glide time by GRID (stops at the next glide), **SEL + K3 = MOVE** (3.1.1): the glide at the cursor moves by GRID (off the grid
  it keeps its offset) and the cursor follows, as K3 moves notes; with GRID NONE both go by one tick (faster when you turn fast), the
  cursor frame turns orange the same as in NOTES. Held SEL shows the K3 chip as MOVE with the ticks off the grid. K4 = Q (curve), SEL + K4
  = undo. SEL = glide card: DELETE, CLEAR GLIDES, VIBRATO (up to 3.1.0 also MOVE, a mode moved by SELECT). HOME = back to the notes. On
  a MONO sound only one of
  overlapping notes plays (message MONO SOUND). Patterns from 1.7.1 with the old GLIDE ON load as glides.
  While PLAY runs, glide changes are heard at once (also on a note that is already sounding).
  **SEL + SELECT = select** (3.1.1): a range of steps inside the edited note, like selecting notes; the header shows **GLIDE SEL 2/3**
  (selected / all). K2, K3 and K4 then change **every selected glide** by the same amount (each within its own limits), and the glide
  card says **2 GLIDES**: SEL + K3 moves them together (an unselected glide in the way stops them), DELETE removes them all. SELECT
  without SEL drops the selection, so does K1 to another note.
- **VIBRATO on a note** (3.0; glide edit, SEL = glide card > **VIBRATO**): the knobs switch to the note's vibrato. Vibrato points
  work like glides: SELECT = step, K1 = the note at the cursor, **K2 = depth** (0-200 cents; on a step without a point turning it
  adds one, up to 16 per note), **K3 = how long it takes to reach that depth** (by GRID, GRID NONE by tick), **SEL + K3 = MOVE**
  the point (3.1.1, like a glide), **K4 = shape** (SINE, TRI, SHARP). SEL = point card:
  **RATE** (1/1 ... 1/32 in tempo, then 0.5-20 Hz), DELETE, CLEAR VIBRATO, GLIDE (back to the glides). After the last point the
  vibrato goes on to the end of the note, release included. **SEL + SELECT selects points** like glides (3.1.1): K2 depth, K3 time,
  SEL + K3 move, K4 shape and the point card (RATE, DELETE) work on all selected points. UNDO / REDO work. Every engine with GLIDE plays it (not the drums);
  MIDI OUT BEND / MPE sends it as pitch bend. Before the first point the note sounds exactly as without vibrato.
- **AUTO** (SEQ page after NOTES): two automation lanes per pattern, **AUTO 1 / AUTO 2**, each moves one parameter of a track's
  sound while the pattern plays. It works like glide edit: SELECT = step, **K1 = lane**, **K2 = value** at the cursor (no point there:
  a new point that jumps to the value; left = higher, like NOTES), **K3 = TIME** (how long the move to this value takes, by GRID;
  SEL + K3 = FINE TIME by step; TIME 0 = jump), **K4 = Q** (curve of the move), SEL + K1 / K2 = zoom, SEL + K4 = undo / redo.
  SEL = AUTO card: **PARAMETER** (which parameter the lane moves), **MOVE** (SELECT moves the point by GRID, SEL + SELECT by step,
  HOME back), **DELETE** (the point; on a range its points; a range marked in NOTES: the points of the steps you marked),
  **CLEAR LANE** (points go, the parameter stays). Up to 24 points per lane. Lanes from 1.7.1 play exactly as
  before (STEP = jumps, CURVE = moves to the next point). The pattern's notes show in a pale tint of the display color; drum notes sit in their own rows, as in NOTES (3.0).
- **LOOP**: mark a range (SEL + SELECT), SEL = range card, row **LOOP**, SEL = loop ON (again on the same range = OFF). The loop is
  the range you see, also after a GRID change (a range marked at 1/16 and shown at 1/8 loops its own steps); a range that K3 nudged by
  ticks (GRID NONE, 1/64) loops on the nearest lines of the GRID you marked it with (marked at 1/16: whole steps; marked at NONE:
  1/32), as many steps long, and always with all of its notes starting in it (a note nudged before the start: from the line before
  it; the last note can be cut short at the loop end, the same as the old MOVE mode did). The loop is
  saved with the pattern and plays on all MULTI tracks; it shows in NOTES, RACK, AUTO and PATTERN. **PATTERN > TOOLS > LOOP** = ON / OFF.
  PLAY starts where you start it; at the loop end it jumps back to the loop start (started after the loop: to the pattern end, then
  the loop). Notes stop at the loop end, like at the pattern end. The loop is the range as you see it, also after a GRID change; a
  range that K3 nudged by ticks loops on the nearest lines of the GRID you marked it at, with every note that starts in it (the last
  one can be cut short at the loop end).
- **PLAY from the cursor, a pattern change and the loop start** play the notes that are already held at that point for the rest of
  their length (a glide note at the pitch drawn there; MIDI OUT gets them too). Drum hits start only on their own step.
- **Zoom**: SEL + K2 up to **8 and 16 bars**, SEL + K1 up to **36 and 45 rows**.
- **STRETCH** (SEQ > OPTIONS, SEL = **SEL + K3: LENGTH / STRETCH**, shown in the title): with STRETCH, SEL + K3 on a range
  stretches it like Alt in FL Studio: right = **twice as long**, left = **half as long**, around the range start (positions and
  lengths, glides with their notes; parts of notes past the range end are cut first). One undo step per turn. Default = LENGTH
  (above; up to 2.1.3 FINE LENGTH).
- ARP + REC records only the arpeggio's notes (before 1.8.0 the pattern's own notes were copied in again on every pass).
- **UNDO while recording** (2.2.0; SEL + K4): while REC runs, what you've played since your last action is one undo step, and every
  action is a step of its own (a knob, the note card, SEL + key, TOOLS, an undo, in MULTI a track change, in SOLO an engine change;
  the cursor, the card opening, a selection or a page are not actions). UNDO takes back the last step and REC and PLAY go on: first
  what you just played, then your last action, and so on back to before the recording; REDO brings it back until you play something
  new (then NOTHING TO REDO). An action while recording moves nothing: notes stay where you played them, nothing snaps to the grid
  until the recording ends (REC OFF, STOP, a pattern change; then QUANTIZE from the RECORD page puts this recording on the grid, also
  in the undo history), the loop plays on, a held key records until you let go, and the same knob within 1.5 s is one step. With
  ARP LATCH every UNDO takes the newest arpeggio notes: turn REC off to undo something older. Very long playing without an action
  (over about 220 notes) doesn't fit in the history: UNDO says NOTHING TO UNDO and the recording stays. A DAW's MIDI STOP is a pause
  (REC stays, UNDO and REDO work); REC OFF then ends the recording like STOP. K2 on an empty step and PATTERN K2 (STEPS) are undo
  steps of their own, and SEL + ALGO clicks within 1.5 s are one.
- **SONG** (SEQ settings, the page right after PATTERN) chains patterns into a whole song: 16 positions, each with a **pattern** (K1, P01-P16;
  left of P01 = END, the end of the song) and how many times it plays (**K2**, x1-x16). In MULTI a position can also load the
  sounds of a **scene** (**K3**: - = keep the sounds, S1-S8; the pattern stays the position's). SELECT = position (left of the
  first: PATTERN, right past the last: FEEL), **SEL = SONG ON / OFF** (while playing: from the first position after this pass; the header says NEXT S1 until then). With SONG ON,
  PLAY starts at the first position and after the last one the song starts again; the header shows S2/5. Started from a DAW (MIDI
  clock, CLOCK IN), Start also plays from the first position and Continue goes on from the position where it stopped; when the first
  position has another pattern than the one it stopped on, its very first note can come up to ~20 ms late. The next pattern starts exactly at the end of the
  pass, without a gap (a pattern changed while it played is saved first, with a short gap; a position with a scene fades the
  sound for a moment while its sounds load). While SONG
  plays, a LOOP waits (every pass is the whole pattern). Changing the pattern by hand while playing turns SONG off.
- **SWITCH** (SONG page **K4**): **NOW** (default, as before) or **AT END**: a pattern chosen on PATTERN K1 while playing
  waits for the end of the pass (header NEXT P03); choosing the playing pattern again cancels it. Stopped: it changes at once.
- Drums: **RACK**, like the Channel Rack in FL Studio (white keys = steps). A step with a note glows on its key; during PLAY the current step lights up too (brightest on a note) and the page follows PLAY.
- Drums in NOTES: a note shows how long the sound really rings. Shorten it with SEL + K3 and that hit is cut short (using the sound's FADE; shorter than a step: a finer GRID or NONE); each note has its own length. Lengthen it back and it follows the sound again. K3 moves the hit. Keys and MIDI always play the whole sound.
- **ARP** (ARP = on / off; held = settings, in MULTI 0.7 s): five pages, ARP, MORE, CHORD, KEY and STEPS. 19 modes (UP, DOWN,
  UP-DOWN, AS PLAYED, RANDOM, CHORD, TURING, UP+8, CONVERGE, DIVERGE, PINKY, THUMB, WALK, DOWN-UP, UP&DOWN, DOWN&UP, CON-DIV,
  PINKY U-D, THUMB U-D); STEPS = REPEATS (each step 1-8 times), OFFSET, RETRIG; LATCH (SEL on MORE); CHORD = a chord on every key
  (SEL = learn; in MULTI every track keeps its own chord and VOICING, selected or not; SOLO has its own), KEY = scale
  (ALL / SNAP / LOCK, LIGHTS).
- MULTI: SEQ plays 4 tracks; in the SEQ pages SEL + OP1-OP4 picks the track you edit; notes of the other tracks appear as ghost
  notes. On a track **without an engine** (3.0) SEL + OP3 / OP4 opens its notes for editing too (NOTES, or AUTO if that was open; the
  screen says **T3 EMPTY**); the selected track keeps playing, and leaving the SEQ pages, going to SOLO or putting an engine on the track
  brings the edit back to the selected track. AUTO on such a track has no parameter to pick (NO ENGINE ON THIS TRACK). **SEQ held + OP1-OP4 = mute / unmute T1-T4** (from any screen). SEQ held alone = sequencer settings, in two groups (3.0): **PATTERN / SONG** (SELECT switches between them); SEQ
  there = **OPTIONS - FEEL - RECORD**, SEQ again = back; HOME or SEQ held = back where you came from; **REC held** = straight to
  RECORD (scenes: HOME on HOME,
  chapter 8).
- **SAVE on SEQ pages** (NOTES, PATTERN, FEEL, RACK, AUTO, the SEQ settings, TOOLS, the note card) saves the **pattern** at once,
  without a window (while SEQ plays: SAVES AT STOP, and after STOP **PATTERN SAVING**, then **PATTERN SAVED**; it is saved without a gap in the sound, and if the sound never dies away (a long tail, an endless echo, ARP HOLD) 4 seconds after STOP anyway); there the SAVE light shows the
  pattern's state. To save the sound from there: HOME, then SAVE. A red **NOT SAVED** in the SEQ header = the pattern's notes are
  not in memory yet (they save themselves in silence: right after STOP / REC OFF, otherwise about 10 s after your last touch).

## 8. MULTI: 4 tracks and MASTER

- To enter: **hold HOME** (hold it again to go back to SOLO). The word of the new mode shows on screen for a moment (1.5 s; chapter 2, Key animations).
- **Your SOLO sound and MULTI** (2.1.2): a MULTI track with the same engine plays the same sound as SOLO (one sound per engine;
  a second track with that engine has its own). **GLO > PLAY > SOLO SOUND** decides what happens when you switch: **TRACK**
  (as before) — back in SOLO you play the track you had selected in MULTI; **KEEP** — back in SOLO you get your own SOLO sound;
  **CARRY** — entering MULTI selects the track that plays your SOLO sound, or puts its engine on the selected track (on an
  empty or the first fitting T2-T4 if the selected one can't take it), and back in SOLO you play the selected track. In every
  mode the track's engine list (hold SEL on the main screen) has a **SOLO** row with your SOLO engine, right under EMPTY: SEL puts it on this track
  (or jumps to the track that already plays it).
- Tracks: **T1** plays a drum engine (88, 99, LN, MORPH or DUAL) or nothing; T2-T4 play any engine, drums too. An engine plays on
  two tracks at most, each with its own sound, effects and preset (the second one starts from INIT); VECTOR plays on one track only
  (from 3.0 WAVE and MINI play on two tracks too, and every pair of engines plays together). An engine that can't go on the track
  appears in red with the reason, and the track keeps its current engine. If the MULTI memory runs out (for example MORPH, two WAVE
  and PHYS with BUFFER 2048), the track that doesn't fit stays silent and shows a red **NO MEM** in the track strip; a smaller
  BUFFER or a lighter engine makes it play again. MIDI: channels 1-4 = T1-T4.
- **Lighter (2.2.0)**: every engine and the busiest effects (chapter 6) do the same work in fewer steps, so the same sounds take
  noticeably less of the processor (up to about half, in SOLO too), and the track mix is lighter. The shared REVERB and DELAY are
  worked out in the background, in small pieces, so a track that needs the second core waits a moment at most instead of the whole
  job. Nothing to set: the sound is the same, sample for sample. The second core now also starts after a quick power-off / on when
  it was running before (chapter 9).
- **Notes** (2.2.0): drum hits are never cut, and each of T2-T4 keeps up to **8 held notes** of its own, in every engine and
  whatever plays next to it (up to 2.1.3 the three shared 12, fewer with heavy engines). A ninth note on a track lets go of that
  track's oldest note; the other tracks keep theirs. The notes of a chord that start together all play, on the selected track as on
  the others (2.1.2). When the processor gets busy, a cheaper way of working that you can't hear steps in first; only when the sound
  would break up do the tails of notes you've let go fade out and extra UNISON voices give way; held notes give way only as a last
  resort (chapter 10). A layered track never takes
  notes from the selected one: each keeps its own 8.
- **HOME is the main screen, it works like the FX page**: SELECT = track (like a slot), **SEL + ALGO = the track's engine** (only
  engines that can play; ALGO alone = ALGO KNOB as in SOLO, on an empty track the engine), **K1 VOL, K2 PAN, K3 REVERB send,
  K4 DELAY send, SEL = MUTE**. The sends stay when you change the track's preset or engine (GLO > AUDIO > FX SEND: KEEP; PRESET
  takes them from each preset). A new track starts with both sends at 0 (2.2.0), so turn K3 / K4 up to hear the shared REVERB
  and DELAY. A muted track shows a red **MUTE** in the track bar at the top and in VOL; the selected muted track
  gets a colored frame instead of the full color (like an effect that is off on the FX page).
- **SEL held + K1-K4 = VOL of T1, T2, T3, T4** (a mixer for all four tracks at once, for playing live and recording): while SEL
  is held, the four knob boxes show T1-T4 with their levels (red MUTE on a muted track). It works on the PERFORM screen too. After
  a turn, letting go of SEL does nothing (no MUTE).
- **SEL held longer (without a knob) = engine list** for the track: SELECT = engine, ALGO = group, SEL = OK, HOME = back without a change; red = can't play now, with the reason. From 3.3 it is the same wheel as the SOLO ENGINE window, with the group and n / 20 above it; EMPTY and SOLO are places on the wheel. On an empty track a short
  SEL opens the list too.
- **4 sounds at once**: the 4 tracks play together from the sequencer and from MIDI (channels 1-4). The FM1 keys play the
  **selected** track, plus the tracks layered on it. **KEYS LAYER** (3.3: every track has its own): **hold ARP + OP1-OP4** =
  T1-T4 ON / OFF as a layer of the track under the cursor (on that track itself: SELECTED), so T2 can play together with T1 while
  T3 plays alone. A **+** in the track bar marks the layers of the track under the cursor; while ARP is held their OP keys light
  up. Layers play from the FM1 keys, from ARP and (3.3) from MIDI notes that play the selected track (its channel, or a channel no
  track listens to: UNASSIGNED, chapter 9). Layered synth tracks get the same notes as the selected one (octave, TRANSPOSE, chord,
  ARP, LATCH, pedal); a layered drum track plays the sound under the key, and from MIDI the note itself, as on its own channel. The
  layers are saved with MULTI and in scenes, each track's own; after updating from 3.2.0 every track with an engine gets the layers
  you had (so it plays as before), an empty track none. Recording with the keys goes to the selected track only, and the
  sequencer's patterns don't use layers. Switching the selected track doesn't cut a long note coming from a DAW.
- **An empty track under the cursor is silent** (3.3): with the cursor on a track without an engine, the FM1 keys play nothing,
  and neither do MIDI notes on that track's channel or on a channel no track listens to (up to 3.2.0 the track selected before
  played). Only that empty track's own layers play, if it has any (without ARP, CHORD, LATCH or pedal). The track selected before
  keeps playing its pattern and its own MIDI channel; notes held on the keys stop when the cursor moves onto the empty track.
- **OCT** on a synth track moves the keys of the synth tracks; on a drum track it is the drums' DRUM TUNE. The two are kept apart
  (2.0.1), so changing the octave on T2-T4 never retunes the drums.
- **EDIT held + K1-K4 = the engine's quick page** (usually FILTER), like K1-K4 on the SOLO main screen; back after 2 s.
- **PRESETS** = the selected track's sounds, each with its own effects; **SEL held + PRESETS** keeps the current effects (chapter 5).
- **Scenes: HOME on HOME = scene list** (8 scenes; MULTI has no ENGINE window: the engine is SEL + ALGO or the list): SELECT = scene, SEL = load, **SAVE = store** (engines, presets, VOL, PAN, MUTE, sends, MASTER),
  SEL held on a scene = DELETE?, HOME = back. A scene remembers saved presets, so save a changed sound first (message "Tn NOT SAVED").
  A scene also keeps its SEQ pattern: with SEQ > OPTIONS > SCENE = **+ PATTERN** (default) loading it switches to that pattern too
  (SOUND = sounds only).
- **FX page in MULTI**: first **MASTER**, then the shared **REVERB and DELAY sends** (S1 / S2, in the order they play; swap them to
  change it), then the selected track's chain, counted FX 1 / 8 to FX 8 / 8 (3.3; S1, S2 and MASTER have no number; a REVERB or
  DELAY from the SOLO chain plays as a send there and its slot is hidden: FX 1 / 7 ...). The swap (SEL held on a send slot, or SEL
  held + SELECT between them) has three
  settings from 3.0: **DELAY > REVERB**, **REVERB > DELAY** and **REVERB + DELAY**, where neither feeds the other (the echoes stay
  out of the reverb and the reverb out of the echoes); it switches without a click and costs nothing extra.
- **Effects per track**: every effect except REVERB and DELAY plays on a track, with its own sound. OCTAVER, SUB, COMB and AUTO WAH
  follow the notes of their own track (SUB stays silent on T1 and drum tracks). A few are lighter on a track (GRAIN grains up to
  about 90 ms, STUTTER's long DIVs turn pale orange sooner, COMB down to A#0, SHIMMER's octave a touch quieter, no OCTAVER VOICE).
  Track effects, MASTER, the shared REVERB / DELAY and PERFORM share one CPU limit (2.2.0; chapter 6) and the memory that's left:
  an effect that doesn't fit shows **CPU LIMIT** or **NO MEMORY**. The shared REVERB and DELAY count at their own knobs, so the
  send knobs K3 / K4 never run into the CPU limit (turning a shared effect's MIX up from 0 can: at MIX 0 it costs nothing); PERFORM
  has a fixed share, so its keys never do (PERFORM OFF, SEL held on the PERFORM page, gives that share to the effects); a muted track gives its share and its effects' memory
  back (2.2.0), and unmuting counts as adding them: what no longer fits shows CPU LIMIT or NO MEMORY in red, like an effect you add.
  The shared REVERB and DELAY too: when only muted tracks send to one of them, it rings out, stops and frees its memory and the
  processor; its share of the limit stays, so unmuting always fits (its memory comes back like an effect you add: if something took
  it meanwhile, the send on HOME turns red and S1 / S2 shows NO MEMORY). Effects never give way while they play (up to 2.1.3 they could turn NO CPU when the sound broke up).
- **REVERB and DELAY**: one of each for the whole mix, fed by the sends (K3 / K4 on HOME); K4 on their slot = **MIX**, 100 by default
  (2.2.0; up to 2.1.3 it started at 0, and your saved projects sound as before). A preset's own REVERB or DELAY plays only in SOLO
  (in its chain it says SOLO ONLY); with FX SEND = PRESET its MIX sets where the track's send starts (3.0: a preset without one
  sends nothing, the screen shows 0; up to 2.2.0 it sent all of it). The engines come first in the memory (FM6, WAVE and PHYS take the most); from 2.2.0 the shared REVERB and DELAY get
  their memory before PERFORM's history and before newly added track effects (a track effect that no longer fits shows **NO
  MEMORY**; when the track effects need more, a playing DELAY fades out and comes back with a shorter line, never with none). Only
  WAVE and PHYS on two tracks at once leave too little for both: REVERB plays, the DELAY send on HOME (K4) turns **red** and its
  slot on the FX page (S2) shows **NO MEMORY**; it comes back once a lighter engine goes on one of those tracks. With the sends
  using that much memory, PERFORM's effects that need memory show NO MEMORY. From 2.2.0 effects added live no longer shrink the
  DELAY bit by bit until its echo is gone: once it's quiet, it gets a new line from the memory that's free.
- **MASTER**: up to four effects over the whole mix (M1-M4, any effect but REVERB and DELAY, any order), before the output limiter;
  they get processor and memory before the tracks' effects. From 2.1.0 the light effects marked **+** can sit in MASTER more than
  once (ADD in the list, as in a chain), each copy with its own knobs and MORE pages; WET, SYNC and NO DRUMS belong to the slot. On the MASTER position K1-K4 set each one's **WET**; SEL opens the slots
  (they work like a track's chain, FX = the effect's MORE). After the effect's pages FX shows **MASTER ROUTING**: K1 REVERB, K2 DELAY,
  K3 PERFORM = AFTER (MASTER works on their sound too) or BEFORE MASTER; K4 LIMIT = the output limiter's threshold (= GLO > AUDIO >
  LIMIT). FX once more: **MASTER DRUMS**: K1-K4 set each slot to ALL or **NO DRUMS** (that slot works on the mix without the drum
  tracks, and the drums join right after it; NO DRUMS slots always play first). So a SIDECHAIN can duck everything but the drums
  while a COMPRESSOR after it still glues the whole mix. Right after it, **MASTER PERFORM** (3.0): **K1 PERFORM 1**, **K2 PERFORM 2**
  = ALL (default) or **NO DRUMS**: PERFORM then works on the mix without the drum tracks and the drums join after it, always before
  the MASTER slots set to ALL, even with ROUTING PERFORM = BEFORE (the ROUTING page then says PERFORM 1 NO DRUMS: ALWAYS AFTER, and
  the PERFORM pages show NO DRUMS in their header). With PERFORM 2 on NO DRUMS its DRY and its sends skip the drum tracks too. The
  setting changes when PERFORM is quiet. Scenes keep MASTER (2.2.0: a MASTER effect with its RATE turned past 127
  no longer empties MASTER after a power-off or when a scene loads, chapter 10). The master compressor from GLO > AUDIO (before 2.0)
  is now an effect in MASTER, in the first slot, with the same settings.

## 9. GLO settings

PLAY (tuning, transpose, velocity, FIXED VEL, TUNE KNOB, SOLO SOUND: chapter 8, FM ENGINE), MIDI (chapter below), AUDIO, DISPLAY, ALGO KNOB, SYSTEM (INFO, FACTORY
RESET, BACKUP, CALIBRATION, HINTS, UPDATE MODE).

**FM ENGINE** (PLAY, 2.1.2): **MODERN** (the default) is FM6 with everything OG Synth adds; **CLASSIC** makes it plain six-operator
FM, as on a DX7: operators play sine waves only; BRIGHT, OP VOLUME, VINTAGE, UNISON (with WIDTH), FILTER, FILTER ENV, the mod
matrix and AMP ENV are off; LFO RATE goes up to 99 and LFO MODE has no SYNC. Their pages and knobs go (SEL + GLOBAL: VOICE > CONTROL,
F#5 does nothing on FM6, gestures without the matrix: LFO with an operator's LEVEL or tuning still sets AMP SENS or LFO > PITCH,
as on a DX7) and LAB doesn't roll them, but their settings stay in the sound and come back with MODERN. One switch for all of FM6,
MULTI tracks too. The Manager's preset editor has the same switch for its own emulator (it doesn't change the FM-1's setting).

**AUDIO**: SPEAKER EQ, 2ND CORE, MULTI MASTER (OFF, or LIMIT: one more limiter on the MULTI mix), FX SEND (KEEP / PRESET, chapter 8),
**LIMIT** (-12..0 dB, -2 dB by default): the output stays clean, a limiter keeps the loudest moments under this threshold (from
3.0 it holds each peak for 25 ms, so low notes stay clean), and
**BUFFER** (3.0; 256 by default, 512, 1024, 2048): the knob picks a size, **SEL applies it** (the header says SEL APPLY until then;
HOME leaves without a change). It works at once, no restart: the sound stops for a moment and effect tails are cut, as when a scene
loads; SEQ plays on. A bigger buffer lets a heavy MULTI scene borrow time between blocks, so it breaks up less often, but notes from
the keys or MIDI can come later (at worst about 12 / 23 / 46 / 93 ms at 256 / 512 / 1024 / 2048; the line under the knob says what each size gives and costs).
SEQ always plays in time, and the sound itself doesn't change.
From 3.0 a bigger buffer also gives power: the effects' CPU limit goes up by 2 / 2.5 / 3.5 points in SOLO and 1.5 / 2.5 / 4
points in MULTI (the MULTI note budget too); switching to a smaller BUFFER checks the chains again, like loading a preset (what
doesn't fit stands in red, the preset stays as it is). BUFFER 512 and 1024 take nothing from the effects' memory (they use the extra RAM,
below); 2048 still takes some, so a few presets with long DELAYs run their effects in 16 bits there. It doesn't help a scene that is simply too heavy. PERFORM ON / OFF
moved to the PERFORM page in 3.0 (chapter 6).
**USB AUDIO** (3.1.0, page 2; OFF by default): ON makes the FM-1 a USB audio input as well, so a computer (Windows, macOS, Linux),
an iPhone or an iPad can record what the FM-1 plays: 44.1 kHz, 16-bit stereo, the same sound as the output (after MASTER), no driver
needed (on a computer it shows up as an input named after OG Synth; on Windows it is on the recording list as Line (OG Synth): the
FM-1 only sends sound, so it isn't among the speakers). OFF = only MIDI over USB, as before (the FM-1 isn't on the computer's list of
audio devices). The knob picks it and a window says what will happen and asks SURE?   SEL: YES   HOME: NO (3.3; also with HINTS OFF):
**SEL** switches, **HOME** closes the window without a change. The FM-1 then drops off USB for about 2 seconds, MIDI too, and comes
back with or without the audio input, no restart; the sound on the FM-1 keeps going. The setting stays after power-off. It works with every BUFFER size; it takes a little processor (about 1 point in
MULTI), so in the heaviest scenes switch it off when you don't record.
Two USB devices can't connect to each other: a sampler or groovebox that is itself a USB device takes the FM-1's sound from the
headphone / line output instead.
**2ND CORE** (ON by default) lets the FM-1's second core take part of the work (voices of the heavier engines, MULTI's shared REVERB
and DELAY; from 3.1.0, in MULTI both cores take the voices, sends and track effects from one shared queue, so neither waits for the
other; the sound is the same). It starts at power-on, so switched on in GLO it starts at the next one; from 2.2.0 also after a quick power-off / on
when it was running before.
GLO > SYSTEM > INFO shows ON, OFF or why it isn't running (AFTER RESTART: switched on, starts at the next power-on).

**SYSTEM**: INFO (version, CPU with its peak, 2ND CORE, AUDIO DROPOUTS — from 3.0 also blocks that ran twice too long, so the
number can be higher than before — USER presets, EXTRA RAM OFF (3.0: only if the FM-1's start-up memory test of the extra RAM
fails; it then plays as 2.2.0, and BUFFER 512 and 1024 take effects' memory again), DX7 / CZ banks, battery), FACTORY RESET (SETTINGS, PRESETS or EVERYTHING; from 2.2.0
SETTINGS and EVERYTHING also put MULTI's shared REVERB and DELAY at MIX 100 with the track sends at 0, as on a new FM-1; from 3.0
**EVERYTHING really is everything**: also the SEQ patterns and their settings, AUTO lanes, MULTI scenes, USER WAVE tables, samples,
favourites and edited PERFORM 2 transitions — like a first install; the screen lists it all, and with SEQ playing it says STOP THE SEQ
FIRST), BACKUP, CALIBRATION, HINTS, UPDATE MODE.

**DISPLAY**: visuals, lights, **ANIMATIONS** (3.3, right after KEY LIGHTS: the key animations while you work, SOLO / MULTI and saving a preset, ON by default;
OFF keeps only the light at power-on, and the SOLO / MULTI word shows whole at once), color (ORANGE / GREEN / PURPLE / CYAN / RED / MONO / TEAL / **PINK**: neon pink in SOLO, fuchsia across
MULTI), **ENGINE FONT** and **PRESET FONT** (KNEWAVE for engines and SEDGWICK for presets by default, or BARLOW, the look before
2.0, each on its own), where the color goes (2.0.2): **BACKGROUND** and **BARS** OFF / LOW (checkerboard) / HIGH in the theme
color, **TEXT**, **TILES**, **HINTS** and **GRID** (the NOTES / AUTO grid) each OFF (gray), THEME or a color of their own (MONO =
white), SCREEN OFF (1-30 minutes untouched: the screen goes black, the backlight stays on, any key or knob wakes it).

**ALGO KNOB**: up to 8 parameters on ALGO for each engine (ALGO = engine, K1-K4 = KNOB 1-4, SELECT = KNOB 5-8). Each column
shows where the parameter comes from (page, grey), its name (orange) and its current value as a bar; a parameter can sit in
one slot only; on a drum engine they can come from different drum sounds. Kept after power-off and firmware updates; FACTORY
RESET clears them.

**MIDI**: channel (ALL, 1-16 or **MPE**), MIDI OUT, LOCAL, PROG CHANGE, CLOCK IN (AUTO / INTERNAL), CLOCK OUT, GLIDE OUT, T1-T4
CHANNEL, OTHER TRACKS, KNOB PICKUP (JUMP / CATCH), **DRUM SELECT**, **UNASSIGNED** and CONTROLS OUT.
- **MPE** (2.1.0, MIDI CH set to MPE): for MPE controllers (ROLI Seaboard / Lumi, LinnStrument, Osmose, Push 3) and for DAWs that send
  MPE (Ableton Live 11+, Bitwig). Every note comes on its own MIDI channel, so each note has its own pitch bend: bend one finger and only
  that note moves. MPE lower zone: channel 1 works as before for all notes (pitch bend x the preset's BEND RANGE, mod wheel, sustain,
  pressure), channels 2-16 carry the notes, each with its own pitch bend of +-48 semitones (the MPE standard; set your controller to 48).
  Works in every synth engine (a chord from CHORD bends as one note; with GLIDE on, the bend glides too; the arpeggiator plays its own
  notes, without per-note bend). In SOLO; in MULTI it works like ALL. Per-note pressure and slide (CC 74) are not in yet: pressure
  works for all notes as before.
- **PROG CHANGE** (OFF by default): ON = Program Change n loads the n-th preset of the engine (0 = INIT). From 2.1.0 a **Bank Select**
  (CC 0) in front of it picks the engine too, in this order: 0 MINI, 1 SVF, 2 VCO, 3 DCO, 4 ALPHA, 5 LPG, 6 FM6,
  7 PHASE, 8 WAVE, 9 8BIT, 10 PHYS, 11 FORMANT, 12 SAMPLE, 13 88, 14 99, 15 LN, 16 MORPH, 17 DUAL, and from 3.0 **18 88BASS**, **19 VECTOR**
  (the two new engines take the next numbers, so banks 0-17 pick the same engines as in 2.2.0, and in the ENGINE window they
  stand in their groups; a DAW that counts from 1, like Ableton, shows MINI as bank 1). So one bank + program pair from a scene or a marker switches the whole sound. Each MIDI channel
  keeps its last bank; without a bank it works as before (presets of the engine you're on). In MULTI a Program Change on a track's
  channel goes to that track, also one that isn't selected (it becomes the selected one); a bank with another engine changes the
  track's engine like SEL + ALGO, and if that engine can't play there, the screen says why and the track stays as it is.
- **UNASSIGNED** (2.1.0, MULTI): MIDI from a channel that no track listens to (T1-T4 CHANNEL). **SELECTED TRACK** (default, as before):
  its notes play the selected track. **IGNORE**: nothing from such a channel reaches OG Synth, handy on a MIDI bus shared with other
  instruments.
- **DRUM SELECT** (2.0): which notes pick the sound shown on the drum pages. **KEYS** (default): the FM-1's keys and SEL + key;
  MIDI notes only play, so the pages don't jump while a DAW plays the drums. **KEYS+MIDI**: a MIDI note picks its sound too, as
  before 2.0.
- **GLIDE OUT** (how SEQ glides go out on MIDI OUT): **NOTES** (default) = a new note at the end of each glide; **BEND** = pitch
  bend on the track's channel, exactly the drawn curve, while that note plays alone on the channel (otherwise that glide as NOTES; set
  the receiving synth's pitch bend range to 48 semitones - PLAY sends RPN 0 = 48); **MPE** = in SOLO every SEQ note on its own channel
  2-16 (MPE lower zone, master channel 1) with its own pitch bend, so whole chords glide; in MULTI it works like BEND (tracks keep their
  channels).

## 10. Troubleshooting

- **The installer doesn't see the FM-1**: unplug and replug the FM-1, reload the page; the page retries by itself when the
  mode changes. Plug the FM-1 straight into the computer, not into a hub shared with another audio device (such as a headset's
  receiver): there firmware older than 3.3 could get its USB name garbled now and then (from 3.3 the name stays intact, and the
  install and backup pages find an FM-1 with a slightly garbled name too).
- **The page says the FM-1 did not start the update and restarted its old firmware** (3.3): a boot program on the FM-1 (for example
  m-bootloader) refused the package. Nothing was written, and the FM-1 works as before; tell us what its screen showed.
- **The FM-1 stayed in update mode** ("Felucca Update"): running *Install* again finishes the write.
- **OG SYNTH INSTALL / THE INSTALL IS NOT COMPLETE** at power-on (3.0): the install was cut off, or OG Synth's data areas are
  missing or from another version. Run *Install* again from the same page (from 3.1.0 the screen names it: OGSYNTH.CC/INSTALL);
  your sounds stay. **UPDATING** that doesn't move on (3.1.0): an install was cut off while the data areas were written; open the
  install page and press Install, it finishes. **HALF RESTORED / RESTORE AGAIN**:
  a backup restore was interrupted, restore the same file again (chapter 1). **FONTS MISSING / INSTALL AGAIN** in the PERFORM 2
  editor: the same cause, the same cure; the transitions still play. From 3.3 a damaged fonts area stops the FM-1 at power-on
  with THE INSTALL IS NOT COMPLETE instead (up to 3.2.0 it started with the names in BARLOW and said FONTS MISSING).
- **A red NOT SAVED at the bottom of the screen** (3.0): a change couldn't be saved for 15 seconds, because something keeps
  sounding (a held note, an echo that never ends). It saves itself in silence and the message goes away; STOP or REC OFF saves
  everything after one second of silence.
- **The sound breaks up**: too many notes for the processor. From 2.2.0, in SOLO and MULTI, a busy processor first gives up what
  you can't hear: a cheaper way of working (in LO-FI, or a darker VCO / DCO / ALPHA filter) steps in (it steps back after about
  half a second of calm). When that isn't enough and a block runs too long, the tails of notes you've let go fade out and WAVE and
  PHASE thin out their UNISON (as in 2.1.3; it comes back when there's room). A new WAVE note never waits more than one audio block. Held notes give way only when that isn't enough: in MULTI
  every track keeps up to 8 of them until the sound breaks up several blocks in a row; in SOLO the oldest one fades out within a
  few milliseconds when nothing else is left (PHASE, MINI and the drum engines never drop a note). Effects don't switch off while
  they play: what they may cost is checked when you add or turn them (CPU LIMIT, chapter 6). GLO > SYSTEM > INFO counts the AUDIO
  DROPOUTS and shows whether the 2ND CORE runs. If it still breaks up, play fewer notes or use a lighter engine.
- **An effect is red**: it doesn't play, the reason is in the corner (NO MEMORY, CPU LIMIT, SOLO ONLY). **Pale orange**: it plays
  in 16 bits because the effect memory is full.
- **A send is up, but there's no reverb or delay in MULTI**: look at the shared effect's slot on the FX page (S1 / S2). **NO
  MEMORY** = the engines and track effects have taken its memory (FM6, WAVE and PHYS take the most); a lighter engine on a track
  makes room (chapter 8). A MIX at 0 silences it too.
- **MASTER was empty after a power-off** (up to 2.1.3, with a MASTER effect whose LFO RATE was turned past 127; DRUM SELECT went
  back to KEYS too): fixed in 2.2.0. To get it back, load a scene saved with that MASTER (and not saved again since), or restore a
  backup from before (OG SYNTH MANAGER > BACKUP). Updating alone brings it back only if the FM-1 hasn't saved its settings since
  it was lost (up to 2.1.3 it did that by itself about 10 seconds after a power-on in MULTI).

---

Code: MPL-2.0 (application); engines, effects and sequencer are closed (Mike Johnson Beats). Based on fm1-base and
felucca-bsp. Kick and snare models in 88 and the tambourine in 99 from Plaits (Mutable Instruments, MIT). Fonts on the screen:
Barlow, Knewave and Sedgwick Ave Display, SIL OFL 1.1. M-VAVE and FM-1 are trademarks of their owners.
