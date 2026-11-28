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

#include "archi_base/error.fun.h"
#include "archi_base/error_manager.fun.h"
#include "error_manager.typ.h"

#ifndef __STDC_NO_THREADS__
#  include <stdlib.h> // for malloc()
#endif


static
struct archi_error_manager *archi_error_manager;

ARCHI_MANAGER_PTR_GET_FUNC(archi_manager_ptr_get__error)
{
    return archi_error_manager;
}

ARCHI_MANAGER_PTR_INIT_FUNC(archi_manager_ptr_init__error)
{
    if (archi_error_manager != NULL)
        return;

    archi_error_manager = manager;
}

/*****************************************************************************/

archi_error_t*
archi_error(void)
{
    static archi_error_t fallback; // not thread-local

    if (archi_error_manager == NULL)
        return &fallback;

#ifndef __STDC_NO_THREADS__
    archi_error_t *error_ptr = tss_get(archi_error_manager->error_key);

    if (error_ptr == NULL)
    {
        error_ptr = malloc(sizeof(*error_ptr));
        if (error_ptr == NULL)
            return &fallback;

        *error_ptr = (archi_error_t){0};

        if (tss_set(archi_error_manager->error_key, error_ptr) != thrd_success)
        {
            free(error_ptr);
            return &fallback;
        }
    }

    return error_ptr;
#else
    return archi_error_manager->error_ptr;
#endif
}

