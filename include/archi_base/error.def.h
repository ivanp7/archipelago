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
 * @brief Archipelago standard error codes.
 */

#pragma once
#ifndef _ARCHI_BASE_ERROR_DEF_H_
#define _ARCHI_BASE_ERROR_DEF_H_

/**
 * @brief Enumeration of the standard error codes of Archipelago.
 */
enum {
    ARCHI__ENOTIMPL = -1,       ///< Feature or function is not implemented.

    ARCHI__ECONSTRAINT = 1,     ///< Constraint violated.
    ARCHI__ECONTRACT,           ///< Contract violated.

    ARCHI__EATTRIBUTES,         ///< Incompatible attributes encountered.
    ARCHI__EKEY,                ///< Unknown key encountered.
    ARCHI__EINDEX,              ///< Index out of bounds encountered.

    ARCHI__ESYSTEM,             ///< System resource/operation failure.
    ARCHI__EMEMORY,             ///< Memory allocation failure.
    ARCHI__EFILE,               ///< File operation failure.
    ARCHI__ELIBRARY,            ///< Shared library operation failure.
};

#endif // _ARCHI_BASE_ERROR_DEF_H_

