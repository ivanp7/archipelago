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
 * @brief Operations with system error codes.
 */

#pragma once
#ifndef _ARCHI_BASE_UTIL_ERRNO_FUN_H_
#define _ARCHI_BASE_UTIL_ERRNO_FUN_H_

#include "archi_base/error.fun.h"

#include <errno.h>


/**
 * @brief Get the name of a system error code.
 *
 * This function provides names of errors defined by POSIX.
 * For an unrecognized code, the string "errno" is returned.
 * For zero, the empty string is returned.
 *
 * @return Name of a system error code.
 */
const char*
archi_errno_name(
        int errno_value ///< System error code.
);

/**
 * @brief Get the message of a system error code.
 *
 * This function provides messages of errors defined by POSIX.
 * For an unrecognized code or zero, the empty string is returned.
 *
 * This function is equivalent to `strerror()`,
 * but is also guaranteed to be thread-safe.
 *
 * @return Message of a system error code.
 */
const char*
archi_errno_message(
        int errno_value ///< System error code.
);

/**
 * @brief Set error of the current thread (to a non-zero errno code, or to a fallback value).
 */
#define ARCHI_ERROR_SET__ERRNO(fallback_code, ...)  do {                                    \
    if (errno != 0) {                                                                       \
        ARCHI_ERROR_SET_VAR(errno, archi_errno_name, __VA_ARGS__);                          \
        const char *archi_errno_message_ptr = archi_errno_message(errno);                   \
        if (archi_errno_message_ptr[0] != '\0')                                             \
            ARCHI_ERROR_MESSAGE("%s: %s", archi_error()->message, archi_errno_message_ptr); \
    } else                                                                                  \
        ARCHI_ERROR_SET_CONST(fallback_code, __VA_ARGS__);                                  \
} while (0)

#endif // _ARCHI_BASE_UTIL_ERRNO_FUN_H_

