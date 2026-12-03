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
 * @brief Operations with memory.
 */

#include "archi_base/util/memory.fun.h"
#include "archi_base/pointer.fun.h"
#include "archi_base/pointer.def.h"
#include "archi_base/error.fun.h"
#include "archi_base/error.def.h"

#include <string.h> // for memmove(), memcpy()


bool
archi_memmove(
        archi_pointer_t destination,
        archi_pointer_t source,
        ptrdiff_t length)
{
    if (!archi_pointer_valid(source))
    {
        ARCHI_ERROR_MESSAGE("source pointer is invalid: %s",
                archi_error()->message);
        return false;
    }
    else if (!archi_pointer_valid(destination))
    {
        ARCHI_ERROR_MESSAGE("destination pointer is invalid: %s",
                archi_error()->message);
        return false;
    }

    // Unpack attributes
    ptrdiff_t src_length;
    size_t src_stride, src_alignment;
    if (!archi_pointer_attr_unpk__pdata(source.attr,
                &src_length, &src_stride, &src_alignment))
    {
        ARCHI_ERROR_MESSAGE("source is not primitive data: %s",
                archi_error()->message);
        return false;
    }

    ptrdiff_t dest_length;
    size_t dest_stride, dest_alignment;
    if (!archi_pointer_attr_unpk__pdata(destination.attr,
                &dest_length, &dest_stride, &dest_alignment))
    {
        ARCHI_ERROR_MESSAGE("destination is not primitive data: %s",
                archi_error()->message);
        return false;
    }
    else if (!ARCHI_POINTER_TO_WRITABLE_DATA(destination.attr))
    {
        ARCHI_ERROR_SET_CONST(ARCHI__ECONSTRAINT, "destination is not writable");
        return false;
    }

    // Check strides and alignments
    if (src_stride != dest_stride)
    {
        ARCHI_ERROR_SET_CONST(ARCHI__ECONSTRAINT,
                "source stride (%zu) is unequal to destination stride (%zu)",
                src_stride, dest_stride);
        return false;
    }
    else if (src_alignment != dest_alignment)
    {
        ARCHI_ERROR_SET_CONST(ARCHI__ECONSTRAINT,
                "source alignment requirement (%#zx) is unequal to destination alignment requirement (%#zx)",
                src_alignment, dest_alignment);
        return false;
    }

    // Check lengths
    if (length == 0)
        length = src_length;
    else if (length > src_length)
    {
        ARCHI_ERROR_SET_CONST(ARCHI__ECONSTRAINT, "copy length (%ti) exceeds source length (%ti)",
                length, src_length);
        return false;
    }

    if (length > dest_length)
    {
        ARCHI_ERROR_SET_CONST(ARCHI__ECONSTRAINT, "copy length (%ti) exceeds destination length (%ti)",
                length, dest_length);
        return false;
    }

    // Copy the memory
    memmove(destination.ptr, source.cptr, length * src_stride);

    return true;
}

bool
archi_memfill(
        archi_pointer_t destination,
        archi_pointer_t pattern,
        ptrdiff_t length)
{
    if (!archi_pointer_valid(pattern))
    {
        ARCHI_ERROR_MESSAGE("pattern pointer is invalid: %s",
                archi_error()->message);
        return false;
    }
    else if (!archi_pointer_valid(destination))
    {
        ARCHI_ERROR_MESSAGE("destination pointer is invalid: %s",
                archi_error()->message);
        return false;
    }

    // Unpack attributes
    size_t pat_stride, pat_alignment;
    if (!archi_pointer_attr_unpk__pdata(pattern.attr,
                NULL, &pat_stride, &pat_alignment))
    {
        ARCHI_ERROR_MESSAGE("pattern is not primitive data: %s",
                archi_error()->message);
        return false;
    }
    else if (pattern.cptr == NULL)
    {
        ARCHI_ERROR_SET_CONST(ARCHI__ECONSTRAINT, "pattern is NULL");
        return false;
    }

    ptrdiff_t dest_length;
    size_t dest_stride, dest_alignment;
    if (!archi_pointer_attr_unpk__pdata(destination.attr,
                &dest_length, &dest_stride, &dest_alignment))
    {
        ARCHI_ERROR_MESSAGE("destination is not primitive data: %s",
                archi_error()->message);
        return false;
    }
    else if (!ARCHI_POINTER_TO_WRITABLE_DATA(destination.attr))
    {
        ARCHI_ERROR_SET_CONST(ARCHI__ECONSTRAINT, "destination is not writable");
        return false;
    }

    // Check strides and alignments
    if (pat_stride != dest_stride)
    {
        ARCHI_ERROR_SET_CONST(ARCHI__ECONSTRAINT,
                "pattern stride (%zu) is unequal to destination stride (%zu)",
                pat_stride, dest_stride);
        return false;
    }
    else if (pat_alignment != dest_alignment)
    {
        ARCHI_ERROR_SET_CONST(ARCHI__ECONSTRAINT,
                "pattern alignment requirement (%#zx) is unequal to destination alignment requirement (%#zx)",
                pat_alignment, dest_alignment);
        return false;
    }

    // Check lengths
    if (length == 0)
        length = dest_length;
    else if (length > dest_length)
    {
        ARCHI_ERROR_SET_CONST(ARCHI__ECONSTRAINT, "fill length (%ti) exceeds destination length (%ti)",
                length, dest_length);
        return false;
    }

    // Fill the memory
    for (ptrdiff_t i = 0; i < length; i++)
        memcpy((char*)destination.ptr + i * dest_stride, pattern.cptr, pat_stride);

    return true;
}

