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
 * @brief Type of context registry operation functions.
 */

#pragma once
#ifndef _ARCHI_APP_REGISTRY_TYP_H_
#define _ARCHI_APP_REGISTRY_TYP_H_

#include "archi/context/i/handle.typ.h"
#include "archi_base/pointer.typ.h"
#include "archi_base/ref_count.typ.h"


/**
 * @brief Signature of a context registry operation function.
 *
 * If `registry` is not NULL, this function performs the registry operation it implements.
 * If `registry` is NULL, it prints the contexts of `data` in a human-readable manner
 * into the standard error stream instead.
 *
 * @note This function sets archi_error() in case of error.
 */
#define ARCHI_APP_REGISTRY_OPERATION_FUNC(func_name) void func_name(        \
        archi_context_t registry, /* [in] Context registry. */              \
        archi_pointer_t data, /* [in] Operation data. */                    \
        archi_refcount_t ref_count) /* [in] Reference counter for data. */

/**
 * @brief Context registry operation function type.
 */
typedef ARCHI_APP_REGISTRY_OPERATION_FUNC((*archi_app_registry_operation_func_t));

#endif // _ARCHI_APP_REGISTRY_TYP_H_

