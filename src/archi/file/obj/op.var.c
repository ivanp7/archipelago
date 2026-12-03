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
 * @brief Aggregate type descriptions for data of operation functions for file operations.
 */

#include "archi/file/obj/op.var.h"
#include "archi/file/exe/op.typ.h"
#include "archi/file/exe/tag.def.h"


static
const archi_aggr_member_type__value_t
VTYPE_size = ARCHI_AGGR_MEMBER_TYPE__VALUE(size_t, 0);

static
const archi_aggr_member_type__value_t
VTYPE_int = ARCHI_AGGR_MEMBER_TYPE__VALUE(int, 0);

static
const archi_aggr_member_type__value_t
VTYPE_longlong = ARCHI_AGGR_MEMBER_TYPE__VALUE(long long, 0);

static
const archi_aggr_member_type__value_t
VTYPE_file_descriptor = ARCHI_AGGR_MEMBER_TYPE__VALUE(archi_file_descriptor_t, 0);

static
const archi_aggr_member_type__pointer_t
PTYPE_pointer = ARCHI_AGGR_MEMBER_TYPE__POINTER_TO_CDATA(archi_pointer_t, 0);

/*****************************************************************************/

static
const archi_aggr_member_t
MEMBERS_dexgraph_op_data__file_read_write[] = {
    ARCHI_AGGR_MEMBER__VALUE(archi_dexgraph_op_data__file_read_write_t, fd, 1, VTYPE_file_descriptor),

    ARCHI_AGGR_MEMBER__POINTER(archi_dexgraph_op_data__file_read_write_t, buffer, 1, PTYPE_pointer),
    ARCHI_AGGR_MEMBER__VALUE(archi_dexgraph_op_data__file_read_write_t, offset, 1, VTYPE_size),
    ARCHI_AGGR_MEMBER__VALUE(archi_dexgraph_op_data__file_read_write_t, length, 1, VTYPE_size),
};

const archi_aggr_type_t
archi_aggr_type__dexgraph_op_data__file_read_write = ARCHI_AGGR_TYPE(
        archi_dexgraph_op_data__file_read_write_t,
        ARCHI_POINTER_DATA_TAG__DEXGRAPH_OP_DATA__FILE_READ_WRITE,
        MEMBERS_dexgraph_op_data__file_read_write);

/*****************************************************************************/

static
const archi_aggr_member_t
MEMBERS_dexgraph_op_data__file_seek[] = {
    ARCHI_AGGR_MEMBER__VALUE(archi_dexgraph_op_data__file_seek_t, fd, 1, VTYPE_file_descriptor),

    ARCHI_AGGR_MEMBER__VALUE(archi_dexgraph_op_data__file_seek_t, offset, 1, VTYPE_longlong),
    ARCHI_AGGR_MEMBER__VALUE(archi_dexgraph_op_data__file_seek_t, whence, 1, VTYPE_int),
};

const archi_aggr_type_t
archi_aggr_type__dexgraph_op_data__file_seek = ARCHI_AGGR_TYPE(
        archi_dexgraph_op_data__file_seek_t,
        ARCHI_POINTER_DATA_TAG__DEXGRAPH_OP_DATA__FILE_SEEK,
        MEMBERS_dexgraph_op_data__file_seek);

