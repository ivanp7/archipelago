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
 * @brief Context interface for timers.
 */

#include "archi/timer/ctx/timer.var.h"
#include "archi/timer/i/timer.fun.h"
#include "archi/timer/i/tag.def.h"
#include "archi/context/i/interface.def.h"
#include "archi_base/pointer.fun.h"
#include "archi_base/pointer.def.h"
#include "archi_base/util/plist.fun.h"
#include "archi_base/util/check.fun.h"
#include "archi_base/util/string.fun.h"

#include <stdlib.h> // for malloc(), free()
#include <string.h> // for strcmp()


static
ARCHI_CONTEXT_INIT_FUNC(archi_context_init__timer)
{
    // Parse parameters
    const char *name = NULL;
    {
        archi_plist_param_t parsed[] = {
            {.name = "name",
                .check = {archi_value_check__attr, (archi_pointer_attr_t[]){ARCHI_POINTER_ATTR__PDATA(0, char)}},
                .assign = {archi_plist_assign__dptr_n, ARCHI_SPAN(name), NULL}},
            {0},
        };

        if (!archi_plist_parse(&params->n, true, parsed, false))
            return NULL;
    }

    // Construct the context
    ARCHI_CONTEXT_DATA_ALLOC(archi_rcpointer_t){
        .attr = ARCHI_POINTEE_MEM__DATA_GENERIC |
            archi_pointer_attr__cdata(ARCHI_POINTER_DATA_TAG__TIMER),
    };

    archi_timer_t timer = archi_timer_alloc(name);
    if (timer == NULL)
    {
        free(context_data);

        ARCHI_ERROR_SET_CONST(ARCHI__EMEMORY, "couldn't allocate timer");
        return NULL;
    }

    context_data->ptr = timer;

    return context_data;
}

static
ARCHI_CONTEXT_FINAL_FUNC(archi_context_final__timer)
{
    archi_timer_free(context->ptr);
    free(context);
}

static
ARCHI_CONTEXT_EVAL_FUNC(archi_context_eval__timer)
{
    if (!call)
    {
        if (!strcmp(slot.name, "name"))
        {
            if (slot.num_indices != 0)
                ARCHI_CONTEXT_ERROR__NUM_SLOT_INDICES("%s", "0");

            const char *name = archi_timer_name(context->ptr);

            archi_rcpointer_t value = {
                .cptr = name,
                .attr = ARCHI_POINTEE_MEM__DATA_GENERIC |
                    ARCHI_POINTER_ATTR__PDATA(archi_string_size(name), char),
            };

            ARCHI_CONTEXT_YIELD(value);
        }
        else
            ARCHI_CONTEXT_ERROR__SLOT_NAME();
    }
    else
    {
        if (!strcmp(slot.name, "start"))
        {
            if (slot.num_indices != 0)
                ARCHI_CONTEXT_ERROR__NUM_SLOT_INDICES("%s", "0");

            ARCHI_CONTEXT_ASSERT__CALL_NO_PARAMS();

            archi_timer_start(context->ptr);
        }
        else if (!strcmp(slot.name, "stop"))
        {
            if (slot.num_indices != 0)
                ARCHI_CONTEXT_ERROR__NUM_SLOT_INDICES("%s", "0");

            ARCHI_CONTEXT_ASSERT__CALL_NO_PARAMS();

            archi_timer_stop(context->ptr);
        }
        else if (!strcmp(slot.name, "reset"))
        {
            if (slot.num_indices != 0)
                ARCHI_CONTEXT_ERROR__NUM_SLOT_INDICES("%s", "0");

            ARCHI_CONTEXT_ASSERT__CALL_NO_PARAMS();

            archi_timer_reset(context->ptr);
        }
        else
            ARCHI_CONTEXT_ERROR__SLOT_NAME();
    }
}

const archi_context_interface_t
archi_context_interface__timer = {
    .init_fn = archi_context_init__timer,
    .final_fn = archi_context_final__timer,
    .eval_fn = archi_context_eval__timer,
};

