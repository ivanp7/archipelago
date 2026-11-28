/*****************************************************************************
 * Copyright (C) 2023-2026 by Ivan Podmazov                                  *
 *                                                                           *
 * This file is part of Archipelago.                                         *
 *                                                                           *
 *   Archipelago is free software: you can redistribute it and/or modify it  *
 *   under the terms of the GNU Lesser General Public License as published   *
 *   by the Free Software Foundation, either version 3 of the License, or    *
 *   (at your option) any later version.                                     *
 *                                                                           *
 *   Archipelago is distributed in the hope that it will be useful,          *
 *   but WITHOUT ANY WARRANTY; without even the implied warranty of          *
 *   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the           *
 *   GNU Lesser General Public License for more details.                     *
 *                                                                           *
 *   You should have received a copy of the GNU Lesser General Public        *
 *   License along with Archipelago. If not, see                             *
 *   <http://www.gnu.org/licenses/>.                                         *
 *****************************************************************************/

/**
 * @file
 * @brief Types for file and memory operations.
 */

#pragma once
#ifndef _ARCHI_FILE_I_HEADER_TYP_H_
#define _ARCHI_FILE_I_HEADER_TYP_H_

#include "archi_base/util/span.typ.h"


/**
 * @brief Header of a memory-mapped file with support of pointers.
 *
 * The meaning of fields:
 * - `addr`: Required mapping address of the memory (`header->addr` must be equal to `header`).
 * - `size`: Memory size in bytes.
 */
typedef archi_span_t archi_file_ptr_support_header_t;

#endif // _ARCHI_FILE_I_HEADER_TYP_H_

