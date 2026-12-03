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
 * @brief File operations.
 */

#pragma once
#ifndef _ARCHI_FILE_I_FILE_FUN_H_
#define _ARCHI_FILE_I_FILE_FUN_H_

#include "archi/file/i/handle.typ.h"
#include "archi/file/i/file.typ.h"
#include "archi_base/pointer.typ.h"


/**
 * @brief Open a file.
 *
 * @note This function sets archi_error() in case of error.
 *
 * @return File descriptor.
 */
archi_file_descriptor_t
archi_file_open(
        const char *pathname, ///< [in] Path to opened file.
        archi_file_open_params_t params ///< [in] File opening parameters.
);

/**
 * @brief Close a file descriptor.
 *
 * @note This function sets archi_error() in case of error.
 *
 * @return True on success, otherwise false.
 */
bool
archi_file_close(
        archi_file_descriptor_t fd ///< [in] File descriptor.
);

/**
 * @brief Create a duplicate descriptor of a file.
 *
 * @note This function sets archi_error() in case of error.
 *
 * @return New file descriptor.
 */
archi_file_descriptor_t
archi_file_duplicate(
        archi_file_descriptor_t fd ///< [in] File descriptor.
);

/**
 * @brief Reposition read/write file offset.
 *
 * @note This function sets archi_error() in case of error.
 *
 * @return Offset in bytes from the beginning of the file.
 */
long long
archi_file_seek(
        archi_file_descriptor_t fd, ///< [in] File descriptor.
        long long offset, ///< [in] Offset in bytes relative to location specified by whence.
        int whence ///< [in] Location specifier as in fseek().
);

/**
 * @brief Read data from file.
 *
 * If `length` is zero, the whole destination buffer is read.
 *
 * @note This function sets archi_error() in case of error.
 *
 * @return Number of bytes read.
 */
size_t
archi_file_read(
        archi_file_descriptor_t fd, ///< [in] File descriptor.
        archi_pointer_t destination, ///< [in] Destination buffer.
        ptrdiff_t length ///< [in] Number of elements to read.
);

/**
 * @brief Write data to file.
 *
 * If `length` is zero, the whole source buffer is written.
 *
 * @note This function sets archi_error() in case of error.
 *
 * @return Number of bytes written.
 */
size_t
archi_file_write(
        archi_file_descriptor_t fd, ///< [in] File descriptor.
        archi_pointer_t source, ///< [in] Source buffer.
        ptrdiff_t length ///< [in] Number of elements to write.
);

/**
 * @brief Synchronize file state with storage device.
 *
 * @note This function sets archi_error() in case of error.
 *
 * @return True on success, otherwise false.
 */
bool
archi_file_sync(
        archi_file_descriptor_t fd ///< [in] File descriptor.
);

#endif // _ARCHI_FILE_I_FILE_FUN_H_

