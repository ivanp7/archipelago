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
 * @brief Transition functions for branching in directed execution graphs.
 */

#include "archi/exec/exe/branch.fun.h"
#include "archi/exec/exe/branch.typ.h"
#include "archi/exec/exe/tag.def.h"
#include "archi/exec/i/transition.def.h"


ARCHI_DEXGRAPH_TRANSITION_FUNC(archi_dexgraph_transition__branch)
{
    ARCHI_DEXGRAPH_TRANSITION_ASSERT__DATA_ATTR(
            archi_pointer_attr__cdata(ARCHI_POINTER_DATA_TAG__DEXGRAPH_TRANSITION_DATA__BRANCH));

    const archi_dexgraph_transition_data__branch_t *branch = data.cptr;

    if (branch == NULL)
    {
        ARCHI_ERROR_SET_CONST(ARCHI__ECONSTRAINT, "branch description is NULL");
        return NULL;
    }
    else if (branch->function == NULL)
    {
        ARCHI_ERROR_SET_CONST(ARCHI__ECONSTRAINT, "branch condition function is NULL");
        return NULL;
    }

    ARCHI_ERROR_RESET();
    /**********************************************/
    bool condition = branch->function(branch->data);
    /**********************************************/

    if (archi_error()->code != 0)
        return NULL;

    return branch->target[condition];
}

