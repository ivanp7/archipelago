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
 * @brief DEG operation functions for file operations.
 */

#include "archi/file/exe/op.fun.h"
#include "archi/file/exe/op.typ.h"
#include "archi/file/exe/tag.def.h"
#include "archi/file/i/file.fun.h"
#include "archi/exec/i/operation.def.h"
#include "archi_base/pointer.fun.h"
#include "archi_base/util/size.def.h"


ARCHI_DEXGRAPH_OPERATION_FUNC(archi_dexgraph_op__file_read)
{
    ARCHI_DEXGRAPH_OPERATION_ASSERT__DATA_ATTR(
            archi_pointer_attr__cdata(ARCHI_POINTER_DATA_TAG__DEXGRAPH_OP_DATA__FILE_READ_WRITE));

    const archi_dexgraph_op_data__file_read_write_t *read = data.cptr;

    if (read == NULL)
    {
        ARCHI_ERROR_SET_CONST(ARCHI__ECONSTRAINT, "file reading operation data is NULL");
        return;
    }

    // Check validness of parameters
    if (read->offset > PTRDIFF_MAX)
    {
        ARCHI_ERROR_SET_CONST(ARCHI__ECONSTRAINT,
                "buffer offset is greater than PTRDIFF_MAX");
        return;
    }

    // Check validness of parameters
    ARCHI_ERROR_RESET();
    archi_pointer_t destination = archi_pointer_offset(read->buffer, read->offset);

    if (archi_error()->code != 0)
    {
        ARCHI_ERROR_MESSAGE("destination: %s", archi_error()->message);
        return;
    }

    // Read the file
    archi_file_read(read->fd, destination, read->length);
}

ARCHI_DEXGRAPH_OPERATION_FUNC(archi_dexgraph_op__file_write)
{
    ARCHI_DEXGRAPH_OPERATION_ASSERT__DATA_ATTR(
            archi_pointer_attr__cdata(ARCHI_POINTER_DATA_TAG__DEXGRAPH_OP_DATA__FILE_READ_WRITE));

    const archi_dexgraph_op_data__file_read_write_t *write = data.cptr;

    if (write == NULL)
    {
        ARCHI_ERROR_SET_CONST(ARCHI__ECONSTRAINT, "file writing operation data is NULL");
        return;
    }

    // Check validness of parameters
    if (write->offset > PTRDIFF_MAX)
    {
        ARCHI_ERROR_SET_CONST(ARCHI__ECONSTRAINT,
                "buffer offset is greater than PTRDIFF_MAX");
        return;
    }

    // Check validness of parameters
    ARCHI_ERROR_RESET();
    archi_pointer_t source = archi_pointer_offset(write->buffer, write->offset);

    if (archi_error()->code != 0)
    {
        ARCHI_ERROR_MESSAGE("source: %s", archi_error()->message);
        return;
    }

    // Write the file
    archi_file_write(write->fd, source, write->length);
}

ARCHI_DEXGRAPH_OPERATION_FUNC(archi_dexgraph_op__file_seek)
{
    ARCHI_DEXGRAPH_OPERATION_ASSERT__DATA_ATTR(
            archi_pointer_attr__cdata(ARCHI_POINTER_DATA_TAG__DEXGRAPH_OP_DATA__FILE_SEEK));

    const archi_dexgraph_op_data__file_seek_t *seek = data.cptr;

    if (seek == NULL)
    {
        ARCHI_ERROR_SET_CONST(ARCHI__ECONSTRAINT, "file seeking operation data is NULL");
        return;
    }

    // Check validness of parameters
    static const int whence_value[] = {SEEK_SET, SEEK_CUR, SEEK_END};

    if ((seek->whence < 0) || ((size_t)seek->whence >= ARCHI_LENGTH_ARRAY(whence_value)))
    {
        ARCHI_ERROR_SET_CONST(ARCHI__ECONSTRAINT, "unknown 'whence' value of %i", seek->whence);
        return;
    }

    // Reposition read/write file offset
    archi_file_seek(seek->fd, seek->offset, whence_value[seek->whence]);
}

ARCHI_DEXGRAPH_OPERATION_FUNC(archi_dexgraph_op__file_sync)
{
    ARCHI_DEXGRAPH_OPERATION_ASSERT__DATA_ATTR(
            ARCHI_POINTER_ATTR__PDATA(1, archi_file_descriptor_t));

    archi_file_descriptor_t fd = *(archi_file_descriptor_t*)data.ptr;
    archi_file_sync(fd);
}

