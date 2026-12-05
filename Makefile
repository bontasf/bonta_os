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

.PHONY: build install run clean get_dependencies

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
	-device intel-hda -device hda-duplex

clean:
	cd image_creator && $(MAKE) clean
	cd bootloader && $(MAKE) clean
	cd kernel && $(MAKE) clean
	rm -rf build

get_dependencies:
	git clone git@github.com:bontasf/image_creator.git
	git clone git@github.com:bontasf/bootloader.git
	git clone git@github.com:bontasf/kernel.git
