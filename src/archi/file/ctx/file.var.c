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

#include "archi/file/ctx/file.var.h"
#include "archi/file/i/file.fun.h"
#include "archi/file/i/stream.fun.h"
#include "archi/file/i/tag.def.h"
#include "archi/context/i/interface.def.h"
#include "archi_base/pointer.fun.h"
#include "archi_base/pointer.def.h"
#include "archi_base/util/plist.fun.h"
#include "archi_base/util/check.fun.h"

#include <stdlib.h> // for malloc(), free()
#include <string.h> // for strcmp()


struct archi_context_data__file {
    archi_rcpointer_t stream;
    archi_file_descriptor_t fd;
};

static
ARCHI_CONTEXT_INIT_FUNC(archi_context_init__file)
{
    // Parse parameters
    const char *pathname = NULL;
    archi_file_descriptor_t fd = -1;
    archi_file_open_params_t file_open_params = {0};
    bool stream = false;
    bool pathname_set = false, fd_set = false;
    {
        archi_plist_param_t parsed[] = {
            {.name = "pathname",
                .check = {archi_value_check__attr, (archi_pointer_attr_t[]){ARCHI_POINTER_ATTR__PDATA(1, char)}},
                .assign = {archi_plist_assign__dptr, ARCHI_SPAN(pathname), &pathname_set}},
            {.name = "fd",
                .check = {archi_value_check__attr, (archi_pointer_attr_t[]){ARCHI_POINTER_ATTR__PDATA(1, archi_file_descriptor_t)}},
                .assign = {archi_plist_assign__value, ARCHI_SPAN(fd), &fd_set}},
            {.name = "params",
                .check = {archi_value_check__attr, (archi_pointer_attr_t[]){ARCHI_POINTER_ATTR__PDATA(1, archi_file_open_params_t)}},
                .assign = {archi_plist_assign__value, ARCHI_SPAN(file_open_params), NULL}},
            {.name = "size",
                .check = {archi_value_check__attr, (archi_pointer_attr_t[]){ARCHI_POINTER_ATTR__PDATA(1, size_t)}},
                .assign = {archi_plist_assign__value, ARCHI_SPAN(file_open_params.size), NULL}},
            {.name = "readable",
                .check = {archi_value_check__attr, (archi_pointer_attr_t[]){ARCHI_POINTER_ATTR__PDATA(1, char)}},
                .assign = {archi_plist_assign__bool, ARCHI_SPAN(file_open_params.readable), NULL}},
            {.name = "writable",
                .check = {archi_value_check__attr, (archi_pointer_attr_t[]){ARCHI_POINTER_ATTR__PDATA(1, char)}},
                .assign = {archi_plist_assign__bool, ARCHI_SPAN(file_open_params.writable), NULL}},
            {.name = "create",
                .check = {archi_value_check__attr, (archi_pointer_attr_t[]){ARCHI_POINTER_ATTR__PDATA(1, char)}},
                .assign = {archi_plist_assign__bool, ARCHI_SPAN(file_open_params.create), NULL}},
            {.name = "exclusive",
                .check = {archi_value_check__attr, (archi_pointer_attr_t[]){ARCHI_POINTER_ATTR__PDATA(1, char)}},
                .assign = {archi_plist_assign__bool, ARCHI_SPAN(file_open_params.exclusive), NULL}},
            {.name = "truncate",
                .check = {archi_value_check__attr, (archi_pointer_attr_t[]){ARCHI_POINTER_ATTR__PDATA(1, char)}},
                .assign = {archi_plist_assign__bool, ARCHI_SPAN(file_open_params.truncate), NULL}},
            {.name = "append",
                .check = {archi_value_check__attr, (archi_pointer_attr_t[]){ARCHI_POINTER_ATTR__PDATA(1, char)}},
                .assign = {archi_plist_assign__bool, ARCHI_SPAN(file_open_params.append), NULL}},
            {.name = "flags",
                .check = {archi_value_check__attr, (archi_pointer_attr_t[]){ARCHI_POINTER_ATTR__PDATA(1, int)}},
                .assign = {archi_plist_assign__value, ARCHI_SPAN(file_open_params.flags), NULL}},
            {.name = "mode",
                .check = {archi_value_check__attr, (archi_pointer_attr_t[]){ARCHI_POINTER_ATTR__PDATA(1, int)}},
                .assign = {archi_plist_assign__value, ARCHI_SPAN(file_open_params.mode), NULL}},
            {.name = "stream",
                .check = {archi_value_check__attr, (archi_pointer_attr_t[]){ARCHI_POINTER_ATTR__PDATA(1, char)}},
                .assign = {archi_plist_assign__bool, ARCHI_SPAN(stream), NULL}},
            {0},
        };

        if (!archi_plist_parse(&params->n, true, parsed, false))
            return NULL;
    }

    // Check validness of parameters
    if (!pathname_set && !fd_set)
    {
        ARCHI_ERROR_SET_CONST(ARCHI__ECONSTRAINT, "neither pathname nor file descriptor aren't provided");
        return NULL;
    }
    else if (pathname_set && fd_set)
    {
        ARCHI_ERROR_SET_CONST(ARCHI__ECONSTRAINT, "pathname and file descriptor are provided simultaneously");
        return NULL;
    }

    // Construct the context
    ARCHI_CONTEXT_DATA_ALLOC(struct archi_context_data__file){
        .stream = {
            .attr = ARCHI_POINTEE_MEM__DATA_GENERIC |
                archi_pointer_attr__cdata(ARCHI_POINTER_DATA_TAG__FILE_STREAM),
        },
    };

    if (pathname_set)
        context_data->fd = archi_file_open(pathname, file_open_params);
    else if (fd_set)
        context_data->fd = archi_file_duplicate(fd);

    if (context_data->fd < 0)
    {
        free(context_data);
        return NULL;
    }

    if (stream)
    {
        context_data->stream.ptr = archi_file_stream_open(context_data->fd, file_open_params);
        if (context_data->stream.ptr == NULL)
        {
            archi_file_close(context_data->fd);
            free(context_data);
            return NULL;
        }
    }

    return (archi_rcpointer_t*)context_data;
}

