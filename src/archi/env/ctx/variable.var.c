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
 * @brief Context interface for environment variables.
 */

#include "archi/env/ctx/variable.var.h"
#include "archi/env/i/variable.fun.h"
#include "archi/context/i/interface.def.h"
#include "archi_base/rcpointer.fun.h"
#include "archi_base/pointer.fun.h"
#include "archi_base/pointer.def.h"
#include "archi_base/ref_count.fun.h"
#include "archi_base/util/plist.fun.h"
#include "archi_base/util/check.fun.h"

#include <stdlib.h> // for malloc(), free()
#include <string.h> // for strcmp(), strlen()
#include <stdbool.h>


static
ARCHI_CONTEXT_INIT_FUNC(archi_context_init__env_variable)
{
    // Parse parameters
    archi_rcpointer_t default_value = {.attr = ARCHI_POINTER_ATTR__PDATA(0, char)};
    {
        archi_plist_param_t parsed[] = {
            {.name = "default_value",
                .check = {archi_value_check__attr, (archi_pointer_attr_t[]){ARCHI_POINTER_ATTR__PDATA(0, char)}},
                .assign = {archi_plist_assign__rcpointer, ARCHI_SPAN(default_value), NULL}},
            {0},
        };

        if (!archi_plist_parse(&params->n, true, parsed, false))
            return NULL;
    }

    ARCHI_POINTER_NULLIFY_EMPTY(default_value);

    // Construct the context
    ARCHI_CONTEXT_DATA_ALLOC(archi_rcpointer_t){0};

    if (!archi_rcpointer_claim(&default_value))
    {
        free(context_data);
        return NULL;
    }

    *context_data = default_value;

    return context_data;
}

static
ARCHI_CONTEXT_FINAL_FUNC(archi_context_final__env_variable)
{
    archi_rcpointer_abandon(*context);
    free(context);
}

static
ARCHI_CONTEXT_EVAL_FUNC(archi_context_eval__env_variable)
{
    ARCHI_CONTEXT_ASSERT__NO_CALLS();

    if (slot.num_indices != 0)
        ARCHI_CONTEXT_ERROR__NUM_SLOT_INDICES("%s", "0");

    archi_rcpointer_t value = *context; // default value

    ARCHI_ERROR_RESET();
    char *env_var = archi_env_get(slot.name);

    if (archi_error()->code != 0)
        return;

    if (env_var != NULL)
    {
        value = (archi_rcpointer_t){
            .ptr = env_var,
            .attr = ARCHI_POINTEE_MEM__DATA_WRITABLE |
                ARCHI_POINTER_ATTR__PDATA(strlen(env_var) + 1, char),
            .ref_count = archi_refcount_alloc(free, env_var),
        };

        if (value.ref_count == NULL)
        {
            free(env_var);

            ARCHI_ERROR_SET_CONST(ARCHI__EMEMORY, "couldn't allocate reference counter");
            return;
        }
    }

    ARCHI_CONTEXT_YIELD(value);

    if (env_var != NULL)
        archi_refcount_decrement(value.ref_count); // abandon ownership
}

static
ARCHI_CONTEXT_SET_FUNC(archi_context_set__env_variable)
{
    ARCHI_CONTEXT_ASSERT__NO_UNSET();

    if (!strcmp(slot.name, "default_value"))
    {
        if (slot.num_indices != 0)
            ARCHI_CONTEXT_ERROR__NUM_SLOT_INDICES("%s", "0");
        else if (!archi_pointer_attr_compatible(value.attr,
                    ARCHI_POINTER_ATTR__PDATA(0, char)))
        {
            ARCHI_ERROR_SET_CONST(ARCHI__ECONSTRAINT, "assigned value is not a string");
            return;
        }

        ARCHI_POINTER_NULLIFY_EMPTY(value);

        if (!archi_rcpointer_replace(&value, *context))
            return;

        *context = value;
    }
    else
        ARCHI_CONTEXT_ERROR__SLOT_NAME();
}

const archi_context_interface_t
archi_context_interface__env_variable = {
    .init_fn = archi_context_init__env_variable,
    .final_fn = archi_context_final__env_variable,
    .eval_fn = archi_context_eval__env_variable,
    .set_fn = archi_context_set__env_variable,
};

