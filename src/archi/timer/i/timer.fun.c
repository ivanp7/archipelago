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
 * @brief Profiling timer interface.
 */

#include "archi/timer/i/timer.fun.h"
#include "archi_base/error.fun.h"
#include "archi_base/error.def.h"
#include "archi_base/util/string.fun.h"

#include <stdlib.h> // for malloc(), free()
#include <math.h> // for INFINITY, NAN, isfinite(), fmin(), fmax()
#include <sys/time.h> // for gettimeofday(), struct timeval


struct archi_timer {
    char *name; ///< Timer name.

    unsigned long runs_done; ///< Number of runs done.

    float total_seconds; ///< Total accumulated time.
    float last_seconds;  ///< Last run time.
    float min_seconds;   ///< Minimum run time.
    float max_seconds;   ///< Maximum run time.

    struct timeval start_time; ///< Timer start time.
    bool started; ///< Whether the timer is started.
};

archi_timer_t
archi_timer_alloc(
        const char *name)
{
    archi_timer_t timer = malloc(sizeof(*timer));
    if (timer == NULL)
    {
        ARCHI_ERROR_SET_CONST(ARCHI__EMEMORY, "couldn't allocate timer");
        return NULL;
    }

    if (name != NULL)
    {
        char *name_copy = archi_string_copy(name);
        if (name_copy == NULL)
        {
            free(timer);

            ARCHI_ERROR_SET_CONST(ARCHI__EMEMORY, "couldn't copy timer name");
            return NULL;
        }

        timer->name = name_copy;
    }
    else
        timer->name = NULL;

    archi_timer_reset(timer);

    return timer;
}

void
archi_timer_free(
        archi_timer_t timer)
{
    free(timer->name);
    free(timer);
}

void
archi_timer_reset(
        archi_timer_t timer)
{
    if (timer == NULL)
    {
        ARCHI_ERROR_SET_CONST(ARCHI__ECONSTRAINT, "timer is NULL");
        return;
    }

    timer->runs_done = 0;

    timer->total_seconds = 0.0f;
    timer->last_seconds = NAN;
    timer->min_seconds = NAN;
    timer->max_seconds = NAN;

    timer->started = false;
}

bool
archi_timer_record(
        archi_timer_t timer,
        float run_time)
{
    if (timer == NULL)
    {
        ARCHI_ERROR_SET_CONST(ARCHI__ECONSTRAINT, "timer is NULL");
        return false;
    }
    else if (!isfinite(run_time))
    {
        ARCHI_ERROR_SET_CONST(ARCHI__ECONSTRAINT, "run time is not finite");
        return false;
    }
    else if (run_time < 0.0f)
    {
        ARCHI_ERROR_SET_CONST(ARCHI__ECONSTRAINT, "run time is negative");
        return false;
    }

    timer->runs_done++;

    timer->total_seconds += run_time;
    timer->last_seconds = run_time;
    timer->min_seconds = fmin(timer->min_seconds, run_time);
    timer->max_seconds = fmax(timer->max_seconds, run_time);

    return true;
}

bool
archi_timer_start(
        archi_timer_t timer)
{
    if (timer == NULL)
    {
        ARCHI_ERROR_SET_CONST(ARCHI__ECONSTRAINT, "timer is NULL");
        return false;
    }
    else if (timer->started)
    {
        ARCHI_ERROR_SET_CONST(ARCHI__ECONSTRAINT, "timer has been started already");
        return false;
    }

    if (gettimeofday(&timer->start_time, NULL) != 0)
    {
        ARCHI_ERROR_SET_CONST(ARCHI__ESYSTEM, "couldn't get the current time");
        return false;
    }

    timer->started = true;
    return true;
}

float
archi_timer_stop(
        archi_timer_t timer)
{
    if (timer == NULL)
    {
        ARCHI_ERROR_SET_CONST(ARCHI__ECONSTRAINT, "timer is NULL");
        return NAN;
    }
    else if (!timer->started)
    {
        ARCHI_ERROR_SET_CONST(ARCHI__ECONSTRAINT, "timer has not been started");
        return NAN;
    }

    struct timeval stop_time;
    if (gettimeofday(&stop_time, NULL) != 0)
    {
        ARCHI_ERROR_SET_CONST(ARCHI__ESYSTEM, "couldn't get the current time");
        return NAN;
    }

    if (timer->start_time.tv_sec > stop_time.tv_sec)
    {
        ARCHI_ERROR_SET_CONST(ARCHI__ECONSTRAINT, "start time is later than stop time");
        return NAN;
    }

    float seconds;
    {
        seconds = stop_time.tv_sec - timer->start_time.tv_sec;
        seconds += ((long)stop_time.tv_usec  - (long)timer->start_time.tv_usec) * 1e-6f;
    }

    if (!archi_timer_record(timer, seconds))
        return NAN;

    timer->started = false;
    return seconds;
}

const char*
archi_timer_name(
        archi_timer_t timer)
{
    if (timer == NULL)
        return NULL;

    return timer->name;
}

unsigned long
archi_timer_runs_done(
        archi_timer_t timer)
{
    if (timer == NULL)
        return 0;

    return timer->runs_done;
}

float
archi_timer_time_total(
        archi_timer_t timer)
{
    if (timer == NULL)
        return 0.0f;

    return timer->total_seconds;
}

float
archi_timer_time_average(
        archi_timer_t timer)
{
    if (timer == NULL)
        return NAN;
    else if (timer->runs_done == 0)
        return NAN;

    return timer->total_seconds / timer->runs_done;
}

float
archi_timer_time_minimum(
        archi_timer_t timer)
{
    if (timer == NULL)
        return NAN;

    return timer->min_seconds;
}

float
archi_timer_time_maximum(
        archi_timer_t timer)
{
    if (timer == NULL)
        return NAN;

    return timer->max_seconds;
}

float
archi_timer_time_last(
        archi_timer_t timer)
{
    if (timer == NULL)
        return NAN;

    return timer->last_seconds;
}

