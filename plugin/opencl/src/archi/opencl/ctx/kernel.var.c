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
 * @brief Context interface for OpenCL kernels.
 */

#include "archi/opencl/ctx/kernel.var.h"
#include "archi/opencl/i/error.fun.h"
#include "archi/opencl/i/tag.def.h"
#include "archi/context/i/interface.def.h"
#include "archi_base/rcpointer.fun.h"
#include "archi_base/pointer.fun.h"
#include "archi_base/pointer.def.h"
#include "archi_base/util/plist.fun.h"
#include "archi_base/util/check.fun.h"
#include "archi_base/util/string.fun.h"

#include <CL/cl.h>

#include <stdlib.h> // for malloc(), free()
#include <string.h> // for strcmp(), strlen()


struct archi_context_data__opencl_kernel {
    archi_rcpointer_t kernel;
    char *kernel_name;
    cl_uint num_arguments;

    // References
    archi_rcpointer_t ref_program;
};

static
ARCHI_CONTEXT_INIT_FUNC(archi_context_init__opencl_kernel_new)
{
    // Parse parameters
    archi_rcpointer_t program = {0};
    const char *kernel_name = NULL;
    {
        archi_plist_param_t parsed[] = {
            {.name = "program",
                .check = {archi_value_check__attr, (archi_pointer_attr_t[]){archi_pointer_attr__cdata(ARCHI_POINTER_DATA_TAG__OPENCL_PROGRAM)}},
                .assign = {archi_plist_assign__rcpointer, ARCHI_SPAN(program), NULL}},
            {.name = "name",
                .check = {archi_value_check__attr, (archi_pointer_attr_t[]){ARCHI_POINTER_ATTR__PDATA(2, char)}},
                .assign = {archi_plist_assign__dptr, ARCHI_SPAN(kernel_name), NULL}},
            {0},
        };

        if (!archi_plist_parse(&params->n, true, parsed, false))
            return NULL;
    }

    if (program.ptr == NULL)
    {
        ARCHI_ERROR_SET_CONST(ARCHI__ECONSTRAINT, "OpenCL program is not specified");
        return NULL;
    }
    else if (kernel_name == NULL)
    {
        ARCHI_ERROR_SET_CONST(ARCHI__ECONSTRAINT, "OpenCL kernel name is not specified");
        return NULL;
    }

    // Construct the context
    ARCHI_CONTEXT_DATA_ALLOC(struct archi_context_data__opencl_kernel){
        .kernel = {
            .attr = ARCHI_POINTEE_MEM__DATA_GENERIC |
                archi_pointer_attr__cdata(ARCHI_POINTER_DATA_TAG__OPENCL_KERNEL),
        },
    };

    if (!archi_rcpointer_claim(&program))
        goto failure;

    context_data->ref_program = program;

    context_data->kernel_name = archi_string_copy(kernel_name);
    if (context_data->kernel_name == NULL)
    {
        ARCHI_ERROR_SET_CONST(ARCHI__EMEMORY, "couldn't allocate kernel name copy");
        goto failure;
    }

    // Create the kernel
    cl_int ret;
    context_data->kernel.ptr = clCreateKernel(program.ptr, kernel_name, &ret);

    if (context_data->kernel.ptr == NULL)
    {
        ARCHI_ERROR_SET__OPENCL(ret, "couldn't create an OpenCL kernel");
        goto failure;
    }

    // Extract the number of kernel arguments
    ret = clGetKernelInfo(context_data->kernel.ptr, CL_KERNEL_NUM_ARGS,
            sizeof(context_data->num_arguments), &context_data->num_arguments, NULL);
    if (ret != CL_SUCCESS)
    {
        ARCHI_ERROR_SET__OPENCL(ret, "couldn't extract number of OpenCL kernel arguments");
        goto failure;
    }

    return (archi_rcpointer_t*)context_data;

failure:
    if (context_data->kernel.ptr != NULL)
        clReleaseKernel(context_data->kernel.ptr);
    archi_rcpointer_abandon(context_data->ref_program);
    free(context_data->kernel_name);
    free(context_data);

    return NULL;
}

