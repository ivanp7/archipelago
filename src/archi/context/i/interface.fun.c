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
 * @brief Interface operations on contexts.
 */

#include "archi/context/i/interface.fun.h"
#include "archi/context/i/interface.typ.h"
#include "archi/context/i/interface.def.h"
#include "archi/context/i/tag.def.h"
#include "archi_base/pointer.fun.h"
#include "archi_base/pointer.def.h"
#include "archi_base/ref_count.fun.h"
#include "archi_base/error.fun.h"
#include "archi_base/error.def.h"

#include <stdlib.h> // for malloc(), free()


struct archi_context {
    archi_rcpointer_t interface; ///< Context interface.
    archi_rcpointer_t *data;     ///< Context data.
    archi_refcount_t ref_count;  ///< Context reference counter.
};

archi_rcpointer_t
archi_context_interface(
        archi_context_t context)
{
    if (context == NULL)
        return (archi_rcpointer_t){0};

    return context->interface;
}

archi_rcpointer_t
archi_context_data(
        archi_context_t context)
{
    if (context == NULL)
        return (archi_rcpointer_t){0};

    archi_rcpointer_t context_data = *context->data;
    context_data.ref_count = context->ref_count;

    return context_data;
}

/*****************************************************************************/

static
ARCHI_DESTRUCTOR_FUNC(archi_context_destructor)
{
    archi_context_t context = data;

    const archi_context_interface_t *interface_ptr = context->interface.cptr;

    // Finalize the context
    if (interface_ptr->final_fn != NULL)
    {
        /*************************************/
        interface_ptr->final_fn(context->data);
        /*************************************/
    }

    // Decrement the reference count of the interface
    archi_refcount_decrement(context->interface.ref_count);

    // Destroy the context object
    free(context);
}

archi_context_t
archi_context_initialize(
        archi_rcpointer_t interface,
        const archi_krcvlist_t *params)
{
    // Check the context interface
    if (!archi_pointer_valid(interface.p))
    {
        ARCHI_ERROR_MESSAGE("context interface pointer is invalid: %s",
                archi_error()->message);
        return NULL;
    }

    if (!archi_pointer_attr_compatible(interface.attr,
                archi_pointer_attr__cdata(ARCHI_POINTER_DATA_TAG__CONTEXT_INTERFACE)))
    {
        ARCHI_ERROR_MESSAGE("context interface pointer attributes are incorrect: %s",
                archi_error()->message);
        return NULL;
    }
    else if (interface.cptr == NULL)
    {
        ARCHI_ERROR_SET_CONST(ARCHI__ECONSTRAINT, "context interface pointer is NULL");
        return NULL;
    }
    else if (ARCHI_POINTER_TO_TRANSIENT_DATA(interface.attr))
    {
        ARCHI_ERROR_SET_CONST(ARCHI__ECONSTRAINT, "context interface is at transient memory");
        return NULL;
    }

    const archi_context_interface_t *interface_ptr = interface.cptr;
    if (interface_ptr->init_fn == NULL)
    {
        ARCHI_ERROR_SET_CONST(ARCHI__ECONSTRAINT, "context interface doesn't have init_fn()");
        return NULL;
    }

    // Allocate the context object and its reference counter
    archi_context_t context = malloc(sizeof(*context));
    if (context == NULL)
    {
        ARCHI_ERROR_SET_CONST(ARCHI__EMEMORY, "couldn't allocate context object");
        return NULL;
    }

    *context = (struct archi_context){
        .interface = interface,
        .ref_count = archi_refcount_alloc(archi_context_destructor, context),
    };

    if (context->ref_count == NULL)
    {
        ARCHI_ERROR_SET_CONST(ARCHI__EMEMORY, "couldn't allocate context reference counter");
        goto failure;
    }

    // Initialize the context
    ARCHI_ERROR_RESET();
    /*********************************************/
    context->data = interface_ptr->init_fn(params);
    /*********************************************/

    if (context->data == NULL)
    {
        if (archi_error()->code == 0)
            ARCHI_ERROR_SET_CONST(ARCHI__ECONTRACT,
                    "init_fn() returned zero status code on failure");
        goto failure;
    }

    // Increment the reference count of the interface
    archi_refcount_increment(interface.ref_count);

    return context;

failure:
    archi_refcount_free(context->ref_count);
    free(context);

    return NULL;
}

