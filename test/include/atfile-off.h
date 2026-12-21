/* SPDX-License-Identifier: MIT */
/* Copyright (c) 2023-2026 James Tirta Halim <tirtajames45 at gmail dot com> */

/* Test-only shim that forces the io.h USE_ATFILE fallback paths.
 *
 * io.h sets USE_ATFILE from JSTR_HAVE_FDOPENDIR && JSTR_HAVE_ATFILE, and
 * macros.h derives JSTR_HAVE_ATFILE from _ATFILE_SOURCE (which glibc's
 * features.h defines for _XOPEN_SOURCE=700). Force-including this header
 * before the jstr headers drops _ATFILE_SOURCE after features.h has been
 * read, so the fallback code is compiled without touching include/.
 */

#ifndef JSTR_TEST_ATFILE_OFF_H
#define JSTR_TEST_ATFILE_OFF_H

#include <features.h>

#undef _ATFILE_SOURCE
#undef __USE_ATFILE

#endif /* JSTR_TEST_ATFILE_OFF_H */
