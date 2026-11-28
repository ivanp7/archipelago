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
 * @brief Operations with OpenCL error and status codes.
 */

#pragma once
#ifndef _ARCHI_OPENCL_I_ERROR_FUN_H_
#define _ARCHI_OPENCL_I_ERROR_FUN_H_

#include "archi_base/error.fun.h"

#include <CL/cl.h>


/**
 * @brief Get OpenCL program build status name by code.
 *
 * This function provides names of build statuses defined by OpenCL 3.0.
 * For an unrecognized code, the string "CL_BUILD_<unknown>" is returned.
 *
 * @return OpenCL build status name.
 */
const char*
archi_opencl_build_status_name(
        cl_build_status status ///< Program build status.
);

/**
 * @brief Get OpenCL error name by code.
 *
 * This function provides names of build errors defined by OpenCL 3.0.
 * For an unrecognized code, the string "CL_<unknown>" is returned.
 *
 * @return OpenCL error name.
 */
const char*
archi_opencl_error_name(
        cl_int err ///< Error code returned by an OpenCL operation.
);

/**
 * @brief Set error of the current thread (to an OpenCL error code).
 */
#define ARCHI_ERROR_SET__OPENCL(opencl_error, ...)  do {                        \
    ARCHI_ERROR_SET_VAR((opencl_error), archi_opencl_error_name, __VA_ARGS__);  \
} while (0)

#endif // _ARCHI_OPENCL_I_ERROR_FUN_H_

