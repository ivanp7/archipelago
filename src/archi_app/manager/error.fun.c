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

#include "archi_app/manager/error.fun.h"
#include "../../archi_base/error_manager.typ.h" // for struct archi_error_manager
#include "archi_base/error.typ.h"

#include <stdlib.h> // for free()


static
struct archi_error_manager archi_manager__error;

#ifdef __STDC_NO_THREADS__
static
archi_error_t archi_error_global;
#endif

ARCHI_MANAGER_PTR_GET_FUNC(archi_app_manager_ptr_get__error)
{
    return &archi_manager__error;
}

bool
archi_app_manager_initialize__error(void)
{
    if (archi_manager__error.initialized)
        return false;

#ifndef __STDC_NO_THREADS__
    if (tss_create(&archi_manager__error.error_key, free) != thrd_success)
        return false;
#else
    archi_manager__error.error_ptr = &archi_error_global;
#endif

    archi_manager__error.initialized = true;

    return true;
}

void
archi_app_manager_finalize__error(void)
{
    if (!archi_manager__error.initialized)
        return;

#ifndef __STDC_NO_THREADS__
    tss_delete(archi_manager__error.error_key);
#endif

    archi_manager__error = (struct archi_error_manager){0};
}

