# bonta_os

## Build

`make run` builds with LLVM (clang, lld). `make run COMPILER=gcc` builds with GCC instead; the
bootloader then needs the MinGW-w64 cross compiler (`gcc-mingw-w64-x86-64` on Ubuntu). Each
repository keeps its compiler and linker options in `toolchain/<compiler>.mk`.

## Specifications

`make get_documentation` downloads the specifications BontaOS is written against into `docs/` and
checks that each file is, byte for byte, the one the code was written against (SHA-256). They are not
part of the repository: their publishers keep the copyright.

| Specification | Source |
|---|---|
| ACPI 6.5 | [uefi.org](https://uefi.org/sites/default/files/resources/ACPI_Spec_6_5_Aug29.pdf) |
| UEFI 2.10 | [uefi.org](https://uefi.org/sites/default/files/resources/UEFI_Spec_2_10_Aug29.pdf) |
| AHCI 1.3.1 | [intel.com](https://www.intel.com/content/dam/www/public/us/en/documents/technical-specifications/serial-ata-ahci-spec-rev1-3-1.pdf) |
| Serial ATA 3.1 Gold | [sata-io.org](https://sata-io.org/system/files/specifications/SerialATA_Revision_3_1_Gold.pdf) |
| ATA/ATAPI-7, volume 1 (draft d1532v1r4b) | [users.utcluj.ro](https://users.utcluj.ro/~baruch/media/sie/labor/ATA-ATAPI/d1532v1r4b-ATA-ATAPI-7.pdf) |
| PCI Local Bus 3.0 | [lekensteyn.nl](https://lekensteyn.nl/files/docs/PCI_SPEV_V3_0.pdf) |
| FAT32 file system | [cs.fsu.edu](https://www.cs.fsu.edu/~cop4610t/assignments/project3/spec/fatspec.pdf) |

uefi.org refuses scripted downloads, so for its two files the target falls back to the Internet
Archive's copy of the same link.

## License

Copyright (C) 2024, 2026 Sebastiano-Florin Bonta

BontaOS is free software: you can redistribute it and/or modify it under the terms of the
GNU General Public License as published by the Free Software Foundation, either version 3
of the License, or (at your option) any later version. See [LICENSE](LICENSE) for the full
text.

`resources/bios64.bin` (OVMF firmware from the EDK II project) is a third-party file. It is not
covered by this license and keeps its own terms.
