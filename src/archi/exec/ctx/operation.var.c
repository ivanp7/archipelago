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
 * @brief Context interface for directed execution graph operation sequences.
 */

#include "archi/exec/ctx/operation.var.h"
#include "archi/exec/i/operation.fun.h"
#include "archi/exec/i/tag.def.h"
#include "archi/context/i/interface.def.h"
#include "archi_base/rcpointer.fun.h"
#include "archi_base/pointer.fun.h"
#include "archi_base/pointer.def.h"
#include "archi_base/tag.def.h"
#include "archi_base/util/plist.fun.h"
#include "archi_base/util/check.fun.h"

#include <string.h> // for strcmp()


struct archi_context_data__dexgraph_operation_seq {
    archi_rcpointer_t sequence;

    // References
    archi_rcpointer_t ref_name;
    archi_rcpointer_t *ref_function;
    archi_rcpointer_t *ref_data;
};

static
ARCHI_CONTEXT_INIT_FUNC(archi_context_init__dexgraph_operation_seq)
{
    // Parse parameters
    archi_rcpointer_t name = {0};
    size_t sequence_length = 0;
    {
        archi_plist_param_t parsed[] = {
            {.name = "name",
                .check = {archi_value_check__attr, (archi_pointer_attr_t[]){ARCHI_POINTER_ATTR__PDATA(0, char)}},
                .assign = {archi_plist_assign__rcpointer, ARCHI_SPAN(name), NULL}},
            {.name = "length",
                .check = {archi_value_check__attr, (archi_pointer_attr_t[]){ARCHI_POINTER_ATTR__PDATA(1, size_t)}},
                .assign = {archi_plist_assign__value, ARCHI_SPAN(sequence_length), NULL}},
            {0},
        };

        if (!archi_plist_parse(&params->n, true, parsed, false))
            return NULL;
    }

    ARCHI_POINTER_NULLIFY_EMPTY(name);

    // Construct the context
    ARCHI_CONTEXT_DATA_ALLOC(struct archi_context_data__dexgraph_operation_seq){
        .sequence = {
            .ptr = archi_dexgraph_operation_seq_alloc(sequence_length),
            .attr = ARCHI_POINTEE_MEM__DATA_WRITABLE |
                archi_pointer_attr__cdata(ARCHI_POINTER_DATA_TAG__DEXGRAPH_OPERATION_SEQ),
        },
    };

    if (context_data->sequence.ptr == NULL)
    {
        ARCHI_ERROR_SET_CONST(ARCHI__EMEMORY, "couldn't allocate DEG operation sequence (length = %zu)",
                sequence_length);
        goto failure;
    }

    // Initialize references
    if (sequence_length != 0)
    {
        context_data->ref_function = malloc(sizeof(*context_data->ref_function) * sequence_length);
        if (context_data->ref_function == NULL)
        {
            ARCHI_ERROR_SET_CONST(ARCHI__EMEMORY, "couldn't allocate array of references to operation functions (length = %zu)",
                    sequence_length);
            goto failure;
        }

        context_data->ref_data = malloc(sizeof(*context_data->ref_data) * sequence_length);
        if (context_data->ref_data == NULL)
        {
            ARCHI_ERROR_SET_CONST(ARCHI__EMEMORY, "couldn't allocate array of references to data of operation functions (length = %zu)",
                    sequence_length);
            goto failure;
        }

        for (size_t i = 0; i < sequence_length; i++)
        {
            context_data->ref_function[i] = (archi_rcpointer_t){0};
            context_data->ref_data[i] = (archi_rcpointer_t){0};
        }
    }

    if (!archi_rcpointer_claim(&name))
        goto failure;

    context_data->ref_name = name;

    // Initialize data
    archi_dexgraph_operation_seq_t *sequence = context_data->sequence.ptr;

    sequence->name = context_data->ref_name.cptr;

    return (archi_rcpointer_t*)context_data;

failure:
    archi_rcpointer_abandon(context_data->ref_name);

    archi_dexgraph_operation_seq_free(context_data->sequence.ptr);

    free(context_data->ref_function);
    free(context_data->ref_data);
    free(context_data);

    return NULL;
}

static
ARCHI_CONTEXT_FINAL_FUNC(archi_context_final__dexgraph_operation_seq)
{
    ARCHI_CONTEXT_DATA_TYPE(struct archi_context_data__dexgraph_operation_seq);

    archi_dexgraph_operation_seq_t *sequence = context_data->sequence.ptr;

    for (size_t i = 0; i < sequence->length; i++)
    {
        archi_rcpointer_abandon(context_data->ref_function[i]);
        archi_rcpointer_abandon(context_data->ref_data[i]);
    }

    archi_rcpointer_abandon(context_data->ref_name);

    archi_dexgraph_operation_seq_free(sequence);

    free(context_data->ref_function);
    free(context_data->ref_data);
    free(context_data);
}

