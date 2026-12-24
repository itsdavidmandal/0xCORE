# 0xCORE

A DIY arc-reactor-style LED mod for my laptop lid. It is powered over USB and driven by an ESP32-C3 and WS2812B LEDs.

![3D render of the LED ring on the laptop lid](render/stills/overview.jpg)

*This is a 3D render, not a photo.*

**Status:** the LEDs are soldered and working with the test sketch. Light effects are being added one at a time.

> **45 or 46 LEDs?** The wiring diagram, template, render and case were all drawn for 46 LEDs: 24 in the ring, 15 in the triangle and 7 in the core. My build has 45. One LED in the small core circle was not working, so I made that circle with 5 LEDs instead of 6:
>
> | Part | Drawings | My build |
> | --- | --- | --- |
> | Ring | 24 | 24 |
> | Triangle | 15 | 15 |
> | Core | 7 (6 in a circle, 1 in the middle) | 6 (5 in a circle, 1 in the middle) |
> | **Total** | **46** | **45** |
>
> The sketches in this repo are set for 46, to match the drawings. If your build has 45 like mine, change `CORE` to 6 at the top of the sketch.

## What's in this repo

| Folder | What it has |
| --- | --- |
| [`firmware/`](firmware) | Arduino code. Each sketch has its own folder. |
| [`hardware/wiring/`](hardware/wiring) | KiCad schematic, plus a PDF and a picture of it |
| [`hardware/template/`](hardware/template) | 5-page A4 PDF for drawing the layout on cardboard |
| [`hardware/case/`](hardware/case) | STL files for a 5 mm 3D-printed case (not printed or tested yet) |
| [`render/`](render) | Interactive 3D model and still pictures |

## Parts

- ESP32-C3 SuperMini
- 46 WS2812B LEDs, cut from a strip into single pieces (the template assumes 60 LEDs per metre, so each piece is 16.7 x 10 mm)
- 330 Ω resistor for the data line
- 1000 µF capacitor, as shown in the wiring diagram (it does not fit inside the 5 mm case)
- Thin wire in three colours for 5V, GND and data
- USB cable that fits the board's USB-C socket
- Cardboard and double-sided tape
- Soldering iron, solder and a multimeter

## Wiring

![Wiring diagram showing every LED](hardware/wiring/lid-led-schematic.png)

All the LEDs form one chain: ring, then triangle, then core.

| From | To |
| --- | --- |
| Board **5V** | 5V on the first LED |
| Board **G** | GND on the first LED |
| Board **10** (GPIO10) | 330 Ω resistor, then DIN on the first LED |
| Each LED's **5V, DO, GND** | The next LED's **5V, DIN, GND** |

Run an extra 5V and GND wire from the board to the first triangle LED and to the first core LED. This stops the LEDs at the end of the chain from going dim.

Before you plug it in, check with a multimeter that 5V and GND are not touching. Put insulating tape between the solder joints and the lid if the lid is metal. Never solder while it is plugged in.

### Power

46 LEDs at full white could draw about 2.8 A, and a USB 2 port gives 500 mA. The test sketch limits the LEDs to 400 mA with `FastLED.setMaxPowerInVoltsAndMilliamps(5, 400)`. Keep that line in every sketch. The note on the diagram says 600 mA, which is only for a USB 3 port.

## Cardboard template

Print [the template](hardware/template/lid-led-template-A4.pdf) at 100% ("actual size"), then check the 10 cm line with a ruler. If you have no printer, page 2 has the measurements for drawing it with a compass. The disc is 17.5 cm across.

## Uploading the code

1. Install the [Arduino IDE](https://www.arduino.cc/en/software).
2. In **Boards Manager**, install **esp32** by Espressif Systems.
3. In **Library Manager**, install **FastLED**.
4. Open [`firmware/led_test/led_test.ino`](firmware/led_test/led_test.ino).
5. Choose the board **ESP32C3 Dev Module** and its port. To see messages in the Serial Monitor, set **USB CDC On Boot** to **Enabled**.
6. Click **Upload**.

The test repeats three steps:

1. The first LED turns green and the last one red.
2. The ring turns blue, the triangle green and the core red.
3. A white dot walks through every LED.

## Effects

| Sketch | What it does | Status |
| --- | --- | --- |
| [`led_test`](firmware/led_test/led_test.ino) | Checks every LED | Working |
| [`heartbeat`](firmware/heartbeat/heartbeat.ino) | The core beats like a heart (lub-dub, pause), and each beat spreads out to the triangle and ring | Not tested on the lid yet |

Other effects such as pulse, wave, spin and constant light will follow. Each gets its own folder, for example `firmware/pulse/pulse.ino`, because the Arduino IDE joins all the `.ino` files in one folder into a single program.

## 3D-printed case

![The case, open and closed](hardware/case/lid-led-case-5mm-pictures.png)

The case has two parts, a [base](hardware/case/lid-led-1-base-5mm.stl) and a [cover](hardware/case/lid-led-2-cover-5mm.stl). It is 5 mm thick and about 175 x 197 mm. The STL units are millimetres.

**It has not been printed or tested.** The sizes of the LED pieces and the board are assumptions, so measure yours first. The board must have no pin headers, or it will not fit.

## 3D render

Download [`render/arc-ring-lid-mod.html`](render/arc-ring-lid-mod.html) and open it in a browser to turn the model around. GitHub only shows its code. Keep the `stills` folder beside it, because the page shows those pictures if WebGL is turned off. The render shows the original idea, so details such as the USB port differ from the real build.

## Problems I ran into

| Problem | Cause and fix |
| --- | --- |
| LEDs did not work through the breadboard | The breadboard was faulty. I wired straight to the board's pins. |
| The last 3 LEDs of the strip stayed dark | A sharp bend near LED 33 had broken the data line. Cut the strip where it needs to turn, and don't fold it. |
| The core stayed dark after soldering | I suspected a bad joint on the 5V pad of the first core LED. Check that pad, then DO to DIN, then GND. Both 5V pads on an LED are connected, so you can use the other one. |
| One LED in the core circle did not work | I left it out, so the circle has 5 LEDs instead of 6, and I set `CORE` to 6 in the code I upload to my board (5 in the circle plus 1 in the middle). |

## License

[MIT](LICENSE). The render includes [three.js](https://threejs.org), which has its [own MIT license](render/three.js-LICENSE.txt).
