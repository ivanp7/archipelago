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
 * @brief Context interface for parameter lists.
 */

#include "archi/context/ctx/plist.var.h"
#include "archi/context/i/interface.def.h"
#include "archi_base/krcvlist.fun.h"
#include "archi_base/kvlist.fun.h"
#include "archi_base/rcpointer.fun.h"
#include "archi_base/pointer.fun.h"
#include "archi_base/pointer.def.h"
#include "archi_base/ref_count.fun.h"
#include "archi_base/tag.def.h"

#include <stdlib.h> // for malloc(), free()
#include <string.h> // for strcmp()


static
archi_krcvlist_t*
archi_context_parameters_copy(
        const archi_krcvlist_t *params,
        archi_krcvlist_t *base)
{
    if (params == NULL)
        return NULL;

    // Copy the parameter list
    archi_krcvlist_t *head, *tail;
    head = archi_krcvlist_copy(params, &tail);
    if (head == NULL)
    {
        ARCHI_ERROR_SET_CONST(ARCHI__EMEMORY, "couldn't allocate parameter list copy");
        return NULL;
    }

    // Increment reference counters of values, copy transient memory
    for (archi_krcvlist_t *node = head; node != NULL; node = (archi_krcvlist_t*)node->n.next)
    {
        archi_rcpointer_t value = ARCHI_KRCVLIST_RCPOINTER(node);

        if (!archi_rcpointer_claim(&value))
        {
            // Failed to copy memory, undo the work
            for (const archi_krcvlist_t *node2 = head; node2 != node; node2 = (archi_krcvlist_t*)node2->n.next)
                archi_refcount_decrement(node2->ref_count);

            archi_krcvlist_free(head, false);
            return NULL;
        }

        ARCHI_KRCVLIST_SET_RCPOINTER(node, value);
    }

    if (tail != NULL)
        tail->n.next = (archi_kvlist_t*)base;

    return head;
}

static
ARCHI_CONTEXT_INIT_FUNC(archi_context_init__plist)
{
    // Construct the context
    ARCHI_CONTEXT_DATA_ALLOC(archi_rcpointer_t){
        .attr = ARCHI_POINTEE_MEM__DATA_GENERIC |
            archi_pointer_attr__cdata(ARCHI_POINTER_DATA_TAG__KRCVLIST),
    };

    context_data->ptr = archi_context_parameters_copy(params, NULL);
    if ((context_data->ptr == NULL) && (params != NULL))
    {
        free(context_data);
        return NULL;
    }

    return context_data;
}

static
ARCHI_CONTEXT_FINAL_FUNC(archi_context_final__plist)
{
    archi_krcvlist_free(context->ptr, true);
    free(context);
}

static
ARCHI_CONTEXT_EVAL_FUNC(archi_context_eval__plist)
{
    if (!call)
    {
        if (slot.num_indices != 0)
            ARCHI_CONTEXT_ERROR__NUM_SLOT_INDICES("%s", "0");

        const archi_krcvlist_t *node = (archi_krcvlist_t*)archi_kvlist_find(
                context->ptr, slot.name, NULL, NULL);
        if (node == NULL)
        {
            ARCHI_ERROR_SET_CONST(ARCHI__EKEY, "key '%s' isn't in the list", slot.name);
            return;
        }

        ARCHI_CONTEXT_YIELD(ARCHI_KRCVLIST_RCPOINTER(node));
    }
    else
    {
        if (!strcmp(slot.name, ""))
        {
            if (slot.num_indices != 0)
                ARCHI_CONTEXT_ERROR__NUM_SLOT_INDICES("%s", "0");

            archi_krcvlist_t *copy = archi_context_parameters_copy(params, context->ptr);
            if ((copy == NULL) && (params != NULL))
                return;

            // Update context pointer and attributes
            context->ptr = copy;
            context->attr = ARCHI_POINTEE_MEM__DATA_GENERIC |
                archi_pointer_attr__cdata(ARCHI_POINTER_DATA_TAG__KRCVLIST);
        }
        else
            ARCHI_CONTEXT_ERROR__SLOT_NAME();
    }
}

static
ARCHI_CONTEXT_SET_FUNC(archi_context_set__plist)
{
    ARCHI_CONTEXT_ASSERT__NO_UNSET();

    if (slot.num_indices != 0)
        ARCHI_CONTEXT_ERROR__NUM_SLOT_INDICES("%s", "0");

    // Increment reference counter of the new value or copy its memory
    if (!archi_rcpointer_claim(&value))
        return;

    // Find node with the specified key
    archi_krcvlist_t *node = (archi_krcvlist_t*)archi_kvlist_find(
            context->ptr, slot.name, NULL, NULL);

    if (node == NULL)
    {
        // Create new node
        node = archi_krcvlist_node_alloc(slot.name);
        if (node == NULL)
        {
            archi_rcpointer_abandon(value);

            ARCHI_ERROR_SET_CONST(ARCHI__EMEMORY, "couldn't allocate key-value list node");
            return;
        }

        node->n.next = context->ptr;
        ARCHI_KRCVLIST_SET_RCPOINTER(node, value);

        // Update context pointer and attributes
        context->ptr = node;
        context->attr = ARCHI_POINTEE_MEM__DATA_GENERIC |
            archi_pointer_attr__cdata(ARCHI_POINTER_DATA_TAG__KRCVLIST);
    }
    else
    {
        archi_refcount_decrement(node->ref_count);
        ARCHI_KRCVLIST_SET_RCPOINTER(node, value);
    }
}

const archi_context_interface_t
archi_context_interface__plist = {
    .init_fn = archi_context_init__plist,
    .final_fn = archi_context_final__plist,
    .eval_fn = archi_context_eval__plist,
    .set_fn = archi_context_set__plist,
};

