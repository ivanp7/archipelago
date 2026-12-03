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
 * @brief Data for DEG operation functions for file operations.
 */

#pragma once
#ifndef _ARCHI_FILE_EXE_OP_TYP_H_
#define _ARCHI_FILE_EXE_OP_TYP_H_

#include "archi/file/i/handle.typ.h"
#include "archi_base/pointer.typ.h"

#include <stddef.h> // for size_t


/**
 * @brief Operation function data: read/write data from/to file.
 */
typedef struct archi_dexgraph_op_data__file_read_write {
    archi_file_descriptor_t fd; ///< File descriptor.

    archi_pointer_t buffer; ///< Data buffer.
    size_t offset; ///< Offset of the slice within the data buffer.
    size_t length; ///< Length of the slice within the data buffer.
} archi_dexgraph_op_data__file_read_write_t;

/**
 * @brief Operation function data: reposition read/write file offset.
 *
 * `whence` has the following valid values:
 *  - `0` means `SEEK_SET`
 *  - `1` means `SEEK_CUR`
 *  - `2` means `SEEK_END`
 */
typedef struct archi_dexgraph_op_data__file_seek {
    archi_file_descriptor_t fd; ///< File descriptor.

    long long offset; ///< [in] Offset in bytes relative to location specified by whence.
    int whence; ///< [in] Location specifier.
} archi_dexgraph_op_data__file_seek_t;

#endif // _ARCHI_FILE_EXE_OP_TYP_H_

