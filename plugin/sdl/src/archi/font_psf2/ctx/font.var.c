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
 * @brief Context interface for PSFv2 font.
 */

#include "archi/font_psf2/ctx/font.var.h"
#include "archi/font_psf2/i/font.fun.h"
#include "archi/font_psf2/i/tag.def.h"
#include "archi/context/i/interface.def.h"
#include "archi_base/pointer.fun.h"
#include "archi_base/pointer.def.h"
#include "archi_base/util/plist.fun.h"
#include "archi_base/util/check.fun.h"
#include "archi_base/util/string.fun.h"

#include <stdlib.h> // for malloc(), free()
#include <string.h> // for strcmp()


static
ARCHI_CONTEXT_INIT_FUNC(archi_context_init__font_psf2)
{
    // Parse parameters
    archi_rcpointer_t data = {0};
    {
        archi_plist_param_t parsed[] = {
            {.name = "data",
                .check = {archi_value_check__attr, (archi_pointer_attr_t[]){ARCHI_POINTER_ATTR__PDATA(sizeof(archi_font_psf2_header_t), char)}},
                .assign = {archi_plist_assign__rcpointer, ARCHI_SPAN(data), NULL}},
            {0},
        };

        if (!archi_plist_parse(&params->n, true, parsed, false))
            return NULL;
    }

    // Construct the context
    ARCHI_CONTEXT_DATA_ALLOC(archi_rcpointer_t){
        .attr = ARCHI_POINTEE_MEM__DATA_GENERIC |
            archi_pointer_attr__cdata(ARCHI_POINTER_DATA_TAG__FONT_PSF2),
    };

    archi_font_psf2_t font = archi_font_psf2_load(data);
    if (font == NULL)
    {
        free(context_data);
        return NULL;
    }

    context_data->ptr = font;

    return context_data;
}

static
ARCHI_CONTEXT_FINAL_FUNC(archi_context_final__font_psf2)
{
    archi_font_psf2_unload(context->ptr);
    free(context);
}

static
ARCHI_CONTEXT_EVAL_FUNC(archi_context_eval__font_psf2)
{
    ARCHI_CONTEXT_ASSERT__NO_CALLS();

    if (!strcmp(slot.name, ""))
    {
        if (slot.num_indices != 1)
            ARCHI_CONTEXT_ERROR__NUM_SLOT_INDICES("%s", "1");

        if ((slot.index[0] < 0) || (slot.index[0] > ARCHI_STRING_UNICODE_CODEPOINT_MAX))
            ARCHI_CONTEXT_ERROR__SLOT_INDEX(0, "[%s; %u]", "0", ARCHI_STRING_UNICODE_CODEPOINT_MAX);

        archi_rcpointer_t glyph = archi_font_psf2_glyph(context->ptr, slot.index[0]);
        if (glyph.cptr == NULL)
        {
            ARCHI_ERROR_SET_CONST(ARCHI__EINDEX, "no glyph exists for codepoint %lli",
                    slot.index[0]);
            return;
        }

        ARCHI_CONTEXT_YIELD(glyph);
    }
    else if (!strcmp(slot.name, "width"))
    {
        if (slot.num_indices != 0)
            ARCHI_CONTEXT_ERROR__NUM_SLOT_INDICES("%s", "0");

        int width = archi_font_psf2_header(context->ptr).width;

        archi_rcpointer_t value = {
            .ptr = &width,
            .attr = ARCHI_POINTEE_MEM__DATA_TRANSIENT |
                ARCHI_POINTER_ATTR__PDATA(1, int),
        };

        ARCHI_CONTEXT_YIELD(value);
    }
    else if (!strcmp(slot.name, "height"))
    {
        if (slot.num_indices != 0)
            ARCHI_CONTEXT_ERROR__NUM_SLOT_INDICES("%s", "0");

        int height = archi_font_psf2_header(context->ptr).height;

        archi_rcpointer_t value = {
            .ptr = &height,
            .attr = ARCHI_POINTEE_MEM__DATA_TRANSIENT |
                ARCHI_POINTER_ATTR__PDATA(1, int),
        };

        ARCHI_CONTEXT_YIELD(value);
    }
    else
        ARCHI_CONTEXT_ERROR__SLOT_NAME();
}

const archi_context_interface_t
archi_context_interface__font_psf2 = {
    .init_fn = archi_context_init__font_psf2,
    .final_fn = archi_context_final__font_psf2,
    .eval_fn = archi_context_eval__font_psf2,
};

