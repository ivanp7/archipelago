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
 * @brief Context interface for directed execution graph nodes.
 */

#include "archi/exec/ctx/node.var.h"
#include "archi/exec/i/node.typ.h"
#include "archi/exec/i/node.fun.h"
#include "archi/exec/i/tag.def.h"
#include "archi/context/i/interface.def.h"
#include "archi_base/rcpointer.fun.h"
#include "archi_base/pointer.fun.h"
#include "archi_base/pointer.def.h"
#include "archi_base/tag.def.h"
#include "archi_base/util/plist.fun.h"
#include "archi_base/util/check.fun.h"

#include <string.h> // for strcmp()


struct archi_context_data__dexgraph_node {
    archi_rcpointer_t node;

    // References
    archi_rcpointer_t ref_name;
    archi_rcpointer_t ref_operation_func;
    archi_rcpointer_t ref_operation_data;
    archi_rcpointer_t ref_transition_func;
    archi_rcpointer_t ref_transition_data;
};

static
ARCHI_CONTEXT_INIT_FUNC(archi_context_init__dexgraph_node)
{
    // Parse parameters
    archi_rcpointer_t name = {0}, operation_data = {0}, transition_data = {0},
                      operation_func = ARCHI_POINTER_NULL_FUNCTION,
                      transition_func = ARCHI_POINTER_NULL_FUNCTION;
    {
        archi_plist_param_t parsed[] = {
            {.name = "name",
                .check = {archi_value_check__attr, (archi_pointer_attr_t[]){ARCHI_POINTER_ATTR__PDATA(0, char)}},
                .assign = {archi_plist_assign__rcpointer, ARCHI_SPAN(name), NULL}},
            {.name = "operation_func",
                .check = {archi_value_check__attr, (archi_pointer_attr_t[]){archi_pointer_attr__func(ARCHI_POINTER_FUNC_TAG__DEXGRAPH_OPERATION)}},
                .assign = {archi_plist_assign__rcpointer, ARCHI_SPAN(operation_func), NULL}},
            {.name = "operation_data",
                .check = {archi_value_check__attr, (archi_pointer_attr_t[]){archi_pointer_attr__cdata(0)}},
                .assign = {archi_plist_assign__rcpointer, ARCHI_SPAN(operation_data), NULL}},
            {.name = "transition_func",
                .check = {archi_value_check__attr, (archi_pointer_attr_t[]){archi_pointer_attr__func(ARCHI_POINTER_FUNC_TAG__DEXGRAPH_TRANSITION)}},
                .assign = {archi_plist_assign__rcpointer, ARCHI_SPAN(transition_func), NULL}},
            {.name = "transition_data",
                .check = {archi_value_check__attr, (archi_pointer_attr_t[]){archi_pointer_attr__cdata(0)}},
                .assign = {archi_plist_assign__rcpointer, ARCHI_SPAN(transition_data), NULL}},
            {0},
        };

        if (!archi_plist_parse(&params->n, true, parsed, false))
            return NULL;
    }

    ARCHI_POINTER_NULLIFY_EMPTY(name);

    // Construct the context
    ARCHI_CONTEXT_DATA_ALLOC(struct archi_context_data__dexgraph_node){
        .node = {
            .ptr = malloc(sizeof(archi_dexgraph_node_t)),
            .attr = ARCHI_POINTEE_MEM__DATA_WRITABLE |
                archi_pointer_attr__cdata(ARCHI_POINTER_DATA_TAG__DEXGRAPH_NODE),
        },
    };

    if (context_data->node.ptr == NULL)
    {
        ARCHI_ERROR_SET_CONST(ARCHI__EMEMORY, "couldn't allocate DEG node");
        goto failure;
    }

    // Initialize references
    if (!archi_rcpointer_claim(&name))
        goto failure;

    context_data->ref_name = name;

    if (!archi_rcpointer_claim(&operation_func))
        goto failure;

    context_data->ref_operation_func = operation_func;

    if (!archi_rcpointer_claim(&operation_data))
        goto failure;

    context_data->ref_operation_data = operation_data;

    if (!archi_rcpointer_claim(&transition_func))
        goto failure;

    context_data->ref_transition_func = transition_func;

    if (!archi_rcpointer_claim(&transition_data))
        goto failure;

    context_data->ref_transition_data = transition_data;

    // Initialize data
    archi_dexgraph_node_t *node = context_data->node.ptr;

    node->name = context_data->ref_name.cptr;
    node->operation.function = (archi_dexgraph_operation_func_t)context_data->ref_operation_func.fptr;
    node->operation.data = context_data->ref_operation_data.p;
    node->transition.function = (archi_dexgraph_transition_func_t)context_data->ref_transition_func.fptr;
    node->transition.data = context_data->ref_transition_data.p;

    return (archi_rcpointer_t*)context_data;

failure:
    archi_rcpointer_abandon(context_data->ref_name);
    archi_rcpointer_abandon(context_data->ref_operation_func);
    archi_rcpointer_abandon(context_data->ref_operation_data);
    archi_rcpointer_abandon(context_data->ref_transition_func);
    archi_rcpointer_abandon(context_data->ref_transition_data);

    free(context_data->node.ptr);
    free(context_data);

    return NULL;
}

static
ARCHI_CONTEXT_FINAL_FUNC(archi_context_final__dexgraph_node)
{
    ARCHI_CONTEXT_DATA_TYPE(struct archi_context_data__dexgraph_node);

    archi_rcpointer_abandon(context_data->ref_name);
    archi_rcpointer_abandon(context_data->ref_operation_func);
    archi_rcpointer_abandon(context_data->ref_operation_data);
    archi_rcpointer_abandon(context_data->ref_transition_func);
    archi_rcpointer_abandon(context_data->ref_transition_data);

    free(context_data->node.ptr);
    free(context_data);
}