void
archi_context_finalize(
        archi_context_t context)
{
    if (context == NULL)
        return;

    // Decrement the reference count of the context itself
    archi_refcount_decrement(context->ref_count);
}

struct archi_context_callback_wrapper_data {
    archi_context_callback_t callback;
    int times_called;

    archi_refcount_t context_ref_count;
    archi_refcount_t interface_ref_count;
};

static
ARCHI_CONTEXT_CALLBACK_FUNC(archi_context_callback_wrapper)
{
    struct archi_context_callback_wrapper_data *wrapper_data = data.ptr;

    // Protect the callback from multiple calls
    if (wrapper_data->times_called == 0)
        wrapper_data->times_called = 1;
    else
    {
        wrapper_data->times_called = 2;
        return; // don't call the callback function multiple times
    }

    // Check the pointer for validness
    if (!archi_pointer_valid(value.p))
    {
        ARCHI_ERROR_MESSAGE("pointer yielded by context is invalid: %s",
                archi_error()->message);
        return;
    }

    // Process the reference counter pointer
    if (ARCHI_POINTER_IS_NULL(value.p) || ARCHI_POINTER_TO_TRANSIENT_DATA(value.attr))
        value.ref_count = NULL;
    else
    {
        // Substitute reference counter if needed
        if (value.ref_count == ARCHI_CONTEXT_REF_COUNT)
            value.ref_count = wrapper_data->context_ref_count;
        else if (value.ref_count == ARCHI_CONTEXT_INTERFACE_REF_COUNT)
            value.ref_count = wrapper_data->interface_ref_count;
    }

    // Call the user callback
    /**********************************************************************/
    if (wrapper_data->callback.function != NULL)
        wrapper_data->callback.function(value, wrapper_data->callback.data);
    /**********************************************************************/
}

void
archi_context_get(
        archi_context_t context,
        archi_context_slot_t slot,
        archi_context_callback_t callback)
{
    // Perform necessary checks
    if (context == NULL)
    {
        ARCHI_ERROR_SET_CONST(ARCHI__ECONSTRAINT, "context is NULL");
        return;
    }
    else if (callback.function == NULL)
    {
        ARCHI_ERROR_SET_CONST(ARCHI__ECONSTRAINT, "context callback function is NULL");
        return;
    }

    if (!archi_pointer_valid(callback.data))
    {
        ARCHI_ERROR_MESSAGE("context callback data pointer is invalid: %s",
                archi_error()->message);
        return;
    }

    if (slot.name == NULL)
        slot.name = "";

    if (!ARCHI_CONTEXT_SLOT_VALID(slot))
    {
        ARCHI_ERROR_SET_CONST(ARCHI__ECONSTRAINT, "context slot is invalid");
        return;
    }

    if (ARCHI_CONTEXT_SLOT_EMPTY(slot))
    {
        // Process empty slot
        /************************************************************/
        callback.function(archi_context_data(context), callback.data);
        /************************************************************/
    }
    else
    {
        // Check context interface
        const archi_context_interface_t *interface_ptr = context->interface.cptr;
        if (interface_ptr->eval_fn == NULL)
        {
            ARCHI_ERROR_SET_CONST(ARCHI__ECONSTRAINT,
                    "context interface doesn't have eval_fn()");
            return;
        }

        // Prepare callback wrapper data
        struct archi_context_callback_wrapper_data wrapper_data = {
            .callback = callback,

            .context_ref_count = context->ref_count,
            .interface_ref_count = context->interface.ref_count,
        };

        // Call the evaluation function
        ARCHI_ERROR_RESET();
        /****************************************************************************/
        interface_ptr->eval_fn(context->data, slot, false, NULL,
                (archi_context_callback_t){.function = archi_context_callback_wrapper,
                .data.ptr = &wrapper_data});
        /****************************************************************************/

        if (wrapper_data.times_called == 0)
        {
            if (archi_error()->code == 0)
                ARCHI_ERROR_SET_CONST(ARCHI__ECONTRACT,
                        "eval_fn() didn't call callback function and returned zero status code");
        }
        else if (wrapper_data.times_called > 1)
            ARCHI_ERROR_SET_CONST(ARCHI__ECONSTRAINT,
                    "context callback has been called by eval_fn() more than once");
    }
}

