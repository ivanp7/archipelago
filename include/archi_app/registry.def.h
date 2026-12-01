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
 * @brief Context registry constants.
 */

#pragma once
#ifndef _ARCHI_APP_REGISTRY_DEF_H_
#define _ARCHI_APP_REGISTRY_DEF_H_

/*****************************************************************************/
// Keys of built-in contexts
/*****************************************************************************/

#define ARCHI_APP_REGISTRY_KEY__REGISTRY            "archi.registry"        ///< Built-in context: the context registry itself.

#define ARCHI_APP_REGISTRY_KEY__EXECUTABLE          "archi.executable"      ///< Built-in context: the library handle of the executable itself.

#define ARCHI_APP_REGISTRY_KEY__STREAM_STDIN        "archi.stream.stdin"    ///< Built-in context: the standard input stream.
#define ARCHI_APP_REGISTRY_KEY__STREAM_STDOUT       "archi.stream.stdout"   ///< Built-in context: the standard output stream.
#define ARCHI_APP_REGISTRY_KEY__STREAM_STDERR       "archi.stream.stderr"   ///< Built-in context: the standard error stream.

#define ARCHI_APP_REGISTRY_KEY__INPUT_FILE_PREV     "archi.input_file.prev" ///< Built-in context: the previous input file mapping.
#define ARCHI_APP_REGISTRY_KEY__INPUT_FILE_CURR     "archi.input_file.curr" ///< Built-in context: the current input file mapping.
#define ARCHI_APP_REGISTRY_KEY__INPUT_FILE_NEXT     "archi.input_file.next" ///< Built-in context: the next input file mapping.

#define ARCHI_APP_REGISTRY_KEY__SIGNAL_HANDLER      "archi.signal_handler"  ///< Built-in context: the signal handler data.

#endif // _ARCHI_APP_REGISTRY_DEF_H_

