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
 * @brief DEG operation functions for profiling timer operations.
 */

#include "archi/timer/exe/timer.fun.h"
#include "archi/timer/i/timer.fun.h"
#include "archi/timer/i/tag.def.h"
#include "archi/exec/i/operation.def.h"

#include <stdio.h>


ARCHI_DEXGRAPH_OPERATION_FUNC(archi_dexgraph_op__timer_reset)
{
    ARCHI_DEXGRAPH_OPERATION_ASSERT__DATA_ATTR(
            archi_pointer_attr__cdata(ARCHI_POINTER_DATA_TAG__TIMER));

    archi_timer_reset(data.ptr);
}

ARCHI_DEXGRAPH_OPERATION_FUNC(archi_dexgraph_op__timer_start)
{
    ARCHI_DEXGRAPH_OPERATION_ASSERT__DATA_ATTR(
            archi_pointer_attr__cdata(ARCHI_POINTER_DATA_TAG__TIMER));

    archi_timer_start(data.ptr);
}

ARCHI_DEXGRAPH_OPERATION_FUNC(archi_dexgraph_op__timer_stop)
{
    ARCHI_DEXGRAPH_OPERATION_ASSERT__DATA_ATTR(
            archi_pointer_attr__cdata(ARCHI_POINTER_DATA_TAG__TIMER));

    archi_timer_stop(data.ptr);
}

ARCHI_DEXGRAPH_OPERATION_FUNC(archi_dexgraph_op__timer_report)
{
    ARCHI_DEXGRAPH_OPERATION_ASSERT__DATA_ATTR(
            archi_pointer_attr__cdata(ARCHI_POINTER_DATA_TAG__TIMER));

    archi_timer_t timer = data.ptr;

    if (timer == NULL)
    {
        ARCHI_ERROR_SET_CONST(ARCHI__ECONSTRAINT, "timer is NULL");
        return;
    }

    fprintf(stderr, "\n------ TIMER REPORT ------\n");

    {
        const char *name = archi_timer_name(timer);
        if (name != NULL)
            fprintf(stderr, "Name         : %s\n", name);
    }

    {
        unsigned long runs_done = archi_timer_runs_done(timer);
        fprintf(stderr, "Runs done    : %lu\n", runs_done);
    }

#define PRINT_TIME(name, func) {                                            \
        float time = func(timer);                                           \
        fprintf(stderr, name ": %.3g s (%.3g ms)\n", time, time * 1e+3f);   \
    }

    PRINT_TIME("Minimum time ", archi_timer_time_minimum);
    PRINT_TIME("Average time ", archi_timer_time_average);
    PRINT_TIME("Maximum time ", archi_timer_time_maximum);
    PRINT_TIME("Last time    ", archi_timer_time_last);

#undef PRINT_TIME

    {
        float runs_per_second = 1.0f / archi_timer_time_average(timer);
        fprintf(stderr, "Average rate : %.3g runs/s (%.3g runs/ms)\n",
                runs_per_second, runs_per_second * 1e-3f);
    }

    fprintf(stderr, "--- END OF TIMER REPORT ---\n");
}