void
archi_context_call(
        archi_context_t context,
        archi_context_slot_t slot,
        const archi_krcvlist_t *params,
        archi_context_callback_t callback)
{
    // Perform necessary checks
    if (context == NULL)
    {
        ARCHI_ERROR_SET_CONST(ARCHI__ECONSTRAINT, "context is NULL");
        return;
    }

    if ((callback.function != NULL) && !archi_pointer_valid(callback.data))
    {
        ARCHI_ERROR_MESSAGE("context callback data pointer is invalid: %s",
                archi_error()->message);
        return;
    }

    if (slot.name == NULL)
        slot.name = "";

    if (!ARCHI_CONTEXT_SLOT_VALID(slot))
    {
        ARCHI_ERROR_SET_CONST(ARCHI__ECONSTRAINT, "context slot is invalid");
        return;
    }

    // Check context interface
    const archi_context_interface_t *interface_ptr = context->interface.cptr;
    if (interface_ptr->eval_fn == NULL)
    {
        ARCHI_ERROR_SET_CONST(ARCHI__ECONSTRAINT, "context interface doesn't have eval_fn()");
        return;
    }

    // Prepare callback wrapper data
    struct archi_context_callback_wrapper_data wrapper_data = {
        .callback = callback,

        .context_ref_count = context->ref_count,
        .interface_ref_count = context->interface.ref_count,
    };

    // Call the evaluation function
    ARCHI_ERROR_RESET();
    /****************************************************************************/
    interface_ptr->eval_fn(context->data, slot, true, params,
            (archi_context_callback_t){.function = archi_context_callback_wrapper,
            .data.ptr = &wrapper_data});
    /****************************************************************************/

    if (wrapper_data.times_called == 0)
    {
        if ((archi_error()->code == 0) && (callback.function != NULL))
            ARCHI_ERROR_SET_CONST(ARCHI__ECONSTRAINT,
                    "eval_fn() didn't call callback function, but an output value was expected");
    }
    else if (wrapper_data.times_called > 1)
        ARCHI_ERROR_SET_CONST(ARCHI__ECONSTRAINT,
                "context callback has been called by eval_fn() more than once");
}

void
archi_context_set(
        archi_context_t context,
        archi_context_slot_t slot,
        archi_rcpointer_t value)
{
    // Perform necessary checks
    if (context == NULL)
    {
        ARCHI_ERROR_SET_CONST(ARCHI__ECONSTRAINT, "context is NULL");
        return;
    }

    if (slot.name == NULL)
        slot.name = "";

    if (!ARCHI_CONTEXT_SLOT_VALID(slot))
    {
        ARCHI_ERROR_SET_CONST(ARCHI__ECONSTRAINT, "context slot is invalid");
        return;
    }
    else if (ARCHI_CONTEXT_SLOT_EMPTY(slot))
    {
        ARCHI_ERROR_SET_CONST(ARCHI__ECONSTRAINT, "context slot is empty");
        return;
    }

    if (!archi_pointer_valid(value.p))
    {
        ARCHI_ERROR_MESSAGE("value assigned to context slot is invalid: %s",
                archi_error()->message);
        return;
    }

    // Check context interface
    const archi_context_interface_t *interface_ptr = context->interface.cptr;
    if (interface_ptr->set_fn == NULL)
    {
        ARCHI_ERROR_SET_CONST(ARCHI__ECONSTRAINT, "context interface doesn't have set_fn()");
        return;
    }

    // Call the setter function
    /*******************************************************/
    interface_ptr->set_fn(context->data, slot, false, value);
    /*******************************************************/
}

