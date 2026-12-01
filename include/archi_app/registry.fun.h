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
 * @brief Context registry operations.
 */

#pragma once
#ifndef _ARCHI_APP_REGISTRY_FUN_H_
#define _ARCHI_APP_REGISTRY_FUN_H_

#include "archi_app/registry.typ.h"
#include "archi/context/i/slot.typ.h"
#include "archi_base/kvlist.typ.h"


/**
 * @brief Declare a registry operation function.
 *
 * `name` will be a string referring to the registry operation function
 * in an Archipelago input file.
 */
#define ARCHI_APP_REGISTRY_OPERATION_FUNCTION(name) \
    ARCHI_APP_REGISTRY_OPERATION_FUNC(archi_app_registry_op__##name)

/**
 * @brief Declare a registry operation function and define its data.
 */
#define ARCHI_APP_REGISTRY_OPERATION(name)          \
    ARCHI_APP_REGISTRY_OPERATION_FUNCTION(name);    \
    struct archi_app_registry_op_data__##name

/*****************************************************************************/

/**
 * @brief Parameter list description for context registry operation data.
 */
typedef struct archi_app_registry_op_data_params {
    const char *context_key; ///< Key of a parameter list context (dynamic parameter list).
    const archi_kvlist_t *list; ///< Static parameter list.
} archi_app_registry_op_data_params_t;

/*****************************************************************************/

/**
 * @brief Registry operation: delete a context.
 */
ARCHI_APP_REGISTRY_OPERATION(delete) {
    const char *key; ///< Key of the deleted context.
};

/**
 * @brief Registry operation: create a context alias.
 */
ARCHI_APP_REGISTRY_OPERATION(alias) {
    const char *key; ///< Key of a created context alias.
    const char *original_key; ///< Key of the original context.
};

/**
 * @brief Registry operation: create a new context using interface of another context.
 */
ARCHI_APP_REGISTRY_OPERATION(create_as) {
    const char *key; ///< Key of the created context.
    const char *sample_key; ///< Key of a context with the required interface.
    archi_app_registry_op_data_params_t init_params; ///< Context initialization parameters.
};

/**
 * @brief Registry operation: create a new context using interface obtained from another context slot.
 */
ARCHI_APP_REGISTRY_OPERATION(create_from) {
    const char *key; ///< Key of the created context.
    const char *source_key; ///< Key of a interface source context.
    archi_context_slot_t source_slot; ///< Source context slot.
    archi_app_registry_op_data_params_t init_params; ///< Context initialization parameters.
};

/**
 * @brief Registry operation: create a new parameter list context.
 */
ARCHI_APP_REGISTRY_OPERATION(create_plist) {
    const char *key; ///< Key of the created context.
    archi_app_registry_op_data_params_t params; ///< List of parameters.
};

/**
 * @brief Registry operation: create a new pointer context.
 */
ARCHI_APP_REGISTRY_OPERATION(create_ptr) {
    const char *key; ///< Key of the created context.
    archi_pointer_t pointee; ///< Pointee.
};

/**
 * @brief Registry operation: create a new data pointer array context.
 */
ARCHI_APP_REGISTRY_OPERATION(create_dptr_array) {
    const char *key; ///< Key of the created context.
    size_t length; ///< Length of the created array.
};

/**
 * @brief Registry operation: invoke context call.
 */
ARCHI_APP_REGISTRY_OPERATION(invoke) {
    const char *key; ///< Key of the target context.
    archi_context_slot_t slot; ///< Target context slot.
    archi_app_registry_op_data_params_t call_params; ///< Context call parameters.
};

/**
 * @brief Registry operation: unassign a context slot.
 */
ARCHI_APP_REGISTRY_OPERATION(unassign) {
    const char *key; ///< Key of the target context.
    archi_context_slot_t slot; ///< Target context slot.
};

/**
 * @brief Registry operation: assign a value to a context slot.
 */
ARCHI_APP_REGISTRY_OPERATION(assign) {
    const char *key; ///< Key of the target context.
    archi_context_slot_t slot; ///< Target context slot.
    archi_pointer_t value; ///< Value to set.
};

/**
 * @brief Registry operation: assign context slot to another context slot.
 */
ARCHI_APP_REGISTRY_OPERATION(assign_slot) {
    const char *key; ///< Key of the target context.
    archi_context_slot_t slot; ///< Target context slot.
    const char *source_key; ///< Key of the source context.
    archi_context_slot_t source_slot; ///< Source context slot.
};

/**
 * @brief Registry operation: assign context slot to another context slot (unsetting reference counter).
 */
ARCHI_APP_REGISTRY_OPERATION_FUNCTION(assign_slot_weak);

/**
 * @brief Registry operation: assign context slot to value returned by another context call.
 */
ARCHI_APP_REGISTRY_OPERATION(assign_call) {
    const char *key; ///< Key of the target context.
    archi_context_slot_t slot; ///< Target context slot.
    const char *source_key; ///< Key of the source context.
    archi_context_slot_t source_slot; ///< Source context slot.
    archi_app_registry_op_data_params_t source_call_params; ///< Source context call parameters.
};

/**
 * @brief Registry operation: assign context slot to value returned by another context call (unsetting reference counter).
 */
ARCHI_APP_REGISTRY_OPERATION_FUNCTION(assign_call_weak);

#endif // _ARCHI_APP_REGISTRY_FUN_H_

