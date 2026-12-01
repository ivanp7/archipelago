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

#include "archi/library/i/library.fun.h"
#include "archi_base/error.fun.h"
#include "archi_base/error.def.h"

#include <dlfcn.h> // for dlopen(), dlclose(), dlsym()
#include <stddef.h> // for NULL


archi_library_handle_t
archi_library_load(
        const char *pathname,
        archi_library_load_params_t params)
{
    int flags = params.flags;

    if (params.lazy)
        flags |= RTLD_LAZY;
    else
        flags |= RTLD_NOW;

    if (params.global)
        flags |= RTLD_GLOBAL;
    else
        flags |= RTLD_LOCAL;

    archi_library_handle_t library = dlopen(pathname, flags);
    if (library == NULL)
    {
        ARCHI_ERROR_SET_CONST(ARCHI__ELIBRARY, "couldn't load shared library at '%s': %s",
                pathname, dlerror());
        return NULL;
    }

    return library;
}

bool
archi_library_unload(
        archi_library_handle_t library)
{
    if (library == NULL)
    {
        ARCHI_ERROR_SET_CONST(ARCHI__ECONSTRAINT, "shared library handle is NULL");
        return false;
    }

    if (dlclose(library) != 0)
    {
        ARCHI_ERROR_SET_CONST(ARCHI__ELIBRARY, "couldn't unload shared library: %s",
                dlerror());
        return false;
    }

    return true;
}

archi_ptr_t
archi_library_get_symbol(
        archi_library_handle_t library,
        const char *symbol)
{
    if (library == NULL)
    {
        ARCHI_ERROR_SET_CONST(ARCHI__ECONSTRAINT, "shared library handle is NULL");
        return (archi_ptr_t){0};
    }
    else if (symbol == NULL)
    {
        ARCHI_ERROR_SET_CONST(ARCHI__ECONSTRAINT, "symbol name is NULL");
        return (archi_ptr_t){0};
    }

    // Clear the last error if there was one
    dlerror();

    // Get the symbol address
    void *addr = dlsym(library, symbol);

    // Get the error message
    const char *error = dlerror();

    if (error != NULL) // there was an error
        ARCHI_ERROR_SET_CONST(ARCHI__ELIBRARY, "couldn't obtain address of symbol '%s': %s",
                symbol, error);

    return (archi_ptr_t){addr};
}