void
archi_context_unset(
        archi_context_t context,
        archi_context_slot_t slot)
{
    // Perform necessary checks
    if (context == NULL)
    {
        ARCHI_ERROR_SET_CONST(ARCHI__ECONSTRAINT, "context is NULL");
        return;
    }

    if (slot.name == NULL)
        slot.name = "";

    if (!ARCHI_CONTEXT_SLOT_VALID(slot))
    {
        ARCHI_ERROR_SET_CONST(ARCHI__ECONSTRAINT, "context slot is invalid");
        return;
    }
    else if (ARCHI_CONTEXT_SLOT_EMPTY(slot))
    {
        ARCHI_ERROR_SET_CONST(ARCHI__ECONSTRAINT, "context slot is empty");
        return;
    }

    // Check context interface
    const archi_context_interface_t *interface_ptr = context->interface.cptr;
    if (interface_ptr->set_fn == NULL)
    {
        ARCHI_ERROR_SET_CONST(ARCHI__ECONSTRAINT, "context interface doesn't have set_fn()");
        return;
    }

    // Call the setter function
    /***********************************************************************/
    interface_ptr->set_fn(context->data, slot, true, (archi_rcpointer_t){0});
    /***********************************************************************/
}

/*****************************************************************************/

struct archi_context_set__callback_data {
    archi_context_set_func_t set_fn;
    archi_rcpointer_t *context_data;
    archi_context_slot_t slot;
    bool weak_ref;
};

static
ARCHI_CONTEXT_CALLBACK_FUNC(archi_context_set__callback)
{
    struct archi_context_set__callback_data *callback_data = data.ptr;

    if (callback_data->weak_ref)
        value.ref_count = NULL;

    /************************************************************************************/
    callback_data->set_fn(callback_data->context_data, callback_data->slot, false, value);
    /************************************************************************************/
}

void
archi_context_set_from_get(
        archi_context_t context,
        archi_context_slot_t slot,

        archi_context_t src_context,
        archi_context_slot_t src_slot,
        bool weak_ref)
{
    // Perform necessary checks
    if (context == NULL)
    {
        ARCHI_ERROR_SET_CONST(ARCHI__ECONSTRAINT, "destination context is NULL");
        return;
    }
    else if (src_context == NULL)
    {
        ARCHI_ERROR_SET_CONST(ARCHI__ECONSTRAINT, "source context is NULL");
        return;
    }

    if (slot.name == NULL)
        slot.name = "";
    if (src_slot.name == NULL)
        src_slot.name = "";

    if (!ARCHI_CONTEXT_SLOT_VALID(slot))
    {
        ARCHI_ERROR_SET_CONST(ARCHI__ECONSTRAINT, "destination context slot is invalid");
        return;
    }
    else if (!ARCHI_CONTEXT_SLOT_VALID(src_slot))
    {
        ARCHI_ERROR_SET_CONST(ARCHI__ECONSTRAINT, "source context slot is invalid");
        return;
    }
    else if (ARCHI_CONTEXT_SLOT_EMPTY(slot))
    {
        ARCHI_ERROR_SET_CONST(ARCHI__ECONSTRAINT, "destination context slot is empty");
        return;
    }

    // Check context interfaces
    const archi_context_interface_t *interface_ptr = context->interface.cptr;
    const archi_context_interface_t *src_interface_ptr = src_context->interface.cptr;

    if (interface_ptr->set_fn == NULL)
    {
        ARCHI_ERROR_SET_CONST(ARCHI__ECONSTRAINT, "destination context interface doesn't have set_fn()");
        return;
    }
    else if (!ARCHI_CONTEXT_SLOT_EMPTY(src_slot) && (src_interface_ptr->eval_fn == NULL))
    {
        ARCHI_ERROR_SET_CONST(ARCHI__ECONSTRAINT,
                "source context interface doesn't have eval_fn()");
        return;
    }

    // Prepare callback data
    struct archi_context_set__callback_data callback_data = {
        .set_fn = interface_ptr->set_fn,
        .context_data = context->data,
        .slot = slot,
        .weak_ref = weak_ref,
    };

    if (ARCHI_CONTEXT_SLOT_EMPTY(src_slot))
    {
        // Process empty source slot
        /**********************************************************/
        archi_context_set__callback(archi_context_data(src_context),
                (archi_pointer_t){.ptr = &callback_data});
        /**********************************************************/
    }
    else
    {
        // Prepare callback wrapper data
        struct archi_context_callback_wrapper_data wrapper_data = {
            .callback = {
                .function = archi_context_set__callback,
                .data.ptr = &callback_data,
            },

            .context_ref_count = src_context->ref_count,
            .interface_ref_count = src_context->interface.ref_count,
        };

        // Call the evaluation function
        ARCHI_ERROR_RESET();
        /****************************************************************************/
        src_interface_ptr->eval_fn(src_context->data, src_slot, false, NULL,
                (archi_context_callback_t){.function = archi_context_callback_wrapper,
                .data.ptr = &wrapper_data});
        /****************************************************************************/

        if (wrapper_data.times_called == 0)
        {
            if (archi_error()->code == 0)
                ARCHI_ERROR_SET_CONST(ARCHI__ECONTRACT,
                        "eval_fn() didn't call callback function and returned zero status code");
        }
        else if (wrapper_data.times_called > 1)
            ARCHI_ERROR_SET_CONST(ARCHI__ECONSTRAINT,
                    "context callback has been called by eval_fn() more than once");
    }
}

