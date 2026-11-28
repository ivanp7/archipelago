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
 * @brief Types for error handling.
 */

#pragma once
#ifndef _ARCHI_BASE_ERROR_TYP_H_
#define _ARCHI_BASE_ERROR_TYP_H_

/**
 * @brief Description of an error location.
 */
typedef struct archi_error_location {
    const char *func; ///< Function name.

    const char *file; ///< File name.
    int line;         ///< Line number.
} archi_error_location_t;

/**
 * @brief Error location literal of the current location.
 */
#define ARCHI_ERROR_LOCATION_HERE() \
    {.func = __func__, .file = __FILE__, .line = __LINE__}

/*****************************************************************************/

/**
 * @brief Error code type.
 */
typedef int archi_error_code_t;

/**
 * @brief Size of an error code name buffer.
 */
#define ARCHI_ERROR_CODENAME_SIZE   (1 << 6) // 64

/**
 * @brief Size of an error message buffer.
 */
#define ARCHI_ERROR_MESSAGE_SIZE    (1 << 10) // 1024

/**
 * @brief Error description.
 *
 * Errors with the same code value, but different code names, are considered not equivalent.
 * The only exception is the code value of `0`, which always designates the absence of error.
 *
 * Message can still be set for the code value of `0` -- it will be interpreted as a warning.
 */
typedef struct archi_error {
    archi_error_code_t code; ///< Integer code value.
    char codename[ARCHI_ERROR_CODENAME_SIZE]; ///< Code name.
    char message[ARCHI_ERROR_MESSAGE_SIZE]; ///< Error message.
    archi_error_location_t location; ///< Error location.
} archi_error_t;

#endif // _ARCHI_BASE_ERROR_TYP_H_

