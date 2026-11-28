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
 * @brief The signal manager operations.
 */

#include "archi_app/manager/signal.fun.h"
#include "archi/signal/i/signal.fun.h"
#include "archi/signal/i/manager.fun.h"
#include "../../archi/signal/i/manager.typ.h" // for struct archi_signal_manager_base
#include "archi_base/error.fun.h"
#include "archi_base/error.def.h"

#include <stdlib.h> // for malloc(), free()
#include <threads.h> // for mtx_*
#include <signal.h> // for pthread_sigmask(), sigset_t, sigemptyset(), sigaddset(), siginfo_t, sigtimedwait()
#include <pthread.h> // for pthread_t, pthread_create(), phtread_join()
#include <time.h> // for timespec


static
struct archi_signal_manager
{
    struct archi_signal_manager_base base; // Flags and signal handler.

    pthread_t thread;
    sigset_t set;

    bool thread_running;
    archi_signal_flag_t terminate;
} archi_app_manager__signal;

ARCHI_MANAGER_PTR_GET_FUNC(archi_app_manager_ptr_get__signal)
{
    return &archi_app_manager__signal;
}

static
void*
archi_app_manager_thread__signal(
        void *arg)
{
    (void) arg;

    siginfo_t siginfo;
    struct timespec interval = {.tv_sec = 0, .tv_nsec = 1000000}; // 1 ms

    while (!ARCHI_SIGNAL_FLAG_IS_SET(archi_app_manager__signal.terminate))
    {
        // Wait for a signal up to the specified time interval
        int signal = sigtimedwait(&archi_app_manager__signal.set, &siginfo, &interval);
        if (signal <= 0) // no signal received during the time interval
            continue;

        bool set_flag = true;
        {
            // Thread-safely extract the current signal handler
            archi_signal_handler_t signal_handler = archi_signal_manager_handler();

            // Don't set the signal flag only if the signal handler function returns false
            if ((signal_handler.function != NULL) &&
                    !signal_handler.function(signal, &siginfo,
                        archi_app_manager__signal.base.flags, signal_handler.data))
                set_flag = false;
        }

        // Set the signal flag if needed
        if (set_flag)
        {
            switch (signal)
            {
#define CASE_SIGNAL(signo)  case signo: \
                ARCHI_SIGNAL_FLAG_SET(archi_app_manager__signal.base.flags->signal[ARCHI__##signo]); break

                CASE_SIGNAL(SIGINT);
                CASE_SIGNAL(SIGQUIT);
                CASE_SIGNAL(SIGTERM);

                CASE_SIGNAL(SIGCHLD);
                CASE_SIGNAL(SIGCONT);
                CASE_SIGNAL(SIGTSTP);
                CASE_SIGNAL(SIGXCPU);
                CASE_SIGNAL(SIGXFSZ);

                CASE_SIGNAL(SIGPIPE);
                CASE_SIGNAL(SIGPOLL);
                CASE_SIGNAL(SIGURG);

                CASE_SIGNAL(SIGALRM);
                CASE_SIGNAL(SIGVTALRM);
                CASE_SIGNAL(SIGPROF);

                CASE_SIGNAL(SIGHUP);
                CASE_SIGNAL(SIGTTIN);
                CASE_SIGNAL(SIGTTOU);
                CASE_SIGNAL(SIGWINCH);

                CASE_SIGNAL(SIGUSR1);
                CASE_SIGNAL(SIGUSR2);

#undef CASE_SIGNAL

                default:
                    if ((signal >= SIGRTMIN) && (signal <= SIGRTMAX))
                        ARCHI_SIGNAL_FLAG_SET(archi_app_manager__signal.base.flags->rt_signal[signal - SIGRTMIN]);
            }
        }
    }

    return NULL;
}

bool
archi_app_manager_initialize__signal(
        archi_signal_set_const_t signals,
        archi_signal_handler_t signal_handler)
{
    if (archi_app_manager__signal.thread_running)
    {
        ARCHI_ERROR_SET_CONST(ARCHI__ECONSTRAINT, "signal management thread is already running");
        return false;
    }
    else if (signals == NULL)
    {
        ARCHI_ERROR_SET_CONST(ARCHI__ECONSTRAINT, "signal set is NULL");
        return false;
    }

    // Allocate signal flags
    archi_app_manager__signal.base.flags = archi_signal_flags_alloc();
    if (archi_app_manager__signal.base.flags == NULL)
    {
        ARCHI_ERROR_SET_CONST(ARCHI__EMEMORY, "couldn't allocate signal flags structure");
        goto failure_alloc_flags;
    }

    // Allocate signal handler protection mutex
    archi_app_manager__signal.base.signal_handler_lock = malloc(
            sizeof(*archi_app_manager__signal.base.signal_handler_lock));
    if (archi_app_manager__signal.base.signal_handler_lock == NULL)
    {
        ARCHI_ERROR_SET_CONST(ARCHI__EMEMORY, "couldn't allocate signal handler mutex");
        goto failure_alloc_lock;
    }

    // Initialize signal handler protection mutex
    {
        int ret = mtx_init(archi_app_manager__signal.base.signal_handler_lock, mtx_plain);
        if (ret != thrd_success)
        {
            ARCHI_ERROR_SET_CONST(ARCHI__ESYSTEM, "couldn't initialize signal handler lock");
            goto failure_init_lock;
        }
    }

    // Set initial signal handler
    archi_app_manager__signal.base.signal_handler = signal_handler;

    // Initialize the thread termination flag
    ARCHI_SIGNAL_FLAG_INIT(archi_app_manager__signal.terminate);

    // Initialize set of signals to block
    sigemptyset(&archi_app_manager__signal.set);

    {
#define ADD_SIGNAL(signo) do {                                      \
        if (archi_signal_set_contains(signals, ARCHI__##signo)) {   \
            sigaddset(&archi_app_manager__signal.set, signo); } } while (0)

        ADD_SIGNAL(SIGINT);
        ADD_SIGNAL(SIGQUIT);
        ADD_SIGNAL(SIGTERM);

        ADD_SIGNAL(SIGCHLD);
        ADD_SIGNAL(SIGCONT);
        ADD_SIGNAL(SIGTSTP);
        ADD_SIGNAL(SIGXCPU);
        ADD_SIGNAL(SIGXFSZ);

        ADD_SIGNAL(SIGPIPE);
        ADD_SIGNAL(SIGPOLL);
        ADD_SIGNAL(SIGURG);

        ADD_SIGNAL(SIGALRM);
        ADD_SIGNAL(SIGVTALRM);
        ADD_SIGNAL(SIGPROF);

        ADD_SIGNAL(SIGHUP);
        ADD_SIGNAL(SIGTTIN);
        ADD_SIGNAL(SIGTTOU);
        ADD_SIGNAL(SIGWINCH);

        ADD_SIGNAL(SIGUSR1);
        ADD_SIGNAL(SIGUSR2);

#undef ADD_SIGNAL

        for (int i = 0; i < ARCHI_SIGNAL_NUMBER_REALTIME; i++)
        {
            if (archi_signal_set_contains(signals, ARCHI__SIGRTMIN+i))
                sigaddset(&archi_app_manager__signal.set, SIGRTMIN+i);
        }
    }

    // Block the specified signals
    if (pthread_sigmask(SIG_BLOCK, &archi_app_manager__signal.set, (sigset_t*)NULL) != 0)
    {
        ARCHI_ERROR_SET_CONST(ARCHI__ESYSTEM, "can't block signals");
        goto failure_sigmask;
    }

    // Create the signal management thread
    if (pthread_create(&archi_app_manager__signal.thread, NULL,
                archi_app_manager_thread__signal, NULL) != 0)
    {
        ARCHI_ERROR_SET_CONST(ARCHI__ESYSTEM, "couldn't start signal management thread");
        goto failure_thread;
    }

    archi_app_manager__signal.thread_running = true;

    return true;

    // Undo the progress in case of failure
failure_thread:
    pthread_sigmask(SIG_UNBLOCK, &archi_app_manager__signal.set, (sigset_t*)NULL);

failure_sigmask:
    mtx_destroy(archi_app_manager__signal.base.signal_handler_lock);

failure_init_lock:
    free(archi_app_manager__signal.base.signal_handler_lock);

failure_alloc_lock:
    free(archi_app_manager__signal.base.flags);

failure_alloc_flags:
    archi_app_manager__signal = (struct archi_signal_manager){0};

    return false;
}

void
archi_app_manager_finalalize__signal(void)
{
    if (!archi_app_manager__signal.thread_running)
        return;

    // Set the thread termination flag and wait for it to terminate
    ARCHI_SIGNAL_FLAG_SET(archi_app_manager__signal.terminate);
    pthread_join(archi_app_manager__signal.thread, (void**)NULL);

    // Unlock the specified signals
    pthread_sigmask(SIG_UNBLOCK, &archi_app_manager__signal.set, (sigset_t*)NULL);

    // Destroy and deallocate the signal handler protection mutex
    mtx_destroy(archi_app_manager__signal.base.signal_handler_lock);
    free(archi_app_manager__signal.base.signal_handler_lock);

    // Deallocate signal flags
    free(archi_app_manager__signal.base.flags);

    // Clean the context state
    archi_app_manager__signal = (struct archi_signal_manager){0};
}

