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
 * @brief Context interface for lock-free queues.
 */

#include "archi/thread/ctx/lfqueue.var.h"
#include "archi/thread/i/lfqueue.fun.h"
#include "archi/thread/i/tag.def.h"
#include "archi/context/i/interface.def.h"
#include "archi_base/pointer.fun.h"
#include "archi_base/pointer.def.h"
#include "archi_base/util/plist.fun.h"
#include "archi_base/util/check.fun.h"

#include <stdlib.h> // for malloc(), free()
#include <string.h> // for strcmp()
#include <stdalign.h>


static
ARCHI_CONTEXT_INIT_FUNC(archi_context_init__thread_lfqueue)
{
    // Parse parameters
    archi_thread_lfqueue_alloc_params_t lfqueue_alloc_params = {0};
    {
        archi_plist_param_t parsed[] = {
            {.name = "params",
                .check = {archi_value_check__attr, (archi_pointer_attr_t[]){ARCHI_POINTER_ATTR__PDATA(1, archi_thread_lfqueue_alloc_params_t)}},
                .assign = {archi_plist_assign__value, ARCHI_SPAN(lfqueue_alloc_params), NULL}},
            {.name = "capacity",
                .check = {archi_value_check__attr, (archi_pointer_attr_t[]){ARCHI_POINTER_ATTR__PDATA(1, size_t)}},
                .assign = {archi_plist_assign__value, ARCHI_SPAN(lfqueue_alloc_params.capacity), NULL}},
            {.name = "elt_size",
                .check = {archi_value_check__attr, (archi_pointer_attr_t[]){ARCHI_POINTER_ATTR__PDATA(1, size_t)}},
                .assign = {archi_plist_assign__value, ARCHI_SPAN(lfqueue_alloc_params.elt_size), NULL}},
            {0},
        };

        if (!archi_plist_parse(&params->n, true, parsed, false))
            return NULL;
    }

    // Construct the context
    ARCHI_CONTEXT_DATA_ALLOC(archi_rcpointer_t){
        .attr = ARCHI_POINTEE_MEM__DATA_GENERIC |
            archi_pointer_attr__cdata(ARCHI_POINTER_DATA_TAG__THREAD_LFQUEUE),
    };

    archi_thread_lfqueue_t lfqueue = archi_thread_lfqueue_alloc(lfqueue_alloc_params);
    if (lfqueue == NULL)
    {
        free(context_data);
        return NULL;
    }

    context_data->ptr = lfqueue;

    return context_data;
}

static
ARCHI_CONTEXT_FINAL_FUNC(archi_context_final__thread_lfqueue)
{
    archi_thread_lfqueue_free(context->ptr);
    free(context);
}

static
ARCHI_CONTEXT_EVAL_FUNC(archi_context_eval__thread_lfqueue)
{
    ARCHI_CONTEXT_ASSERT__NO_CALLS();

    if (!strcmp(slot.name, "capacity"))
    {
        if (slot.num_indices != 0)
            ARCHI_CONTEXT_ERROR__NUM_SLOT_INDICES("%s", "0");

        size_t capacity = archi_thread_lfqueue_capacity(context->ptr);

        archi_rcpointer_t value = {
            .ptr = &capacity,
            .attr = ARCHI_POINTEE_MEM__DATA_TRANSIENT |
                ARCHI_POINTER_ATTR__PDATA(1, size_t),
        };

        ARCHI_CONTEXT_YIELD(value);
    }
    else if (!strcmp(slot.name, "elt_size"))
    {
        if (slot.num_indices != 0)
            ARCHI_CONTEXT_ERROR__NUM_SLOT_INDICES("%s", "0");

        size_t element_size = archi_thread_lfqueue_elt_size(context->ptr);

        archi_rcpointer_t value = {
            .ptr = &element_size,
            .attr = ARCHI_POINTEE_MEM__DATA_TRANSIENT |
                ARCHI_POINTER_ATTR__PDATA(1, size_t),
        };

        ARCHI_CONTEXT_YIELD(value);
    }
    else
        ARCHI_CONTEXT_ERROR__SLOT_NAME();
}

const archi_context_interface_t
archi_context_interface__thread_lfqueue = {
    .init_fn = archi_context_init__thread_lfqueue,
    .final_fn = archi_context_final__thread_lfqueue,
    .eval_fn = archi_context_eval__thread_lfqueue,
};

