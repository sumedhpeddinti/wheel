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
