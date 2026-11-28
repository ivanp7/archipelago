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
 * @brief Context interface for OpenCL command queues.
 */

#include "archi/opencl/ctx/command_queue.var.h"
#include "archi/opencl/i/error.fun.h"
#include "archi/opencl/i/tag.def.h"
#include "archi/context/i/interface.def.h"
#include "archi_base/rcpointer.fun.h"
#include "archi_base/pointer.fun.h"
#include "archi_base/pointer.def.h"
#include "archi_base/util/plist.fun.h"
#include "archi_base/util/check.fun.h"

#include <CL/cl.h>

#include <stdlib.h> // for malloc(), free()
#include <string.h> // for strcmp()


struct archi_context_data__opencl_command_queue {
    archi_rcpointer_t command_queue;
    cl_platform_id platform_id;
    cl_device_id device_id;

    // References
    archi_rcpointer_t ref_context;
};

static
ARCHI_CONTEXT_INIT_FUNC(archi_context_init__opencl_command_queue)
{
    // Parse parameters
    archi_rcpointer_t opencl_context = {0};
    cl_device_id device_id = NULL;
    bool out_of_order_exec = false, profiling = false;
#if defined(cl_khr_priority_hints)
    cl_queue_priority_khr priority_hint = 0;
#endif
#if defined(cl_khr_throttle_hints)
    cl_queue_throttle_khr throttle_hint = 0;
#endif
    {
        archi_plist_param_t parsed[] = {
            {.name = "context",
                .check = {archi_value_check__attr, (archi_pointer_attr_t[]){archi_pointer_attr__cdata(ARCHI_POINTER_DATA_TAG__OPENCL_CONTEXT)}},
                .assign = {archi_plist_assign__rcpointer, ARCHI_SPAN(opencl_context), NULL}},
            {.name = "device_id",
                .check = {archi_value_check__attr, (archi_pointer_attr_t[]){archi_pointer_attr__cdata(ARCHI_POINTER_DATA_TAG__OPENCL_DEVICE_ID)}},
                .assign = {archi_plist_assign__dptr, ARCHI_SPAN(device_id), NULL}},
            {.name = "out_of_order_exec",
                .check = {archi_value_check__attr, (archi_pointer_attr_t[]){ARCHI_POINTER_ATTR__PDATA(1, char)}},
                .assign = {archi_plist_assign__bool, ARCHI_SPAN(out_of_order_exec), NULL}},
            {.name = "profiling",
                .check = {archi_value_check__attr, (archi_pointer_attr_t[]){ARCHI_POINTER_ATTR__PDATA(1, char)}},
                .assign = {archi_plist_assign__bool, ARCHI_SPAN(profiling), NULL}},
#if defined(cl_khr_priority_hints)
            {.name = "priority_hint",
                .check = {archi_value_check__attr, (archi_pointer_attr_t[]){ARCHI_POINTER_ATTR__PDATA(1, cl_queue_priority_khr)}},
                .assign = {archi_plist_assign__value, ARCHI_SPAN(priority_hint), NULL}},
#endif
#if defined(cl_khr_throttle_hints)
            {.name = "throttle_hint",
                .check = {archi_value_check__attr, (archi_pointer_attr_t[]){ARCHI_POINTER_ATTR__PDATA(1, cl_queue_throttle_khr)}},
                .assign = {archi_plist_assign__value, ARCHI_SPAN(throttle_hint), NULL}},
#endif
            {0},
        };

        if (!archi_plist_parse(&params->n, true, parsed, false))
            return NULL;
    }

    if (opencl_context.ptr == NULL)
    {
        ARCHI_ERROR_SET_CONST(ARCHI__ECONSTRAINT, "OpenCL context is not specified");
        return NULL;
    }
    else if (device_id == NULL)
    {
        ARCHI_ERROR_SET_CONST(ARCHI__ECONSTRAINT, "OpenCL device ID is not specified");
        return NULL;
    }

    // Construct the context
    ARCHI_CONTEXT_DATA_ALLOC(struct archi_context_data__opencl_command_queue){
        .command_queue = {
            .attr = ARCHI_POINTEE_MEM__DATA_GENERIC |
                archi_pointer_attr__cdata(ARCHI_POINTER_DATA_TAG__OPENCL_COMMAND_QUEUE),
        },
        .device_id = device_id,
    };

    if (!archi_rcpointer_claim(&opencl_context))
    {
        free(context_data);
        return NULL;
    }

    context_data->ref_context = opencl_context;

    // Get platform ID
    {
        cl_int ret = clGetDeviceInfo(device_id, CL_DEVICE_PLATFORM,
                sizeof(context_data->platform_id), &context_data->platform_id, NULL);
        if (ret != CL_SUCCESS)
        {
            archi_rcpointer_abandon(context_data->ref_context);
            free(context_data);

            ARCHI_ERROR_SET__OPENCL(ret, "couldn't obtain platform ID of the devices");
            return NULL;
        }
    }

    // Create the command queue
    cl_queue_properties properties[] = {
        CL_QUEUE_PROPERTIES, (out_of_order_exec ? CL_QUEUE_OUT_OF_ORDER_EXEC_MODE_ENABLE : 0) |
            (profiling ? CL_QUEUE_PROFILING_ENABLE : 0),
#if defined(cl_khr_priority_hints)
        CL_QUEUE_PRIORITY_KHR, priority_hint,
#endif
#if defined(cl_khr_throttle_hints)
        CL_QUEUE_THROTTLE_KHR, throttle_hint,
#endif
        0};

    cl_int ret;
    context_data->command_queue.ptr = clCreateCommandQueueWithProperties(
            opencl_context.ptr, device_id, properties, &ret);

    if (context_data->command_queue.ptr == NULL)
    {
        archi_rcpointer_abandon(context_data->ref_context);
        free(context_data);

        ARCHI_ERROR_SET__OPENCL(ret, "couldn't create an OpenCL command queue");
        return NULL;
    }

    return (archi_rcpointer_t*)context_data;
}

