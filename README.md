# codal-steami-samples

Sample programs for the [STeaMi](https://www.steami.cc) board written in C++ with
[CODAL](https://github.com/lancaster-university/codal) (Component Oriented Device Abstraction
Layer), the runtime used by MakeCode.

The CODAL support of the board is being resumed (December 2026): the samples were written for
the first hardware revisions and are not yet all checked on the V1c. The maintained ways to
program the board are MicroPython and Arduino: see the [STeaMi wiki](https://wiki.steami.cc).

## Content

One folder per sample in [`samples/`](samples/). [`samples/main.cpp`](samples/main.cpp) starts
the sample selected at build time by a configuration flag (`BLINK_SAMPLE` by default; the list
is in `main.cpp`).

The board support comes from three libraries, pinned in `target-locked.json`:

- [codal-core](https://github.com/letssteam/codal-core): the CODAL runtime;
- [codal-stm32](https://github.com/letssteam/codal-stm32): the STM32 drivers;
- [codal-stm32-STEAM32_WB55RG](https://github.com/letssteam/codal-stm32-STEAM32_WB55RG): the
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
  "config": { "BUTTONS_SAMPLE": 1 }
}
JSON
docker run --rm --user "$(id -u):$(id -g)" -e HOME=/tmp -v "$PWD":/work -w /work \
    letssteam/makecode-toolchain:latest ./build.py -d
```

The build writes `STM32.hex` and `STM32.bin`. Copy one of them to the `STeaMi` USB volume to
flash the board.

## FUS operator

The sources of the FUS operator used to flash the wireless stack are maintained in
[DapLink-EasyFlash, `fus-operator/`](https://github.com/steamicc/DapLink-EasyFlash/tree/main/fus-operator).
The original files stay here in
[`samples/Peripherals/FUS_WS_Operator`](samples/Peripherals/FUS_WS_Operator).

## License

[GPL-3.0-or-later](LICENSE), with an [additional permission](LICENSE-EXCEPTION.md) to link with the
software of STMicroelectronics under SLA0044 (Bluetooth and USB).

The code published before this change was under the MIT license: its notice stays in [LICENSES/MIT.txt](LICENSES/MIT.txt).
