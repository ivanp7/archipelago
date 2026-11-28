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
 * @brief The error manager.
 */

#pragma once
#ifndef _ARCHI_BASE_ERROR_MANAGER_FUN_H_
#define _ARCHI_BASE_ERROR_MANAGER_FUN_H_

#include "archi_base/manager.typ.h"


/**
 * @brief Retrieve the error manager pointer.
 *
 * If the error manager pointer hasn't been initialized yet, the function returns NULL.
 *
 * @return Pointer to the error manager.
 */
ARCHI_MANAGER_PTR_GET_FUNC(archi_manager_ptr_get__error);

/**
 * @brief Initialize the error manager pointer.
 *
 * @pre
 *      manager != NULL
 *
 * @post
 *      Error API is ready to be used.
 *
 * @note Subsequent invocations have no effect.
 *
 * @param[in] manager
 *      Error manager.
 */
ARCHI_MANAGER_PTR_INIT_FUNC(archi_manager_ptr_init__error);

#endif // _ARCHI_BASE_ERROR_MANAGER_FUN_H_

