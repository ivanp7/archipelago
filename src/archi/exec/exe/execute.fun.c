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
 * @brief Operation functions for executing directed execution graphs.
 */

#include "archi/exec/exe/execute.fun.h"
#include "archi/exec/i/operation.def.h"
#include "archi/exec/i/node.fun.h"
#include "archi/exec/i/tag.def.h"


ARCHI_DEXGRAPH_OPERATION_FUNC(archi_dexgraph_op__execute)
{
    ARCHI_DEXGRAPH_OPERATION_ASSERT__DATA_ATTR(
            archi_pointer_attr__cdata(ARCHI_POINTER_DATA_TAG__DEXGRAPH_NODE));

    archi_dexgraph_execute(data.cptr);
}

