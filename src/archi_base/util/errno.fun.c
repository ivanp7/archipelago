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
 * @brief Operations with system error codes.
 */

#include "archi_base/util/errno.fun.h"

#include <errno.h> // for E*


const char*
archi_errno_name(
        int errno_value)
{
    switch (errno_value)
    {
        case 0: return "";
        default: return "errno";

        // The list of codes is taken from https://pubs.opengroup.org/onlinepubs/9799919799/basedefs/errno.h.html

#define CASE(code)  case code: return #code

#ifdef E2BIG
        CASE(E2BIG);
#endif
#ifdef EACCES
        CASE(EACCES);
#endif
#ifdef EADDRINUSE
        CASE(EADDRINUSE);
#endif
#ifdef EADDRNOTAVAIL
        CASE(EADDRNOTAVAIL);
#endif
#ifdef EAFNOSUPPORT
        CASE(EAFNOSUPPORT);
#endif
#ifdef EAGAIN
        CASE(EAGAIN);
#endif
#ifdef EALREADY
        CASE(EALREADY);
#endif
#ifdef EBADF
        CASE(EBADF);
#endif
#ifdef EBADMSG
        CASE(EBADMSG);
#endif
#ifdef EBUSY
        CASE(EBUSY);
#endif
#ifdef ECANCELED
        CASE(ECANCELED);
#endif
#ifdef ECHILD
        CASE(ECHILD);
#endif
#ifdef ECONNABORTED
        CASE(ECONNABORTED);
#endif
#ifdef ECONNREFUSED
        CASE(ECONNREFUSED);
#endif
#ifdef ECONNRESET
        CASE(ECONNRESET);
#endif
#ifdef EDEADLK
        CASE(EDEADLK);
#endif
#ifdef EDESTADDRREQ
        CASE(EDESTADDRREQ);
#endif
#ifdef EDOM
        CASE(EDOM);
#endif
#ifdef EDQUOT
        CASE(EDQUOT);
#endif
#ifdef EEXIST
        CASE(EEXIST);
#endif
#ifdef EFAULT
        CASE(EFAULT);
#endif
#ifdef EFBIG
        CASE(EFBIG);
#endif
#ifdef EHOSTUNREACH
        CASE(EHOSTUNREACH);
#endif
#ifdef EIDRM
        CASE(EIDRM);
#endif
#ifdef EILSEQ
        CASE(EILSEQ);
#endif
#ifdef EINPROGRESS
        CASE(EINPROGRESS);
#endif
#ifdef EINTR
        CASE(EINTR);
#endif
#ifdef EINVAL
        CASE(EINVAL);
#endif
#ifdef EIO
        CASE(EIO);
#endif
#ifdef EISCONN
        CASE(EISCONN);
#endif
#ifdef EISDIR
        CASE(EISDIR);
#endif
#ifdef ELOOP
        CASE(ELOOP);
#endif
#ifdef EMFILE
        CASE(EMFILE);
#endif
#ifdef EMLINK
        CASE(EMLINK);
#endif
#ifdef EMSGSIZE
        CASE(EMSGSIZE);
#endif
#ifdef EMULTIHOP
        CASE(EMULTIHOP);
#endif
#ifdef ENAMETOOLONG
        CASE(ENAMETOOLONG);
#endif
#ifdef ENETDOWN
        CASE(ENETDOWN);
#endif
#ifdef ENETRESET
        CASE(ENETRESET);
#endif
#ifdef ENETUNREACH
        CASE(ENETUNREACH);
#endif
#ifdef ENFILE
        CASE(ENFILE);
#endif
#ifdef ENOBUFS
        CASE(ENOBUFS);
#endif
#ifdef ENODEV
        CASE(ENODEV);
#endif
#ifdef ENOENT
        CASE(ENOENT);
#endif
#ifdef ENOEXEC
        CASE(ENOEXEC);
#endif
#ifdef ENOLCK
        CASE(ENOLCK);
#endif
#ifdef ENOLINK
        CASE(ENOLINK);
#endif
#ifdef ENOMEM
        CASE(ENOMEM);
#endif
#ifdef ENOMSG
        CASE(ENOMSG);
#endif
#ifdef ENOPROTOOPT
        CASE(ENOPROTOOPT);
#endif
#ifdef ENOSPC
        CASE(ENOSPC);
#endif
#ifdef ENOSYS
        CASE(ENOSYS);
#endif
#ifdef ENOTCONN
        CASE(ENOTCONN);
#endif
#ifdef ENOTDIR
        CASE(ENOTDIR);
#endif
#ifdef ENOTEMPTY
        CASE(ENOTEMPTY);
#endif
#ifdef ENOTRECOVERABLE
        CASE(ENOTRECOVERABLE);
#endif
#ifdef ENOTSOCK
        CASE(ENOTSOCK);
#endif
#ifdef ENOTSUP
        CASE(ENOTSUP);
#endif
#ifdef ENOTTY
        CASE(ENOTTY);
#endif
#ifdef ENXIO
        CASE(ENXIO);
#endif
#if defined(EOPNOTSUPP) && (!defined(ENOTSUP) || (EOPNOTSUPP != ENOTSUP))
        CASE(EOPNOTSUPP);
#endif
#ifdef EOVERFLOW
        CASE(EOVERFLOW);
#endif
#ifdef EOWNERDEAD
        CASE(EOWNERDEAD);
#endif
#ifdef EPERM
        CASE(EPERM);
#endif
#ifdef EPIPE
        CASE(EPIPE);
#endif
#ifdef EPROTO
        CASE(EPROTO);
#endif
#ifdef EPROTONOSUPPORT
        CASE(EPROTONOSUPPORT);
#endif
#ifdef EPROTOTYPE
        CASE(EPROTOTYPE);
#endif
#ifdef ERANGE
        CASE(ERANGE);
#endif
#ifdef EROFS
        CASE(EROFS);
#endif
#ifdef ESOCKTNOSUPPORT
        CASE(ESOCKTNOSUPPORT);
#endif
#ifdef ESPIPE
        CASE(ESPIPE);
#endif
#ifdef ESRCH
        CASE(ESRCH);
#endif
#ifdef ESTALE
        CASE(ESTALE);
#endif
#ifdef ETIMEDOUT
        CASE(ETIMEDOUT);
#endif
#ifdef ETXTBSY
        CASE(ETXTBSY);
#endif
#if defined(EWOULDBLOCK) && (!defined(EAGAIN) || (EWOULDBLOCK != EAGAIN))
        CASE(EWOULDBLOCK);
#endif
#ifdef EXDEV
        CASE(EXDEV);
#endif

#undef CASE
    }
}

