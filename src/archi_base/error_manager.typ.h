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
 * @brief The error manager type.
 */

#pragma once
#ifndef _SRC_ARCHI_BASE_ERROR_MANAGER_TYP_H_
#define _SRC_ARCHI_BASE_ERROR_MANAGER_TYP_H_

#ifndef __STDC_NO_THREADS__
#  include <threads.h> // for tss_t
#endif

#include <stdbool.h>


struct archi_error;

struct archi_error_manager {
#ifndef __STDC_NO_THREADS__
    tss_t error_key;
#else
    struct archi_error *error_ptr;
#endif

    bool initialized;
};

#endif // _SRC_ARCHI_BASE_ERROR_MANAGER_TYP_H_

