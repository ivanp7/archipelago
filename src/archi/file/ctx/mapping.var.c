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
 * @brief Context interface for files.
 */

#include "archi/file/ctx/mapping.var.h"
#include "archi/file/i/map.fun.h"
#include "archi/context/i/interface.def.h"
#include "archi_base/pointer.fun.h"
#include "archi_base/pointer.def.h"
#include "archi_base/util/plist.fun.h"
#include "archi_base/util/check.fun.h"
#include "archi_base/util/size.def.h"

#include <stdlib.h> // for malloc(), free()
#include <string.h> // for strcmp()


static
ARCHI_CONTEXT_INIT_FUNC(archi_context_init__file_mapping)
{
    // Parse parameters
    int fd = -1;
    size_t stride = 1, alignment = 1;
    archi_file_map_params_t file_map_params = {0};
    bool fd_set = false, stride_set = false, alignment_set = false;
    {
        archi_plist_param_t parsed[] = {
            {.name = "fd",
                .check = {archi_value_check__attr, (archi_pointer_attr_t[]){ARCHI_POINTER_ATTR__PDATA(1, archi_file_descriptor_t)}},
                .assign = {archi_plist_assign__value, ARCHI_SPAN(fd), &fd_set}},
            {.name = "stride",
                .check = {archi_value_check__attr, (archi_pointer_attr_t[]){ARCHI_POINTER_ATTR__PDATA(1, size_t)}},
                .assign = {archi_plist_assign__value, ARCHI_SPAN(stride), &stride_set}},
            {.name = "alignment",
                .check = {archi_value_check__attr, (archi_pointer_attr_t[]){ARCHI_POINTER_ATTR__PDATA(1, size_t)}},
                .assign = {archi_plist_assign__value, ARCHI_SPAN(alignment), &alignment_set}},
            {.name = "params",
                .check = {archi_value_check__attr, (archi_pointer_attr_t[]){ARCHI_POINTER_ATTR__PDATA(1, archi_file_map_params_t)}},
                .assign = {archi_plist_assign__value, ARCHI_SPAN(file_map_params), NULL}},
            {.name = "size",
                .check = {archi_value_check__attr, (archi_pointer_attr_t[]){ARCHI_POINTER_ATTR__PDATA(1, size_t)}},
                .assign = {archi_plist_assign__value, ARCHI_SPAN(file_map_params.size), NULL}},
            {.name = "offset",
                .check = {archi_value_check__attr, (archi_pointer_attr_t[]){ARCHI_POINTER_ATTR__PDATA(1, size_t)}},
                .assign = {archi_plist_assign__value, ARCHI_SPAN(file_map_params.offset), NULL}},
            {.name = "ptr_support",
                .check = {archi_value_check__attr, (archi_pointer_attr_t[]){ARCHI_POINTER_ATTR__PDATA(1, char)}},
                .assign = {archi_plist_assign__bool, ARCHI_SPAN(file_map_params.ptr_support), NULL}},
            {.name = "readable",
                .check = {archi_value_check__attr, (archi_pointer_attr_t[]){ARCHI_POINTER_ATTR__PDATA(1, char)}},
                .assign = {archi_plist_assign__bool, ARCHI_SPAN(file_map_params.readable), NULL}},
            {.name = "writable",
                .check = {archi_value_check__attr, (archi_pointer_attr_t[]){ARCHI_POINTER_ATTR__PDATA(1, char)}},
                .assign = {archi_plist_assign__bool, ARCHI_SPAN(file_map_params.writable), NULL}},
            {.name = "shared",
                .check = {archi_value_check__attr, (archi_pointer_attr_t[]){ARCHI_POINTER_ATTR__PDATA(1, char)}},
                .assign = {archi_plist_assign__bool, ARCHI_SPAN(file_map_params.shared), NULL}},
            {.name = "flags",
                .check = {archi_value_check__attr, (archi_pointer_attr_t[]){ARCHI_POINTER_ATTR__PDATA(1, int)}},
                .assign = {archi_plist_assign__value, ARCHI_SPAN(file_map_params.flags), NULL}},
            {0},
        };

        if (!archi_plist_parse(&params->n, true, parsed, false))
            return NULL;
    }

    // Check validness of parameters
    if (!fd_set)
    {
        ARCHI_ERROR_SET_CONST(ARCHI__ECONSTRAINT, "file descriptor is not set");
        return NULL;
    }
    else if (fd < 0)
    {
        ARCHI_ERROR_SET_CONST(ARCHI__ECONSTRAINT, "file descriptor (%i) is invalid", fd);
        return NULL;
    }

    if (file_map_params.ptr_support)
    {
        if (stride_set)
        {
            ARCHI_ERROR_SET_CONST(ARCHI__ECONSTRAINT,
                    "stride specified for mapping of file with pointer support");
            return NULL;
        }
        else if (alignment_set)
        {
            ARCHI_ERROR_SET_CONST(ARCHI__ECONSTRAINT,
                    "alignment specified for mapping of file with pointer support");
            return NULL;
        }
    }
    else
    {
        if (stride == 0)
        {
            ARCHI_ERROR_SET_CONST(ARCHI__ECONSTRAINT, "file element stride is 0");
            return NULL;
        }
        else if (file_map_params.size % stride != 0)
        {
            ARCHI_ERROR_SET_CONST(ARCHI__ECONSTRAINT,
                    "file mapping size (%zu) is not divisible by stride (%zu)",
                    file_map_params.size, stride);
            return NULL;
        }
        else if (!ARCHI_ALIGNMENT_VALID(alignment))
        {
            ARCHI_ERROR_SET_CONST(ARCHI__ECONSTRAINT,
                    "file element alignment requirement (%#zx) is not a power of two",
                    alignment);
            return NULL;
        }
        else if (stride % alignment != 0)
        {
            ARCHI_ERROR_SET_CONST(ARCHI__ECONSTRAINT,
                    "file element stride (%zu) is not divisible by alignment requirement (%#zx)",
                    stride, alignment);
            return NULL;
        }
    }

    // Construct the context
    ARCHI_CONTEXT_DATA_ALLOC(archi_rcpointer_t){0};

    archi_span_t map = archi_file_map(fd, file_map_params);
    if (map.addr == NULL)
    {
        free(context_data);
        return NULL;
    }

    if (map.size % stride != 0)
    {
        archi_file_unmap(map);
        free(context_data);

        ARCHI_ERROR_SET_CONST(ARCHI__ECONSTRAINT, "file mapping size (%zu) is not divisible by stride (%zu)",
                map.size, stride);
        return NULL;
    }

    archi_pointer_attr_t attr = archi_pointer_attr__pdata(map.size / stride, stride, alignment);
    if (attr == (archi_pointer_attr_t)-1)
    {
        archi_file_unmap(map);
        free(context_data);
        return NULL;
    }

    *context_data = (archi_rcpointer_t){
        .ptr = map.addr,
        .attr = (file_map_params.writable ?
                ARCHI_POINTEE_MEM__DATA_WRITABLE : ARCHI_POINTEE_MEM__DATA_GENERIC) | attr,
    };

    return context_data;
}

