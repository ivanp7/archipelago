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
 * @brief The error manager operations.
 */

#pragma once
#ifndef _ARCHI_APP_MANAGER_ERROR_FUN_H_
#define _ARCHI_APP_MANAGER_ERROR_FUN_H_

#include "archi_base/manager.typ.h"

#include <stdbool.h>


/**
 * @brief Retrieve the error manager.
 *
 * @return Pointer to the error manager.
 */
ARCHI_MANAGER_PTR_GET_FUNC(archi_app_manager_ptr_get__error);

/*****************************************************************************/

/**
 * @brief Initialize the error manager.
 *
 * @return True on success, false on failure.
 */
bool
archi_app_manager_initialize__error(void);

/**
 * @brief Finalize the error manager.
 */
void
archi_app_manager_finalize__error(void);

#endif // _ARCHI_APP_MANAGER_ERROR_FUN_H_