static
ARCHI_CONTEXT_INIT_FUNC(archi_context_init__opencl_kernel_clone)
{
    // Parse parameters
    archi_rcpointer_t source_kernel = {0};
    {
        archi_plist_param_t parsed[] = {
            {.name = "kernel",
                .check = {archi_value_check__attr, (archi_pointer_attr_t[]){archi_pointer_attr__cdata(ARCHI_POINTER_DATA_TAG__OPENCL_KERNEL)}},
                .assign = {archi_plist_assign__rcpointer, ARCHI_SPAN(source_kernel), NULL}},
            {0},
        };

        if (!archi_plist_parse(&params->n, true, parsed, false))
            return NULL;
    }

    if (source_kernel.ptr == NULL)
    {
        ARCHI_ERROR_SET_CONST(ARCHI__ECONSTRAINT, "OpenCL kernel is not specified");
        return NULL;
    }

    // Construct the context
    ARCHI_CONTEXT_DATA_ALLOC(struct archi_context_data__opencl_kernel){
        .kernel = {
            .attr = ARCHI_POINTEE_MEM__DATA_GENERIC |
                archi_pointer_attr__cdata(ARCHI_POINTER_DATA_TAG__OPENCL_KERNEL),
        },
        .ref_program = {
            .attr = ARCHI_POINTEE_MEM__DATA_GENERIC |
                archi_pointer_attr__cdata(ARCHI_POINTER_DATA_TAG__OPENCL_PROGRAM),
            .ref_count = source_kernel.ref_count,
        },
    };

    // Clone the kernel
    cl_int ret;
    context_data->kernel.ptr = clCloneKernel(source_kernel.ptr, &ret);

    if (context_data->kernel.ptr == NULL)
    {
        ARCHI_ERROR_SET__OPENCL(ret, "couldn't clone an OpenCL kernel");
        goto failure;
    }

    // Obtain the kernel program
    ret = clGetKernelInfo(context_data->kernel.ptr, CL_KERNEL_PROGRAM,
            sizeof(context_data->ref_program.ptr), &context_data->ref_program.ptr, NULL);

    if (ret != CL_SUCCESS)
    {
        ARCHI_ERROR_SET__OPENCL(ret, "couldn't extract an OpenCL program from kernel");
        goto failure;
    }

    // Obtain the kernel name
    {
        size_t name_len;
        ret = clGetKernelInfo(context_data->kernel.ptr, CL_KERNEL_FUNCTION_NAME,
                0, NULL, &name_len);
        if (ret != CL_SUCCESS)
        {
            ARCHI_ERROR_SET__OPENCL(ret, "couldn't extract size of the name of an OpenCL kernel");
            goto failure;
        }

        context_data->kernel_name = malloc(name_len);
        if (context_data->kernel_name == NULL)
        {
            ARCHI_ERROR_SET_CONST(ARCHI__EMEMORY,
                    "couldn't allocate kernel name buffer (size = %zu)", name_len);
            goto failure;
        }

        ret = clGetKernelInfo(context_data->kernel.ptr, CL_KERNEL_FUNCTION_NAME,
                name_len, context_data->kernel_name, NULL);
        if (ret != CL_SUCCESS)
        {
            ARCHI_ERROR_SET__OPENCL(ret, "couldn't extract name of an OpenCL kernel");
            goto failure;
        }
    }

    // Extract the number of kernel arguments
    ret = clGetKernelInfo(context_data->kernel.ptr, CL_KERNEL_NUM_ARGS,
            sizeof(context_data->num_arguments), &context_data->num_arguments, NULL);
    if (ret != CL_SUCCESS)
    {
        ARCHI_ERROR_SET__OPENCL(ret, "couldn't extract number of OpenCL kernel arguments");
        goto failure;
    }

    return (archi_rcpointer_t*)context_data;

failure:
    if (context_data->kernel.ptr != NULL)
        clReleaseKernel(context_data->kernel.ptr);
    free(context_data->kernel_name);
    free(context_data);

    return NULL;
}

static
ARCHI_CONTEXT_FINAL_FUNC(archi_context_final__opencl_kernel)
{
    ARCHI_CONTEXT_DATA_TYPE(struct archi_context_data__opencl_kernel);

    clReleaseKernel(context_data->kernel.ptr);
    if (context_data->ref_program.ref_count != ARCHI_CONTEXT_REF_COUNT)
        archi_rcpointer_abandon(context_data->ref_program);
    free(context_data->kernel_name);
    free(context_data);
}

