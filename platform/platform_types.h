/*
 * Copyright (C) 2024, 2026 Sebastiano-Florin Bonta
 *
 * This file is part of BontaOS.
 *
 * BontaOS is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * BontaOS is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with BontaOS.  If not, see <https://www.gnu.org/licenses/>.
 */

#ifndef _PLATFORM_TYPES_H_
#define _PLATFORM_TYPES_H_

#define API __attribute__((ms_abi))
#define NAKED __attribute__((naked))
#define PACKED __attribute__((packed))
#define PACKED_64 __attribute__((aligned(8)))
#define PACKED_128 __attribute__((aligned(16)))

#define ASM __asm__ volatile
#define INTERRUPT __attribute__((interrupt))
#define NORETURN __attribute__((noreturn))
#define REALIGN_STACK __attribute__((force_align_arg_pointer))

#define IN
#define OUT
#define OPTIONAL
#define CONST const

typedef char INT8;
typedef short INT16;
typedef int INT32;
typedef long long int INT64;

typedef unsigned char UINT8;
typedef unsigned short UINT16;
typedef unsigned int UINT32;
typedef unsigned long long int UINT64;

typedef INT64 INTN;
typedef UINT64 UINTN;

typedef UINT8 CHAR8;
typedef UINT16 CHAR16;

typedef UINT8 BOOLEAN;
#define TRUE 1
#define FALSE 0

typedef void VOID;
#define NULL_PTR (VOID *)0

typedef UINT64 STATUS;

typedef UINT64 PHYSICAL_ADDRESS;
typedef UINT64 VIRTUAL_ADDRESS;

#define E_OK 0x00000000
#define E_NOT_OK 0x00000001
#define E_OUT_OF_MEMORY 0x01000001
#define E_INVALID_PARAMETER 0x03000001
#define E_NOT_FOUND 0x03000002
#define E_NOT_SUPPORTED 0x04000001

typedef struct _STRING
{
    CHAR16 *Buffer;
    UINT64 Length;
    UINT64 Capacity;
} STRING;

typedef struct _APPLICATION_VIEW_INFO
{
    UINT64 PositionX;
    UINT64 PositionY;
    UINT64 Width;
    UINT64 Height;
    UINT32 *FrameBuffer;
} APPLICATION_VIEW_INFO;

typedef STATUS(API *NOTIFY_CALLBACK)(VOID);

typedef struct _INTERRUPT_FRAME
{
    UINT64 Rip;
    UINT64 Cs;
    UINT64 RFlags;
    UINT64 RSP;
    UINT64 SS;
} PACKED INTERRUPT_FRAME;

typedef VOID* HANDLE;

typedef struct _DIRECTORY_CONTENT
{
    CHAR16 DirectoryEntryName[32];
    BOOLEAN IsDirectory;
} DIRECTORY_CONTENT;

typedef enum _MEMORY_TYPE
{
    MemoryUsable,
    MemoryReserved,
    MemoryACPI,
    MemoryMMIO,
    MemoryFramebuffer,
    MemoryKernelImage,
    MemoryBootloader,
} MEMORY_TYPE;

typedef struct _MEMORY_REGION_DESCRIPTOR
{
    PHYSICAL_ADDRESS PhysicalStart;
    UINT64 PageCount;
    MEMORY_TYPE Type;
    UINT64 Attribute;
} MEMORY_REGION_DESCRIPTOR;

typedef struct _SYSTEM_MEMORY
{
    MEMORY_REGION_DESCRIPTOR *MemoryDescriptors;
    UINT64 NumberOfMemoryDescriptors;
} SYSTEM_MEMORY;

typedef struct _PIXEL_BITMASK
{
    UINT32 RedMask;
    UINT32 GreenMask;
    UINT32 BlueMask;
    UINT32 ReservedMask;
} PIXEL_BITMASK;

typedef struct _GRAPHICS_OUTPUT_MODE_INFORMATION
{
    UINT32 Version;
    UINT32 HorizontalResolution;
    UINT32 VerticalResolution;
    UINT8 PixelFormat;
    PIXEL_BITMASK PixelInformation;
    UINT32 PixelsPerScanLine;
} GRAPHICS_OUTPUT_MODE_INFORMATION;

typedef struct _VIDEO_ADAPTER
{
    GRAPHICS_OUTPUT_MODE_INFORMATION Info;
    UINT64 FrameBufferBase;
    UINT64 FrameBufferSize;
} VIDEO_ADAPTER;

typedef struct _HII_LETTER_BITMAP
{
    UINT64 LetterWidth;
    UINT64 LetterHeight;
    UINT8* LetterBuffer;
} PACKED HII_LETTER_BITMAP;

typedef struct _HII_CHARACTERS
{
    HII_LETTER_BITMAP Letters[0x100];
} PACKED HII_CHARACTERS;

typedef VIRTUAL_ADDRESS (API *PHYSICAL_TO_VIRTUAL_MAP)(PHYSICAL_ADDRESS PhysicalAddress);

typedef struct _KERNEL_BOOT_INFORMATION
{
    UINT64 RootSystemDescriptorPointer;
    SYSTEM_MEMORY *SystemMemory;
    VIDEO_ADAPTER *VideoAdapter;
    HII_CHARACTERS *CharatersBitmap;
} KERNEL_BOOT_INFORMATION;

VIRTUAL_ADDRESS API PhysicalToVirtual(PHYSICAL_ADDRESS PhysicalAddress);

PHYSICAL_ADDRESS API VirtualToPhysical(VIRTUAL_ADDRESS VirtualAddress);

#endif /* _PLATFORM_TYPES_H_ */
