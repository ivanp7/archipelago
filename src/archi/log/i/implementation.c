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
 * @brief Implementation of the logging module.
 */

#include "archi/log/i/manager.fun.h"
#include "archi/log/i/print.fun.h"
#include "archi/log/i/verbosity.def.h"
#include "archi/log/i/color.def.h"
#include "manager.typ.h" // for struct archi_log_manager

#include <time.h> // for struct timespec, timespec_get()
#include <stdio.h> // for fprintf(), vfprintf(), stderr
#include <stdarg.h>
#include <stdint.h> // for uintptr_t


static
struct archi_log_manager *archi_log_manager;

ARCHI_MANAGER_PTR_GET_FUNC(archi_manager_ptr_get__log)
{
    return archi_log_manager;
}

ARCHI_MANAGER_PTR_INIT_FUNC(archi_manager_ptr_init__log)
{
    if (archi_log_manager != NULL)
        return;

    archi_log_manager = manager;
}

/*****************************************************************************/

void
archi_log_elapsed_time(
        struct timespec *ts)
{
    if (archi_log_manager == NULL)
        return;
    else if (archi_log_manager->stream == NULL)
        return;
    else if (ts == NULL)
        return;

    struct timespec start_time = archi_log_manager->start_time;

    struct timespec current_time;
    timespec_get(&current_time, TIME_UTC);

    struct timespec elapsed_time = {
        .tv_sec = current_time.tv_sec - start_time.tv_sec,
        .tv_nsec = current_time.tv_nsec - start_time.tv_nsec,
    };

    if (elapsed_time.tv_nsec < 0)
    {
        elapsed_time.tv_nsec += 1000000000; // 1,000,000,000 ns == 1 s
        elapsed_time.tv_sec--;
    }

    *ts = elapsed_time;
}

int
archi_log_verbosity(void)
{
    if (archi_log_manager == NULL)
        return ARCHI_LOG_VERBOSITY__QUIET;

    return archi_log_manager->verbosity_level;
}

int
archi_log_indentation(void)
{
    if (archi_log_manager == NULL)
        return 0;

    return archi_log_manager->indentation_width;
}

bool
archi_log_colorful(void)
{
    if (archi_log_manager == NULL)
        return false;

    return archi_log_manager->colorful;
}

/*****************************************************************************/

bool
archi_print_lock(
        int verbosity)
{
    if (archi_log_manager == NULL)
        return false;
    else if (archi_log_manager->stream == NULL)
        return false;

    if (archi_log_verbosity() < verbosity)
        return false;

#ifndef __STDC_NO_THREADS__
    if (archi_log_manager->lock != NULL)
    {
        int ret = mtx_lock(archi_log_manager->lock);
        if (ret != thrd_success)
            return false;
    }
#endif

    return true;
}

void
archi_print_unlock(void)
{
    if (archi_log_manager == NULL)
        return;
    else if (archi_log_manager->stream == NULL)
        return;

#ifndef __STDC_NO_THREADS__
    if (archi_log_manager->lock != NULL)
        mtx_unlock(archi_log_manager->lock);
#endif
}

/*****************************************************************************/

int
archi_print(
        const char *format,
        ...)
{
    if (archi_log_manager == NULL)
        return 0;
    else if (archi_log_manager->stream == NULL)
        return 0;
    else if (format == NULL)
        return 0;

    int printed;
    {
        va_list args;
        va_start(args, format);

        printed = vfprintf(archi_log_manager->stream, format, args);

        va_end(args);
    }

    return printed;
}

int
archi_print_string(
        const char *string)
{
    if (string == NULL)
        return 0;

    return archi_print("%s", string);
}

int
archi_print_indent(
        unsigned level)
{
    return archi_print("%*s", archi_log_indentation() * level, "");
}

int
archi_print_color(
        const char *string)
{
    if (!archi_log_colorful())
        return 0;

    return archi_print_string(string);
}

