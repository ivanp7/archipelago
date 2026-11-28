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
 * @brief Macros and constants for contexts.
 */

#pragma once
#ifndef _ARCHI_CONTEXT_I_INTERFACE_DEF_H_
#define _ARCHI_CONTEXT_I_INTERFACE_DEF_H_

#include "archi/context/i/callback.typ.h"
#include "archi_base/ref_count.typ.h"
#include "archi_base/error.fun.h"
#include "archi_base/error.def.h"


/**
 * @brief Special reference counter placeholder used for output values
 * in context evaluation functions (placeholder for context reference counter).
 */
#define ARCHI_CONTEXT_REF_COUNT             ((archi_refcount_t)-1)

/**
 * @brief Special reference counter placeholder used for output values
 * in context evaluation functions (placeholder for context interface reference counter).
 */
#define ARCHI_CONTEXT_INTERFACE_REF_COUNT   ((archi_refcount_t)-2)

/*****************************************************************************/
// Helper macros for context interface functions
/*****************************************************************************/

/**
 * @brief Allocate context data and store the address into the local pointer.
 *
 * This macro must be followed by a data type literal to initialize the allocated memory.
 *
 * @note This macro is to be used within a context initialization function.
 */
#define ARCHI_CONTEXT_DATA_ALLOC(type)                                          \
    type *context_data = malloc(sizeof(*context_data));                         \
    if (context_data == NULL) {                                                 \
        ARCHI_ERROR_SET_CONST(ARCHI__EMEMORY,                                   \
                "couldn't allocate context data (sizeof(" #type ") == %zu)",    \
                sizeof(type));                                                  \
        return NULL; }                                                          \
    *context_data = (type)

/**
 * @brief Define a context data pointer of the appropriate type.
 *
 * @note This macro is to be used within context functions.
 */
#define ARCHI_CONTEXT_DATA_TYPE(type)   \
    type *context_data = (type*)context \

/**
 * @brief Call a context callback with the specified value.
 *
 * @note This macro is to be used within a context evaluation function.
 */
#define ARCHI_CONTEXT_YIELD(value)          do {    \
    if (callback.function != NULL)                  \
        callback.function((value), callback.data);  \
} while (0)

/**
 * @brief Set error if the current slot is a call.
 *
 * @note This macro is to be used within a context evaluation function.
 */
#define ARCHI_CONTEXT_ASSERT__NO_CALLS()    do {                    \
    (void) params;                                                  \
    if (call) {                                                     \
        ARCHI_ERROR_SET_CONST(ARCHI__EKEY,                          \
                "no calls are provided by the context interface");  \
        return; }                                                   \
} while (0)

/**
 * @brief Set error if the current slot is not a call.
 *
 * @note This macro is to be used within a context evaluation function.
 */
#define ARCHI_CONTEXT_ASSERT__CALLS_ONLY()  do {                        \
    if (!call) {                                                        \
        ARCHI_ERROR_SET_CONST(ARCHI__EKEY,                              \
                "only calls are provided by the context interface");    \
        return; }                                                       \
} while (0)

/**
 * @brief Set error if parameters are provided to a call not accepting any.
 *
 * @note This macro is to be used within a context evaluation function.
 */
#define ARCHI_CONTEXT_ASSERT__CALL_NO_PARAMS()  do {    \
    if (params != NULL) {                               \
        ARCHI_ERROR_SET_CONST(ARCHI__EKEY,              \
                "call doesn't accept parameters");      \
        return; }                                       \
} while (0)

/**
 * @brief Set error on attempt to unset the current slot.
 *
 * @note This macro is to be used within a context setter function.
 */
#define ARCHI_CONTEXT_ASSERT__NO_UNSET()    do {                            \
    if (unset) {                                                            \
        ARCHI_ERROR_SET_CONST(ARCHI__EKEY,                                  \
                "slot unsetting is not allowed by the context interface");  \
        return; }                                                           \
} while (0)

/**
 * @brief Set error: unknown slot name encountered.
 *
 * @note This macro is to be used within a context evaluation or a setter function.
 */
#define ARCHI_CONTEXT_ERROR__SLOT_NAME()    do {                        \
    ARCHI_ERROR_SET_CONST(ARCHI__EKEY, "unknown slot '%s' encountered", \
            slot.name);                                                 \
    return;                                                             \
} while (0)

/**
 * @brief Set error: incorrect number of slot indices encountered.
 *
 * @note This macro is to be used within a context evaluation or a setter function.
 */
#define ARCHI_CONTEXT_ERROR__NUM_SLOT_INDICES(format, num)      do {    \
    ARCHI_ERROR_SET_CONST(ARCHI__EINDEX,                                \
            "number of slot indices, %zu isn't " format,                \
            slot.num_indices, (num));                                   \
    return;                                                             \
} while (0)

/**
 * @brief Set error: slot index is out of range.
 *
 * @note This macro is to be used within a context evaluation or a setter function.
 */
#define ARCHI_CONTEXT_ERROR__SLOT_INDEX(i, format, left, right) do {    \
    ARCHI_ERROR_SET_CONST(ARCHI__EINDEX,                                \
            "slot index [%zu] = %lli is out of range " format,          \
            (size_t)(i), slot.index[i], (left), (right));               \
    return;                                                             \
} while (0)

#endif // _ARCHI_CONTEXT_I_INTERFACE_DEF_H_

