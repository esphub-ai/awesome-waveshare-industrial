# awesome-waveshare-industrial

EspHub projects and firmware examples for the **Waveshare ESP32-S3 Industrial** series.

## On EspHub

[EspHub](https://esphub.ai) gives coding agents such as Claude Code, Codex, and Cursor MCP tools to build, wirelessly OTA-flash, roll back, and remotely access ESP32 boards. The projects in this repository are published to the EspHub catalog and can be installed over the air.

- **Board pages:** [Waveshare ESP32-S3-ETH](https://esphub.ai/boards/waveshare/esp32-s3-eth) · [Waveshare ESP32-S3-ETH-8DI-8RO](https://esphub.ai/boards/waveshare/esp32-s3-eth-8di-8ro) · [Waveshare ESP32-S3-ETH-8DI-8RO-C](https://esphub.ai/boards/waveshare/esp32-s3-eth-8di-8ro-c) · [Waveshare ESP32-S3-POE-ETH](https://esphub.ai/boards/waveshare/esp32-s3-poe-eth) · [Waveshare ESP32-S3-POE-ETH-8DI-8DO](https://esphub.ai/boards/waveshare/esp32-s3-poe-eth-8di-8do) · [Waveshare ESP32-S3-Relay-1CH](https://esphub.ai/boards/waveshare/esp32-s3-relay-1ch) · [Waveshare ESP32-S3-Relay-6CH](https://esphub.ai/boards/waveshare/esp32-s3-relay-6ch) · [Waveshare ESP32-S3-CAN-2CH](https://esphub.ai/boards/waveshare/esp32-s3-can-2ch) · [Waveshare ESP32-S3-RS485-CAN](https://esphub.ai/boards/waveshare/esp32-s3-rs485-can) · [Waveshare ESP32-S3-RS485-WLED](https://esphub.ai/boards/waveshare/esp32-s3-rs485-wled)
- **Project pages:** [ESP32-S3-CAN-2CH Web Console](https://esphub.ai/projects/esp32-s3-can-2ch-web-console) · [ESP32-S3 Ethernet Camera](https://esphub.ai/projects/esp32-s3-ethernet-camera) · [ESP32-S3-RS485-WLED Web Control](https://esphub.ai/projects/esp32-s3-rs485-wled-web-control) · [Waveshare ESP32-S3 Industrial I/O Controller](https://esphub.ai/projects/waveshare-esp32-s3-industrial-i-o-controller)
- **Browse:** [All Waveshare boards](https://esphub.ai/boards/waveshare) · [All ESP32 boards](https://esphub.ai/boards) · [All projects](https://esphub.ai/projects)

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
| `can-2ch-web-console` | ESP32-S3-CAN-2CH Web Console | `waveshare/esp32-s3-can-2ch` | `d5357538-187b-43e3-9038-63b21dba304b` |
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
