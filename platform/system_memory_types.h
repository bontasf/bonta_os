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

#ifndef _MEMORY_CONTROLLER_TYPES_H_
#define _MEMORY_CONTROLLER_TYPES_H_

#include "platform_types.h"

#define MEMORY_UC 0x0000000000000001
#define MEMORY_WC 0x0000000000000002
#define MEMORY_WT 0x0000000000000004
#define MEMORY_WB 0x0000000000000008
#define MEMORY_UCE 0x0000000000000010
#define MEMORY_WP 0x0000000000001000
#define MEMORY_RP 0x0000000000002000
#define MEMORY_XP 0x0000000000004000
#define MEMORY_NV 0x0000000000008000
#define MEMORY_MORE_RELIABLE 0x0000000000010000
#define MEMORY_RO 0x0000000000020000
#define MEMORY_SP 0x0000000000040000
#define MEMORY_CPU_CRYPTO 0x0000000000080000
#define MEMORY_RUNTIME 0x8000000000000000
#define MEMORY_ISA_VALID 0x4000000000000000
#define MEMORY_ISA_MASK 0x0FFFF00000000000

typedef enum _MEMORY_CACHE_TYPE
{
    MemoryCacheWriteBack        = 0,
    MemoryCacheWriteThrough     = 1,
    MemoryCacheUncacheableMinus = 2,
    MemoryCacheUncacheable      = 3,
    /* PAT entries 4 and 5 repeat write-back and write-through */
    MemoryCacheWriteCombining   = 6,
    MemoryCacheWriteProtected   = 7,
} MEMORY_CACHE_TYPE;

#endif /* _MEMORY_CONTROLLER_TYPES_H_ */