static
ARCHI_CONTEXT_FINAL_FUNC(archi_context_final__file)
{
    ARCHI_CONTEXT_DATA_TYPE(struct archi_context_data__file);

    if (context_data->stream.ptr != NULL)
        archi_file_stream_close(context_data->stream.ptr);
    else
        archi_file_close(context_data->fd);

    free(context_data);
}

static
ARCHI_CONTEXT_EVAL_FUNC(archi_context_eval__file)
{
    ARCHI_CONTEXT_ASSERT__NO_CALLS();
    ARCHI_CONTEXT_DATA_TYPE(struct archi_context_data__file);

    if (!strcmp(slot.name, "fd"))
    {
        if (slot.num_indices != 0)
            ARCHI_CONTEXT_ERROR__NUM_SLOT_INDICES("%s", "0");

        archi_file_descriptor_t fd = context_data->fd;

        archi_rcpointer_t value = {
            .ptr = &fd,
            .attr = ARCHI_POINTEE_MEM__DATA_TRANSIENT |
                ARCHI_POINTER_ATTR__PDATA(1, archi_file_descriptor_t),
        };

        ARCHI_CONTEXT_YIELD(value);
    }
    else
        ARCHI_CONTEXT_ERROR__SLOT_NAME();
}

const archi_context_interface_t
archi_context_interface__file = {
    .init_fn = archi_context_init__file,
    .final_fn = archi_context_final__file,
    .eval_fn = archi_context_eval__file,
};

/*****************************************************************************/

static
ARCHI_CONTEXT_INIT_FUNC(archi_context_init__file_std)
{
    // Parse parameters
    int stream_id = -1;
    {
        archi_plist_param_t parsed[] = {
            {.name = "id",
                .check = {archi_value_check__attr, (archi_pointer_attr_t[]){ARCHI_POINTER_ATTR__PDATA(1, int)}},
                .assign = {archi_plist_assign__value, ARCHI_SPAN(stream_id), NULL}},
            {0},
        };

        if (!archi_plist_parse(&params->n, true, parsed, false))
            return NULL;
    }

    archi_file_stream_t stream;
    switch (stream_id)
    {
        case 0:
            stream = stdin;
            break;

        case 1:
            stream = stdout;
            break;

        case 2:
            stream = stderr;
            break;

        default:
            ARCHI_ERROR_SET_CONST(ARCHI__ECONSTRAINT, "incorrect standard stream ID provided");
            return NULL;
    }

    // Construct the context
    ARCHI_CONTEXT_DATA_ALLOC(struct archi_context_data__file){
        .stream = {
            .ptr = stream,
            .attr = ARCHI_POINTEE_MEM__DATA_GENERIC |
                archi_pointer_attr__cdata(ARCHI_POINTER_DATA_TAG__FILE_STREAM),
        },
        .fd = archi_file_stream_descriptor(stream),
    };

    if (context_data->fd < 0)
    {
        free(context_data);
        return NULL;
    }

    return (archi_rcpointer_t*)context_data;
}

const archi_context_interface_t
archi_context_interface__file_std = {
    .init_fn = archi_context_init__file_std,
    .eval_fn = archi_context_eval__file,
};

