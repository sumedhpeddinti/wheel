# Wi-Fi robot car hardware

One board that replaces the ESP32 board, L298N module and wiring, plus a printable chassis. The motor pins match the firmware (GPIO 18, 19, 21, 22).

![Chassis](images/chassis.png)
![Board](images/pcb-3d.png)
![Layer by layer](images/layer-by-layer.gif)

## Status

Design v1.0. **It has not been built yet.** KiCad's electrical and layout checks report 0 issues, the board matches the schematic, and the printed parts were checked in 3D against the board model. Order a small batch first, and check the first board's 3.3 V supply before connecting anything else.

## Files

| Path | What it is |
|---|---|
| `wheel-controller.kicad_pro` | KiCad 9 project (schematic and board) |
| `wheel-controller-schematic.pdf` | Schematic to read without KiCad |
| `fab/wheel-controller-gerbers.zip` | Upload this to the PCB manufacturer |
| `fab/wheel-controller-bom.csv` | Parts list |
| `fab/wheel-controller-positions.csv` | Part positions for machine assembly |
| `fab/wheel-controller.step` | 3D model of the board |
| `chassis/*.stl`, `*.step` | Printable parts, and editable versions |

## Ordering the board

2 layers, 1.6 mm, 1 oz copper. Smallest track and gap 0.15 mm, smallest drill 0.3 mm.

KiCad has no 3D model for a few parts (such as the USB-C socket). The simple shapes in `3dmodels/` stand in for them in the pictures and the STEP file. They show size and position only.

## Power

- **Battery: 7 to 12.6 V** (2 or 3 lithium cells in series). Never more than 12.6 V. Use protected cells.
- The input has a resettable fuse and reverse polarity protection.
- **SWITCH (J2) must have a switch or a wire link**, or the battery is not connected.
- USB-C powers only the ESP32, for programming. It does not drive the motors.
- Keep the **ENA and ENB jumpers fitted**, as the firmware expects.
- Fit a heatsink to the L298N if the motors draw more than about 1 A. Its metal tab is connected to GND.

## Connections

| Connector | Goes to |
|---|---|
| J1 | Battery + and - |
| J2 | On/off switch |
| J3, J4 | Motor A, Motor B |
| J5 | USB-C, programming |
| J6 | Spare: 3V3, GND, GPIO 25, 26, 32, 33 |

If a motor turns the wrong way, swap its two wires.

## Security

`wheel/f/src/main.cpp` contains a Wi-Fi name and password, and this repository is public. Change that password on the router or phone. Deleting it from the code is not enough, because it stays in the history.

## Printing and assembly

PLA or PETG, 0.2 mm layers, 4 walls, 25 % infill. Print one of each part, and **4** of `car-pcb-spacer-x4`. The files are already turned the right way up.

You need: 2 TT gear motors with 65 mm wheels, a 2 x 18650 holder (about 77 x 41 mm), a 20 mm strap, 2 zip ties, a 16 mm steel or glass ball, 4 countersunk M3 x 25 mm and 6 countersunk M3 x 12 mm screws, and 10 M3 nuts.

1. Put the 4 long screws through the plate **from below** first; the motors cover two of them later.
2. Bolt on the motor brackets and ball caster, then press the ball in.
3. Set the motors against the brackets and hold each with a zip tie through the groove. The bracket slots also take the motor's own screws.
4. Fit the spacers and board, strap the battery down, and connect the wires.

**Check your motors first.** The brackets are made for the common 18.8 x 22.5 mm yellow TT motor.
