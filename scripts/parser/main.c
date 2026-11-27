#include "jstrgen.h"

#include <stdio.h>
#include <string.h>

static void
jp_usage(const char *prog)
{
	fprintf(stderr,
	        "usage: %s [--check] <gen-func|namespace> [--prefix STR] [file]\n",
	        prog);
}

int
main(int argc, char **argv)
{
	jp_buf_ty in;
	jp_buf_ty out;
	const char *mode = NULL;
	const char *path = NULL;
	const char *prefix = "JSTR_INTERNAL_";
	int check = 0;
	int i;
	int rc;

	for (i = 1; i < argc; i++) {
		if (strcmp(argv[i], "--check") == 0) {
			check = 1;
			continue;
		}
		if (strcmp(argv[i], "--prefix") == 0) {
			if (++i >= argc) {
				jp_usage(argv[0]);
				return 2;
			}
			prefix = argv[i];
			continue;
		}
		if (argv[i][0] == '-') {
			jp_usage(argv[0]);
			return 2;
		}
		if (mode == NULL) {
			mode = argv[i];
			continue;
		}
		if (path != NULL) {
			jp_usage(argv[0]);
			return 2;
		}
		path = argv[i];
	}
	if (mode == NULL || (strcmp(mode, "gen-func") != 0 && strcmp(mode, "namespace") != 0)) {
		jp_usage(argv[0]);
		return 2;
	}

	if (path != NULL) {
		if (jp_read_file(path, &in) != 0) {
			fprintf(stderr, "%s: cannot read %s\n", argv[0], path);
			return 2;
		}
	} else {
		char tmp[8192];

		jp_buf_init(&in);
		for (;;) {
			size_t n = fread(tmp, 1, sizeof(tmp), stdin);

			if (n && jp_buf_append(&in, tmp, n) != 0) {
				jp_buf_free(&in);
				return 2;
			}
			if (n < sizeof(tmp))
				break;
		}
	}

	if (strcmp(mode, "gen-func") == 0)
		rc = jp_generate(in.data ? in.data : "", in.len, &out);
	else
		rc = jp_namespace(in.data ? in.data : "", in.len,
		                  (jp_str_ty){prefix, strlen(prefix)}, &out);
	if (rc != 0) {
		const char *msg = "generation failed";

		if (rc == -2)
			msg = "unterminated block comment";
		else if (rc == -3)
			msg = "unterminated string or character literal";
		fprintf(stderr, "%s: %s: %s\n", argv[0], path ? path : "<stdin>", msg);
		jp_buf_free(&in);
		return 1;
	}
	if (!check && out.len)
		fwrite(out.data, 1, out.len, stdout);
	jp_buf_free(&out);
	jp_buf_free(&in);
	return 0;
}