static
ARCHI_CONTEXT_EVAL_FUNC(archi_context_eval__opencl_kernel)
{
    ARCHI_CONTEXT_ASSERT__NO_CALLS();
    ARCHI_CONTEXT_DATA_TYPE(struct archi_context_data__opencl_kernel);

    if (!strcmp(slot.name, "program"))
    {
        if (slot.num_indices != 0)
            ARCHI_CONTEXT_ERROR__NUM_SLOT_INDICES("%s", "0");

        ARCHI_CONTEXT_YIELD(context_data->ref_program);
    }
    else if (!strcmp(slot.name, "name"))
    {
        if (slot.num_indices != 0)
            ARCHI_CONTEXT_ERROR__NUM_SLOT_INDICES("%s", "0");

        archi_rcpointer_t value = {
            .ptr = context_data->kernel_name,
            .attr = ARCHI_POINTEE_MEM__DATA_GENERIC |
                ARCHI_POINTER_ATTR__PDATA(strlen(context_data->kernel_name) + 1, char),
            .ref_count = ARCHI_CONTEXT_REF_COUNT,
        };

        ARCHI_CONTEXT_YIELD(value);
    }
    else if (!strcmp(slot.name, "num_args"))
    {
        if (slot.num_indices != 0)
            ARCHI_CONTEXT_ERROR__NUM_SLOT_INDICES("%s", "0");

        cl_uint num_arguments = context_data->num_arguments;

        archi_rcpointer_t value = {
            .ptr = &num_arguments,
            .attr = ARCHI_POINTEE_MEM__DATA_TRANSIENT |
                ARCHI_POINTER_ATTR__PDATA(1, cl_uint),
        };

        ARCHI_CONTEXT_YIELD(value);
    }
    else
        ARCHI_CONTEXT_ERROR__SLOT_NAME();
}

