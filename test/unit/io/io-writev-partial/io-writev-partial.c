/* SPDX-License-Identifier: MIT */
/* Copyright (c) 2023-2026 James Tirta Halim <tirtajames45 at gmail dot com> */

#define _GNU_SOURCE
#include <assert.h>
#include <dlfcn.h>
#include <stddef.h>
#include <sys/uio.h>
#include <unistd.h>

#include "io.h"
#include "jstr.h"

/* Deterministic stand-in for writev: while active it accepts one byte per
 * call and returns 0 for a zero-length request. A partial-write loop that
 * advances from the data iovec to a zero-length newline iovec therefore
 * spins. Inactive calls (other tests share this binary) go to libc. */
static int mock_active;
static int calls;
static int zero_len_calls;
static int accept_budget;

ssize_t
writev(int fd, const struct iovec *iov, int iovcnt)
{
	static ssize_t (*real_writev)(int, const struct iovec *, int);
	if (!mock_active) {
		if (!real_writev)
			real_writev = (ssize_t (*)(int, const struct iovec *, int))dlsym(RTLD_NEXT, "writev");
		return real_writev(fd, iov, iovcnt);
	}
	size_t req = 0;
	for (int i = 0; i < iovcnt; ++i)
		req += iov[i].iov_len;
	if (req == 0)
		++zero_len_calls;
	if (++calls > 100)
		return -1;
	if (accept_budget == 0)
		return 0;
	--accept_budget;
	return (ssize_t)(req < 1 ? req : 1);
}

int
main(void)
{
	jstr_ret_ty ret;
	/* "abc\n" ends in a newline, so the second iovec is empty. A partial
	 * write that leaves one byte must not move on to that empty iovec. */
	mock_active = 1;
	accept_budget = 4;
	ret = jstr_io_writefilefd_len("abc\n", 4, -1);
	assert(ret == JSTR_RET_SUCC);
	assert(calls <= 8);
	assert(zero_len_calls == 0);
	mock_active = 0;
	return 0;
}
