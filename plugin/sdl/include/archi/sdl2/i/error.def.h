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
 * @brief SDL error codes.
 */

#pragma once
#ifndef _ARCHI_SDL2_I_ERROR_DEF_H_
#define _ARCHI_SDL2_I_ERROR_DEF_H_

#include "archi_base/error.fun.h"

#include "SDL_error.h"


/**
 * @brief Set error of the current thread (to an SDL error code).
 */
#define ARCHI_ERROR_SET__SDL(sdl_code, ...)  do {               \
    ARCHI_ERROR_SET((sdl_code), "SDL", __VA_ARGS__);            \
    const char *archi_sdl_message_ptr = SDL_GetError();         \
    if (archi_sdl_message_ptr[0] != '\0')                       \
        ARCHI_ERROR_MESSAGE("%s: %s", archi_error()->message,   \
                archi_sdl_message_ptr);                         \
} while (0)

#endif // _ARCHI_SDL2_I_ERROR_DEF_H_

