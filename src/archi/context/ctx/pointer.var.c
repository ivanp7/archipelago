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
 * @brief Context interface for pointer wrappers.
 */

#include "archi/context/ctx/pointer.var.h"
#include "archi/context/i/interface.def.h"
#include "archi_base/rcpointer.fun.h"
#include "archi_base/pointer.fun.h"
#include "archi_base/pointer.def.h"
#include "archi_base/tag.def.h"
#include "archi_base/util/plist.fun.h"
#include "archi_base/util/check.fun.h"

#include <stdlib.h> // for malloc(), free()
#include <string.h> // for strcmp(), memcpy(), memmove()
#include <stdint.h> // for uintmax_t


static
ARCHI_CONTEXT_INIT_FUNC(archi_context_init__pointer)
{
    // Parse parameters
    archi_rcpointer_t entity = {0};
    {
        archi_plist_param_t parsed[] = {
            {.name = "pointee",
                .assign = {archi_plist_assign__rcpointer, ARCHI_SPAN(entity), NULL}},
            {0},
        };

        if (!archi_plist_parse(&params->n, true, parsed, false))
            return NULL;
    }

    // Construct the context
    ARCHI_CONTEXT_DATA_ALLOC(archi_rcpointer_t){0};

    // Own the entity
    if (!archi_rcpointer_claim(&entity))
    {
        free(context_data);
        return NULL;
    }

    *context_data = entity;

    return context_data;
}

static
ARCHI_CONTEXT_FINAL_FUNC(archi_context_final__pointer)
{
    archi_rcpointer_abandon(*context);
    free(context);
}

static
ARCHI_CONTEXT_EVAL_FUNC(archi_context_eval__pointer)
{
    ARCHI_CONTEXT_ASSERT__NO_CALLS();

    if (!strcmp(slot.name, "pointee"))
    {
        if (slot.num_indices != 0)
            ARCHI_CONTEXT_ERROR__NUM_SLOT_INDICES("%s", "0");

        ARCHI_CONTEXT_YIELD(*context);
    }
    else
        ARCHI_CONTEXT_ERROR__SLOT_NAME();
}

static
ARCHI_CONTEXT_SET_FUNC(archi_context_set__pointer)
{
    ARCHI_CONTEXT_ASSERT__NO_UNSET();

    if (!strcmp(slot.name, "pointee"))
    {
        if (slot.num_indices != 0)
            ARCHI_CONTEXT_ERROR__NUM_SLOT_INDICES("%s", "0");

        if (!archi_rcpointer_replace(&value, *context))
            return;

        *context = value;
    }
    else
        ARCHI_CONTEXT_ERROR__SLOT_NAME();
}

const archi_context_interface_t
archi_context_interface__pointer = {
    .init_fn = archi_context_init__pointer,
    .final_fn = archi_context_final__pointer,
    .eval_fn = archi_context_eval__pointer,
    .set_fn = archi_context_set__pointer,
};

/*****************************************************************************/

static
ARCHI_CONTEXT_INIT_FUNC(archi_context_init__dpointer)
{
    // Parse parameters
    archi_rcpointer_t data = {0};
    bool writable = false;
    bool writable_set = false;
    {
        archi_plist_param_t parsed[] = {
            {.name = "pointee",
                .check = {archi_value_check__attr, (archi_pointer_attr_t[]){archi_pointer_attr__cdata(0)}},
                .assign = {archi_plist_assign__rcpointer, ARCHI_SPAN(data), NULL}},
            {.name = "writable",
                .check = {archi_value_check__attr, (archi_pointer_attr_t[]){ARCHI_POINTER_ATTR__PDATA(1, char)}},
                .assign = {archi_plist_assign__bool, ARCHI_SPAN(writable), &writable_set}},
            {0},
        };

        if (!archi_plist_parse(&params->n, true, parsed, false))
            return NULL;
    }

    // Construct the context
    ARCHI_CONTEXT_DATA_ALLOC(archi_rcpointer_t){0};

    // Own the data
    if (!archi_rcpointer_claim(&data))
    {
        free(context_data);
        return NULL;
    }

    *context_data = data;

    // Change writability if required
    if (writable_set)
    {
        context_data->attr &= ~ARCHI_POINTER_ATTR_MASK__MEM_KIND;
        context_data->attr |= writable ? ARCHI_POINTEE_MEM__DATA_WRITABLE :
            ARCHI_POINTEE_MEM__DATA_GENERIC;
    }

    return context_data;
}

static
ARCHI_CONTEXT_EVAL_FUNC(archi_context_eval__dpointer)
{
    ARCHI_CONTEXT_ASSERT__NO_CALLS();

    if (!strcmp(slot.name, "pointee"))
    {
        if (slot.num_indices != 0)
            ARCHI_CONTEXT_ERROR__NUM_SLOT_INDICES("%s", "0");

        ARCHI_CONTEXT_YIELD(*context);
    }
    else if (!strcmp(slot.name, "writable"))
    {
        if (slot.num_indices != 0)
            ARCHI_CONTEXT_ERROR__NUM_SLOT_INDICES("%s", "0");

        char writable = ARCHI_POINTER_TO_WRITABLE_DATA(context->attr);

        archi_rcpointer_t value = {
            .ptr = &writable,
            .attr = ARCHI_POINTEE_MEM__DATA_TRANSIENT |
                ARCHI_POINTER_ATTR__PDATA(1, char),
        };

        ARCHI_CONTEXT_YIELD(value);
    }
    else
        ARCHI_CONTEXT_ERROR__SLOT_NAME();
}

