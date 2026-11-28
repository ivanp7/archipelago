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
 * @brief Context interface for hashmaps.
 */

#include "archi/hashmap/ctx/hashmap.var.h"
#include "archi/hashmap/i/hashmap.fun.h"
#include "archi/hashmap/i/tag.def.h"
#include "archi/context/i/interface.def.h"
#include "archi_base/pointer.fun.h"
#include "archi_base/pointer.def.h"
#include "archi_base/util/plist.fun.h"
#include "archi_base/util/check.fun.h"

#include <stdlib.h> // for malloc(), free()
#include <string.h> // for strcmp()


static
ARCHI_CONTEXT_INIT_FUNC(archi_context_init__hashmap)
{
    // Parse parameters
    archi_hashmap_alloc_params_t hashmap_alloc_params = {0};
    {
        archi_plist_param_t parsed[] = {
            {.name = "params",
                .check = {archi_value_check__attr, (archi_pointer_attr_t[]){ARCHI_POINTER_ATTR__PDATA(1, archi_hashmap_alloc_params_t)}},
                .assign = {archi_plist_assign__value, ARCHI_SPAN(hashmap_alloc_params), NULL}},
            {.name = "capacity",
                .check = {archi_value_check__attr, (archi_pointer_attr_t[]){ARCHI_POINTER_ATTR__PDATA(1, size_t)}},
                .assign = {archi_plist_assign__value, ARCHI_SPAN(hashmap_alloc_params.capacity), NULL}},
            {0},
        };

        if (!archi_plist_parse(&params->n, true, parsed, false))
            return NULL;
    }

    // Construct the context
    ARCHI_CONTEXT_DATA_ALLOC(archi_rcpointer_t){
        .attr = ARCHI_POINTEE_MEM__DATA_GENERIC |
            archi_pointer_attr__cdata(ARCHI_POINTER_DATA_TAG__HASHMAP),
    };

    archi_hashmap_t hashmap = archi_hashmap_alloc(NULL, hashmap_alloc_params);
    if (hashmap == NULL)
    {
        free(context_data);
        return NULL;
    }

    context_data->ptr = hashmap;

    return context_data;
}

static
ARCHI_CONTEXT_FINAL_FUNC(archi_context_final__hashmap)
{
    archi_hashmap_free(context->ptr);
    free(context);
}

static
ARCHI_CONTEXT_EVAL_FUNC(archi_context_eval__hashmap)
{
    ARCHI_CONTEXT_ASSERT__NO_CALLS();

    if (slot.num_indices != 0)
        ARCHI_CONTEXT_ERROR__NUM_SLOT_INDICES("%s", "0");

    archi_rcpointer_t value = {0};

    ARCHI_ERROR_RESET();
    bool success = archi_hashmap_get(context->ptr, slot.name, &value);

    if (!success)
    {
        if (archi_error()->code == 0)
            ARCHI_ERROR_SET_CONST(ARCHI__EKEY, "key '%s' not found", slot.name);
        return;
    }

    ARCHI_CONTEXT_YIELD(value);
}

static
ARCHI_CONTEXT_SET_FUNC(archi_context_set__hashmap)
{
    if (slot.num_indices != 0)
        ARCHI_CONTEXT_ERROR__NUM_SLOT_INDICES("%s", "0");

    if (!unset)
    {
        archi_hashmap_set_params_t params = {
            .insertion_allowed = true,
            .update_allowed = true,
        };
        archi_hashmap_set(context->ptr, slot.name, value, params);
    }
    else
    {
        archi_hashmap_unset_params_t params = {0};
        archi_hashmap_unset(context->ptr, slot.name, params);
    }
}

const archi_context_interface_t
archi_context_interface__hashmap = {
    .init_fn = archi_context_init__hashmap,
    .final_fn = archi_context_final__hashmap,
    .eval_fn = archi_context_eval__hashmap,
    .set_fn = archi_context_set__hashmap,
};

