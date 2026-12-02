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
 * @brief Standard value check functions.
 */

#include "archi_base/util/check.fun.h"
#include "archi_base/pointer.fun.h"
#include "archi_base/error.fun.h"
#include "archi_base/error.def.h"


ARCHI_VALUE_CHECK_FUNC(archi_value_check__attr)
{
    if (data == NULL)
    {
        ARCHI_ERROR_SET_CONST(ARCHI__ECONSTRAINT, "value attributes is NULL");
        return false;
    }

    archi_pointer_attr_t attr = *(archi_pointer_attr_t*)data;

    return archi_pointer_attr_compatible(value.attr, attr);
}

ARCHI_VALUE_CHECK_FUNC(archi_value_check__attrs)
{
    if (data == NULL)
    {
        ARCHI_ERROR_SET_CONST(ARCHI__ECONSTRAINT, "array of value attributes is NULL");
        return false;
    }

    const archi_pointer_attr_t *attr = data;
    archi_pointer_attr_t terminator = attr[0];

    archi_error_t error = *archi_error();

    for (size_t i = 1; attr[i] != terminator; i++)
        if (archi_pointer_attr_compatible(value.attr, attr[i]))
        {
            *archi_error() = error;
            return true;
        }

    ARCHI_ERROR_SET_CONST(ARCHI__EATTRIBUTES, "value attributes is compatible to no samples");
    return false;
}

