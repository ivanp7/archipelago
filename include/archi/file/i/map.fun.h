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
 * @brief File mapping operations.
 */

#pragma once
#ifndef _ARCHI_FILE_I_MAP_FUN_H_
#define _ARCHI_FILE_I_MAP_FUN_H_

#include "archi/file/i/handle.typ.h"
#include "archi/file/i/file.typ.h"
#include "archi_base/util/span.typ.h"


/**
 * @brief Get page size.
 *
 * @return Page size, or zero in case of error.
 */
size_t
archi_file_page_size(void);

/**
 * @brief Map a file into memory.
 *
 * If config.size is 0, it means "until the end of the file".
 *
 * @note This function sets archi_error() in case of error.
 *
 * @return Mapped memory span: address (NULL in case of failure), and size in bytes.
 */
archi_span_t
archi_file_map(
        archi_file_descriptor_t fd, ///< [in] File descriptor.
        archi_file_map_params_t params ///< [in] File mapping parameters.
);

/**
 * @brief Unmap a memory-mapped file.
 *
 * @note This function sets archi_error() in case of error.
 *
 * @return True on success, otherwise false.
 */
bool
archi_file_unmap(
        archi_span_t mem ///< [in] Mapped memory span.
);

#endif // _ARCHI_FILE_I_MAP_FUN_H_

