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
 * @brief Operations with shared libraries.
 */

#pragma once
#ifndef _ARCHI_LIBRARY_I_LIBRARY_FUN_H_
#define _ARCHI_LIBRARY_I_LIBRARY_FUN_H_

#include "archi/library/i/handle.typ.h"
#include "archi/library/i/library.typ.h"
#include "archi_base/pointer.typ.h"


/**
 * @brief Load a shared library.
 *
 * @note This function sets archi_error() in case of error.
 *
 * @return Handle of the loaded library, or NULL in case of failure.
 */
archi_library_handle_t
archi_library_load(
        const char *pathname, ///< [in] Pathname of library file, or NULL for the main program.
        archi_library_load_params_t params ///< [in] Shared library loading parameters.
);

/**
 * @brief Unload a shared library.
 *
 * @note This function sets archi_error() in case of error.
 *
 * @return True on success, false in case of error.
 */
bool
archi_library_unload(
        archi_library_handle_t library ///< [in] Handle of the unloaded library.
);

/**
 * @brief Get pointer to a symbol from a shared library.
 *
 * @note This function sets archi_error() in case of error.
 *
 * @return Pointer to the specified symbol.
 */
archi_ptr_t
archi_library_get_symbol(
        archi_library_handle_t library, ///< [in] Handle of the library.
        const char *symbol ///< [in] Symbol name.
);

#endif // _ARCHI_LIBRARY_I_LIBRARY_FUN_H_

