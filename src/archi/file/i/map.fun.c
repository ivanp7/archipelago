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
 * @brief File mapping operations.
 */

#include "archi/file/i/map.fun.h"
#include "archi/file/i/header.typ.h"
#include "archi_base/error.def.h"
#include "archi_base/util/errno.fun.h"

#include <sys/mman.h> // for mmap(), munmap()
#include <sys/stat.h> // for fstat()
#include <unistd.h> // for sysconf()
#include <stdint.h> // for uintptr_t


size_t
archi_file_page_size(void)
{
    long page_size = sysconf(_SC_PAGE_SIZE);
    return page_size < 0 ? 0 : page_size;
}

archi_span_t
archi_file_map(
        archi_file_descriptor_t fd,
        archi_file_map_params_t params)
{
    if (fd < 0)
    {
        ARCHI_ERROR_SET_CONST(ARCHI__ECONSTRAINT, "file descriptor (%i) is invalid", fd);
        return (archi_span_t){0};
    }

    int prot = (params.readable ? PROT_READ : 0) | (params.writable ? PROT_WRITE : 0);
    int all_flags = (params.shared ? MAP_SHARED_VALIDATE : MAP_PRIVATE) | params.flags;

    struct stat statbuf;

    errno = 0;
    if (fstat(fd, &statbuf) != 0)
    {
        ARCHI_ERROR_SET__ERRNO(ARCHI__EFILE, "couldn't get status of file descriptor (%i)", fd);
        return (archi_span_t){0};
    }

    if (!params.ptr_support)
    {
        if (params.size == 0)
        {
            if (params.offset >= (size_t)statbuf.st_size)
            {
                ARCHI_ERROR_SET_CONST(ARCHI__ECONSTRAINT, "offset (%zu) is greater or equal to file size (%zu)",
                        params.offset, (size_t)statbuf.st_size);
                return (archi_span_t){0};
            }

            params.size = (size_t)statbuf.st_size - params.offset;
        }

        errno = 0;
        void *mm = mmap(NULL, params.size, prot, all_flags, fd, params.offset);
        if (mm == MAP_FAILED)
        {
            ARCHI_ERROR_SET__ERRNO(ARCHI__EFILE,
                    "couldn't map file descriptor (%i), offset = %zu, size = %zu, flags = %#x, prot = %#x",
                    fd, params.offset, params.size, all_flags, prot);
            return (archi_span_t){0};
        }

        return (archi_span_t){.addr = mm, .size = params.size};
    }
    else
    {
        archi_file_ptr_support_header_t *mm;
        archi_file_ptr_support_header_t header;

        if ((size_t)statbuf.st_size < sizeof(header))
        {
            ARCHI_ERROR_SET_CONST(ARCHI__ECONSTRAINT, "file size (%zu) is less than the pointer support header size (%zu)",
                    (size_t)statbuf.st_size, sizeof(header));
            return (archi_span_t){0};
        }

        // Map the memory initially to extract the header
        errno = 0;
        mm = mmap(NULL, sizeof(header), prot, all_flags, fd, 0);
        if (mm == MAP_FAILED)
        {
            ARCHI_ERROR_SET__ERRNO(ARCHI__EFILE,
                    "couldn't map file descriptor (%i), offset = 0, size = %zu, flags = %#x, prot = %#x",
                    fd, sizeof(header), all_flags, prot);
            return (archi_span_t){0};
        }

        header = *mm;

        // Unmap the memory
        errno = 0;
        if (munmap(mm, sizeof(header)) != 0)
        {
            ARCHI_ERROR_SET__ERRNO(ARCHI__EFILE, "couldn't unmap mapped memory at %p, size = %zu",
                    (void*)mm, sizeof(header));
            return (archi_span_t){0};
        }

        // Check the header
        if (header.size < sizeof(header))
        {
            ARCHI_ERROR_SET_CONST(ARCHI__ECONSTRAINT,
                    "file size as specified in the pointer support header (%zu) is less than header size (%zu)",
                    header.size, sizeof(header));
            return (archi_span_t){0};
        }

        if (params.size == 0)
        {
            if (params.offset >= header.size)
            {
                ARCHI_ERROR_SET_CONST(ARCHI__ECONSTRAINT,
                        "offset (%zu) is greater or equal to file size as specified in the pointer support header (%zu)",
                        params.offset, header.size);
                return (archi_span_t){0};
            }

            params.size = header.size - params.offset;
        }

        // Remap the memory of the correct size at the correct address
        all_flags |= MAP_FIXED_NOREPLACE; // enforce the address, but don't clobber with existing mappings

        errno = 0;
        mm = mmap(header.addr, params.size, prot, all_flags, fd, params.offset);
        if (mm == MAP_FAILED)
        {
            ARCHI_ERROR_SET__ERRNO(ARCHI__EFILE,
                    "couldn't map file descriptor (%i) at %p, offset = %zu, size = %zu, flags = %#x, prot = %#x",
                    fd, header.addr, params.offset, params.size, all_flags, prot);
            return (archi_span_t){0};
        }

        // Check if memory is mapped at the correct address
        if (mm != header.addr)
        {
            munmap(mm, params.size);

            ARCHI_ERROR_SET_CONST(ARCHI__EFILE, "file is mapped at the wrong address (%p), expected %p",
                    (void*)mm, header.addr);
            return (archi_span_t){0};
        }

        return (archi_span_t){.addr = mm, .size = params.size};
    }
}

bool
archi_file_unmap(
        archi_span_t mem)
{
    if (mem.addr == NULL)
    {
        ARCHI_ERROR_SET_CONST(ARCHI__ECONSTRAINT, "mapped memory pointer is NULL");
        return false;
    }

    errno = 0;
    if (munmap(mem.addr, mem.size) != 0)
    {
        ARCHI_ERROR_SET__ERRNO(ARCHI__EFILE, "couldn't unmap mapped memory at %p, size = %zu",
                mem.addr, mem.size);
        return false;
    }

    return true;
}

