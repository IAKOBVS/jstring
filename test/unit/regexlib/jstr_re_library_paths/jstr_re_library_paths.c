/* SPDX-License-Identifier: MIT */
/* Copyright (c) 2023-2026 James Tirta Halim <tirtajames45 at gmail dot com> */

/* Public regex entry points that the library only reaches on error or
 * reporting paths: jstr_re_match, jstr_re_err, jstr_re_errdie (in a child),
 * and backreference replacement templates.
 *
 * This lives under its own group so that no test in the same binary defines
 * JSTR_IMPLEMENTATION: such a definition would satisfy the calls locally and
 * leave the shared library uncovered. */

#define __STDC_NO_VLA__ 1

#include <assert.h>
#include <fcntl.h>
#include <regex.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>

#include "jstr.h"
#include "regex.h"

static void
backref_replace(const jstr_re_ty *preg, const char *rplc)
{
	char *s = NULL;
	size_t sz = 0, cap = 0;
	assert(jstr_assign_len(&s, &sz, &cap, "abc", 3) == JSTR_RET_SUCC);
	const size_t rplc_len = strlen(rplc);
	const jstr_re_off_ty r = jstr_re_rplc_backref_len_exec(preg, &s, &sz, &cap, rplc, rplc_len, 0, 10);
	assert(r == 1);
	assert(sz == strlen(s));
	jstr_free(&s, &sz, &cap);
}

int
main(void)
{
	jstr_re_ty re;
	memset(&re, 0, sizeof re);
	assert(!jstr_re_chkcomp(jstr_re_comp(&re, "\\(b\\)", 0)));

	/* jstr_re_match: match and mismatch. */
	volatile jstr_re_ret_ty m = jstr_re_match(&re, "abc", 0);
	assert(m == JSTR_RE_RET_NOERROR);
	m = jstr_re_match(&re, "xyz", 0);
	assert(m == JSTR_RE_RET_NOMATCH);

	/* jstr_re_err: formats and writes the POSIX error to stderr. */
	assert(jstr_re_err(JSTR_RE_RET_EESCAPE, &re, "ctx %d\n", 1) == 0);

	/* jstr_re_err: an unwritable stderr makes the report fail. */
	{
		const int saved = dup(STDERR_FILENO);
		assert(saved >= 0);
		const int full = open("/dev/full", O_WRONLY);
		assert(full >= 0);
		assert(dup2(full, STDERR_FILENO) == STDERR_FILENO);
		assert(jstr_re_err(JSTR_RE_RET_EESCAPE, &re, "fail %d\n", 3) == -1);
		assert(dup2(saved, STDERR_FILENO) == STDERR_FILENO);
		close(saved);
		close(full);
		clearerr(stderr);
	}

	/* jstr_re_errdie: reports then exits with failure. */
	{
		pid_t pid = fork();
		assert(pid >= 0);
		if (pid == 0) {
			jstr_re_errdie(JSTR_RE_RET_EESCAPE, &re, "die %d\n", 2);
			_exit(0);
		}
		int st = 0;
		assert(waitpid(pid, &st, 0) == pid);
		assert(WIFEXITED(st) && WEXITSTATUS(st) == EXIT_FAILURE);
	}

	/* Backreference templates: valid, literal pairs around a backref, a
	 * trailing invalid pair, and a lone trailing backslash. */
	backref_replace(&re, "\\1\\1");
	backref_replace(&re, "\\x\\1");
	backref_replace(&re, "\\1\\x");
	backref_replace(&re, "\\x\\y");
	backref_replace(&re, "\\0");
	backref_replace(&re, "\\9");
	backref_replace(&re, "x\\");

	jstr_re_free(&re);
	return EXIT_SUCCESS;
}