static
ARCHI_CONTEXT_SET_FUNC(archi_context_set__dpointer)
{
    ARCHI_CONTEXT_ASSERT__NO_UNSET();

    if (!strcmp(slot.name, "pointee"))
    {
        if (slot.num_indices != 0)
            ARCHI_CONTEXT_ERROR__NUM_SLOT_INDICES("%s", "0");
        else if (ARCHI_POINTER_TO_FUNCTION(value.attr))
        {
            ARCHI_ERROR_SET_CONST(ARCHI__ECONSTRAINT, "assigned value is not data");
            return;
        }

        if (!archi_rcpointer_replace(&value, *context))
            return;

        *context = value;
    }
    else if (!strcmp(slot.name, "writable"))
    {
        if (slot.num_indices != 0)
            ARCHI_CONTEXT_ERROR__NUM_SLOT_INDICES("%s", "0");
        else if (!archi_pointer_attr_compatible(value.attr,
                    ARCHI_POINTER_ATTR__PDATA(1, char)))
        {
            ARCHI_ERROR_MESSAGE("assigned value is not a boolean");
            return;
        }

        bool writable = *(char*)value.ptr;

        context->attr &= ~ARCHI_POINTER_ATTR_MASK__MEM_KIND;
        context->attr |= writable ? ARCHI_POINTEE_MEM__DATA_WRITABLE :
            ARCHI_POINTEE_MEM__DATA_GENERIC;
    }
    else
        ARCHI_CONTEXT_ERROR__SLOT_NAME();
}

const archi_context_interface_t
archi_context_interface__dpointer = {
    .init_fn = archi_context_init__dpointer,
    .final_fn = archi_context_final__pointer,
    .eval_fn = archi_context_eval__dpointer,
    .set_fn = archi_context_set__dpointer,
};

/*****************************************************************************/

static
ARCHI_CONTEXT_INIT_FUNC(archi_context_init__pdpointer)
{
    // Parse parameters
    archi_rcpointer_t data = {0};
    long long offset = 0;
    size_t offset_unit = 1;
    bool writable = false;
    size_t length = 0, stride = 1, alignment = 1;
    bool writable_set = false, length_set = false, stride_set = false, alignment_set = false;
    {
        archi_plist_param_t parsed[] = {
            {.name = "pointee",
                .check = {archi_value_check__attr, (archi_pointer_attr_t[]){archi_pointer_attr__cdata(0)}},
                .assign = {archi_plist_assign__rcpointer, ARCHI_SPAN(data), NULL}},
            {.name = "offset",
                .check = {archi_value_check__attr, (archi_pointer_attr_t[]){ARCHI_POINTER_ATTR__PDATA(1, long long)}},
                .assign = {archi_plist_assign__value, ARCHI_SPAN(offset), NULL}},
            {.name = "offset_unit",
                .check = {archi_value_check__attr, (archi_pointer_attr_t[]){ARCHI_POINTER_ATTR__PDATA(1, size_t)}},
                .assign = {archi_plist_assign__value, ARCHI_SPAN(offset_unit), NULL}},
            {.name = "writable",
                .check = {archi_value_check__attr, (archi_pointer_attr_t[]){ARCHI_POINTER_ATTR__PDATA(1, char)}},
                .assign = {archi_plist_assign__bool, ARCHI_SPAN(writable), &writable_set}},
            {.name = "length",
                .check = {archi_value_check__attr, (archi_pointer_attr_t[]){ARCHI_POINTER_ATTR__PDATA(1, size_t)}},
                .assign = {archi_plist_assign__value, ARCHI_SPAN(length), &length_set}},
            {.name = "stride",
                .check = {archi_value_check__attr, (archi_pointer_attr_t[]){ARCHI_POINTER_ATTR__PDATA(1, size_t)}},
                .assign = {archi_plist_assign__value, ARCHI_SPAN(stride), &stride_set}},
            {.name = "alignment",
                .check = {archi_value_check__attr, (archi_pointer_attr_t[]){ARCHI_POINTER_ATTR__PDATA(1, size_t)}},
                .assign = {archi_plist_assign__value, ARCHI_SPAN(alignment), &alignment_set}},
            {0},
        };

        if (!archi_plist_parse(&params->n, true, parsed, false))
            return NULL;
    }

    // Check validness of parameters
    if (offset_unit == 0)
    {
        ARCHI_ERROR_SET_CONST(ARCHI__ECONSTRAINT, "pointer offset unit is zero");
        return NULL;
    }

    // Parse pointer attributes
    if ((!length_set || !stride_set || !alignment_set) &&
            !archi_pointer_attr_unpk__pdata(data.attr, (!length_set ? &length : NULL),
                (!stride_set ? &stride : NULL), (!alignment_set ? &alignment : NULL)))
        return NULL;

    // Check pointer alignment
    if (data.ptr != NULL)
    {
        uintptr_t addr = (uintptr_t)data.ptr;

        if (offset > 0)
            addr += (size_t)offset * offset_unit;
        else if (offset < 0)
            addr -= (size_t)-offset * offset_unit;

        if (addr % alignment != 0)
        {
            ARCHI_ERROR_SET_CONST(ARCHI__ECONSTRAINT, "pointer is misaligned");
            return NULL;
        }
    }

    // Construct new pointer attributes
    archi_pointer_attr_t attr = archi_pointer_attr__pdata(length, stride, alignment);
    if (attr == (archi_pointer_attr_t)-1)
        return NULL;

    data.attr = (data.attr & ARCHI_POINTER_ATTR_MASK__MEM_KIND) | attr;

    // Apply offset
    if (data.ptr != NULL)
    {
        if (offset > 0)
            data.ptr = (char*)data.ptr + (size_t)offset * offset_unit;
        else if (offset < 0)
            data.ptr = (char*)data.ptr - (size_t)-offset * offset_unit;
    }

    // Construct the context
    ARCHI_CONTEXT_DATA_ALLOC(archi_rcpointer_t){0};

    // Own the data
    if (!archi_rcpointer_claim(&data))
    {
        free(context_data);
        return NULL;
    }

    *context_data = data;

    // Change writability if required
    if (writable_set)
    {
        context_data->attr &= ~ARCHI_POINTER_ATTR_MASK__MEM_KIND;
        context_data->attr |= writable ? ARCHI_POINTEE_MEM__DATA_WRITABLE :
            ARCHI_POINTEE_MEM__DATA_GENERIC;
    }

    // Set pointer attributes
    context_data->attr = (context_data->attr & ARCHI_POINTER_ATTR_MASK__MEM_KIND) | attr;

    return context_data;
}

