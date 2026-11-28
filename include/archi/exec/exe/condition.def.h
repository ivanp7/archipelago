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
 * @brief Macros for condition functions for branching in directed execution graphs.
 */

#pragma once
#ifndef _ARCHI_EXEC_EXE_CONDITION_DEF_H_
#define _ARCHI_EXEC_EXE_CONDITION_DEF_H_

#include "archi_base/pointer.fun.h"
#include "archi_base/error.fun.h"
#include "archi_base/error.def.h"


/**
 * @brief Set error if condition data attributes are incorrect.
 *
 * @note This macro is to be used within a directed execution graph condition function.
 */
#define ARCHI_DEXGRAPH_CONDITION_ASSERT__DATA_ATTR(data_attr)   do {    \
    if (!archi_pointer_attr_compatible(data.attr, (data_attr))) {       \
        ARCHI_ERROR_MESSAGE("condition data has incorrect type: %s",    \
                archi_error()->message);                                \
        return false; }                                                 \
} while (0)

#endif // _ARCHI_EXEC_EXE_CONDITION_DEF_H_