void
archi_context_set_from_call(
        archi_context_t context,
        archi_context_slot_t slot,

        archi_context_t src_context,
        archi_context_slot_t src_slot,
        const archi_krcvlist_t *src_params,
        bool weak_ref)
{
    // Perform necessary checks
    if (context == NULL)
    {
        ARCHI_ERROR_SET_CONST(ARCHI__ECONSTRAINT, "destination context is NULL");
        return;
    }
    else if (src_context == NULL)
    {
        ARCHI_ERROR_SET_CONST(ARCHI__ECONSTRAINT, "source context is NULL");
        return;
    }

    if (slot.name == NULL)
        slot.name = "";
    if (src_slot.name == NULL)
        src_slot.name = "";

    if (!ARCHI_CONTEXT_SLOT_VALID(slot))
    {
        ARCHI_ERROR_SET_CONST(ARCHI__ECONSTRAINT, "destination context slot is invalid");
        return;
    }
    else if (!ARCHI_CONTEXT_SLOT_VALID(src_slot))
    {
        ARCHI_ERROR_SET_CONST(ARCHI__ECONSTRAINT, "source context slot is invalid");
        return;
    }
    else if (ARCHI_CONTEXT_SLOT_EMPTY(slot))
    {
        ARCHI_ERROR_SET_CONST(ARCHI__ECONSTRAINT, "destination context slot is empty");
        return;
    }

    // Check context interfaces
    const archi_context_interface_t *interface_ptr = context->interface.cptr;
    const archi_context_interface_t *src_interface_ptr = src_context->interface.cptr;

    if (interface_ptr->set_fn == NULL)
    {
        ARCHI_ERROR_SET_CONST(ARCHI__ECONSTRAINT, "destination context interface doesn't have set_fn()");
        return;
    }
    else if (src_interface_ptr->eval_fn == NULL)
    {
        ARCHI_ERROR_SET_CONST(ARCHI__ECONSTRAINT,
                "source context interface doesn't have eval_fn()");
        return;
    }

    // Prepare callback data
    struct archi_context_set__callback_data callback_data = {
        .set_fn = interface_ptr->set_fn,
        .context_data = context->data,
        .slot = slot,
        .weak_ref = weak_ref,
    };

    // Prepare callback wrapper data
    struct archi_context_callback_wrapper_data wrapper_data = {
        .callback = {
            .function = archi_context_set__callback,
            .data.ptr = &callback_data,
        },

        .context_ref_count = src_context->ref_count,
        .interface_ref_count = src_context->interface.ref_count,
    };

    // Call the evaluation function
    ARCHI_ERROR_RESET();
    /****************************************************************************/
    src_interface_ptr->eval_fn(src_context->data, src_slot, true, src_params,
            (archi_context_callback_t){.function = archi_context_callback_wrapper,
            .data.ptr = &wrapper_data});
    /****************************************************************************/

    if (wrapper_data.times_called == 0)
    {
        if (archi_error()->code == 0)
            ARCHI_ERROR_SET_CONST(ARCHI__ECONTRACT,
                    "eval_fn() didn't call callback function and returned zero status code");
    }
    else if (wrapper_data.times_called > 1)
        ARCHI_ERROR_SET_CONST(ARCHI__ECONSTRAINT,
                "context callback has been called by eval_fn() more than once");
}

