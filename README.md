# awesome-waveshare-industrial

EspHub projects and firmware examples for the **Waveshare ESP32-S3 Industrial** series.

## Supported Boards

| Board ID | Model | SoC | Flash | PSRAM |
|---|---|---|---|---|
| `waveshare/esp32-s3-eth` | Waveshare ESP32-S3-ETH | `esp32s3` | 16 MB (Quad) | Octal |
| `waveshare/esp32-s3-eth-8di-8ro` | Waveshare ESP32-S3-ETH-8DI-8RO | `esp32s3` | 16 MB (Quad) | Octal |
| `waveshare/esp32-s3-eth-8di-8ro-c` | Waveshare ESP32-S3-ETH-8DI-8RO-C | `esp32s3` | 16 MB (Quad) | Octal |
| `waveshare/esp32-s3-poe-eth` | Waveshare ESP32-S3-POE-ETH | `esp32s3` | 16 MB (Quad) | Octal |
| `waveshare/esp32-s3-poe-eth-8di-8do` | Waveshare ESP32-S3-POE-ETH-8DI-8DO | `esp32s3` | 16 MB (Quad) | Octal |
| `waveshare/esp32-s3-relay-1ch` | Waveshare ESP32-S3-Relay-1CH | `esp32s3` | 16 MB (Quad) | Octal |
| `waveshare/esp32-s3-relay-6ch` | Waveshare ESP32-S3-Relay-6CH | `esp32s3` | 16 MB (Quad) | — |
| `waveshare/esp32-s3-can-2ch` | Waveshare ESP32-S3-CAN-2CH | `esp32s3` | 16 MB (Quad) | Octal |
| `waveshare/esp32-s3-rs485-can` | Waveshare ESP32-S3-RS485-CAN | `esp32s3` | 16 MB (Quad) | Octal |
| `waveshare/esp32-s3-rs485-wled` | Waveshare ESP32-S3-RS485-WLED | `esp32s3` | 16 MB (Quad) | Octal |

## Projects

| Slug | Name | Boards | EspHub Project ID |
|---|---|---|---|
| `can-2ch-chip-info` | ESP32-S3-CAN-2CH Chip Info | `waveshare/esp32-s3-can-2ch` | `c104c6d3-d9d4-47e6-96b3-5b76ceac2946` |
| `can-2ch-web-console` | ESP32-S3-CAN-2CH Web Console | `waveshare/esp32-s3-can-2ch` | `d5357538-187b-43e3-9038-63b21dba304b` |
| `eth-rgb-blink` | ESP32-S3-ETH RGB Blink | `waveshare/esp32-s3-eth`, `waveshare/esp32-s3-poe-eth` | `3462bb0a-0094-46ba-8fca-0c407a287feb` |
| `relay-1ch-chip-info` | ESP32-S3-Relay-1CH Chip Info | `waveshare/esp32-s3-relay-1ch` | `060608b6-942d-4d77-ae81-f385292e67f3` |
| `rgb-blink` | ESP32-S3 Industrial RGB Blink | `waveshare/esp32-s3-eth-8di-8ro`, `waveshare/esp32-s3-eth-8di-8ro-c`, `waveshare/esp32-s3-poe-eth-8di-8do`, `waveshare/esp32-s3-relay-6ch` | `6767f4cb-46cd-4b2e-8e65-4227899f9c75` |
| `rs485-can-chip-info` | ESP32-S3-RS485-CAN Chip Info | `waveshare/esp32-s3-rs485-can` | `ef1358c3-9932-4012-a961-673eaf26d3b7` |
| `eth-web-cam` | ESP32-S3 Ethernet Camera | `waveshare/esp32-s3-eth`, `waveshare/esp32-s3-poe-eth` | `0850fd4f-7c4b-45a9-a80b-ddcfb9d1d53b` |
| `rs485-wled-web-control` | ESP32-S3-RS485-WLED Web Control | `waveshare/esp32-s3-rs485-wled` | `dc06591f-d1d6-4b31-9ef7-91f0c1bdf4da` |
| `io-controller` | Waveshare ESP32-S3 Industrial I/O Controller | `waveshare/esp32-s3-poe-eth-8di-8do`, `waveshare/esp32-s3-eth-8di-8ro` | `9160e0c7-e4d6-4e5a-bb3e-99d0ef57539a` |

The CAN-2CH and RS485-WLED projects retain their Waveshare hotspots and web consoles at `http://192.168.4.1`. With saved EspHub Wi-Fi credentials, the firmware also joins a Wi-Fi network for remote management. Use the EspHub device controls to enter the bootloader once the agent connects.

The community I/O Controller targets the 8DI/8DO and 8DI/8RO boards. The [8DI/8RO-C pin map](https://www.waveshare.com/wiki/ESP32-S3-ETH-8DI-8RO-C) routes CAN to GPIO17/18, which the upstream firmware uses for RS-485. That variant needs a separate bus configuration and hardware validation.

## Local Validation & Build

```bash
npm run validate
npm test
python3 scripts/build.py --all --out dist
```

## Return to EspHub Bootloader

For an in-app **Return to EspHub Bootloader** action, include `eh_agent.h` and call `eh_enter_bootloader()` after `eh_agent_start()` succeeds. The device restarts on success. If the call returns an error, report it in the application.
