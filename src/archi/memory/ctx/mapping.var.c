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
 * @brief Context interface for memory mapping objects.
 */

#include "archi/memory/ctx/mapping.var.h"
#include "archi/memory/i/interface.fun.h"
#include "archi/memory/i/tag.def.h"
#include "archi/context/i/interface.def.h"
#include "archi_base/pointer.fun.h"
#include "archi_base/pointer.def.h"
#include "archi_base/util/plist.fun.h"
#include "archi_base/util/check.fun.h"

#include <stdlib.h> // for malloc(), free()
#include <string.h> // for strcmp()


struct archi_context_data__memory_mapping {
    archi_rcpointer_t mapping;

    size_t offset; ///< Offset of mapped region.
    size_t length; ///< Length of mapped region.
};

static
ARCHI_CONTEXT_INIT_FUNC(archi_context_init__memory_mapping)
{
    // Parse parameters
    archi_rcpointer_t memory = {0};
    archi_pointer_t map_data = {0};
    size_t offset = 0, length = 0;
    {
        archi_plist_param_t parsed[] = {
            {.name = "memory",
                .check = {archi_value_check__attr, (archi_pointer_attr_t[]){archi_pointer_attr__cdata(ARCHI_POINTER_DATA_TAG__MEMORY)}},
                .assign = {archi_plist_assign__rcpointer, ARCHI_SPAN(memory), NULL}},
            {.name = "map_data",
                .check = {archi_value_check__attr, (archi_pointer_attr_t[]){archi_pointer_attr__cdata(0)}},
                .assign = {archi_plist_assign__pointer, ARCHI_SPAN(map_data), NULL}},
            {.name = "offset",
                .check = {archi_value_check__attr, (archi_pointer_attr_t[]){ARCHI_POINTER_ATTR__PDATA(1, size_t)}},
                .assign = {archi_plist_assign__value, ARCHI_SPAN(offset), NULL}},
            {.name = "length",
                .check = {archi_value_check__attr, (archi_pointer_attr_t[]){ARCHI_POINTER_ATTR__PDATA(1, size_t)}},
                .assign = {archi_plist_assign__value, ARCHI_SPAN(length), NULL}},
            {0},
        };

        if (!archi_plist_parse(&params->n, true, parsed, false))
            return NULL;
    }

    // Construct the context
    ARCHI_CONTEXT_DATA_ALLOC(struct archi_context_data__memory_mapping){
        .mapping = {
            .attr = ARCHI_POINTEE_MEM__DATA_GENERIC |
                archi_pointer_attr__cdata(ARCHI_POINTER_DATA_TAG__MEMORY_MAPPING),
        },
        .offset = offset,
        .length = length,
    };

    archi_memory_mapping_t mapping = archi_memory_map(
            memory.ptr, map_data, offset, length);
    if (mapping == NULL)
    {
        free(context_data);
        return NULL;
    }

    context_data->mapping.ptr = mapping;

    return (archi_rcpointer_t*)context_data;
}

static
ARCHI_CONTEXT_FINAL_FUNC(archi_context_final__memory_mapping)
{
    ARCHI_CONTEXT_DATA_TYPE(struct archi_context_data__memory_mapping);

    archi_memory_unmap(context_data->mapping.ptr);
    free(context_data);
}

static
ARCHI_CONTEXT_EVAL_FUNC(archi_context_eval__memory_mapping)
{
    ARCHI_CONTEXT_ASSERT__NO_CALLS();
    ARCHI_CONTEXT_DATA_TYPE(struct archi_context_data__memory_mapping);

    if (!strcmp(slot.name, "memory"))
    {
        if (slot.num_indices != 0)
            ARCHI_CONTEXT_ERROR__NUM_SLOT_INDICES("%s", "0");

        archi_memory_t memory = archi_memory_mapping_memory(context_data->mapping.ptr);

        archi_rcpointer_t value = {
            .ptr = memory,
            .ref_count = archi_memory_allocation(memory).ref_count,
            .attr = ARCHI_POINTEE_MEM__DATA_GENERIC |
                archi_pointer_attr__cdata(ARCHI_POINTER_DATA_TAG__MEMORY),
        };

        ARCHI_CONTEXT_YIELD(value);
    }
    else if (!strcmp(slot.name, "ptr"))
    {
        if (slot.num_indices != 0)
            ARCHI_CONTEXT_ERROR__NUM_SLOT_INDICES("%s", "0");

        ARCHI_CONTEXT_YIELD(archi_memory_mapping_pointer(context_data->mapping.ptr));
    }
    else if (!strcmp(slot.name, "offset"))
    {
        if (slot.num_indices != 0)
            ARCHI_CONTEXT_ERROR__NUM_SLOT_INDICES("%s", "0");

        size_t offset = context_data->offset;

        archi_rcpointer_t value = {
            .ptr = &offset,
            .attr = ARCHI_POINTEE_MEM__DATA_TRANSIENT |
                ARCHI_POINTER_ATTR__PDATA(1, size_t),
        };

        ARCHI_CONTEXT_YIELD(value);
    }
    else if (!strcmp(slot.name, "length"))
    {
        if (slot.num_indices != 0)
            ARCHI_CONTEXT_ERROR__NUM_SLOT_INDICES("%s", "0");

        size_t length = context_data->length;

        archi_rcpointer_t value = {
            .ptr = &length,
            .attr = ARCHI_POINTEE_MEM__DATA_TRANSIENT |
                ARCHI_POINTER_ATTR__PDATA(1, size_t),
        };

        ARCHI_CONTEXT_YIELD(value);
    }
    else if (!strcmp(slot.name, "size"))
    {
        if (slot.num_indices != 0)
            ARCHI_CONTEXT_ERROR__NUM_SLOT_INDICES("%s", "0");

        archi_memory_t memory = archi_memory_mapping_memory(context_data->mapping.ptr);
        size_t size = context_data->length * archi_memory_stride(memory);

        archi_rcpointer_t value = {
            .ptr = &size,
            .attr = ARCHI_POINTEE_MEM__DATA_TRANSIENT |
                ARCHI_POINTER_ATTR__PDATA(1, size_t),
        };

        ARCHI_CONTEXT_YIELD(value);
    }
    else
        ARCHI_CONTEXT_ERROR__SLOT_NAME();
}

const archi_context_interface_t
archi_context_interface__memory_mapping = {
    .init_fn = archi_context_init__memory_mapping,
    .final_fn = archi_context_final__memory_mapping,
    .eval_fn = archi_context_eval__memory_mapping,
};

