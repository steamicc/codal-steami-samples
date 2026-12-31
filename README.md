# codal-steami-samples

Sample programs for the [STeaMi](https://www.steami.cc) board written in C++ with
[CODAL](https://github.com/lancaster-university/codal) (Component Oriented Device Abstraction
Layer), the runtime used by MakeCode.

The CODAL support of the board is being resumed (December 2026): the samples were written for
the first hardware revisions and are not yet all checked on the V1c. The maintained ways to
program the board are MicroPython and Arduino: see the [STeaMi wiki](https://wiki.steami.cc).

## Content

One folder per sample in [`samples/`](samples/): `<topic>/<name>/<name>.cpp`, with the names of
[arduino-steami-sample](https://github.com/steamicc/arduino-steami-sample). [`samples/main.cpp`](samples/main.cpp) starts
the sample selected at build time by a configuration flag (`CLIGNOTER_LED_SAMPLE` by default; the list
is in `main.cpp`). A flag is the name of the sample, after its topic when the name alone says too little
(`BATTERIE_NIVEAU_SAMPLE`). The build stops on a flag that is not in the list.

[`samples/common/`](samples/common/) holds what several samples share: text, and programs of the two demos. The part that
does not need the board is tested on the computer by [`tests/test_common.cpp`](tests/test_common.cpp).

The samples move, one after the other, to `Steami`, the object of
[arduino-steami-lib](https://github.com/steamicc/arduino-steami-lib/blob/main/codal/README.md) that knows the board: the same
program runs on a V1a, a V1b and a V1c, each with its own sensors. Start from
[`meteo`](samples/environnement/meteo/meteo.cpp). When a sample needs one chip in particular, `Steami` gives its driver:
see [`driver-bme280`](samples/environnement/driver-bme280/driver-bme280.cpp). What remains to move is in
https://github.com/steamicc/codal-steami-samples/issues/18.

The board support comes from five libraries, listed in `target.json`:

- [arduino-steami-lib](https://github.com/steamicc/arduino-steami-lib): the drivers and the `Steami` object, shared with
  Arduino, at the tag of a release;
- [codal-core](https://github.com/letssteam/codal-core): the CODAL runtime;
- [codal-stm32](https://github.com/letssteam/codal-stm32): the STM32 drivers;
- [codal-jacdac](https://github.com/letssteam/codal-jacdac): Jacdac, with the physical layer of
  the micro:bit;
- [codal-stm32-STEAM32_WB55RG](https://github.com/steamicc/codal-stm32-STEAM32_WB55RG): the
  model of the board.

## Build a sample

Docker is the only tool needed: the image `letssteam/makecode-toolchain` holds the compiler.

```sh
git clone https://github.com/letssteam/codal
cd codal
cat > codal.json <<'JSON'
{
  "target": {
    "name": "codal-steami-samples",
    "url": "https://github.com/steamicc/codal-steami-samples",
    "branch": "main",
    "type": "git",
    "dev": true
  },
  "config": { "LEDS_BOUTONS_SAMPLE": 1 }
}
JSON
docker run --rm --user "$(id -u):$(id -g)" -e HOME=/tmp -v "$PWD":/work -w /work \
    letssteam/makecode-toolchain:latest ./build.py -d
```

The build writes `STM32.hex` and `STM32.bin`. Copy one of them to the `STeaMi` USB volume to
flash the board.

With `"dev": true`, the build takes the latest libraries, from `target.json`. Without it, it takes the exact versions
of `target-locked.json`, which work together.

To renew these versions, once they are tried on a board: run `python3 scripts/snapshot.py v0.2.0` in a branch, with the
next version, and open a pull request. Once it is merged, put the tag `v0.2.0` on the merged commit.

## Jacdac

`JACDAC_MODULES_SAMPLE` ([`samples/communication/jacdac-modules`](samples/communication/jacdac-modules)) makes the board
join the Jacdac bus as a client, as a micro:bit does. Every second it prints on the serial port
(115200 baud) the modules plugged into the Jacdac connector, their services and the reading of
the sensors; a button module prints a line when it is pressed and released.

## FUS operator

The sources of the FUS operator used to flash the wireless stack are maintained in
[DapLink-EasyFlash, `fus-operator/`](https://github.com/steamicc/DapLink-EasyFlash/tree/main/fus-operator).
The original files stay here in
[`samples/Peripherals/FUS_WS_Operator`](samples/Peripherals/FUS_WS_Operator).

## Contributing

[CONTRIBUTING.md](CONTRIBUTING.md) gives the workflow, the format of the commits and the checks.

## License

[GPL-3.0-or-later](LICENSE), with an [additional permission](LICENSE-EXCEPTION.md) to link with the
software of STMicroelectronics under SLA0044 (Bluetooth and USB).

The code published before this change was under the MIT license: its notice stays in [LICENSES/MIT.txt](LICENSES/MIT.txt).
