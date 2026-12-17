# Meshtastic_femto
Experimental minimalistic meshtastic project for MCU's with limited resources.
No Arduino/PlatformIO frameworks needed, used MCU and LoRa transceivers manufacturers libraries only.
Primary targets are SoC's: STM32WLE5 and ASR6601, but can run on any 32-bit MCU with 128+ KB FLASH and 16+ KB RAM, e.g. STM32F103CB etc.
For filesystem, it is planned to use external SPI FLASH memory chip instead of internal FLASH. In addition to expanding memory for the file system, this will protect the internal flash from corruption in case of failures.

## Project Status
Work is close to starting point now.

Implemented, testing in progress:

- Basic radio related routines.
- Decoding/encoding of basic packet types (broadcast only).

Work in progress:

- Channels management.
- Decoding/encoding direct messages.
- Porting to ASR6601 platform (Ra-08, E78 etc).

Plan for the near future:

- Routing logic.
- Node database management.
- Messages database management.
- Filesystem in external SPI FLASH memory. 






