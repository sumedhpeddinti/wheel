# wheel

A two-motor robot car driven from a phone or browser over Wi-Fi, built with an ESP32 and an L298N motor driver. The firmware is in [`wheel/f`](wheel/f). Before building, copy `wheel/f/include/secrets.example.h` to `secrets.h` in the same folder and enter your Wi-Fi name and password.

## PCB

![Finished board](PCB/images/pcb-3d.png)

100 x 80 mm, 2 layers. ESP32 and L298N motor driver on one board, with battery input protection, a 5 V supply and USB-C for programming.

**Layer by layer** ([video](PCB/images/layer-by-layer.mp4))

![Layer by layer, from outline to finished board](PCB/images/layer-by-layer.gif)

| Top | Bottom |
|---|---|
| ![Top](PCB/images/pcb-top.png) | ![Bottom](PCB/images/pcb-bottom.png) |

[Build guide](PCB/README.md) · [Schematic](PCB/wheel-controller-schematic.pdf) · [Gerbers](PCB/fab/wheel-controller-gerbers.zip) · [Parts list](PCB/fab/wheel-controller-bom.csv) · [printable car chassis](PCB/chassis)

These are computer renders. The board has not been built yet.

## Driving

Open the car's IP address (shown on the serial monitor) in a browser. **Hold** a button, or W, A, S or D, to drive, and let go to stop. The car also stops by itself if commands stop arriving for 0.6 seconds, for example when the phone locks or loses Wi-Fi.

**With a ready-made L298N module:** remove both EN jumpers, connect ENA and ENB to GPIO 23, and add a 10k resistor from GPIO 23 to GND. If you leave the jumpers on, the car still drives, but the motors are not held off while the ESP32 starts.
