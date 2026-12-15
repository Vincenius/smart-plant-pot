# Smart Plant Pot

A 3D printed plant pot that shows the moisture of the potting soil with a light ring: **blue** when everything is fine, **red** when the plant needs water. An Adafruit ESP32 Feather V2 measures the soil moisture three times a day, sends the values to Home Assistant via ESPHome and sleeps in between, so the pot runs on a battery.

**Read the full blog post, with the parts list and the build:**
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

## Firmware & Home Assistant setup

The ESPHome config is in `firmware/esphome/plant-pot.yaml`.

1. **Add the secrets:** copy `firmware/esphome/secrets.yaml.example` to `secrets.yaml` and fill in `wifi_ssid`, `wifi_password`, `plant_pot_api_key` and `plant_pot_ota_password`. If you create a new device in the ESPHome Device Builder, it generates an API key for you.
2. **Adjust the config:** set the timezone (`time:` → `timezone`) and, if you like, the wake-up times (`day_start`, `midday`, `night_start`, default 7:00, 13:00 and 22:00).
3. **Flash the firmware:** build the firmware with ESPHome and flash the first version via USB, e.g. with [ESPHome Web](https://web.esphome.io). After that, updates can be installed over Wi-Fi (see below).
4. **Add the device:** as soon as the pot is connected to the Wi-Fi, Home Assistant discovers it. Go to *Settings → Devices & services*, click *Configure* on the new "Plant Pot" device and enter the API key.
5. **Create the helpers:** a few settings are read from Home Assistant every time the pot wakes up, so you can change them without flashing new firmware. Create them under *Settings → Devices & services → Helpers*. The entity ID comes from the name, so a number helper called "Plant Pot Voltage Dry" becomes `input_number.plant_pot_voltage_dry`.

| Helper | Meaning | Default |
|---|---|---|
| `input_number.plant_pot_voltage_dry` | sensor voltage at 0% moisture (sensor in the air) | 1.95V |
| `input_number.plant_pot_voltage_wet` | sensor voltage at 100% moisture (freshly watered soil) | 1.65V |
| `input_number.plant_pot_red_threshold` | below this moisture (%) the LED turns red | 10 |
| `input_boolean.plant_pot_stay_awake` | keeps the pot awake instead of going to sleep, e.g. for over-the-air updates | off |

6. **Calibrate the sensor:** the pot also reports the raw sensor voltage ("Sensor Voltage"). Note the value when the soil is dry and right after watering, and put both values into the voltage helpers.

After that, Home Assistant shows the soil moisture, the battery level, a "Needs Water" sensor and the current LED color. Because the pot sleeps most of the day, the values only change when it wakes up.

### Updates over Wi-Fi

Switch on the `plant_pot_stay_awake` helper, wait until the pot wakes up the next time and install the update from the ESPHome Device Builder. When you switch the helper off again, the pot goes back to sleep.

## License

- **Code** (`firmware/`, including the test sketches): [MIT](LICENSE)
- **3D models and wiring diagram** (`models/`, `docs/`): [CC BY 4.0](LICENSE-CC-BY-4.0). You can print, remix and share them, also commercially, as long as you credit Vincent Will and link to this repository.