static
ARCHI_CONTEXT_FINAL_FUNC(archi_context_final__file_mapping)
{
    ptrdiff_t length;
    size_t stride;
    archi_pointer_attr_unpk__pdata(context->attr, &length, &stride, NULL);

    archi_file_unmap((archi_span_t){.addr = context->ptr, .size = length * stride});
    free(context);
}

static
ARCHI_CONTEXT_EVAL_FUNC(archi_context_eval__file_mapping)
{
    ARCHI_CONTEXT_ASSERT__NO_CALLS();

    if (!strcmp(slot.name, "length"))
    {
        if (slot.num_indices != 0)
            ARCHI_CONTEXT_ERROR__NUM_SLOT_INDICES("%s", "0");

        ptrdiff_t length;
        archi_pointer_attr_unpk__pdata(context->attr, &length, NULL, NULL);

        archi_rcpointer_t value = {
            .ptr = &length,
            .attr = ARCHI_POINTEE_MEM__DATA_TRANSIENT |
                ARCHI_POINTER_ATTR__PDATA(1, ptrdiff_t),
        };

        ARCHI_CONTEXT_YIELD(value);
    }
    else if (!strcmp(slot.name, "stride"))
    {
        if (slot.num_indices != 0)
            ARCHI_CONTEXT_ERROR__NUM_SLOT_INDICES("%s", "0");

        size_t stride;
        archi_pointer_attr_unpk__pdata(context->attr, NULL, &stride, NULL);

        archi_rcpointer_t value = {
            .ptr = &stride,
            .attr = ARCHI_POINTEE_MEM__DATA_TRANSIENT |
                ARCHI_POINTER_ATTR__PDATA(1, size_t),
        };

        ARCHI_CONTEXT_YIELD(value);
    }
    else if (!strcmp(slot.name, "size"))
    {
        if (slot.num_indices != 0)
            ARCHI_CONTEXT_ERROR__NUM_SLOT_INDICES("%s", "0");

        ptrdiff_t length;
        size_t stride;
        archi_pointer_attr_unpk__pdata(context->attr, &length, &stride, NULL);

        size_t size = length * stride;

        archi_rcpointer_t value = {
            .ptr = &size,
            .attr = ARCHI_POINTEE_MEM__DATA_TRANSIENT |
                ARCHI_POINTER_ATTR__PDATA(1, size_t),
        };

        ARCHI_CONTEXT_YIELD(value);
    }
    else if (!strcmp(slot.name, "alignment"))
    {
        if (slot.num_indices != 0)
            ARCHI_CONTEXT_ERROR__NUM_SLOT_INDICES("%s", "0");

        size_t alignment;
        archi_pointer_attr_unpk__pdata(context->attr, NULL, NULL, &alignment);

        archi_rcpointer_t value = {
            .ptr = &alignment,
            .attr = ARCHI_POINTEE_MEM__DATA_TRANSIENT |
                ARCHI_POINTER_ATTR__PDATA(1, size_t),
        };

        ARCHI_CONTEXT_YIELD(value);
    }
    else
        ARCHI_CONTEXT_ERROR__SLOT_NAME();
}

const archi_context_interface_t
archi_context_interface__file_mapping = {
    .init_fn = archi_context_init__file_mapping,
    .final_fn = archi_context_final__file_mapping,
    .eval_fn = archi_context_eval__file_mapping,
};

