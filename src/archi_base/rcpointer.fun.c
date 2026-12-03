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
 * @brief Operations with reference-counted generic pointers.
 */

#include "archi_base/rcpointer.fun.h"
#include "archi_base/pointer.fun.h"
#include "archi_base/pointer.def.h"
#include "archi_base/ref_count.fun.h"
#include "archi_base/error.fun.h"
#include "archi_base/error.def.h"

#include <stdlib.h> // for aligned_alloc(), free()
#include <string.h> // for memcpy()


archi_rcpointer_t
archi_rcpointer(
        archi_pointer_t p,
        archi_refcount_t ref_count)
{
    return (archi_rcpointer_t){
        .p = p,
        .ref_count = (!ARCHI_POINTER_IS_NULL(p) && !ARCHI_POINTER_TO_TRANSIENT_DATA(p.attr)) ? ref_count : NULL,
    };
}

archi_rcpointer_t
archi_rcpointer_memcopy(
        archi_rcpointer_t source)
{
    // Check validness of source pointer
    if (ARCHI_POINTER_TO_FUNCTION(source.attr))
    {
        ARCHI_ERROR_SET_CONST(ARCHI__ECONSTRAINT, "cannot copy a function");
        return (archi_rcpointer_t){0};
    }
    else if (ARCHI_POINTER_TO_COMPLEX_DATA(source.attr))
    {
        ARCHI_ERROR_SET_CONST(ARCHI__ECONSTRAINT, "cannot copy complex data: doesn't know the size");
        return (archi_rcpointer_t){0};
    }
    else if (!archi_pointer_valid(source.p))
        return (archi_rcpointer_t){0};

    // Parse source pointer attributes
    ptrdiff_t length;
    size_t stride, alignment;
    if (!archi_pointer_attr_unpk__pdata(source.attr, &length, &stride, &alignment))
        return (archi_rcpointer_t){0};

    // Copy the pointer
    archi_rcpointer_t copy = source;

    // Change pointer type
    copy.attr &= ~ARCHI_POINTER_ATTR_MASK__MEM_KIND;
    copy.attr |= ARCHI_POINTEE_MEM__DATA_WRITABLE;

    if (source.ptr != NULL)
    {
        // Allocate the memory copy
        size_t size = length * stride;

        copy.ptr = aligned_alloc(alignment, size);
        if (copy.ptr == NULL)
        {
            ARCHI_ERROR_SET_CONST(ARCHI__EMEMORY, "couldn't allocate memory copy (%zu bytes, alignment = %#zx)",
                    size, alignment);
            return (archi_rcpointer_t){0};
        }

        // Allocate the reference counter
        copy.ref_count = archi_refcount_alloc(free, copy.ptr);
        if (copy.ref_count == NULL)
        {
            free(copy.ptr);

            ARCHI_ERROR_SET_CONST(ARCHI__EMEMORY, "couldn't allocate reference counter of memory copy");
            return (archi_rcpointer_t){0};
        }

        // Copy memory contents
        memcpy(copy.ptr, source.ptr, size);
    }

    return copy;
}

bool
archi_rcpointer_claim(
        archi_rcpointer_t *entity)
{
    if (entity == NULL)
    {
        ARCHI_ERROR_SET_CONST(ARCHI__ECONSTRAINT, "pointer to claimed entity is NULL");
        return false;
    }

    if (!ARCHI_POINTER_TO_TRANSIENT_DATA(entity->attr))
        archi_refcount_increment(entity->ref_count);
    else
    {
        archi_rcpointer_t entity_copy = archi_rcpointer_memcopy(*entity);
        if ((entity_copy.ptr == NULL) && (entity->ptr != NULL))
            return false;

        *entity = entity_copy;
    }

    return true;
}

void
archi_rcpointer_abandon(
        archi_rcpointer_t entity)
{
    archi_refcount_decrement(entity.ref_count);
}

bool
archi_rcpointer_replace(
        archi_rcpointer_t *claimed_entity,
        archi_rcpointer_t abandoned_entity)
{
    if (!archi_rcpointer_claim(claimed_entity))
        return false;

    archi_rcpointer_abandon(abandoned_entity);

    return true;
}

