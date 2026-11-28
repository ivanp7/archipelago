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
 * @brief Operations with directed execution graph nodes.
 */

#include "archi/exec/i/node.fun.h"
#include "archi/exec/i/node.typ.h"
#include "archi/exec/i/operation.fun.h"
#include "archi/exec/i/transition.fun.h"
#include "archi_base/error.fun.h"
#include "archi_base/error.def.h"


const archi_dexgraph_node_t*
archi_dexgraph_execute_node(
        const archi_dexgraph_node_t *node)
{
    if (node == NULL)
        return NULL;

    ARCHI_ERROR_RESET();

    // Execute the node operation
    archi_dexgraph_operation_call(node->operation);
    if (archi_error()->code != 0)
        return node;

    // Execute the node transition
    return archi_dexgraph_transition_target(node->transition);
}

void
archi_dexgraph_execute(
        const archi_dexgraph_node_t *node)
{
    ARCHI_ERROR_RESET();

    while (node != NULL)
    {
        const archi_dexgraph_node_t *successor = archi_dexgraph_execute_node(node);

        if (archi_error()->code == 0)
            node = successor;
        else
        {
            if (node->name != NULL)
                ARCHI_ERROR_MESSAGE("DEG node \"%s\" -> %s", node->name, archi_error()->message);
            else
                ARCHI_ERROR_MESSAGE("DEG -> %s", archi_error()->message);

            break;
        }
    }
}

