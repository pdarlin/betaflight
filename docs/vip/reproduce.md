# Reproduce the Tropic timing configuration

No physical hardware is flashed by this cleanup. The commands below document a
future supervised bench session and separate firmware preparation from captures.

## Pinned build inputs

Firmware `86d7cd376e9aa171618bbd77d42201c2257d52d7`, parent/reference
`f3fb13cb329b5dfdd539c46c1f978af75fd7b8c4`; board selector
`CONFIG=MR_VMU_TROPIC`, MCU `MIMXRT1064`; board configuration
`43f9df5ee4adf747603b4ade0daddeab2c4b100c` from
`https://github.com/PetervdPerk/bf-config.git`; Arm GNU 13.3.Rel1 / GCC 13.3.1.
The pinned header mentions rev D; the measured physical board was reported as
rev F. Verify physical sensor alignment and pin mappings before use.

```sh
git clone https://github.com/pdarlin/betaflight.git betaflight-vip
cd betaflight-vip
git checkout --detach 86d7cd376e9aa171618bbd77d42201c2257d52d7
git submodule update --init lib/modules/mcux-devices-rt lib/modules/tinyusb lib/modules/dronecan/libcanard lib/modules/mavlink src/config
git clone https://github.com/PetervdPerk/bf-config.git ../bf-config
git -C ../bf-config checkout --detach 43f9df5ee4adf747603b4ade0daddeab2c4b100c
# Install the pinned compiler via the project tool target.
make arm_sdk_install
export LC_ALL=C TZ=UTC SOURCE_DATE_EPOCH=1794527223
make -j8 CONFIG=MR_VMU_TROPIC CONFIG_DIR=../bf-config OPTIONS='ENABLE_GPIO_TIMING=1 GPIO_TIMING_CONTROL_PIN=GPIO_AD_B0_14 GPIO_TIMING_ACQUISITION_PIN=GPIO_AD_B0_15'
make -j8 CONFIG=MR_VMU_TROPIC CONFIG_DIR=../bf-config OPTIONS='ENABLE_GPIO_TIMING=1 GPIO_TIMING_CONTROL_PIN=GPIO_AD_B0_14 GPIO_TIMING_ACQUISITION_PIN=GPIO_AD_B0_15' binary
make EXTRA_FLAGS=-Werror checks
make -j8 EXTRA_FLAGS=-Werror test
```

Confirm the installer target and requested compiler version in the pinned
`mk/tools.mk`. Export `ARM_SDK_PREFIX` when using an existing installation.
Submodule pins: mcux-devices-rt `3664324bd1240a92e05a31301f6636a7a19f01d2`,
tinyusb `86ad6e56c1700e85f1c5678607a762cfe3aa2f47`, libcanard
`601ed35467e0ac38819df17cd7c918de19f62d58`, mavlink
`6b4243f0e54b42ddb1e65df7a3a5e8c99d15ec1f`, generic config
`fe7e7d196204d7be2653956d48a372af99234516`. The external `CONFIG_DIR` deliberately
selects the historical Tropic board without changing a firmware gitlink.

Preserve enabled and disabled build outputs separately. In a new checkout at
`f3fb13cb3`, omit marker options for the baseline. A second build of v2 with options
omitted checks that the feature defaults off. Avoid reusing objects after changing
`OPTIONS`; separate output directories are supported. If specifying `BIN_DIR`,
create it first. Keep the ELF, HEX, BIN, map, source pin, dirty diff, board header,
compiler version, flags and hashes together. Firmware embeds revision metadata;
the old uncommitted image reported `norevision`. A rebuild from a committed source
can differ in bytes even when flight logic is unchanged.

## Native and matched-control-rate hardware tests

First save `version`, `diff all`, `dump all`, `status`, `tasks`, `resource`,
`get pid_process_denom`, `get motor_pwm_protocol` and telemetry/filter settings.
Do not import simulator settings onto physical hardware.

| Test | Runtime setting | Expected nominal gyro / PID | Evidence status |
| --- | --- | --- | --- |
| Native timing | `pid_process_denom = 1` | 6400 / 6400 Hz | Continuous physical DShot results reported; normal valid-RC PID path not established. |
| Matched control rate | `pid_process_denom = 4` | 6400 / 1600 Hz | Planned hardware comparison; no verified divider-4 result found. |
| Matched acquisition rate | Separate changed-ODR variant, divider 1 | 1600 / 1600 Hz | Proposed, not implemented by this cleanup. |

For the future matched-control-rate session, with the saved baseline configuration:

```text
set pid_process_denom = 4
save
```

Reconnect and verify `get pid_process_denom`, `tasks`, `status`, and measured
CH1/DShot cadence. Runtime validation and telemetry settings can change the rate.
Keep gyro ODR unchanged for this first test. Restore the saved divider and full
configuration afterward; do not assume the saved baseline used divider 1.

## Probe boundaries and statistics

CH1: J7-5 / GPIO1_IO14, PID task entry through `mixTable()`, before motor output.
It excludes separate gyro sampling, filtering and attitude tasks. CH2: J7-4 /
GPIO1_IO15, accepted recurring ICM45686 gyro DMA request through completion
notification. It includes queue/ISR delay and a seven-byte gyro SPI burst, not
accelerometer acquisition. Both grounds use J7-6. DShot Motor 1 is J13-5 /
GPIO_EMC_06, with the documented J13-2 ground; confirm rev F harness orientation.

Both GPIOs must be free; ownership conflict disables the markers. Confirm the
actual `GYRO_EXTI_INT_DMA` path. A monitored failure latches CH2 HIGH until reboot;
reject the rest of that capture. Record mode/RC validity, arm state, logging,
tracing, telemetry, scope/probe settings and thresholds. Save raw waveforms and
settings. Measure complete positive widths and adjacent rising periods with
independent counts, sample SD and quantiles where possible. The original
[marker guide](https://github.com/pdarlin/betaflight/blob/86d7cd376e9aa171618bbd77d42201c2257d52d7/docs/development/tropic-gpio-timing.md)
defines pairing, queueing, fault handling and interrupt serialization precisely.

DShot600 means 600 kbit/s, 1.667 us/bit and nominal 26.667 us/16-bit frame.
Packet update cadence is a separate quantity. GPIO widths are elapsed intervals,
not exclusive CPU time, pure PID time, or end-to-end IMU-to-motor latency. Do not
sum marker widths or assign the next packet to a sample without causal identity.
The available final comparison ran at different control rates and lacks raw
captures locally; it does not rank controller architectures at a matched rate.

## Flashing and restoring (future bench session)

Save full current firmware/readback and bootloader layout plus configuration
before switching stacks. Verify the image hash and board, remove propellers and
disconnect motor power for initial checks. Use the HEX's embedded addresses.
Betaflight's RT1064 raw image starts at `0x70000000` and can replace a CogniPilot
bootloader. Do not apply an MCUboot application-only flash command to this image.

A prepared J-Link Commander script can contain:

```text
r
h
loadfile /path/to/verified/betaflight.hex
r
h
exit
```

Run it only after selecting the actual supported RT1064 internal-QSPI device:

```sh
JLinkExe -device VERIFIED_RT1064_DEVICE -if SWD -speed 1000 -autoconnect 1 -CommanderScript flash-halted.jlink
```

Require programming/verification success and retain the log/readback hash. Restore
using the original verified full-image/bootloader procedure and saved settings.
The earlier November package's `FLASHING.md` describes its own GCC 15.2.1 image;
it is preserved locally and is not proof that this different image was flashed.
The full-NOR recovery images referenced in the handoff were not recovered here.
Until verified backups are available, cross-stack restoration remains incomplete.