static
ARCHI_CONTEXT_EVAL_FUNC(archi_context_eval__dexgraph_node)
{
    ARCHI_CONTEXT_DATA_TYPE(struct archi_context_data__dexgraph_node);

    archi_dexgraph_node_t *node = context_data->node.ptr;

    if (!call)
    {
        if (!strcmp(slot.name, "name"))
        {
            if (slot.num_indices != 0)
                ARCHI_CONTEXT_ERROR__NUM_SLOT_INDICES("%s", "0");

            ARCHI_CONTEXT_YIELD(context_data->ref_name);
        }
        else if (!strcmp(slot.name, "operation.function"))
        {
            if (slot.num_indices != 0)
                ARCHI_CONTEXT_ERROR__NUM_SLOT_INDICES("%s", "0");

            ARCHI_CONTEXT_YIELD(context_data->ref_operation_func);
        }
        else if (!strcmp(slot.name, "operation.data"))
        {
            if (slot.num_indices != 0)
                ARCHI_CONTEXT_ERROR__NUM_SLOT_INDICES("%s", "0");

            ARCHI_CONTEXT_YIELD(context_data->ref_operation_data);
        }
        else if (!strcmp(slot.name, "transition.function"))
        {
            if (slot.num_indices != 0)
                ARCHI_CONTEXT_ERROR__NUM_SLOT_INDICES("%s", "0");

            ARCHI_CONTEXT_YIELD(context_data->ref_transition_func);
        }
        else if (!strcmp(slot.name, "transition.data"))
        {
            if (slot.num_indices != 0)
                ARCHI_CONTEXT_ERROR__NUM_SLOT_INDICES("%s", "0");

            ARCHI_CONTEXT_YIELD(context_data->ref_transition_data);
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

            // Execute the graph
            archi_dexgraph_execute(node);
        }
        else
            ARCHI_CONTEXT_ERROR__SLOT_NAME();
    }
}

static
ARCHI_CONTEXT_SET_FUNC(archi_context_set__dexgraph_node)
{
    ARCHI_CONTEXT_ASSERT__NO_UNSET();
    ARCHI_CONTEXT_DATA_TYPE(struct archi_context_data__dexgraph_node);

    archi_dexgraph_node_t *node = context_data->node.ptr;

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

        node->name = value.cptr;
        context_data->ref_name = value;
    }
    else if (!strcmp(slot.name, "operation.function"))
    {
        if (slot.num_indices != 0)
            ARCHI_CONTEXT_ERROR__NUM_SLOT_INDICES("%s", "0");
        else if (!archi_pointer_attr_compatible(value.attr,
                    archi_pointer_attr__func(ARCHI_POINTER_FUNC_TAG__DEXGRAPH_OPERATION)))
        {
            ARCHI_ERROR_SET_CONST(ARCHI__ECONSTRAINT, "assigned value is not a DEG operation function");
            return;
        }

        if (!archi_rcpointer_replace(&value, context_data->ref_operation_func))
            return;

        node->operation.function = (archi_dexgraph_operation_func_t)value.fptr;
        context_data->ref_operation_func = value;
    }
    else if (!strcmp(slot.name, "operation.data"))
    {
        if (slot.num_indices != 0)
            ARCHI_CONTEXT_ERROR__NUM_SLOT_INDICES("%s", "0");
        else if (ARCHI_POINTER_TO_FUNCTION(value.attr))
        {
            ARCHI_ERROR_SET_CONST(ARCHI__ECONSTRAINT, "assigned value is not data");
            return;
        }

        if (!archi_rcpointer_replace(&value, context_data->ref_operation_data))
            return;

        node->operation.data = value.p;
        context_data->ref_operation_data = value;
    }
    else if (!strcmp(slot.name, "transition.function"))
    {
        if (slot.num_indices != 0)
            ARCHI_CONTEXT_ERROR__NUM_SLOT_INDICES("%s", "0");
        else if (!archi_pointer_attr_compatible(value.attr,
                    archi_pointer_attr__func(ARCHI_POINTER_FUNC_TAG__DEXGRAPH_TRANSITION)))
        {
            ARCHI_ERROR_SET_CONST(ARCHI__ECONSTRAINT, "assigned value is not a DEG transition function");
            return;
        }

        if (!archi_rcpointer_replace(&value, context_data->ref_transition_func))
            return;

        node->transition.function = (archi_dexgraph_transition_func_t)value.fptr;
        context_data->ref_transition_func = value;
    }
    else if (!strcmp(slot.name, "transition.data"))
    {
        if (slot.num_indices != 0)
            ARCHI_CONTEXT_ERROR__NUM_SLOT_INDICES("%s", "0");
        else if (ARCHI_POINTER_TO_FUNCTION(value.attr))
        {
            ARCHI_ERROR_SET_CONST(ARCHI__ECONSTRAINT, "assigned value is not data");
            return;
        }

        if (!archi_rcpointer_replace(&value, context_data->ref_transition_data))
            return;

        node->transition.data = value.p;
        context_data->ref_transition_data = value;
    }
    else
        ARCHI_CONTEXT_ERROR__SLOT_NAME();
}

const archi_context_interface_t
archi_context_interface__dexgraph_node = {
    .init_fn = archi_context_init__dexgraph_node,
    .final_fn = archi_context_final__dexgraph_node,
    .eval_fn = archi_context_eval__dexgraph_node,
    .set_fn = archi_context_set__dexgraph_node,
};

