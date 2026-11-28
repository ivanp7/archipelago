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
 * @brief The memory span type.
 */

#pragma once
#ifndef _ARCHI_BASE_UTIL_SPAN_TYP_H_
#define _ARCHI_BASE_UTIL_SPAN_TYP_H_

#include <stddef.h> // for size_t


/**
 * @struct
 * @brief Object span (address and size).
 */
typedef struct archi_span {
    void *addr; ///< Object address.
    size_t size; ///< Object size.
} archi_span_t;

/**
 * @def
 * @brief A span literal.
 */
#define ARCHI_SPAN(obj) {.addr = &(obj), .size = sizeof(obj)}

#endif // _ARCHI_BASE_UTIL_SPAN_TYP_H_