static
ARCHI_CONTEXT_EVAL_FUNC(archi_context_eval__dexgraph_operation_seq)
{
    ARCHI_CONTEXT_DATA_TYPE(struct archi_context_data__dexgraph_operation_seq);

    archi_dexgraph_operation_seq_t *sequence = context_data->sequence.ptr;

    if (!call)
    {
        if (!strcmp(slot.name, "name"))
        {
            if (slot.num_indices != 0)
                ARCHI_CONTEXT_ERROR__NUM_SLOT_INDICES("%s", "0");

            ARCHI_CONTEXT_YIELD(context_data->ref_name);
        }
        else if (!strcmp(slot.name, "length"))
        {
            if (slot.num_indices != 0)
                ARCHI_CONTEXT_ERROR__NUM_SLOT_INDICES("%s", "0");

            size_t sequence_length = sequence->length;

            archi_rcpointer_t value = {
                .ptr = &sequence_length,
                .attr = ARCHI_POINTEE_MEM__DATA_TRANSIENT |
                    ARCHI_POINTER_ATTR__PDATA(1, size_t),
            };

            ARCHI_CONTEXT_YIELD(value);
        }
        else if (!strcmp(slot.name, "function"))
        {
            if (slot.num_indices != 1)
                ARCHI_CONTEXT_ERROR__NUM_SLOT_INDICES("%s", "1");

            archi_context_slot_index_t index = slot.index[0];
            if ((index < 0) || ((size_t)index >= sequence->length))
                ARCHI_CONTEXT_ERROR__SLOT_INDEX(0, "[%s; %zu)", "0", sequence->length);

            ARCHI_CONTEXT_YIELD(context_data->ref_function[index]);
        }
        else if (!strcmp(slot.name, "data"))
        {
            if (slot.num_indices != 1)
                ARCHI_CONTEXT_ERROR__NUM_SLOT_INDICES("%s", "1");

            archi_context_slot_index_t index = slot.index[0];
            if ((index < 0) || ((size_t)index >= sequence->length))
                ARCHI_CONTEXT_ERROR__SLOT_INDEX(0, "[%s; %zu)", "0", sequence->length);

            ARCHI_CONTEXT_YIELD(context_data->ref_data[index]);
        }
        else
            ARCHI_CONTEXT_ERROR__SLOT_NAME();
    }
    else
    {
        if (!strcmp(slot.name, "execute"))
        {
            if (slot.num_indices != 0)
                ARCHI_CONTEXT_ERROR__NUM_SLOT_INDICES("%s", "0");

            ARCHI_CONTEXT_ASSERT__CALL_NO_PARAMS();

            // Execute the operation sequence
            archi_dexgraph_operation_seq_call(sequence);
        }
        else
            ARCHI_CONTEXT_ERROR__SLOT_NAME();
    }
}

static
ARCHI_CONTEXT_SET_FUNC(archi_context_set__dexgraph_operation_seq)
{
    ARCHI_CONTEXT_ASSERT__NO_UNSET();
    ARCHI_CONTEXT_DATA_TYPE(struct archi_context_data__dexgraph_operation_seq);

    archi_dexgraph_operation_seq_t *sequence = context_data->sequence.ptr;

    if (!strcmp(slot.name, "name"))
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

        if (!archi_rcpointer_replace(&value, context_data->ref_name))
            return;

        sequence->name = value.cptr;
        context_data->ref_name = value;
    }
    else if (!strcmp(slot.name, "function"))
    {
        if (slot.num_indices != 1)
            ARCHI_CONTEXT_ERROR__NUM_SLOT_INDICES("%s", "1");
        else if (!archi_pointer_attr_compatible(value.attr,
                    archi_pointer_attr__func(ARCHI_POINTER_FUNC_TAG__DEXGRAPH_OPERATION)))
        {
            ARCHI_ERROR_SET_CONST(ARCHI__ECONSTRAINT, "assigned value is not a DEG operation function");
            return;
        }

        archi_context_slot_index_t index = slot.index[0];
        if ((index < 0) || ((size_t)index >= sequence->length))
            ARCHI_CONTEXT_ERROR__SLOT_INDEX(0, "[%s; %zu)", "0", sequence->length);

        if (!archi_rcpointer_replace(&value, context_data->ref_function[index]))
            return;

        sequence->operation[index].function = (archi_dexgraph_operation_func_t)value.fptr;
        context_data->ref_function[index] = value;
    }
    else if (!strcmp(slot.name, "data"))
    {
        if (slot.num_indices != 1)
            ARCHI_CONTEXT_ERROR__NUM_SLOT_INDICES("%s", "1");
        else if (ARCHI_POINTER_TO_FUNCTION(value.attr))
        {
            ARCHI_ERROR_SET_CONST(ARCHI__ECONSTRAINT, "assigned value is not data");
            return;
        }

        archi_context_slot_index_t index = slot.index[0];
        if ((index < 0) || ((size_t)index >= sequence->length))
            ARCHI_CONTEXT_ERROR__SLOT_INDEX(0, "[%s; %zu)", "0", sequence->length);

        if (!archi_rcpointer_replace(&value, context_data->ref_data[index]))
            return;

        sequence->operation[index].data = value.p;
        context_data->ref_data[index] = value;
    }
    else
        ARCHI_CONTEXT_ERROR__SLOT_NAME();
}

const archi_context_interface_t
archi_context_interface__dexgraph_operation_seq = {
    .init_fn = archi_context_init__dexgraph_operation_seq,
    .final_fn = archi_context_final__dexgraph_operation_seq,
    .eval_fn = archi_context_eval__dexgraph_operation_seq,
    .set_fn = archi_context_set__dexgraph_operation_seq,
};