static
ARCHI_CONTEXT_FINAL_FUNC(archi_context_final__opencl_command_queue)
{
    ARCHI_CONTEXT_DATA_TYPE(struct archi_context_data__opencl_command_queue);

    clReleaseCommandQueue(context_data->command_queue.ptr);
    archi_rcpointer_abandon(context_data->ref_context);
    free(context_data);
}

static
ARCHI_CONTEXT_EVAL_FUNC(archi_context_eval__opencl_command_queue)
{
    ARCHI_CONTEXT_ASSERT__NO_CALLS();
    ARCHI_CONTEXT_DATA_TYPE(struct archi_context_data__opencl_command_queue);

    if (!strcmp(slot.name, "context"))
    {
        if (slot.num_indices != 0)
            ARCHI_CONTEXT_ERROR__NUM_SLOT_INDICES("%s", "0");

        ARCHI_CONTEXT_YIELD(context_data->ref_context);
    }
    else if (!strcmp(slot.name, "platform_id"))
    {
        if (slot.num_indices != 0)
            ARCHI_CONTEXT_ERROR__NUM_SLOT_INDICES("%s", "0");

        archi_rcpointer_t value = {
            .ptr = context_data->platform_id,
            .attr = ARCHI_POINTEE_MEM__DATA_GENERIC |
                archi_pointer_attr__cdata(ARCHI_POINTER_DATA_TAG__OPENCL_PLATFORM_ID),
        };

        ARCHI_CONTEXT_YIELD(value);
    }
    else if (!strcmp(slot.name, "device_id"))
    {
        if (slot.num_indices != 0)
            ARCHI_CONTEXT_ERROR__NUM_SLOT_INDICES("%s", "0");

        archi_rcpointer_t value = {
            .ptr = context_data->device_id,
            .attr = ARCHI_POINTEE_MEM__DATA_GENERIC |
                archi_pointer_attr__cdata(ARCHI_POINTER_DATA_TAG__OPENCL_DEVICE_ID),
        };

        ARCHI_CONTEXT_YIELD(value);
    }
    else
        ARCHI_CONTEXT_ERROR__SLOT_NAME();
}

const archi_context_interface_t
archi_context_interface__opencl_command_queue = {
    .init_fn = archi_context_init__opencl_command_queue,
    .final_fn = archi_context_final__opencl_command_queue,
    .eval_fn = archi_context_eval__opencl_command_queue,
};

