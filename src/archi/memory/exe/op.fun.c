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
 * @brief DEG operation functions for memory operations.
 */

#include "archi/memory/exe/op.fun.h"
#include "archi/memory/exe/op.typ.h"
#include "archi/memory/exe/tag.def.h"
#include "archi/exec/i/operation.def.h"
#include "archi_base/pointer.fun.h"
#include "archi_base/util/memory.fun.h"


ARCHI_DEXGRAPH_OPERATION_FUNC(archi_dexgraph_op__memory_copy)
{
    ARCHI_DEXGRAPH_OPERATION_ASSERT__DATA_ATTR(
            archi_pointer_attr__cdata(ARCHI_POINTER_DATA_TAG__DEXGRAPH_OP_DATA__MEMORY_COPY));

    const archi_dexgraph_op_data__memory_copy_t *copy = data.cptr;

    if (copy == NULL)
    {
        ARCHI_ERROR_SET_CONST(ARCHI__ECONSTRAINT, "memory copying operation data is NULL");
        return;
    }

    // Check validness of parameters
    if (copy->offset_src > PTRDIFF_MAX)
    {
        ARCHI_ERROR_SET_CONST(ARCHI__ECONSTRAINT,
                "source offset is greater than PTRDIFF_MAX");
        return;
    }
    else if (copy->offset_dest > PTRDIFF_MAX)
    {
        ARCHI_ERROR_SET_CONST(ARCHI__ECONSTRAINT,
                "destination offset is greater than PTRDIFF_MAX");
        return;
    }

    // Compute offset pointers
    ARCHI_ERROR_RESET();
    archi_pointer_t destination = archi_pointer_offset(copy->destination, copy->offset_dest);

    if (archi_error()->code != 0)
    {
        ARCHI_ERROR_MESSAGE("destination: %s", archi_error()->message);
        return;
    }

    ARCHI_ERROR_RESET();
    archi_pointer_t source = archi_pointer_offset(copy->source, copy->offset_src);

    if (archi_error()->code != 0)
    {
        ARCHI_ERROR_MESSAGE("source: %s", archi_error()->message);
        return;
    }

    // Copy the memory
    archi_memmove(destination, source, copy->length);
}

ARCHI_DEXGRAPH_OPERATION_FUNC(archi_dexgraph_op__memory_fill)
{
    ARCHI_DEXGRAPH_OPERATION_ASSERT__DATA_ATTR(
            archi_pointer_attr__cdata(ARCHI_POINTER_DATA_TAG__DEXGRAPH_OP_DATA__MEMORY_COPY));

    const archi_dexgraph_op_data__memory_copy_t *copy = data.cptr;

    if (copy == NULL)
    {
        ARCHI_ERROR_SET_CONST(ARCHI__ECONSTRAINT, "memory copying operation data is NULL");
        return;
    }

    // Check validness of parameters
    if (copy->offset_src > PTRDIFF_MAX)
    {
        ARCHI_ERROR_SET_CONST(ARCHI__ECONSTRAINT,
                "pattern offset is greater than PTRDIFF_MAX");
        return;
    }
    else if (copy->offset_dest > PTRDIFF_MAX)
    {
        ARCHI_ERROR_SET_CONST(ARCHI__ECONSTRAINT,
                "destination offset is greater than PTRDIFF_MAX");
        return;
    }

    // Compute offset pointers
    ARCHI_ERROR_RESET();
    archi_pointer_t destination = archi_pointer_offset(copy->destination, copy->offset_dest);

    if (archi_error()->code != 0)
    {
        ARCHI_ERROR_MESSAGE("destination: %s", archi_error()->message);
        return;
    }

    ARCHI_ERROR_RESET();
    archi_pointer_t pattern = archi_pointer_offset(copy->source, copy->offset_src);

    if (archi_error()->code != 0)
    {
        ARCHI_ERROR_MESSAGE("pattern: %s", archi_error()->message);
        return;
    }

    // Fill the memory
    archi_memfill(destination, pattern, copy->length);
}

