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
 * @brief File stream operations.
 */

#pragma once
#ifndef _ARCHI_FILE_I_STREAM_FUN_H_
#define _ARCHI_FILE_I_STREAM_FUN_H_

#include "archi/file/i/handle.typ.h"
#include "archi/file/i/file.typ.h"


/**
 * @brief Open a file stream.
 *
 * @note The file descriptor becomes owned by the newly created stream.
 * It must not be closed using archi_file_close(),
 * otherwise it will invoke undefined behavior.
 *
 * @note This function sets archi_error() in case of error.
 *
 * @return File stream.
 */
archi_file_stream_t
archi_file_stream_open(
        archi_file_descriptor_t fd, ///< [in] File descriptor.
        archi_file_open_params_t params ///< [in] File opening parameters.
);

/**
 * @brief Close a file stream and its underlying descriptor.
 *
 * @note This function sets archi_error() in case of error.
 *
 * @return True on success, otherwise false.
 */
bool
archi_file_stream_close(
        archi_file_stream_t file ///< [in] File stream.
);

/**
 * @brief Obtain file descriptor from a file stream.
 *
 * @note This function sets archi_error() in case of error.
 *
 * @return File descriptor belonging to stream.
 */
archi_file_descriptor_t
archi_file_stream_descriptor(
        archi_file_stream_t file ///< [in] File stream.
);

#endif // _ARCHI_FILE_I_STREAM_FUN_H_

