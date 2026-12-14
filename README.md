# Smart Plant Pot

A 3D printed plant pot that shows the moisture of the potting soil with a light ring: **blue** when everything is fine, **red** when the plant needs water. An Adafruit ESP32 Feather V2 measures the soil moisture three times a day, sends the values to Home Assistant via ESPHome and sleeps in between, so the pot runs on a battery.

**Read the full blog post, with the parts list, the build and the Home Assistant setup:**
https://vincentwill.com/blog/2026-12-14-smart-plant-pot/

## What's in this repository

```
firmware/
  esphome/plant-pot.yaml     ESPHome config for the pot
  esphome/secrets.yaml.example
docs/wiring.svg              wiring diagram
  tests/led-test/            Arduino sketch: turns both LED strips on
  tests/sensor-test/         Arduino sketch: prints the raw sensor voltage
models/
  stl/                       the 4 parts, ready to print (mm, print orientation)
  rhino/                     Rhino source file (Rhino 8 and Rhino 7 version, units: cm)
```

## Parts

1. **Bottom**: closes the electronics container from below
2. **Electronics container**: holds the Feather, the battery and the USB-C socket
3. **LED ring**: the LED strips are glued around it
4. **Plant pot**: the top part, with a slot for the moisture sensor

The parts are stacked in this order. The electronics container, the LED ring and the plant pot are screwed together with 4 screws 3.0x16mm, and the bottom is attached with 4 screws 2.5x10mm. The STL files are already oriented for printing, so the electronics container is upside down.

## Wiring

![Wiring diagram](docs/wiring.svg)

| Feather pin | Connected to |
|---|---|
| GPIO32 | Sensor VCC (only switched on while measuring) |
| GPIO34 (A2) | Sensor signal |
| GPIO33 | Blue LED strip + (through a 2.2kΩ resistor) |
| GPIO27 | Red LED strip + (through a 470Ω resistor) |
| GND | Sensor GND, LED strip − (both colors) |
| JST | Li-Ion battery |
| USB-C | USB-C panel mount in the case wall, so the battery can be charged without opening the case |

The battery voltage is measured through the Feather's built-in voltage divider on GPIO35, so it needs no extra wire. The LED strips are 5V USB strips: cut off the USB plug and controller, and solder the wires directly to the strip.

You can check the wiring before installing ESPHome with the two test sketches in `firmware/tests/` (Arduino IDE with the ESP32 board package).

## Firmware

1. Copy `firmware/esphome/secrets.yaml.example` to `secrets.yaml` and fill in your Wi-Fi and keys.
2. Adjust the timezone (`time:` → `timezone`) and, if you like, the wake-up times (`day_start`, `midday`, `night_start`, default 7:00, 13:00 and 22:00).
3. Build the firmware with ESPHome, flash it once via USB, add the device in Home Assistant and create these helpers:

| Helper | Meaning | Default |
|---|---|---|
| `input_number.plant_pot_voltage_dry` | sensor voltage at 0% moisture | 1.95V |
| `input_number.plant_pot_voltage_wet` | sensor voltage at 100% moisture | 1.65V |
| `input_number.plant_pot_red_threshold` | below this moisture (%) the LED turns red | 10 |
| `input_boolean.plant_pot_stay_awake` | keeps the pot awake, e.g. for over-the-air updates | off |

The blog post explains each step in more detail.