void
archi_print__hex_dump(
        const void *memory,
        size_t length,
        bool absolute,
        unsigned indent_level)
{
    if (archi_log_manager == NULL)
        return;
    else if (archi_log_manager->stream == NULL)
        return;
    else if ((memory == NULL) || (length == 0))
        return;

#define BYTES_PER_LINE  (1 << 4) // 16

    uintptr_t start_addr = (uintptr_t)memory; // address of the first byte
    uintptr_t end_addr = start_addr + length; // address of the byte after the last

    uintptr_t addr; // current line address/offset
    int width; // field width for line address/offset

    if (absolute)
    {
        addr = start_addr & ~((uintptr_t)BYTES_PER_LINE - 1); // line address must be aligned to BYTES_PER_LINE
        width = sizeof(addr) * 2; // two hex characters per byte
    }
    else
    {
        addr = start_addr;
        width = 2;
        while (((size_t)1 << (width*4)) < length) // 4 bits per hex character
            width += 2; // two hex characters per byte
    }

    for (; addr < end_addr; addr += BYTES_PER_LINE)
    {
        // Print indentation
        archi_print_indent(indent_level);

        if (absolute) // Print address
            archi_print("%0*zx:", width, (size_t)addr);
        else // Print offset
            archi_print("%0*tx:", width, (ptrdiff_t)(addr - start_addr));

        // Print line bytes in hexadecimal format
        for (uintptr_t i = 0; i < BYTES_PER_LINE; i++)
        {
            if (i % 2 == 0)
                archi_print(" "); // separator between pairs of bytes

            if ((addr + i >= start_addr) && (addr + i < end_addr))
                archi_print("%02hhx", *(unsigned char*)(addr + i));
            else
                archi_print("%2s", "");
        }

        // Print separator whitespace
        archi_print("  ");

        // Print line bytes as characters
        for (uintptr_t i = 0; i < BYTES_PER_LINE; i++)
        {
            if ((addr + i >= start_addr) && (addr + i < end_addr))
            {
                int c = *(unsigned char*)(addr + i);

                if ((c >= 0x20) && (c < 0x7F)) // printable ASCII character
                    archi_print("%c", c);
                else
                    archi_print(".");
            }
            else
                archi_print(" ");
        }

        // Print the newline
        archi_print("\n");
    }

#undef BYTES_PER_LINE
}

/*****************************************************************************/

static
void
archi_log_impl(
        const char *message_char,
        const char *message_color,
        const char *origin,
        const char *format,
        va_list args)
{
    // Get current date/time
    struct timespec ts;
    archi_log_elapsed_time(&ts);

#ifndef __STDC_NO_THREADS__
    if (archi_log_manager->lock != NULL)
    {
        int ret = mtx_lock(archi_log_manager->lock);
        if (ret != thrd_success)
            return;
    }
#endif

    if (archi_log_manager->colorful)
        fprintf(archi_log_manager->stream, "%s", ARCHI_COLOR_RESET);

    fprintf(archi_log_manager->stream, "\r");

    if (archi_log_manager->colorful)
        fprintf(archi_log_manager->stream, "%s", message_color);

    // Set the color, print date/time and message type character
    fprintf(archi_log_manager->stream, " %li:%02li:%02li.%03li,%03li [%s] ",
            (long)ts.tv_sec / 60 / 60,      // hours
            (long)ts.tv_sec / 60 % 60,      // minutes
            (long)ts.tv_sec % 60,           // seconds
            (long)ts.tv_nsec / 1000 / 1000, // milliseconds
            (long)ts.tv_nsec / 1000 % 1000, // microseconds
            message_char);

    // Print message origin name
    if (origin != NULL)
        fprintf(archi_log_manager->stream, "(%s) ", origin);

    // Print the message
    if (format != NULL)
        vfprintf(archi_log_manager->stream, format, args);

    // Finally, reset the color
    if (archi_log_manager->colorful)
        fprintf(archi_log_manager->stream, "%s", ARCHI_COLOR_RESET);

    fprintf(archi_log_manager->stream, "\n");

#ifndef __STDC_NO_THREADS__
    if (archi_log_manager->lock != NULL)
        mtx_unlock(archi_log_manager->lock);
#endif
}

