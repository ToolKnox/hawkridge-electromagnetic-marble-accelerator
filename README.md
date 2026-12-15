# Electromagnetic Marble Accelerator for GraviTrax-compatible Runs

![The finished electromagnetic marble accelerator: two wound coils on a printed housing standing on hexagon base plates](images/cover.jpg)

A two-coil electromagnetic accelerator for GraviTrax-compatible marble runs. A steel ball rolls in, a Hall sensor under the track spots it, and the first coil switches on and pulls the ball through. When a second Hall sensor sees the ball reach the middle of the coil, the Arduino Nano switches that coil off and fires the second coil for a short pulse, so the ball leaves much faster than it came in, fast enough to climb a long rail. Two logic-level MOSFETs with flyback diodes switch the coils from a 12 V plug-in adapter, an LED shows when a coil is on, and the whole electronics stack hides in a printed housing that snaps onto the hex base plates. A printed spooler lets you wind both coils with an ordinary drill.

Remix of [Electromagnetic Marble Accelerator for Gravitrax](https://www.instructables.com/Electromagnetic-Marble-Accelerator-for-Gravitrax/) by lincoln1clarke, updated/refurbished for modern use. Print files unchanged.

## Install and build guide

Everything the guide refers to is in this repository: the four sketches `HallTest.ino`, `ElectroMagnetTestForLinearAccelerator.ino`, `Electromagnetic_Linear_AcceleratorCode.ino` and `Electromagnetic_Linear_AcceleratorCode-step11-calibrating.ino` in `source/upstream/files/`, the author's photos and diagrams in `source/upstream/images/`, and the 13 print files in `print-files/`.

This accelerator sits in a marble run and makes a steel ball leave much faster than it came in. The ball rolls along a
printed track that passes through two hand-wound coils. A Hall sensor under the track entry notices the ball arrive and
the Arduino Nano switches coil 1 on, which pulls the ball in. A second Hall sensor inside coil 1 sees the field change as
the ball reaches the middle of the coil; at that moment the Nano switches coil 1 off (otherwise it would pull the ball
back) and gives coil 2 a short 83 ms pulse. Each coil is switched by a logic-level MOSFET with a flyback diode, from a
12 V plug-in adapter. The printed housing hides all the electronics and has hexagon feet that fit the base plates of
GraviTrax-compatible marble runs.

Design: Electromagnetic Marble Accelerator by lincoln1clarke, CC BY-NC-SA 4.0 —
https://www.instructables.com/Electromagnetic-Marble-Accelerator-for-Gravitrax/ . This guide and parts list were written
by Hawkridge; the print files and sketches are unchanged. This remix has not been built and tested by Hawkridge yet.
GraviTrax is a trademark of Ravensburger; this is an independent fan build and Ravensburger is not involved with it.

### What you need

The Bill of Material lists every part with a link. In short:

- An Arduino Nano compatible board (ATmega328P) with soldered pin headers.
- Two RFP30N06LE logic-level MOSFETs, two 10SQ050 Schottky diodes (10 A, 50 V), one L7808 8 V regulator.
- Three SS49E linear Hall sensors and four 3 x 1 mm neodymium disc magnets.
- Two 10 kOhm resistors, one 220 Ohm resistor and a 5 mm LED.
- 24 AWG (0.5 mm) enamelled copper magnet wire: about 58 g (32 m) per coil, so 120 g or more.
- A piece of perfboard, eight female-to-female jumper wires, 20 AWG silicone wire (red and black) and Kapton tape.
- A 5.5 x 2.5 mm threaded panel-mount DC jack and a 12 V 10 A plug-in power adapter with a 5.5 x 2.5 mm plug.
- Eleven M3 x 10 mm and three M3 x 12 mm socket head cap screws.
- About 150 g of PLA, solder, super glue and hot glue.
- Steel balls for your marble run. The coils only pull iron or steel: glass or plastic marbles pass straight through.
- Tools: a 3D printer, a soldering iron, a cordless drill (the printed spooler has a 9 mm round shaft), a step drill or
  round file, a 2.5 mm hex key, side cutters, a hobby knife, a multimeter, a kitchen scale (useful for the coils), and a
  computer with the Arduino IDE plus a USB data cable that fits your Nano (mini-USB or USB-C).

### Safety first

- The coils draw about 4.4 A each at 12 V (2.7 Ohm of copper). The sketch never leaves a coil on for more than 1.2
  seconds, but a coil that stays on gets hot quickly. Unplug the adapter whenever you change wiring or code, and never
  leave a test sketch running unattended.
- Never run a coil without its flyback diode. When a coil switches off it produces a spike of about 45 V that destroys
  the MOSFET (the original author lost one this way). The diode stripe (cathode) goes to +12 V.
- Use only a plug-in low-voltage adapter. Nothing in this build is wired to mains.
- Small neodymium magnets and steel balls are a swallowing hazard: keep them away from small children. The ball can
  leave the accelerator fast, so keep faces away from the exit when testing.

### 1. Install the software and test the sensors first

1. Install the Arduino IDE (2.x) from arduino.cc. No extra libraries are needed.
2. Download the four sketches from the GitHub repository (`source/upstream/files/`). Each one goes in a folder with the
   same name as the file, which the IDE offers to create when you open it.
3. Plug the Nano into the computer. Choose **Tools > Board > Arduino AVR Boards > Arduino Nano** and processor
   **ATmega328P**. If the upload fails, pick **ATmega328P (Old Bootloader)**; many clone boards need it. Boards with a
   CH340 USB chip may need the CH340 driver on older Windows and macOS versions.
4. Open `HallTest.ino` and upload it. It switches the LED pin (D9) on and prints the entry sensor (A0) to the Serial
   Monitor at 9600 baud. With a Hall sensor wired to the Nano (5V, GND, OUT to A0, see the wiring table), the reading
   should sit in the middle of the range (around 500) and change when you bring a magnet close. This proves the sensor
   and your wiring before anything is glued in.

### 2. Print the parts

Print one of each:

- `Bottom Housing with Hex Inserts.stl` (the hexagon feet sit on the base plates), `Middle Housing.stl`,
  `Top Housing.stl` and `Track.stl`.
- `Electromagnet 1 Spool.stl`, `Electromagnet 2 spool.stl`, `Electromagnet 1 Connector.stl` and
  `Electromagnet 2 connector.stl`.
- `Spooler.stl`: a threaded winding bit that goes in the drill chuck.
- Optional: one or more of the three long guard rails (4 hex, 5 hex and 6 hex long with 30 to 50 mm climb). The guard
  stops a fast ball from bouncing out after the accelerator.

`Support Blocker.stl` is a 30 mm cube for the slicer, not a part: load it as a support-blocker modifier over small areas
that do not need supports.

Print settings from the author: use a fine layer height (0.16 mm or less) because of the threads. Print the spools on
their own, without a brim, with the support overhang angle set to 80 degrees, an X/Y support distance over 1 mm, and X/Y
distance taking priority over Z, so supports do not stick to the threads.

### 3. Wind the two coils

Both coils are the same.

1. Weigh an empty spool on a kitchen scale and write the number down.
2. Lay one SS49E Hall sensor flat on the outside of the spool core, with its body near the middle of the winding area
   and its legs pointing towards the thick, threaded flange, and glue it down with super glue. Solder a thin 20 cm wire
   to each leg, lead the wires out past the thick flange, and wrap the sensor and joints in Kapton tape so the winding
   cannot rub through. The coil is wound over the top of it (the article's step 8, picture 4).
3. Screw the spool onto the threaded end of the printed spooler and clamp the spooler's 9 mm shaft in the drill chuck.
4. Tape the start of the magnet wire to the spool, leaving about 15 cm free. Run the drill slowly and guide the wire
   back and forth so the layers are even. Wind until about 58 g of wire is on the spool (roughly 32 m, around 390 turns)
   and the coil reaches the rim of the flanges.
5. Leave a 15 cm tail, cut the wire and fix the last turns with a drop of super glue or a strip of Kapton tape.
6. Scrape the enamel off the last 1 cm of both coil leads with a hobby knife until the copper is bright, and tin them.
7. Check each coil with a multimeter: about 2.7 Ohm between its two leads. Far less means shorted turns; an open circuit
   means a lead is not bare.

### 4. Build the perfboard and wire everything

Solder the two MOSFETs, two diodes and two 10 kOhm resistors to the perfboard as in the table. Use 20 AWG silicone wire
for every 12 V and ground run that carries coil current (jack, coil leads, MOSFET sources). The sensor, gate and LED wires
carry almost no current and can be jumper wires. The female jumper wires plug onto the Nano's header pins.

Pin reminders: RFP30N06LE with the text facing you, legs down: Gate, Drain, Source (left to right). L7808 the same way:
1 In, 2 GND, 3 Out. SS49E with the flat, printed face towards you: 1 = 5 V, 2 = GND, 3 = Out.

| From | To | Note |
|---|---|---|
| DC jack centre pin (+12 V) | +12 V rail on the perfboard | 20 AWG red |
| DC jack sleeve (GND) | GND rail on the perfboard | 20 AWG black |
| +12 V rail | One lead of coil 1 and one lead of coil 2 | 20 AWG to the coil leads |
| Coil 1, other lead | MOSFET 1 drain (middle leg) | Coil 1 is the one the ball enters first |
| Coil 2, other lead | MOSFET 2 drain (middle leg) | |
| Diode 1 | Across coil 1: stripe to +12 V, other end to MOSFET 1 drain | Flyback, never leave out |
| Diode 2 | Across coil 2: stripe to +12 V, other end to MOSFET 2 drain | Flyback, never leave out |
| MOSFET 1 and 2 source (right leg) | GND rail | 20 AWG black |
| MOSFET 1 gate (left leg) | Nano D3 | 10 kOhm from this gate to GND |
| MOSFET 2 gate (left leg) | Nano D6 | 10 kOhm from this gate to GND |
| L7808 pin 1 (In) | +12 V rail | |
| L7808 pin 2 (GND) | GND rail | |
| L7808 pin 3 (Out, 8 V) | Nano VIN | Powers the Nano from the adapter |
| GND rail | Nano GND | |
| Each Hall sensor pin 1 and pin 2 | Nano 5V and GND | All three sensors |
| Entry Hall sensor, pin 3 | Nano A0 | The sensor under the track entry |
| Coil 1 Hall sensor, pin 3 | Nano A1 | Ends the coil 1 pulse |
| Coil 2 Hall sensor, pin 3 | Nano A7 | Wired for later tuning; the sketch does not read it |
| Nano D9 | LED long leg (anode) | LED short leg to 220 Ohm, then to GND |

The pins come from the sketch (`#define Hall0Pin A0`, `Hall1Pin A1`, `Mag1Pin 3`, `Mag2Pin 6`, `LEDPin 9`) and the
author's complete circuit diagram. The schematic draws a 10 mH coil symbol: that is the wound coil itself, not an extra
part.

### 5. Assemble

1. Join `Electromagnet 1 Connector` to `Electromagnet 2 connector` with three M3 x 10 mm screws through the counterbored
   holes in connector 1. The screws cut their own thread in the 2.8 mm holes of connector 2: drive them in slowly.
2. Only now screw the two wound spools onto the threads of their connectors (spool 1 onto connector 1, spool 2 onto
   connector 2). Route the coil leads and sensor wires downwards.
3. Fit the coil block into the middle housing and screw it on from below with three M3 x 12 mm screws through the
   floor bosses (one into connector 1, two into connector 2).
4. Screw the top housing onto the middle housing with four M3 x 10 mm screws into the corner pillars.
5. Slide the track in through the coils from its narrow end. Snap its wide end onto the top housing at the entry side
   and fix it with super glue.
6. Entry sensor: stack four 3 x 1 mm magnets, glue the stack to the third Hall sensor with super glue and wrap it in
   Kapton tape. The magnets give the sensor a steady field that a passing steel ball changes. Glue the sensor under the
   track at the entry end.
7. Open the 10.5 mm side hole for the jack to about 12 mm with a step drill or a round file until the jack's thread
   passes, then fit the jack from outside and tighten its nut. Push the LED into the 5.4 mm hole next to it from inside
   and fix it with a drop of hot glue.
8. The 14 mm round opening in the other side wall is not described in the article. If you place the Nano with its USB
   socket facing it, you can re-upload the sketch later without opening the housing.
9. Fix the perfboard, the L7808 and the Nano inside the middle housing with hot glue. Insulate any bare joint with
   Kapton tape.
10. Screw the bottom housing on from below with four M3 x 10 mm screws.

### 6. Tune the coil sensor and upload the final sketch

The coil 1 threshold depends on your coil, your sensor and how it sits, so measure it once.

1. Unplug the 12 V adapter, connect the Nano by USB and upload `ElectroMagnetTestForLinearAccelerator.ino`. Open the
   Serial Monitor at 9600 baud.
2. Plug in the 12 V adapter. Every 20 seconds the sketch switches coil 1 on for 3.5 seconds and prints the coil 1 Hall
   sensor (A1) all the time. Note three readings: coil off, coil on with no ball, and coil on with a ball pulled into
   the middle of the coil (hold the ball near the entry and let the coil pull it in). The author saw 523, 544 and 560.
3. If the reading falls instead of rising when the coil switches on, unplug the adapter and swap that coil's two leads
   (the diode stays with its stripe on +12 V).
4. Unplug the adapter as soon as you have the numbers: the test keeps pulsing the coil and warms it up.
5. Open `Electromagnetic_Linear_AcceleratorCode-step11-calibrating.ino` (the author's improved version) and set
   `Hall1Threshold` between your "coil on, no ball" and "ball in the middle" readings, closer to the lower one (the
   author used 551 for 544 and 560, because the coil takes a moment to switch off). Upload it.

This version calibrates the entry sensor by itself: for 3 seconds after power-up the LED flashes quickly and the Nano
records the lowest reading with no ball on the track, then uses one step below that as the trigger. Keep balls off the
track while the LED flashes. The older `Electromagnetic_Linear_AcceleratorCode.ino` uses a fixed entry threshold of 365
instead.

### 7. First run

1. Put the accelerator on the base plates with a track feeding the entry and a long guard rail, rising if you like, after
   the exit.
2. Plug in the adapter, wait until the LED stops flashing, then roll a steel ball in. The LED lights while a coil is on.
3. If the ball comes out slowly or is pulled back, adjust `Hall1Threshold` (coil 1 switches off too early or too late)
   and the coil 2 pulse length, `delay(83)` in the sketch, in small steps.

### Troubleshooting

- **Nothing happens when the ball rolls in**: the entry sensor did not see it. Watch A0 with `HallTest.ino`; if the
  reading barely changes when a ball passes, move the magnet stack slightly or check that the sensor sits right under
  the track. Power-cycle with no ball on the track so the calibration is clean.
- **Coil 1 switches on but the ball stops in the middle**: coil 1 stays on too long. Lower `Hall1Threshold` a little.
  After 1.2 s the sketch switches everything off by itself (`maxOnTime`).
- **The coil fires with no ball**: the entry threshold is too tight; restart with the track empty, or raise the margin
  in the calibration line (`Hall0Threshold=Hall0Threshold-1`).
- **A MOSFET gets hot or stays on**: check its diode orientation and the 10 kOhm gate resistor, and that it is an
  RFP30N06LE (logic level).
- **The Nano resets when a coil fires**: thicken the ground wires from the jack to the MOSFET sources and keep the Nano
  ground on the same rail.
- **Upload fails**: pick the "Old Bootloader" processor option and make sure no other program uses the serial port.

## Bill of Material and build guide (PDF)

- **Bill of Material (web page):** [open in the browser](https://toolknox.github.io/hawkridge-electromagnetic-marble-accelerator/bill-of-material.html) - click straight through to each part.
- More Hawkridge builds: [browse every project with its parts list](https://toolknox.github.io/?utm_source=github&utm_medium=readme&utm_campaign=electromagnetic-marble-accelerator)
- [Bill of Material (PDF)](docs/Electromagnetic%20Marble%20Accelerator%20for%20GraviTrax-compatible%20Runs%20-%20Bill%20of%20Material.pdf) - every part to buy, with shop links.
- [Build Guide (PDF)](docs/Electromagnetic%20Marble%20Accelerator%20for%20GraviTrax-compatible%20Runs%20-%20Build%20Guide.pdf)

## Repository contents

- `print-files/` - the 13 print files (STL): three-part housing, track, two coil spools and their connectors, the drill spooler, the slicer support-blocker cube and three long guard rails, unchanged from the original.
- `source/upstream/` - the files attached to the original Instructable (`Instructable, published 2025-01-14`): the STL files and the four sketches in `files/` (the step 11 calibrating sketch, which has the same file name as the step 9 one, is saved as `Electromagnetic_Linear_AcceleratorCode-step11-calibrating.ino`), and the author's photos in `images/`. Unchanged.
- `docs/` - this build guide as Markdown and PDF, the Bill of Material PDF, the upstream file manifest with hashes, the Instructable record and its licence record.
- `images/` - cover image.

## Credits and license

Original design, files and photos: lincoln1clarke, Electromagnetic Marble Accelerator for Gravitrax - https://www.instructables.com/Electromagnetic-Marble-Accelerator-for-Gravitrax/ (Instructable `Instructable, published 2025-01-14`).

Creative Commons Attribution-NonCommercial-ShareAlike 4.0 International (CC BY-NC-SA 4.0) - see `LICENSE.md`. The original Instructable, its print files, sketches and photos were published by lincoln1clarke under CC BY-NC-SA 4.0 (Instructables licence record in `docs/upstream-license.txt`). This remix is shared under the same licence: credit the original author, non-commercial use only, and share changes under the same terms. GraviTrax is a trademark of Ravensburger; this is an independent fan build and Ravensburger is not involved with it.

Changes in this repository: a new build guide (sensor tests first, printing, winding the coils, the MOSFET board with a wiring table checked against the sketch and circuit diagram, assembly with the screw lengths read from the print files, threshold tuning, safety notes, troubleshooting) and a Bill of Material with current US-available parts: a 12 V plug-in adapter, a 5.5 x 2.5 mm threaded DC jack, M3 screws and 3 x 1 mm magnets. Print files and sketches unchanged.
