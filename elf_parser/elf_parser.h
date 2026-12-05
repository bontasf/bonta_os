/*
 * Copyright (C) 2024 Sebastiano-Florin Bonta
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

#ifndef _ELF_PARSER_H_
#define _ELF_PARSER_H_

#include "platform_types.h"

typedef STATUS (API *ALLOCATE_MEMORY)(OUT VOID** Buffer, IN CONST UINT64 Size);

STATUS API ParseElf64(IN VOID *FileBuffer, OUT VOID **ElfEntry, IN ALLOCATE_MEMORY AllocateMemory);

#endif /* _ELF_PARSER_H_ */
