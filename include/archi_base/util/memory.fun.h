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
 * @brief Operations with memory.
 */

#pragma once
#ifndef _ARCHI_BASE_UTIL_MEMORY_FUN_H_
#define _ARCHI_BASE_UTIL_MEMORY_FUN_H_

#include "archi_base/pointer.typ.h"

#include <stddef.h> // for ptrdiff_t
#include <stdbool.h>


/**
 * @brief Copy memory.
 *
 * If `length` is zero, the whole source is copied.
 *
 * Both source and destination pointers must refer to primitive data,
 * be valid, have the same strides and alignment requirements,
 * and have length not less than the number of copied data elements.
 *
 * @note This function sets archi_error() in case of error.
 *
 * @return True on success, false in case of error.
 */
bool
archi_memmove(
        archi_pointer_t destination, ///< [in] Destination.
        archi_pointer_t source, ///< [in] Source.
        ptrdiff_t length ///< Number of data elements to copy.
);

/**
 * @brief Fill memory with the specified pattern.
 *
 * The first element of 'pattern' is used to overwrite
 * the specified number of elements in 'destination'.
 *
 * If `length` is zero, the whole destination is filled.
 *
 * Both pattern and destination pointers must refer to primitive data,
 * be valid, have the same strides and alignment requirements.
 * Pattern must not be empty, and destination must have length
 * not less than the number of filled data elements.
 *
 * @note This function sets archi_error() in case of error.
 *
 * @return True on success, false in case of error.
 */
bool
archi_memfill(
        archi_pointer_t destination, ///< [in] Destination.
        archi_pointer_t pattern, ///< [in] Pattern.
        ptrdiff_t length ///< Number of data elements to fill.
);

#endif // _ARCHI_BASE_UTIL_MEMORY_FUN_H_