const char*
archi_errno_message(
        int errno_value)
{
    switch (errno_value)
    {
        case 0: return "";
        default: return "";

        // The list of codes is taken from https://pubs.opengroup.org/onlinepubs/9799919799/basedefs/errno.h.html

#ifdef E2BIG
        case E2BIG: return "argument list too long";
#endif
#ifdef EACCES
        case EACCES: return "permission denied";
#endif
#ifdef EADDRINUSE
        case EADDRINUSE: return "address in use";
#endif
#ifdef EADDRNOTAVAIL
        case EADDRNOTAVAIL: return "address not available";
#endif
#ifdef EAFNOSUPPORT
        case EAFNOSUPPORT: return "address family not supported";
#endif
#ifdef EAGAIN
        case EAGAIN: return "resource unavailable, try again";
#endif
#ifdef EALREADY
        case EALREADY: return "connection already in progress";
#endif
#ifdef EBADF
        case EBADF: return "bad file descriptor";
#endif
#ifdef EBADMSG
        case EBADMSG: return "bad message";
#endif
#ifdef EBUSY
        case EBUSY: return "device or resource busy";
#endif
#ifdef ECANCELED
        case ECANCELED: return "operation canceled";
#endif
#ifdef ECHILD
        case ECHILD: return "no child processes";
#endif
#ifdef ECONNABORTED
        case ECONNABORTED: return "connection aborted";
#endif
#ifdef ECONNREFUSED
        case ECONNREFUSED: return "connection refused";
#endif
#ifdef ECONNRESET
        case ECONNRESET: return "connection reset";
#endif
#ifdef EDEADLK
        case EDEADLK: return "resource deadlock would occur";
#endif
#ifdef EDESTADDRREQ
        case EDESTADDRREQ: return "destination address required";
#endif
#ifdef EDOM
        case EDOM: return "mathematics argument out of domain of function";
#endif
#ifdef EDQUOT
        case EDQUOT: return "";
#endif
#ifdef EEXIST
        case EEXIST: return "file exists";
#endif
#ifdef EFAULT
        case EFAULT: return "bad address";
#endif
#ifdef EFBIG
        case EFBIG: return "file too large";
#endif
#ifdef EHOSTUNREACH
        case EHOSTUNREACH: return "host is unreachable";
#endif
#ifdef EIDRM
        case EIDRM: return "identifier removed";
#endif
#ifdef EILSEQ
        case EILSEQ: return "illegal byte sequence";
#endif
#ifdef EINPROGRESS
        case EINPROGRESS: return "operation in progress";
#endif
#ifdef EINTR
        case EINTR: return "interrupted function";
#endif
#ifdef EINVAL
        case EINVAL: return "invalid argument";
#endif
#ifdef EIO
        case EIO: return "I/O error";
#endif
#ifdef EISCONN
        case EISCONN: return "socket is connected";
#endif
#ifdef EISDIR
        case EISDIR: return "is a directory";
#endif
#ifdef ELOOP
        case ELOOP: return "too many levels of symbolic links";
#endif
#ifdef EMFILE
        case EMFILE: return "file descriptor value too large";
#endif
#ifdef EMLINK
        case EMLINK: return "too many hard links";
#endif
#ifdef EMSGSIZE
        case EMSGSIZE: return "message too large";
#endif
#ifdef EMULTIHOP
        case EMULTIHOP: return "";
#endif
#ifdef ENAMETOOLONG
        case ENAMETOOLONG: return "filename too long";
#endif
#ifdef ENETDOWN
        case ENETDOWN: return "network is down";
#endif
#ifdef ENETRESET
        case ENETRESET: return "connection aborted by network";
#endif
#ifdef ENETUNREACH
        case ENETUNREACH: return "network unreachable";
#endif
#ifdef ENFILE
        case ENFILE: return "too many files open in system";
#endif
#ifdef ENOBUFS
        case ENOBUFS: return "no buffer space available";
#endif
#ifdef ENODEV
        case ENODEV: return "no such device";
#endif
#ifdef ENOENT
        case ENOENT: return "no such file or directory";
#endif
#ifdef ENOEXEC
        case ENOEXEC: return "executable file format error";
#endif
#ifdef ENOLCK
        case ENOLCK: return "no locks available";
#endif
#ifdef ENOLINK
        case ENOLINK: return "";
#endif
#ifdef ENOMEM
        case ENOMEM: return "not enough space";
#endif
#ifdef ENOMSG
        case ENOMSG: return "no message of the desired type";
#endif
#ifdef ENOPROTOOPT
        case ENOPROTOOPT: return "protocol not available";
#endif
#ifdef ENOSPC
        case ENOSPC: return "no space left on device";
#endif
#ifdef ENOSYS
        case ENOSYS: return "functionality not supported";
#endif
#ifdef ENOTCONN
        case ENOTCONN: return "the socket is not connected";
#endif
#ifdef ENOTDIR
        case ENOTDIR: return "not a directory or a symbolic link to a directory";
#endif
#ifdef ENOTEMPTY
        case ENOTEMPTY: return "directory not empty";
#endif
#ifdef ENOTRECOVERABLE
        case ENOTRECOVERABLE: return "state not recoverable";
#endif
#ifdef ENOTSOCK
        case ENOTSOCK: return "not a socket";
#endif
#ifdef ENOTSUP
        case ENOTSUP: return "not supported";
#endif
#ifdef ENOTTY
        case ENOTTY: return "inappropriate I/O control operation";
#endif
#ifdef ENXIO
        case ENXIO: return "no such device or address";
#endif
#if defined(EOPNOTSUPP) && (!defined(ENOTSUP) || (EOPNOTSUPP != ENOTSUP))
        case EOPNOTSUPP: return "operation not supported on socket";
#endif
#ifdef EOVERFLOW
        case EOVERFLOW: return "value too large to be stored in data type";
#endif
#ifdef EOWNERDEAD
        case EOWNERDEAD: return "previous owner died";
#endif
#ifdef EPERM
        case EPERM: return "operation not permitted";
#endif
#ifdef EPIPE
        case EPIPE: return "broken pipe";
#endif
#ifdef EPROTO
        case EPROTO: return "protocol error";
#endif
#ifdef EPROTONOSUPPORT
        case EPROTONOSUPPORT: return "protocol not supported";
#endif
#ifdef EPROTOTYPE
        case EPROTOTYPE: return "protocol wrong type for socket";
#endif
#ifdef ERANGE
        case ERANGE: return "result too large";
#endif
#ifdef EROFS
        case EROFS: return "read-only file system";
#endif
#ifdef ESOCKTNOSUPPORT
        case ESOCKTNOSUPPORT: return "socket type not supported";
#endif
#ifdef ESPIPE
        case ESPIPE: return "invalid seek";
#endif
#ifdef ESRCH
        case ESRCH: return "no such process";
#endif
#ifdef ESTALE
        case ESTALE: return "";
#endif
#ifdef ETIMEDOUT
        case ETIMEDOUT: return "connection timed out";
#endif
#ifdef ETXTBSY
        case ETXTBSY: return "text file busy";
#endif
#if defined(EWOULDBLOCK) && (!defined(EAGAIN) || (EWOULDBLOCK != EAGAIN))
        case EWOULDBLOCK: return "operation would block";
#endif
#ifdef EXDEV
        case EXDEV: return "improper hard link";
#endif
    }
}

