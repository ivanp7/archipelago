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

#pragma once
#ifndef _ARCHI_FILE_EXE_OP_FUN_H_
#define _ARCHI_FILE_EXE_OP_FUN_H_

#include "archi/exec/i/operation.typ.h"


/**
 * @brief Operation function: read data from file.
 *
 * Function data type: archi_dexgraph_op_data__file_read_write_t.
 */
ARCHI_DEXGRAPH_OPERATION_FUNC(archi_dexgraph_op__file_read);

/**
 * @brief Operation function: write data to file.
 *
 * Function data type: archi_dexgraph_op_data__file_read_write_t.
 */
ARCHI_DEXGRAPH_OPERATION_FUNC(archi_dexgraph_op__file_write);

/**
 * @brief Operation function: reposition read/write file offset.
 *
 * Function data type: archi_dexgraph_op_data__file_seek_t.
 */
ARCHI_DEXGRAPH_OPERATION_FUNC(archi_dexgraph_op__file_seek);

/**
 * @brief Operation function: synchronize file with the underlying storage.
 *
 * Function data type: archi_file_descriptor_t.
 */
ARCHI_DEXGRAPH_OPERATION_FUNC(archi_dexgraph_op__file_sync);

#endif // _ARCHI_FILE_EXE_OP_FUN_H_