void
archi_log(
        int verbosity,
        const char *origin,
        const char *format,
        ...)
{
    if (archi_log_verbosity() < verbosity)
        return;

    const char *message_char, *message_color;
    switch (verbosity)
    {
        case ARCHI_LOG_VERBOSITY__ERROR:
            message_char = "ERR";
            message_color = ARCHI_LOG_COLOR_ERROR;
            break;

        case ARCHI_LOG_VERBOSITY__WARNING:
            message_char = "WRN";
            message_color = ARCHI_LOG_COLOR_WARNING;
            break;

        case ARCHI_LOG_VERBOSITY__NOTICE:
            message_char = "NTC";
            message_color = ARCHI_LOG_COLOR_NOTICE;
            break;

        case ARCHI_LOG_VERBOSITY__INFO:
            message_char = "INF";
            message_color = ARCHI_LOG_COLOR_INFO;
            break;

        default:
            message_char = "DBG";
            message_color = ARCHI_LOG_COLOR_DEBUG;
            break;
    }

    va_list args;
    va_start(args, format);

    archi_log_impl(message_char, message_color, origin, format, args);

    va_end(args);
}

/*****************************************************************************/

void
archi_log__error(
        archi_error_t error)
{
    if (error.code == 0)
        return;

    // Generate lines of the log message separately
#define PREFIX_LEN 13           // the part before ':', the character ':' and one space after it
#define UINT_LEN 10             // maximum number of characters used by a value of `unsigned int` type
#define SINT_LEN (1+UINT_LEN)   // maximum number of characters used by a value of `signed int` type
#define FUNC_LEN 128            // maximum number of characters used by a function name
#define PATH_LEN 256            // maximum number of characters used by a file path
#define TERMINATOR_LEN 2        // the newline character and the zero terminator

    struct {
        char code[PREFIX_LEN + SINT_LEN + (3 + ARCHI_ERROR_CODENAME_SIZE) + TERMINATOR_LEN]; // + space + parens
        char message[PREFIX_LEN + ARCHI_ERROR_MESSAGE_SIZE + TERMINATOR_LEN];
        char location_func[PREFIX_LEN + (FUNC_LEN + 2) + TERMINATOR_LEN]; // + parens
        char location_file[PREFIX_LEN + PATH_LEN + TERMINATOR_LEN];
        char location_line[PREFIX_LEN + UINT_LEN + TERMINATOR_LEN];
    } msg;

#undef PREFIX_LEN
#undef UINT_LEN
#undef SINT_LEN
#undef FUNC_LEN
#undef PATH_LEN
#undef TERMINATOR_LEN

    if (error.code != 0)
    {
        if (error.codename[0] != '\0')
            snprintf(msg.code, sizeof(msg.code), "  Code     : %+i (%s)\n",
                    error.code, error.codename);
        else
            snprintf(msg.code, sizeof(msg.code), "  Code     : %+i\n",
                    error.code);
    }
    else if (error.codename[0] != '\0')
    {
        snprintf(msg.code, sizeof(msg.code), "  Codename : %s\n",
                error.codename);
    }
    else
        msg.code[0] = '\0';

    if (error.message[0] != '\0')
    {
        snprintf(msg.message, sizeof(msg.message), "  Message  : %s\n",
                error.message);
    }
    else
        msg.message[0] = '\0';

    if ((error.location.func != NULL) && (error.location.func[0] != '\0'))
    {
        snprintf(msg.location_func, sizeof(msg.location_func), "  Function : %s()\n",
                error.location.func);
    }
    else
        msg.location_func[0] = '\0';

    if ((error.location.file != NULL) && (error.location.file[0] != '\0'))
    {
        snprintf(msg.location_file, sizeof(msg.location_file), "  File     : %s\n",
                error.location.file);
    }
    else
        msg.location_file[0] = '\0';

    if (error.location.line != 0)
    {
        snprintf(msg.location_line, sizeof(msg.location_line), "  Line     : %i\n",
                error.location.line);
    }
    else
        msg.location_line[0] = '\0';

    // Log the message
#define TOP_SEP    "--------------------------------"
#define BOTTOM_SEP    " -----------------------" TOP_SEP

    ARCHI_LOG_ERROR(NULL, TOP_SEP "\n%s%s%s%s%s" BOTTOM_SEP,
            msg.code,
            msg.message,
            msg.location_func,
            msg.location_file,
            msg.location_line);

#undef TOP_SEP
#undef BOTTOM_SEP
}

