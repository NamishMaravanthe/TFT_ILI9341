# ILI9341 TFT Experiments

A collection of ESP32/Arduino sketches for testing an ILI9341 SPI TFT, drawing graphics, generating random colour patterns and displaying RGB565 bitmap data.

## Included experiments

- `graphicstest/` — Adafruit ILI9341 graphics test sketch.
- `random_grgh/` — random image/colour generation experiment.
- `image-display-aug11/` and `image-display-aug19/` — image rendering sketches with their matching `im.h` pixel arrays.
- `logo-from-Projects/` and `logo-from-OneDrive/` — two separately preserved copies of the logo-rendering sketch from the two uploaded archives.

The two logo sketches are kept separately because their source copies are not byte-identical. Large pixel arrays are embedded in the `.ino` or `.h` files.

## Hardware and libraries

The image-rendering sketches define:
- TFT CS: GPIO 15
- TFT DC: GPIO 2
- TFT reset: GPIO 4

The sketches include `SPI`, `Adafruit_GFX` and `Adafruit_ILI9341`. Install the Adafruit GFX and ILI9341 libraries through Arduino Library Manager.

## Upload

Open the sketch inside the corresponding subfolder. Keep each image sketch beside its matching `im.h`; do not mix the headers between versions. Select the correct board and confirm your display's wiring before uploading.

## Notes

- Display rotation and image format are defined in each sketch and may need adjustment for a different panel.
- The `graphicstest` example retains its upstream Adafruit example comments and attribution.