static
ARCHI_CONTEXT_SET_FUNC(archi_context_set__opencl_kernel)
{
    ARCHI_CONTEXT_ASSERT__NO_UNSET();
    ARCHI_CONTEXT_DATA_TYPE(struct archi_context_data__opencl_kernel);

    if (!strcmp(slot.name, "arg.local_mem_size"))
    {
        if (slot.num_indices != 1)
            ARCHI_CONTEXT_ERROR__NUM_SLOT_INDICES("%s", "1");
        else if (!archi_pointer_attr_compatible(value.attr,
                    ARCHI_POINTER_ATTR__PDATA(1, size_t)))
        {
            ARCHI_ERROR_SET_CONST(ARCHI__ECONSTRAINT, "assigned value is not a size");
            return;
        }

        archi_context_slot_index_t arg_index = slot.index[0];
        if ((arg_index < 0) || ((size_t)arg_index >= context_data->num_arguments))
            ARCHI_CONTEXT_ERROR__SLOT_INDEX(0, "[%s; %u)", "0", context_data->num_arguments);

        size_t arg_size = *(size_t*)value.ptr;

        cl_int ret = clSetKernelArg(context_data->kernel.ptr, arg_index, arg_size, NULL);
        if (ret != CL_SUCCESS)
        {
            ARCHI_ERROR_SET__OPENCL(ret, "couldn't set OpenCL kernel argument #%lli", arg_index);
            return;
        }
    }
    else if (!strcmp(slot.name, "arg.value"))
    {
        if (slot.num_indices != 1)
            ARCHI_CONTEXT_ERROR__NUM_SLOT_INDICES("%s", "1");

        ptrdiff_t length;
        size_t stride;

        if (!archi_pointer_attr_unpk__pdata(value.attr, &length, &stride, NULL))
            return;

        archi_context_slot_index_t arg_index = slot.index[0];
        if ((arg_index < 0) || ((size_t)arg_index >= context_data->num_arguments))
            ARCHI_CONTEXT_ERROR__SLOT_INDEX(0, "[%s; %u)", "0", context_data->num_arguments);

        cl_int ret = clSetKernelArg(context_data->kernel.ptr, arg_index, length * stride, value.ptr);
        if (ret != CL_SUCCESS)
        {
            ARCHI_ERROR_SET__OPENCL(ret, "couldn't set OpenCL kernel argument #%lli", arg_index);
            return;
        }
    }
    else if (!strcmp(slot.name, "arg.mem_object"))
    {
        if (slot.num_indices != 1)
            ARCHI_CONTEXT_ERROR__NUM_SLOT_INDICES("%s", "1");
        else if (!archi_pointer_attr_compatible(value.attr,
                    archi_pointer_attr__cdata(ARCHI_POINTER_DATA_TAG__OPENCL_MEM_OBJECT)))
        {
            ARCHI_ERROR_SET_CONST(ARCHI__ECONSTRAINT, "assigned value is not a memory object");
            return;
        }

        archi_context_slot_index_t arg_index = slot.index[0];
        if ((arg_index < 0) || ((size_t)arg_index >= context_data->num_arguments))
            ARCHI_CONTEXT_ERROR__SLOT_INDEX(0, "[%s; %u)", "0", context_data->num_arguments);

        cl_int ret = clSetKernelArg(context_data->kernel.ptr, arg_index, sizeof(cl_mem), value.ptr);
        if (ret != CL_SUCCESS)
        {
            ARCHI_ERROR_SET__OPENCL(ret, "couldn't set OpenCL kernel argument #%lli", arg_index);
            return;
        }
    }
    else if (!strcmp(slot.name, "arg.svm_ptr"))
    {
        if (slot.num_indices != 1)
            ARCHI_CONTEXT_ERROR__NUM_SLOT_INDICES("%s", "1");
        else if (!archi_pointer_attr_compatible(value.attr,
                    archi_pointer_attr__cdata(0)))
        {
            ARCHI_ERROR_SET_CONST(ARCHI__ECONSTRAINT, "assigned value is not data");
            return;
        }

        archi_context_slot_index_t arg_index = slot.index[0];
        if ((arg_index < 0) || ((size_t)arg_index >= context_data->num_arguments))
            ARCHI_CONTEXT_ERROR__SLOT_INDEX(0, "[%s; %u)", "0", context_data->num_arguments);

        cl_int ret = clSetKernelArgSVMPointer(context_data->kernel.ptr, arg_index, value.ptr);
        if (ret != CL_SUCCESS)
        {
            ARCHI_ERROR_SET__OPENCL(ret, "couldn't set OpenCL kernel argument #%lli (SVM)", arg_index);
            return;
        }
    }
    else if (!strcmp(slot.name, "exec_info.svm_ptrs"))
    {
        if (slot.num_indices != 0)
            ARCHI_CONTEXT_ERROR__NUM_SLOT_INDICES("%s", "0");

        ptrdiff_t length;
        size_t stride;

        if (!archi_pointer_attr_unpk__pdata(value.attr, &length, &stride, NULL))
            return;
        else if (stride != sizeof(void*))
        {
            ARCHI_ERROR_SET_CONST(ARCHI__ECONSTRAINT, "assigned value is not an array of data pointers");
            return;
        }

        ARCHI_POINTER_NULLIFY_EMPTY(value);

        cl_int ret = clSetKernelExecInfo(context_data->kernel.ptr, CL_KERNEL_EXEC_INFO_SVM_PTRS,
                length * stride, value.ptr);
        if (ret != CL_SUCCESS)
        {
            ARCHI_ERROR_SET__OPENCL(ret, "couldn't set OpenCL kernel SVM pointers");
            return;
        }
    }
    else
        ARCHI_CONTEXT_ERROR__SLOT_NAME();
}

const archi_context_interface_t
archi_context_interface__opencl_kernel_new = {
    .init_fn = archi_context_init__opencl_kernel_new,
    .final_fn = archi_context_final__opencl_kernel,
    .eval_fn = archi_context_eval__opencl_kernel,
    .set_fn = archi_context_set__opencl_kernel,
};

const archi_context_interface_t
archi_context_interface__opencl_kernel_clone = {
    .init_fn = archi_context_init__opencl_kernel_clone,
    .final_fn = archi_context_final__opencl_kernel,
    .eval_fn = archi_context_eval__opencl_kernel,
    .set_fn = archi_context_set__opencl_kernel,
};

