# Wi-Fi robot car hardware

One board that replaces the ESP32 board, L298N module and wiring, plus a printable chassis. The motor pins match the firmware (GPIO 18, 19, 21, 22, and 23 for enable).

![Chassis](images/chassis.png)
![Board](images/pcb-3d.png)
![Layer by layer](images/layer-by-layer.gif)

## Status

Design v1.1. **It has not been built yet.** KiCad's electrical and layout checks report 0 issues and the board matches the schematic. Heat, electrical noise and radio range have not been measured. Order a small batch first, and follow "First power-up" below.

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

Notes for assembly:

- Do not swap the 3.3 V regulator (U3, `TLV1117LV33`) for an AMS1117. The AMS1117 is not specified for the ceramic output capacitor used here.
- The 10 uF tantalum capacitor next to U3 is polarized. Its resistance absorbs the voltage spike when USB is plugged in, so do not replace it with a ceramic one.
- The pad under the ESP32 has open 0.3 mm vias. Ask the assembler to check the solder paste for it.
- Check the parts list against stock before ordering. Pin headers and terminals have no fixed part number where any standard 2.54 mm part fits.

KiCad has no 3D model for a few parts (such as the USB-C socket). The simple shapes in `3dmodels/` stand in for them in the pictures and the STEP file. They show size and position only.

## Power

- **Battery: 7 to 12.6 V** (2 or 3 lithium cells in series). Never more than 12.6 V. Use protected cells.
- The input has a resettable fuse and reverse polarity protection.
- **SWITCH (J2) must have a switch or a wire link**, or the battery is not connected.
- USB-C powers only the ESP32, for programming. It does not drive the motors.
- **Always fit a heatsink to the L298N.** With 1 A in each motor it can give off up to 6.4 W. Its metal tab is connected to GND.
- **Check your motors' stall current.** The fuse protects the battery wiring, not the motors, and the L298N allows 2 A per motor at most.

## Motor safety

Both L298N enable pins share one line, which a resistor holds off. The motors can run only when the 5 V supply is above about 4.4 V **and** the ESP32 turns on GPIO 23. They stay off while the ESP32 starts, resets or is being programmed.

The firmware also stops the car if commands stop arriving for 0.6 seconds. **Version 1.1 boards need the current firmware**: older firmware never turns on GPIO 23, so the motors would not move.

When the battery is switched off, the motors are disabled as the 5 V supply falls, not before.

## First power-up

1. Before power, measure between 3V3 and GND with a multimeter. It must not be a short.
2. Leave the battery and motors off. Connect USB and check for 3.2 to 3.4 V on 3V3.
3. Flash the firmware, then unplug USB.
4. Connect a 9 V supply with a current limit of about 0.3 A to the battery terminals, still without motors. Check for 5 V on C12 and 3.3 V on 3V3.
5. Lift the wheels off the ground, connect the motors, and check that they stay still at power-on and at power-off.
6. Hold Forward on the web page and turn off the phone's Wi-Fi. The motors must stop within about a second.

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

The Wi-Fi name and password go in `wheel/f/include/secrets.h`, which git ignores. Never put them in `main.cpp`.

## Printing and assembly

PLA or PETG, 0.2 mm layers, 4 walls, 25 % infill. Print one of each part, and **4** of `car-pcb-spacer-x4`. The files are already turned the right way up.

You need: 2 TT gear motors with 65 mm wheels, a 2 x 18650 holder (about 77 x 41 mm), a 20 mm strap, 2 zip ties, a 16 mm steel or glass ball, 4 countersunk M3 x 25 mm and 6 countersunk M3 x 12 mm screws, and 10 M3 nuts.

1. Put the 4 long screws through the plate **from below** first; the motors cover two of them later.
2. Bolt on the motor brackets and ball caster, then press the ball in.
3. Set the motors against the brackets and hold each with a zip tie through the groove. The bracket slots also take the motor's own screws.
4. Fit the spacers and board, strap the battery down, and connect the wires.

**Check your motors first.** The brackets are made for the common 18.8 x 22.5 mm yellow TT motor.