static
ARCHI_CONTEXT_EVAL_FUNC(archi_context_eval__pdpointer)
{
    if (!call)
    {
        if (!strcmp(slot.name, "pointee"))
        {
            if (slot.num_indices != 0)
                ARCHI_CONTEXT_ERROR__NUM_SLOT_INDICES("%s", "0");

            ARCHI_CONTEXT_YIELD(*context);
        }
        else if (!strcmp(slot.name, ""))
        {
            if (slot.num_indices != 1)
                ARCHI_CONTEXT_ERROR__NUM_SLOT_INDICES("%s", "1");

            size_t length, stride, alignment;
            archi_pointer_attr_unpk__pdata(context->attr, &length, &stride, &alignment);

            archi_context_slot_index_t offset = slot.index[0];
            if ((offset > 0) && ((size_t)offset > length))
            {
                ARCHI_ERROR_SET_CONST(ARCHI__EINDEX, "offset (%lli) exceeds data length (%zu)", offset, length);
                return;
            }
            else if ((offset < 0) && (length - offset >= (ARCHI_POINTER_ATTR_MAX__DATA_SIZE + 1) / stride))
            {
                ARCHI_ERROR_SET_CONST(ARCHI__EINDEX, "(offset+length)*stride (%lli*%zu+%zu) exceeds ARCHI_POINTER_ATTR_MAX__DATA_SIZE",
                        offset, stride, length);
                return;
            }

            archi_rcpointer_t value;

            if (context->ptr != NULL)
            {
                value = (archi_rcpointer_t){
                    .ptr = (char*)context->ptr + (ptrdiff_t)offset * (ptrdiff_t)stride,
                    .attr = (context->attr & ARCHI_POINTER_ATTR_MASK__MEM_KIND) |
                        archi_pointer_attr__pdata(length - offset, stride, alignment),
                    .ref_count = context->ref_count,
                };
            }
            else
            {
                value = (archi_rcpointer_t){
                    .attr = (context->attr & ARCHI_POINTER_ATTR_MASK__MEM_KIND) |
                        archi_pointer_attr__pdata(0, stride, alignment),
                };
            }

            ARCHI_CONTEXT_YIELD(value);
        }
        else if (!strcmp(slot.name, "writable"))
        {
            if (slot.num_indices != 0)
                ARCHI_CONTEXT_ERROR__NUM_SLOT_INDICES("%s", "0");

            char writable = ARCHI_POINTER_TO_WRITABLE_DATA(context->attr);

            archi_rcpointer_t value = {
                .ptr = &writable,
                .attr = ARCHI_POINTEE_MEM__DATA_TRANSIENT |
                    ARCHI_POINTER_ATTR__PDATA(1, char),
            };

            ARCHI_CONTEXT_YIELD(value);
        }
        else if (!strcmp(slot.name, "length"))
        {
            if (slot.num_indices != 0)
                ARCHI_CONTEXT_ERROR__NUM_SLOT_INDICES("%s", "0");

            size_t length;
            archi_pointer_attr_unpk__pdata(context->attr, &length, NULL, NULL);

            archi_rcpointer_t value = {
                .ptr = &length,
                .attr = ARCHI_POINTEE_MEM__DATA_TRANSIENT |
                    ARCHI_POINTER_ATTR__PDATA(1, size_t),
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

            size_t size;
            {
                size_t length, stride;
                archi_pointer_attr_unpk__pdata(context->attr, &length, &stride, NULL);
                size = length * stride;
            }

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
    else
    {
        if (!strcmp(slot.name, "shift_ptr"))
        {
            if (slot.num_indices != 0)
                ARCHI_CONTEXT_ERROR__NUM_SLOT_INDICES("%s", "0");

            size_t stride, alignment;
            archi_pointer_attr_unpk__pdata(context->attr, NULL, &stride, &alignment);

            // Parse parameters
            long long offset = 0;
            {
                archi_plist_param_t parsed[] = {
                    {.name = "offset",
                        .check = {archi_value_check__attr, (archi_pointer_attr_t[]){ARCHI_POINTER_ATTR__PDATA(1, long long)}},
                        .assign = {archi_plist_assign__value, ARCHI_SPAN(offset), NULL}},
                    {0},
                };

                if (!archi_plist_parse(&params->n, true, parsed, false))
                    return;
            }

            // Apply offset
            if (context->ptr != NULL)
            {
                if (offset > 0)
                    context->ptr = (char*)context->ptr + (size_t)offset * stride;
                else if (offset < 0)
                    context->ptr = (char*)context->ptr - (size_t)-offset * stride;
            }
        }
        else if (!strcmp(slot.name, "set_attr"))
        {
            if (slot.num_indices != 0)
                ARCHI_CONTEXT_ERROR__NUM_SLOT_INDICES("%s", "0");

            size_t length, stride, alignment;
            archi_pointer_attr_unpk__pdata(context->attr, &length, &stride, &alignment);

            // Parse parameters
            {
                archi_plist_param_t parsed[] = {
                    {.name = "length",
                        .check = {archi_value_check__attr, (archi_pointer_attr_t[]){ARCHI_POINTER_ATTR__PDATA(1, size_t)}},
                        .assign = {archi_plist_assign__value, ARCHI_SPAN(length), NULL}},
                    {.name = "stride",
                        .check = {archi_value_check__attr, (archi_pointer_attr_t[]){ARCHI_POINTER_ATTR__PDATA(1, size_t)}},
                        .assign = {archi_plist_assign__value, ARCHI_SPAN(stride), NULL}},
                    {.name = "alignment",
                        .check = {archi_value_check__attr, (archi_pointer_attr_t[]){ARCHI_POINTER_ATTR__PDATA(1, size_t)}},
                        .assign = {archi_plist_assign__value, ARCHI_SPAN(alignment), NULL}},
                    {0},
                };

                if (!archi_plist_parse(&params->n, true, parsed, false))
                    return;
            }

            // Check validness of parameters
            archi_pointer_attr_t attr = archi_pointer_attr__pdata(length, stride, alignment);
            if (attr == (archi_pointer_attr_t)-1)
                return;

            if ((context->ptr != NULL) && ((uintptr_t)context->ptr % alignment != 0))
            {
                ARCHI_ERROR_SET_CONST(ARCHI__ECONSTRAINT, "pointer is misaligned");
                return;
            }

            context->attr = (context->attr & ARCHI_POINTER_ATTR_MASK__MEM_KIND) | attr;
        }
        else if (!strcmp(slot.name, "copy"))
        {
            if (slot.num_indices != 0)
                ARCHI_CONTEXT_ERROR__NUM_SLOT_INDICES("%s", "0");
            else if (!ARCHI_POINTER_TO_WRITABLE_DATA(context->attr))
            {
                ARCHI_ERROR_SET_CONST(ARCHI__ECONSTRAINT, "destination memory is not writable");
                return;
            }

            size_t dest_length, dest_stride;
            archi_pointer_attr_unpk__pdata(context->attr, &dest_length, &dest_stride, NULL);

            // Parse parameters
            archi_rcpointer_t source = {0};
            size_t src_offset = 0, dest_offset = 0, copy_length = 0;
            bool source_set = false, copy_length_set = false;
            {
                archi_plist_param_t parsed[] = {
                    {.name = "src",
                        .check = {archi_value_check__attr, (archi_pointer_attr_t[]){archi_pointer_attr__cdata(0)}},
                        .assign = {archi_plist_assign__rcpointer, ARCHI_SPAN(source), &source_set}},
                    {.name = "src_offset",
                        .check = {archi_value_check__attr, (archi_pointer_attr_t[]){ARCHI_POINTER_ATTR__PDATA(1, size_t)}},
                        .assign = {archi_plist_assign__value, ARCHI_SPAN(src_offset), NULL}},
                    {.name = "offset",
                        .check = {archi_value_check__attr, (archi_pointer_attr_t[]){ARCHI_POINTER_ATTR__PDATA(1, size_t)}},
                        .assign = {archi_plist_assign__value, ARCHI_SPAN(dest_offset), NULL}},
                    {.name = "length",
                        .check = {archi_value_check__attr, (archi_pointer_attr_t[]){ARCHI_POINTER_ATTR__PDATA(1, size_t)}},
                        .assign = {archi_plist_assign__value, ARCHI_SPAN(copy_length), &copy_length_set}},
                    {0},
                };

                if (!archi_plist_parse(&params->n, true, parsed, false))
                    return;
            }

            // Check validness of parameters
            if (!source_set)
            {
                ARCHI_ERROR_SET_CONST(ARCHI__ECONSTRAINT, "source pointer is not set");
                return;
            }

            size_t src_length, src_stride;
            if (!archi_pointer_attr_unpk__pdata(source.attr, &src_length, &src_stride, NULL))
            {
                ARCHI_ERROR_MESSAGE("source is not primitive data");
                return;
            }

            if (dest_offset > dest_length)
            {
                ARCHI_ERROR_SET_CONST(ARCHI__ECONSTRAINT, "destination offset (%zu) exceeds destination length (%zu)",
                        dest_offset, dest_length);
                return;
            }
            else if (src_offset > src_length)
            {
                ARCHI_ERROR_SET_CONST(ARCHI__ECONSTRAINT, "source offset (%zu) exceeds source length (%zu)",
                        src_offset, src_length);
                return;
            }

            if (!copy_length_set)
                copy_length = dest_length - dest_offset;

            if (copy_length != 0)
            {
                if (context->ptr == NULL)
                {
                    ARCHI_ERROR_SET_CONST(ARCHI__ECONSTRAINT, "destination pointer is NULL");
                    return;
                }
                else if (source.ptr == NULL)
                {
                    ARCHI_ERROR_SET_CONST(ARCHI__ECONSTRAINT, "source pointer is NULL");
                    return;
                }
            }

            size_t copy_size = copy_length * dest_stride;

            if (copy_size % src_stride != 0)
            {
                ARCHI_ERROR_SET_CONST(ARCHI__ECONSTRAINT, "copied area size (%zu) is not divisible by source stride (%zu)",
                        copy_size, src_stride);
                return;
            }

            if (dest_offset + copy_length > dest_length)
            {
                ARCHI_ERROR_SET_CONST(ARCHI__ECONSTRAINT, "copied area (offset = %zu, length = %zu) is out of destination bounds (length = %zu)",
                        dest_offset, copy_length, dest_length);
                return;
            }
            else if (src_offset + (copy_size / src_stride) > src_length)
            {
                ARCHI_ERROR_SET_CONST(ARCHI__ECONSTRAINT, "copied area (offset = %zu, length = %zu) is out of source bounds (length = %zu)",
                        src_offset, copy_size / src_stride, src_length);
                return;
            }

            // Copy the memory
            memmove((char*)context->ptr + dest_offset * dest_stride,
                    (const char*)source.cptr + src_offset * src_stride,
                    copy_size);
        }
        else if (!strcmp(slot.name, "fill"))
        {
            if (slot.num_indices != 0)
                ARCHI_CONTEXT_ERROR__NUM_SLOT_INDICES("%s", "0");
            else if (!ARCHI_POINTER_TO_WRITABLE_DATA(context->attr))
            {
                ARCHI_ERROR_SET_CONST(ARCHI__ECONSTRAINT, "destination memory is not writable");
                return;
            }

            size_t length, stride, alignment;
            archi_pointer_attr_unpk__pdata(context->attr, &length, &stride, &alignment);

            // Parse parameters
            archi_rcpointer_t pattern = {0};
            size_t offset = 0, fill_length = 0;
            bool pattern_set = false, fill_length_set = false;
            {
                archi_plist_param_t parsed[] = {
                    {.name = "pattern",
                        .check = {archi_value_check__attr, (archi_pointer_attr_t[]){archi_pointer_attr__pdata(1, stride, alignment)}},
                        .assign = {archi_plist_assign__rcpointer, ARCHI_SPAN(pattern), &pattern_set}},
                    {.name = "offset",
                        .check = {archi_value_check__attr, (archi_pointer_attr_t[]){ARCHI_POINTER_ATTR__PDATA(1, size_t)}},
                        .assign = {archi_plist_assign__value, ARCHI_SPAN(offset), NULL}},
                    {.name = "length",
                        .check = {archi_value_check__attr, (archi_pointer_attr_t[]){ARCHI_POINTER_ATTR__PDATA(1, size_t)}},
                        .assign = {archi_plist_assign__value, ARCHI_SPAN(fill_length), &fill_length_set}},
                    {0},
                };

                if (!archi_plist_parse(&params->n, true, parsed, false))
                    return;
            }

            // Check validness of parameters
            if (!pattern_set)
            {
                ARCHI_ERROR_SET_CONST(ARCHI__ECONSTRAINT, "pattern pointer is not set");
                return;
            }

            if (offset > length)
            {
                ARCHI_ERROR_SET_CONST(ARCHI__ECONSTRAINT, "destination offset (%zu) exceeds destination length (%zu)",
                        offset, length);
                return;
            }

            if (!fill_length_set)
                fill_length = length;

            size_t pattern_length;
            archi_pointer_attr_unpk__pdata(pattern.attr, &pattern_length, NULL, NULL);

            if (fill_length % pattern_length != 0)
            {
                ARCHI_ERROR_SET_CONST(ARCHI__ECONSTRAINT, "filled destination length (%zu) is not divisible by pattern length (%zu)",
                        fill_length, pattern_length);
                return;
            }

            // Fill the memory
            size_t num_patterns = fill_length / pattern_length;
            size_t pattern_size = pattern_length * stride;
            for (size_t i = 0; i < num_patterns; i++)
                memcpy((char*)context->ptr + (offset + pattern_length * i) * stride,
                        pattern.cptr, pattern_size);
        }
        else
            ARCHI_CONTEXT_ERROR__SLOT_NAME();
    }
}

static
ARCHI_CONTEXT_SET_FUNC(archi_context_set__pdpointer)
{
    ARCHI_CONTEXT_ASSERT__NO_UNSET();

    if (!strcmp(slot.name, "pointee"))
    {
        if (slot.num_indices != 0)
            ARCHI_CONTEXT_ERROR__NUM_SLOT_INDICES("%s", "0");
        else if (!archi_pointer_attr_unpk__pdata(value.attr, NULL, NULL, NULL))
        {
            ARCHI_ERROR_SET_CONST(ARCHI__ECONSTRAINT, "assigned value is not primitive data");
            return;
        }

        if (!archi_rcpointer_replace(&value, *context))
            return;

        *context = value;
    }
    else if (!strcmp(slot.name, "writable"))
    {
        if (slot.num_indices != 0)
            ARCHI_CONTEXT_ERROR__NUM_SLOT_INDICES("%s", "0");
        else if (!archi_pointer_attr_compatible(value.attr,
                    ARCHI_POINTER_ATTR__PDATA(1, char)))
        {
            ARCHI_ERROR_SET_CONST(ARCHI__ECONSTRAINT, "assigned value is not a boolean");
            return;
        }

        bool writable = *(char*)value.ptr;

        context->attr &= ~ARCHI_POINTER_ATTR_MASK__MEM_KIND;
        context->attr |= writable ? ARCHI_POINTEE_MEM__DATA_WRITABLE :
            ARCHI_POINTEE_MEM__DATA_GENERIC;
    }
    else if (!strcmp(slot.name, "length"))
    {
        if (slot.num_indices != 0)
            ARCHI_CONTEXT_ERROR__NUM_SLOT_INDICES("%s", "0");
        else if (!archi_pointer_attr_compatible(value.attr,
                    ARCHI_POINTER_ATTR__PDATA(1, size_t)))
        {
            ARCHI_ERROR_SET_CONST(ARCHI__ECONSTRAINT, "assigned value is not a size_t");
            return;
        }

        size_t length = *(size_t*)value.ptr;

        size_t stride, alignment;
        archi_pointer_attr_unpk__pdata(context->attr, NULL, &stride, &alignment);

        archi_pointer_attr_t attr = archi_pointer_attr__pdata(length, stride, alignment);
        if (attr == (archi_pointer_attr_t)-1)
            return;

        context->attr = (context->attr & ARCHI_POINTER_ATTR_MASK__MEM_KIND) | attr;
    }
    else if (!strcmp(slot.name, "stride"))
    {
        if (slot.num_indices != 0)
            ARCHI_CONTEXT_ERROR__NUM_SLOT_INDICES("%s", "0");
        else if (!archi_pointer_attr_compatible(value.attr,
                    ARCHI_POINTER_ATTR__PDATA(1, size_t)))
        {
            ARCHI_ERROR_SET_CONST(ARCHI__ECONSTRAINT, "assigned value is not a size_t");
            return;
        }

        size_t stride = *(size_t*)value.ptr;
        if (stride == 0)
        {
            ARCHI_ERROR_SET_CONST(ARCHI__ECONSTRAINT, "assigned stride is 0");
            return;
        }

        size_t length, alignment;
        {
            size_t old_stride;
            archi_pointer_attr_unpk__pdata(context->attr, &length, &old_stride, &alignment);

            size_t size = length * old_stride;
            if (size % stride != 0)
            {
                ARCHI_ERROR_SET_CONST(ARCHI__ECONSTRAINT, "data size (%zu) is not divisible by new stride (%zu)",
                        size, stride);
                return;
            }

            length = size / stride;
        }

        archi_pointer_attr_t attr = archi_pointer_attr__pdata(length, stride, alignment);
        if (attr == (archi_pointer_attr_t)-1)
            return;

        context->attr = (context->attr & ARCHI_POINTER_ATTR_MASK__MEM_KIND) | attr;
    }
    else if (!strcmp(slot.name, "alignment"))
    {
        if (slot.num_indices != 0)
            ARCHI_CONTEXT_ERROR__NUM_SLOT_INDICES("%s", "0");
        else if (!archi_pointer_attr_compatible(value.attr,
                    ARCHI_POINTER_ATTR__PDATA(1, size_t)))
        {
            ARCHI_ERROR_SET_CONST(ARCHI__ECONSTRAINT, "assigned value is not a size_t");
            return;
        }

        size_t alignment = *(size_t*)value.ptr;

        size_t length, stride;
        archi_pointer_attr_unpk__pdata(context->attr, &length, &stride, NULL);

        archi_pointer_attr_t attr = archi_pointer_attr__pdata(length, stride, alignment);
        if (attr == (archi_pointer_attr_t)-1)
            return;

        if ((context->ptr != NULL) && ((uintptr_t)context->ptr % alignment != 0))
        {
            ARCHI_ERROR_SET_CONST(ARCHI__ECONSTRAINT, "assigned alignment (%zu) is greater then pointer alignment",
                    alignment);
            return;
        }

        context->attr = (context->attr & ARCHI_POINTER_ATTR_MASK__MEM_KIND) | attr;
    }
    else
        ARCHI_CONTEXT_ERROR__SLOT_NAME();
}

const archi_context_interface_t
archi_context_interface__pdpointer = {
    .init_fn = archi_context_init__pdpointer,
    .final_fn = archi_context_final__pointer,
    .eval_fn = archi_context_eval__pdpointer,
    .set_fn = archi_context_set__pdpointer,
};

/*****************************************************************************/

static
ARCHI_CONTEXT_INIT_FUNC(archi_context_init__cdpointer)
{
    // Parse parameters
    archi_rcpointer_t data = {0};
    long long offset = 0;
    size_t offset_unit = 1;
    bool writable = false;
    archi_pointer_attr_t tag = 0;
    bool writable_set = false, tag_set = false;
    {
        archi_plist_param_t parsed[] = {
            {.name = "pointee",
                .check = {archi_value_check__attr, (archi_pointer_attr_t[]){archi_pointer_attr__cdata(0)}},
                .assign = {archi_plist_assign__rcpointer, ARCHI_SPAN(data), NULL}},
            {.name = "offset",
                .check = {archi_value_check__attr, (archi_pointer_attr_t[]){ARCHI_POINTER_ATTR__PDATA(1, long long)}},
                .assign = {archi_plist_assign__value, ARCHI_SPAN(offset), NULL}},
            {.name = "offset_unit",
                .check = {archi_value_check__attr, (archi_pointer_attr_t[]){ARCHI_POINTER_ATTR__PDATA(1, size_t)}},
                .assign = {archi_plist_assign__value, ARCHI_SPAN(offset_unit), NULL}},
            {.name = "writable",
                .check = {archi_value_check__attr, (archi_pointer_attr_t[]){ARCHI_POINTER_ATTR__PDATA(1, char)}},
                .assign = {archi_plist_assign__bool, ARCHI_SPAN(writable), &writable_set}},
            {.name = "tag",
                .check = {archi_value_check__attr, (archi_pointer_attr_t[]){ARCHI_POINTER_ATTR__PDATA(1, archi_pointer_attr_t)}},
                .assign = {archi_plist_assign__value, ARCHI_SPAN(tag), &tag_set}},
            {0},
        };

        if (!archi_plist_parse(&params->n, true, parsed, false))
            return NULL;
    }

    // Check validness of parameters
    if (offset_unit == 0)
    {
        ARCHI_ERROR_SET_CONST(ARCHI__ECONSTRAINT, "pointer offset unit is zero");
        return NULL;
    }
    else if (tag > ARCHI_POINTER_ATTR_MAX__DATA_TAG)
    {
        ARCHI_ERROR_SET_CONST(ARCHI__ECONSTRAINT, "data type tag (%#jx) exceeds ARCHI_POINTER_ATTR_MAX__DATA_TAG",
                (uintmax_t)tag);
        return NULL;
    }

    // Apply offset
    if (data.ptr != NULL)
    {
        if (offset > 0)
            data.ptr = (char*)data.ptr + (size_t)offset * offset_unit;
        else if (offset < 0)
            data.ptr = (char*)data.ptr - (size_t)-offset * offset_unit;
    }

    // Construct the context
    ARCHI_CONTEXT_DATA_ALLOC(archi_rcpointer_t){0};

    // Own the data
    if (!archi_rcpointer_claim(&data))
    {
        free(context_data);
        return NULL;
    }

    *context_data = data;

    // Change writability if required
    if (writable_set)
    {
        context_data->attr &= ~ARCHI_POINTER_ATTR_MASK__MEM_KIND;
        context_data->attr |= writable ? ARCHI_POINTEE_MEM__DATA_WRITABLE :
            ARCHI_POINTEE_MEM__DATA_GENERIC;
    }

    // Set data type tag
    if (tag_set || !ARCHI_POINTER_TO_COMPLEX_DATA(context_data->attr))
        context_data->attr = (context_data->attr & ARCHI_POINTER_ATTR_MASK__MEM_KIND) |
            archi_pointer_attr__cdata(tag);

    return context_data;
}

static
ARCHI_CONTEXT_EVAL_FUNC(archi_context_eval__cdpointer)
{
    ARCHI_CONTEXT_ASSERT__NO_CALLS();

    if (!strcmp(slot.name, "pointee"))
    {
        if (slot.num_indices != 0)
            ARCHI_CONTEXT_ERROR__NUM_SLOT_INDICES("%s", "0");

        ARCHI_CONTEXT_YIELD(*context);
    }
    else if (!strcmp(slot.name, "writable"))
    {
        if (slot.num_indices != 0)
            ARCHI_CONTEXT_ERROR__NUM_SLOT_INDICES("%s", "0");

        char writable = ARCHI_POINTER_TO_WRITABLE_DATA(context->attr);

        archi_rcpointer_t value = {
            .ptr = &writable,
            .attr = ARCHI_POINTEE_MEM__DATA_TRANSIENT |
                ARCHI_POINTER_ATTR__PDATA(1, char),
        };

        ARCHI_CONTEXT_YIELD(value);
    }
    else if (!strcmp(slot.name, "tag"))
    {
        if (slot.num_indices != 0)
            ARCHI_CONTEXT_ERROR__NUM_SLOT_INDICES("%s", "0");

        archi_pointer_attr_t tag;
        archi_pointer_attr_unpk__cdata(context->attr, &tag);

        archi_rcpointer_t value = {
            .ptr = &tag,
            .attr = ARCHI_POINTEE_MEM__DATA_TRANSIENT |
                ARCHI_POINTER_ATTR__PDATA(1, archi_pointer_attr_t),
        };

        ARCHI_CONTEXT_YIELD(value);
    }
    else
        ARCHI_CONTEXT_ERROR__SLOT_NAME();
}

static
ARCHI_CONTEXT_SET_FUNC(archi_context_set__cdpointer)
{
    ARCHI_CONTEXT_ASSERT__NO_UNSET();

    if (!strcmp(slot.name, "pointee"))
    {
        if (slot.num_indices != 0)
            ARCHI_CONTEXT_ERROR__NUM_SLOT_INDICES("%s", "0");
        else if (ARCHI_POINTER_TO_FUNCTION(value.attr))
        {
            ARCHI_ERROR_SET_CONST(ARCHI__ECONSTRAINT, "assigned value is not data");
            return;
        }

        if (!archi_rcpointer_replace(&value, *context))
            return;

        if (!ARCHI_POINTER_TO_COMPLEX_DATA(value.attr))
            value.attr = (value.attr & ARCHI_POINTER_ATTR_MASK__MEM_KIND) |
                archi_pointer_attr__cdata(0);

        *context = value;
    }
    else if (!strcmp(slot.name, "writable"))
    {
        if (slot.num_indices != 0)
            ARCHI_CONTEXT_ERROR__NUM_SLOT_INDICES("%s", "0");
        else if (!archi_pointer_attr_compatible(value.attr,
                    ARCHI_POINTER_ATTR__PDATA(1, char)))
        {
            ARCHI_ERROR_SET_CONST(ARCHI__ECONSTRAINT, "assigned value is not a boolean");
            return;
        }

        bool writable = *(char*)value.ptr;

        context->attr &= ~ARCHI_POINTER_ATTR_MASK__MEM_KIND;
        context->attr |= writable ? ARCHI_POINTEE_MEM__DATA_WRITABLE :
            ARCHI_POINTEE_MEM__DATA_GENERIC;
    }
    else if (!strcmp(slot.name, "tag"))
    {
        if (slot.num_indices != 0)
            ARCHI_CONTEXT_ERROR__NUM_SLOT_INDICES("%s", "0");
        else if (!archi_pointer_attr_compatible(value.attr,
                    ARCHI_POINTER_ATTR__PDATA(1, archi_pointer_attr_t)))
        {
            ARCHI_ERROR_SET_CONST(ARCHI__ECONSTRAINT, "assigned value is not pointer attributes");
            return;
        }

        archi_pointer_attr_t tag = *(archi_pointer_attr_t*)value.ptr;
        if (tag > ARCHI_POINTER_ATTR_MAX__DATA_TAG)
        {
            ARCHI_ERROR_SET_CONST(ARCHI__ECONSTRAINT, "data type tag (%#jx) exceeds ARCHI_POINTER_ATTR_MAX__DATA_TAG",
                    (uintmax_t)tag);
            return;
        }

        context->attr = (context->attr & ARCHI_POINTER_ATTR_MASK__MEM_KIND) |
            archi_pointer_attr__cdata(tag);
    }
    else
        ARCHI_CONTEXT_ERROR__SLOT_NAME();
}

const archi_context_interface_t
archi_context_interface__cdpointer = {
    .init_fn = archi_context_init__cdpointer,
    .final_fn = archi_context_final__pointer,
    .eval_fn = archi_context_eval__cdpointer,
    .set_fn = archi_context_set__cdpointer,
};

/*****************************************************************************/

static
ARCHI_CONTEXT_INIT_FUNC(archi_context_init__fpointer)
{
    // Parse parameters
    archi_rcpointer_t function = ARCHI_POINTER_NULL_FUNCTION;
    archi_pointer_attr_t tag = 0;
    bool tag_set = false;
    {
        archi_plist_param_t parsed[] = {
            {.name = "pointee",
                .check = {archi_value_check__attr, (archi_pointer_attr_t[]){archi_pointer_attr__func(0)}},
                .assign = {archi_plist_assign__rcpointer, ARCHI_SPAN(function), NULL}},
            {.name = "tag",
                .check = {archi_value_check__attr, (archi_pointer_attr_t[]){ARCHI_POINTER_ATTR__PDATA(1, archi_pointer_attr_t)}},
                .assign = {archi_plist_assign__value, ARCHI_SPAN(tag), &tag_set}},
            {0},
        };

        if (!archi_plist_parse(&params->n, true, parsed, false))
            return NULL;
    }

    // Check validness of parameters
    if (tag > ARCHI_POINTER_ATTR_MAX__FUNC_TAG)
    {
        ARCHI_ERROR_SET_CONST(ARCHI__ECONSTRAINT, "function type tag (%#jx) exceeds ARCHI_POINTER_ATTR_MAX__FUNC_TAG",
                (uintmax_t)tag);
        return NULL;
    }

    // Construct the context
    ARCHI_CONTEXT_DATA_ALLOC(archi_rcpointer_t){0};

    // Own the data
    if (!archi_rcpointer_claim(&function))
    {
        free(context_data);
        return NULL;
    }

    *context_data = function;

    // Set function type tag
    if (tag_set)
        context_data->attr = archi_pointer_attr__func(tag);

    return context_data;
}

static
ARCHI_CONTEXT_EVAL_FUNC(archi_context_eval__fpointer)
{
    ARCHI_CONTEXT_ASSERT__NO_CALLS();

    if (!strcmp(slot.name, "pointee"))
    {
        if (slot.num_indices != 0)
            ARCHI_CONTEXT_ERROR__NUM_SLOT_INDICES("%s", "0");

        ARCHI_CONTEXT_YIELD(*context);
    }
    else if (!strcmp(slot.name, "tag"))
    {
        if (slot.num_indices != 0)
            ARCHI_CONTEXT_ERROR__NUM_SLOT_INDICES("%s", "0");

        archi_pointer_attr_t tag;
        archi_pointer_attr_unpk__func(context->attr, &tag);

        archi_rcpointer_t value = {
            .ptr = &tag,
            .attr = ARCHI_POINTEE_MEM__DATA_TRANSIENT |
                ARCHI_POINTER_ATTR__PDATA(1, archi_pointer_attr_t),
        };

        ARCHI_CONTEXT_YIELD(value);
    }
    else
        ARCHI_CONTEXT_ERROR__SLOT_NAME();
}

static
ARCHI_CONTEXT_SET_FUNC(archi_context_set__fpointer)
{
    ARCHI_CONTEXT_ASSERT__NO_UNSET();

    if (!strcmp(slot.name, "pointee"))
    {
        if (slot.num_indices != 0)
            ARCHI_CONTEXT_ERROR__NUM_SLOT_INDICES("%s", "0");
        else if (!ARCHI_POINTER_TO_FUNCTION(value.attr))
        {
            ARCHI_ERROR_SET_CONST(ARCHI__ECONSTRAINT, "assigned value is not a function");
            return;
        }

        if (!archi_rcpointer_replace(&value, *context))
            return;

        *context = value;
    }
    else if (!strcmp(slot.name, "tag"))
    {
        if (slot.num_indices != 0)
            ARCHI_CONTEXT_ERROR__NUM_SLOT_INDICES("%s", "0");
        else if (!archi_pointer_attr_compatible(value.attr,
                    ARCHI_POINTER_ATTR__PDATA(1, archi_pointer_attr_t)))
        {
            ARCHI_ERROR_SET_CONST(ARCHI__ECONSTRAINT, "assigned value is not pointer attributes");
            return;
        }

        archi_pointer_attr_t tag = *(archi_pointer_attr_t*)value.ptr;
        if (tag > ARCHI_POINTER_ATTR_MAX__FUNC_TAG)
        {
            ARCHI_ERROR_SET_CONST(ARCHI__ECONSTRAINT, "function type tag (%#jx) exceeds ARCHI_POINTER_ATTR_MAX__FUNC_TAG",
                    (uintmax_t)tag);
            return;
        }

        context->attr = archi_pointer_attr__func(tag);
    }
    else
        ARCHI_CONTEXT_ERROR__SLOT_NAME();
}

const archi_context_interface_t
archi_context_interface__fpointer = {
    .init_fn = archi_context_init__fpointer,
    .final_fn = archi_context_final__pointer,
    .eval_fn = archi_context_eval__fpointer,
    .set_fn = archi_context_set__fpointer,
};

