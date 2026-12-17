# Meshtastic_femto
Experimental minimalistic meshtastic node project for MCU's with limited resources.
No Arduino/PlatformIO frameworks needed, only libraries from manufacturers are used.
Primary targets are SoC's: STM32WLE5 and ASR6601, but can run on any 32-bit MCU with 128+ KB FLASH and 16+ KB RAM, e.g. STM32F103CB etc.
For filesystem, it is planned to use external SPI FLASH memory chip instead of internal FLASH. In addition to expanding memory for the file system, this will protect the internal flash from corruption in case of failures.

## Project Status
Work is close to starting point now.

Implemented, testing in progress:

- Basic radio related routines.
- Decoding/encoding of basic packet types (broadcast only).

Used about 30 KB of FLASH and 6 KB of RAM.

Work in progress:

- Channels management.
- Direct messages decoding/encoding.
- Porting to ASR6601 platform (Ra-08, E78 etc).
- Porting to AT32F413 platform with SX127x, LR11xx, LR20xx RF transceivers (as an example).

Plan for the near future:

- Routing logic.
- Node database management.
- Messages database management.
- Filesystem in external SPI FLASH memory. 
- Host communication protocol.






