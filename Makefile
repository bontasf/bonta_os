# Copyright (C) 2024, 2026 Sebastiano-Florin Bonta
#
# This file is part of BontaOS.
#
# BontaOS is free software: you can redistribute it and/or modify
# it under the terms of the GNU General Public License as published by
# the Free Software Foundation, either version 3 of the License, or
# (at your option) any later version.
#
# BontaOS is distributed in the hope that it will be useful,
# but WITHOUT ANY WARRANTY; without even the implied warranty of
# MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
# GNU General Public License for more details.
#
# You should have received a copy of the GNU General Public License
# along with BontaOS.  If not, see <https://www.gnu.org/licenses/>.

.PHONY: build install run clean get_dependencies get_documentation

IMAGE_CREATOR = image_creator/build/image_creator
BOOTLOADER_IMAGE = bootloader/build/BOOTX64.EFI
KERNEL_IMAGE = kernel/build/Kernel.bin

$(IMAGE_CREATOR):
	cd image_creator && $(MAKE) build

$(BOOTLOADER_IMAGE):
	cd bootloader && $(MAKE) build

$(KERNEL_IMAGE):
	cd kernel && $(MAKE) build

build: $(IMAGE_CREATOR) $(BOOTLOADER_IMAGE) $(KERNEL_IMAGE)

install: build
	rm -rf build
	mkdir build
	cp $(IMAGE_CREATOR) build/image_creator
	mkdir build/input_folder
	mkdir build/input_folder/EFI
	mkdir build/input_folder/EFI/BOOT
	cp $(BOOTLOADER_IMAGE) build/input_folder/EFI/BOOT/BOOTX64.EFI
	mkdir build/input_folder/BONTAOS
	cp $(KERNEL_IMAGE) build/input_folder/BONTAOS/KERNEL.BIN
	cd build && ./image_creator input_folder BontaOS.hdd

run: install
	qemu-system-x86_64 \
	-smp 4 \
	-cpu host \
	-drive format=raw,file=build/BontaOS.hdd \
	-bios resources/bios64.bin \
	-m 32G \
	-vga std \
	-name BontaOS \
	-machine type=q35,accel=kvm \
	-usb \
	-serial none \
	-serial none \
	-serial none \
	-serial file:Kernel.log \
	-device usb-mouse \
	-rtc base=localtime \
	-nic user,model=virtio-net-pci \
	-audiodev none,id=audio \
	-device intel-hda -device hda-duplex,audiodev=audio

clean:
	cd image_creator && $(MAKE) clean
	cd bootloader && $(MAKE) clean
	cd kernel && $(MAKE) clean
	rm -rf build

get_dependencies:
	git clone git@github.com:bontasf/image_creator.git
	git clone git@github.com:bontasf/bootloader.git
	git clone git@github.com:bontasf/kernel.git

# The specifications BontaOS is written against. Their publishers keep the copyright, so they are not
# part of the repository: this target downloads them into docs/ from where they were found and checks
# that each one is, byte for byte, the file the code was written against. uefi.org refuses scripted
# downloads, so the Internet Archive's copy of the same link is the fallback for its two files.
DOCUMENTATION = \
	docs/ACPI_Spec_6_5_Aug29.pdf \
	docs/UEFI_Spec_2_10_Aug29.pdf \
	docs/serial-ata-ahci-spec-rev1-3-1.pdf \
	docs/SerialATA_Revision_3_1_Gold.pdf \
	docs/ATA-ATAPI-7-1.pdf \
	docs/PCI_SPEV_V3_0.pdf \
	docs/fatspec.pdf

UEFI_FORUM = https://uefi.org/sites/default/files/resources
ARCHIVE    = https://web.archive.org/web

# $(call download,File,Sha256,Url[,FallbackUrl])
define download
	@mkdir -p $(dir $(1))
	@echo "Downloading $(notdir $(1))"
	@curl --fail --silent --show-error --location --output $(1).part $(3) \
		|| { [ -n "$(4)" ] && echo "  refused; using the Internet Archive copy instead" \
		     && curl --fail --silent --show-error --location --output $(1).part $(4); }
	@echo "$(2)  $(1).part" | sha256sum --check --quiet
	@mv $(1).part $(1)
endef

get_documentation: $(DOCUMENTATION)

docs/ACPI_Spec_6_5_Aug29.pdf:
	$(call download,$@,9cbe9f1767a29eb42289fd915286c80a9d3793bccb938bd50dfbc590645f3fcc,$(UEFI_FORUM)/ACPI_Spec_6_5_Aug29.pdf,$(ARCHIVE)/20241231013228id_/$(UEFI_FORUM)/ACPI_Spec_6_5_Aug29.pdf)

docs/UEFI_Spec_2_10_Aug29.pdf:
	$(call download,$@,ad9fb298458bb89583dbbd4c876d3302abb8840cfab1b55ca4bc06738831fa75,$(UEFI_FORUM)/UEFI_Spec_2_10_Aug29.pdf,$(ARCHIVE)/20250104232714id_/$(UEFI_FORUM)/UEFI_Spec_2_10_Aug29.pdf)

docs/serial-ata-ahci-spec-rev1-3-1.pdf:
	$(call download,$@,3bbd4b7fc7dbef60948f3e56575d860ffc02a4d3571a20cd757aa2b22fa8e56a,https://www.intel.com/content/dam/www/public/us/en/documents/technical-specifications/serial-ata-ahci-spec-rev1-3-1.pdf)

docs/SerialATA_Revision_3_1_Gold.pdf:
	$(call download,$@,2a54a58a6d4071f6817895c79faca7254325546e724d2e879159d7ffc333e8bf,https://sata-io.org/system/files/specifications/SerialATA_Revision_3_1_Gold.pdf)

docs/ATA-ATAPI-7-1.pdf:
	$(call download,$@,b58dfcfb2c59a741a6a435f0746f657312c1fa6a926ce27e3be3a4479a2bb04e,https://users.utcluj.ro/~baruch/media/sie/labor/ATA-ATAPI/d1532v1r4b-ATA-ATAPI-7.pdf)

docs/PCI_SPEV_V3_0.pdf:
	$(call download,$@,74d05cd79ae9cb1c38e89669c5f5735e521d7e209f03eef11168a5c2f6771019,https://lekensteyn.nl/files/docs/PCI_SPEV_V3_0.pdf)

docs/fatspec.pdf:
	$(call download,$@,3c139dad245420ed25b088f7c2f5c4ac1e7c558d224673f4ff43a76d2b799670,https://www.cs.fsu.edu/~cop4610t/assignments/project3/spec/fatspec.pdf)
