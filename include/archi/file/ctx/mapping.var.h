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
 * @brief Context interface for file mappings.
 */

#pragma once
#ifndef _ARCHI_FILE_CTX_MAPPING_VAR_H_
#define _ARCHI_FILE_CTX_MAPPING_VAR_H_

#include "archi/context/i/interface.typ.h"


/**
 * @brief Context interface: file mapping.
 *
 * Initialization parameters:
 * - "fd"           : (archi_file_descriptor_t) file descriptor
 * - "stride"       : (size_t) file element size
 * - "alignment"    : (size_t) file element alignment requirement
 * - "params"       : (archi_file_map_params_t) file mapping parameters structure
 * - "size"         : (size_t) size of mapped region
 * - "offset"       : (size_t) offset of mapped region
 * - "ptr_support"  : (char) file has pointer support header
 * - "readable"     : (char) file is mapped for reading
 * - "writable"     : (char) file is mapped for writing
 * - "shared"       : (char) file mapping is shared
 * - "flags"        : (int) other file mapping flags
 *
 * Getter slots:
 * - "length"       : (ptrdiff_t) number of mapped file elements
 * - "stride"       : (size_t) file element stride in bytes
 * - "size"         : (size_t) file mapping size in bytes
 * - "alignment"    : (size_t) file element alignment requirement in bytes
 */
extern
const archi_context_interface_t
archi_context_interface__file_mapping;

#endif // _ARCHI_FILE_CTX_MAPPING_VAR_H_

