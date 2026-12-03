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
 * @brief Error handling operations.
 */

#pragma once
#ifndef _ARCHI_BASE_ERROR_FUN_H_
#define _ARCHI_BASE_ERROR_FUN_H_

#include "archi_base/error.typ.h"

#include <stdio.h> // for snprintf()
#include <stdlib.h> // for abort()


/**
 * @brief Get error of the current thread.
 *
 * This function never returns NULL.
 *
 * @return Pointer to the current thread error.
 */
archi_error_t*
archi_error(void);

/*****************************************************************************/

/**
 * @brief Set error of the current thread.
 */
#define ARCHI_ERROR_SET(code_value, code_name, ...)    do {                     \
    archi_error_t archi_error_local = {                                         \
        .code = (code_value),                                                   \
        .codename = code_name,                                                  \
        .location = ARCHI_ERROR_LOCATION_HERE(),                                \
    };                                                                          \
    snprintf(archi_error_local.message, ARCHI_ERROR_MESSAGE_SIZE, __VA_ARGS__)  \
    < 0 ? abort() : (void)0; /* suppress GCC -Wformat-truncation warning */     \
    *archi_error() = archi_error_local;                                         \
} while (0)

/**
 * @brief Set error of the current thread (converting code to codename using a function).
 */
#define ARCHI_ERROR_SET_VAR(code_value, codename_func, ...)   do {              \
    archi_error_t archi_error_local = {                                         \
        .code = (code_value),                                                   \
        .location = ARCHI_ERROR_LOCATION_HERE(),                                \
    };                                                                          \
    snprintf(archi_error_local.codename, ARCHI_ERROR_CODENAME_SIZE, "%s",       \
            codename_func((code_value)))                                        \
    < 0 ? abort() : (void)0; /* suppress GCC -Wformat-truncation warning */     \
    snprintf(archi_error_local.message, ARCHI_ERROR_MESSAGE_SIZE, __VA_ARGS__)  \
    < 0 ? abort() : (void)0; /* suppress GCC -Wformat-truncation warning */     \
    *archi_error() = archi_error_local;                                         \
} while (0)

/**
 * @brief Set error of the current thread (using named error code constant).
 */
#define ARCHI_ERROR_SET_CONST(constant, ...)                                    \
    ARCHI_ERROR_SET((constant), #constant, __VA_ARGS__)

/**
 * @brief Reset error of the current thread.
 */
#define ARCHI_ERROR_RESET() do {                                                \
    *archi_error() = (archi_error_t){0};                                        \
} while (0)

/**
 * @brief Modify message of the current thread error.
 */
#define ARCHI_ERROR_MESSAGE(...) do {                                           \
    archi_error_t archi_error_local = *archi_error();                           \
    snprintf(archi_error_local.message, ARCHI_ERROR_MESSAGE_SIZE, __VA_ARGS__)  \
    < 0 ? abort() : (void)0; /* suppress GCC -Wformat-truncation warning */     \
    *archi_error() = archi_error_local;                                         \
} while (0)

/**
 * @brief Update the current error location.
 */
#define ARCHI_ERROR_RELOCATE()  do {                                                \
    archi_error()->location = (archi_error_location_t)ARCHI_ERROR_LOCATION_HERE();  \
} while (0)

#endif // _ARCHI_BASE_ERROR_FUN_H_

