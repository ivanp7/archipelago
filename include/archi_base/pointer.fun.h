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
 * @brief Operations with generic pointers.
 */

#pragma once
#ifndef _ARCHI_BASE_POINTER_FUN_H_
#define _ARCHI_BASE_POINTER_FUN_H_

#include "archi_base/pointer.typ.h"

#include <stddef.h> // for size_t, ptrdiff_t
#include <stdalign.h> // for alignof()
#include <stdbool.h>


/*****************************************************************************/
// Pointer attributes operations
/*****************************************************************************/

/**
 * @brief Compute pointer attributes (all bits except memory type) for a primitive data type.
 *
 * Data length must be nonnegative.
 * Data size (length * stride) must be not greater than ARCHI_POINTER_ATTR_MAX__DATA_SIZE.
 * Stride must be non-zero. Alignment requirement must be a power of two.
 * Stride must be divisible by alignment requirement.
 *
 * The result of this function can be combined using bit OR (|)
 * with one of ARCHI_POINTEE_MEM__DATA_* constants to specify the memory kind.
 *
 * @note This function sets archi_error() in case of error.
 *
 * @return Primitive data pointer attributes, or -1 on error.
 */
archi_pointer_attr_t
archi_pointer_attr__pdata(
        ptrdiff_t length, ///< [in] Data length.
        size_t stride,    ///< [in] Data stride.
        size_t alignment  ///< [in] Data alignment.
);

/**
 * @brief Compute data pointer attributes for primitive data of specified length and type.
 *
 * The result of this macro can be combined using bit OR (|)
 * with one of ARCHI_POINTEE_MEM__DATA_* constants to specify the memory kind.
 *
 * @note This macro sets archi_error() in case of error.
 *
 */
#define ARCHI_POINTER_ATTR__PDATA(length, type) \
    archi_pointer_attr__pdata((length), sizeof(type), alignof(type))

/**
 * @brief Compute pointer attributes (all bits except pointer type) for a complex data type.
 *
 * Data type tag must not be greater than ARCHI_POINTER_ATTR_MAX__DATA_TAG.
 *
 * The result of this function can be combined using bit OR (|)
 * with one of ARCHI_POINTEE_MEM__DATA_* constants to specify the memory kind.
 *
 * @note This function sets archi_error() in case of error.
 *
 * @return Complex data pointer attributes, or -1 on error.
 */
archi_pointer_attr_t
archi_pointer_attr__cdata(
        archi_pointer_attr_t tag ///< [in] Data type tag.
);

/**
 * @brief Compute function pointer attributes.
 *
 * Function type tag must not be greater than ARCHI_POINTER_ATTR_MAX__FUNC_TAG.
 *
 * @note This function sets archi_error() in case of error.
 *
 * @return Function pointer attributes, or 0 on error.
 */
archi_pointer_attr_t
archi_pointer_attr__func(
        archi_pointer_attr_t tag ///< [in] Function type tag.
);

/**
 * @brief Unpack pointer attributes.
 *
 * This function never fails because there are no invalid representations of pointer attributes.
 * It returns the type of a pointee encoded by the attributes --
 * one of the ARCHI_POINTEE_TYPE__* constants (except ARCHI_POINTEE_TYPE__UNSPEC).
 *
 * @return Type of a pointee.
 */
int
archi_pointer_attr_unpk(
        archi_pointer_attr_t attr, ///< [in] Pointer attributes.
        archi_pointer_attr_t *out_tag, ///< [out] Data or function type tag.
        ptrdiff_t *out_length, ///< [out] Data length.
        size_t *out_stride,    ///< [out] Data stride.
        size_t *out_alignment  ///< [out] Data alignment.
);

/**
 * @brief Unpack attributes of pointer to primitive data.
 *
 * @note This function sets archi_error() in case of error.
 *
 * @return True if attributes describes primitive data, false otherwise.
 */
bool
archi_pointer_attr_unpk__pdata(
        archi_pointer_attr_t attr, ///< [in] Pointer attributes.
        ptrdiff_t *out_length, ///< [out] Data length.
        size_t *out_stride,    ///< [out] Data stride.
        size_t *out_alignment  ///< [out] Data alignment.
);

/**
 * @brief Unpack attributes of pointer to complex data.
 *
 * @note This function sets archi_error() in case of error.
 *
 * @return True if attributes describes complex data, false otherwise.
 */
bool
archi_pointer_attr_unpk__cdata(
        archi_pointer_attr_t attr, ///< [in] Pointer attributes.
        archi_pointer_attr_t *out_tag ///< [out] Data type tag.
);

/**
 * @brief Unpack attributes of pointer to a function.
 *
 * @note This function sets archi_error() in case of error.
 *
 * @return True if attributes describes function, false otherwise.
 */
bool
archi_pointer_attr_unpk__func(
        archi_pointer_attr_t attr, ///< [in] Pointer attributes.
        archi_pointer_attr_t *out_tag ///< [out] Function type tag.
);

/**
 * @brief Check compatibility of pointer attributes with sample attributes.
 *
 * The operation is asymmetric. Attributes `attr` are considered compatible with `sample`,
 * if `sample` can be used in place of `attr` without causing undefined behavior.
 *
 * Data and function attributes are never compatible.
 * Function attributes with tag #0 is compatible with any function attributes.
 * Data attributes with tag #0 is compatible with any data attributes (both primitive and complex).
 *
 * @note This function sets archi_error() in case of error.
 *
 * @return True if attributes are compatible, false otherwise.
 */
bool
archi_pointer_attr_compatible(
        archi_pointer_attr_t attr,  ///< [in] Pointer attributes.
        archi_pointer_attr_t sample ///< [in] Sample attributes.
);

/*****************************************************************************/
// Pointer operations
/*****************************************************************************/

/**
 * @brief Check if pointer is valid.
 *
 * A generic pointer wrapper is invalid if it's a pointer to primitive data,
 * and one of the following is true:
 * - the pointer is NULL and the specified data length is not zero;
 * - the pointer is non-NULL and its address does not satisfy the specified alignment requirement.
 *
 * @note This function sets archi_error() in case of error.
 *
 * @return True if the pointer is valid, false otherwise.
 */
bool
archi_pointer_valid(
        archi_pointer_t p ///< [in] Pointer.
);

/**
 * @brief Compute a pointer offset by the specified number of strides.
 *
 * Input pointer must refer to primitive data.
 * Offset must not exceed the data length, but it can be negative.
 *
 * @note This function sets archi_error() in case of error.
 *
 * @return An offset pointer, or the null pointer in case of error.
 */
archi_pointer_t
archi_pointer_offset(
        archi_pointer_t p, ///< [in] Pointer.
        ptrdiff_t offset ///< Offset in data elements.
);

#endif // _ARCHI_BASE_POINTER_FUN_H_

