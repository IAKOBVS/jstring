#include "jstrgen.h"

#include <stdlib.h>
#include <string.h>

/* All strings in this file carry an explicit length.  The generator never
 * calls strlen: literals use sizeof(s) - 1 and dynamic strings use jp_str_ty. */

#define JP_SLIT(s) ((jp_str_ty)JP_STR_LIT(s))

/* ── small helpers ────────────────────────────────────────────────────── */

static int
jp_isspace(char c)
{
	return c == ' ' || c == '\t' || c == '\n' || c == '\r' || c == '\v' || c == '\f';
}

static int
jp_mem_eq(const char *a, size_t an, const char *b, size_t bn)
{
	return an == bn && (an == 0 || memcmp(a, b, an) == 0);
}

static int
jp_str_eq(jp_str_ty a, jp_str_ty b)
{
	return jp_mem_eq(a.data, a.len, b.data, b.len);
}

static int
jp_str_eq_lit(jp_str_ty a, const char *b, size_t bn)
{
	return jp_mem_eq(a.data, a.len, b, bn);
}

#define JP_EQ(a, lit) jp_str_eq_lit((a), JP_LIT(lit))

static int
jp_ends_with(jp_str_ty s, const char *suffix, size_t suffix_len)
{
	return s.len >= suffix_len &&
	       (suffix_len == 0 || memcmp(s.data + s.len - suffix_len, suffix, suffix_len) == 0);
}

#define JP_ENDS(s, lit) jp_ends_with((s), JP_LIT(lit))

static int
jp_contains(jp_str_ty hay, const char *needle, size_t needle_len)
{
	size_t i;

	if (needle_len == 0)
		return 1;
	if (needle_len > hay.len)
		return 0;
	for (i = 0; i + needle_len <= hay.len; i++) {
		if (memcmp(hay.data + i, needle, needle_len) == 0)
			return 1;
	}
	return 0;
}

#define JP_CONTAINS(s, lit) jp_contains((s), JP_LIT(lit))

static int
jp_starts_with(jp_str_ty s, const char *prefix, size_t prefix_len)
{
	return s.len >= prefix_len && (prefix_len == 0 || memcmp(s.data, prefix, prefix_len) == 0);
}

#define JP_STARTS_STR(s, lit) jp_starts_with((s), JP_LIT(lit))

static jp_str_ty
jp_trimmed_span(const char *src, jp_span_ty sp, jp_arena_ty *arena)
{
	jp_str_ty r;
	size_t a = sp.start;
	size_t b = sp.end;

	while (a < b && jp_isspace(src[a]))
		a++;
	while (b > a && jp_isspace(src[b - 1]))
		b--;
	r.data = jp_arena_strndup(arena, src + a, b - a);
	r.len = b - a;
	return r;
}

static jp_str_ty
jp_buf_commit(jp_buf_ty *b, jp_arena_ty *arena)
{
	jp_str_ty s;

	s.len = b->len;
	s.data = jp_arena_strndup(arena, b->data ? b->data : "", b->len);
	jp_buf_free(b);
	return s;
}

static int
jp_buf_contains(const jp_buf_ty *b, const char *needle, size_t needle_len)
{
	jp_str_ty s;

	s.data = b->data ? b->data : "";
	s.len = b->len;
	return jp_contains(s, needle, needle_len);
}

static int
jp_str_replace_all(jp_buf_ty *b, const char *from, size_t from_len, const char *to, size_t to_len)
{
	size_t i = 0;
	size_t last = 0;
	jp_buf_ty out;

	jp_buf_init(&out);
	while (from_len != 0 && i + from_len <= b->len) {
		if (memcmp(b->data + i, from, from_len) == 0) {
			if (jp_buf_append(&out, b->data + last, i - last) != 0)
				goto fail;
			if (jp_buf_append(&out, to, to_len) != 0)
				goto fail;
			i += from_len;
			last = i;
		} else {
			i++;
		}
	}
	if (jp_buf_append(&out, b->data + last, b->len - last) != 0)
		goto fail;
	jp_buf_free(b);
	*b = out;
	return 0;
fail:
	jp_buf_free(&out);
	return -1;
}

/* Replace bare `JSTR_FUNC` (not followed by an identifier character). */
static jp_str_ty
jp_replace_bare_func(jp_str_ty s, jp_arena_ty *arena)
{
	size_t fl = sizeof("JSTR_FUNC") - 1;
	size_t tl = sizeof("JSTR_FUNC_VOID") - 1;
	size_t i = 0;
	jp_buf_ty out;

	jp_buf_init(&out);
	while (i < s.len) {
		if (i + fl <= s.len && memcmp(s.data + i, "JSTR_FUNC", fl) == 0) {
			char n = (i + fl < s.len) ? s.data[i + fl] : '\0';
			int word = (n >= 'A' && n <= 'Z') || (n >= 'a' && n <= 'z') ||
			           (n >= '0' && n <= '9') || n == '_';
			if (!word) {
				jp_buf_append(&out, "JSTR_FUNC_VOID", tl);
				i += fl;
				continue;
			}
		}
		jp_buf_putc(&out, s.data[i]);
		i++;
	}
	return jp_buf_commit(&out, arena);
}

/* ── name set ─────────────────────────────────────────────────────────── */

typedef struct jp_names {
	jp_str_ty *data;
	size_t len;
	size_t cap;
} jp_names_ty;

static void
jp_names_init(jp_names_ty *s)
{
	s->data = NULL;
	s->len = 0;
	s->cap = 0;
}

static void
jp_names_free(jp_names_ty *s)
{
	free(s->data);
	s->data = NULL;
	s->len = 0;
	s->cap = 0;
}

static int
jp_names_has(const jp_names_ty *s, jp_str_ty name)
{
	size_t i;

	for (i = 0; i < s->len; i++) {
		if (jp_str_eq(s->data[i], name))
			return 1;
	}
	return 0;
}

static int
jp_names_add(jp_names_ty *s, jp_arena_ty *arena, jp_str_ty name)
{
	if (jp_names_has(s, name))
		return 0;
	if (s->len == s->cap) {
		size_t cap = s->cap ? s->cap * 2 : 32;
		jp_str_ty *p = realloc(s->data, cap * sizeof(*p));
		if (!p)
			return -1;
		s->data = p;
		s->cap = cap;
	}
	s->data[s->len].data = jp_arena_strndup(arena, name.data, name.len);
	s->data[s->len].len = name.len;
	if (!s->data[s->len].data)
		return -1;
	s->len++;
	return 0;
}

/* ── signatures ───────────────────────────────────────────────────────── */

typedef struct jp_sigparam {
	jp_str_ty text;
	jp_str_ty var;
	int is_ptr;
	int is_ptr_ptr;
	int is_const;
	int has_size_t;
} jp_sigparam_ty;

typedef struct jp_sig {
	jp_str_ty name;
	jp_str_ty raw_attrs;
	jp_str_ty rettype;
	jp_sigparam_ty *params;
	size_t nparams;
	int variadic;
} jp_sig_ty;

static int
jp_is_jstr_name(jp_str_ty name)
{
	size_t i;

	if (name.len < 4 || memcmp(name.data, "jstr", 4) != 0)
		return 0;
	if (name.len == 4)
		return 0;
	if (name.data[4] == '_')
		return 1;
	for (i = 4; i < name.len && name.data[i] != '_'; i++) {
		char c = name.data[i];
		if (!((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') || (c >= '0' && c <= '9')))
			return 0;
	}
	return i < name.len && name.data[i] == '_';
}

static int
jp_has_end_ptr_suffix(jp_str_ty name)
{
	return JP_ENDS(name, "_p") || JP_CONTAINS(name, "_p_");
}

static jp_str_ty
jp_remove_seg(jp_str_ty name, const char *seg, size_t seg_len, jp_arena_ty *arena)
{
	size_t i = 0;
	jp_buf_ty out;

	jp_buf_init(&out);
	while (i < name.len) {
		if (i + seg_len <= name.len && memcmp(name.data + i, seg, seg_len) == 0 &&
		    (i + seg_len == name.len || name.data[i + seg_len] == '_')) {
			i += seg_len;
			continue;
		}
		jp_buf_putc(&out, name.data[i]);
		i++;
	}
	return jp_buf_commit(&out, arena);
}

static jp_str_ty
jp_concat_lit(jp_str_ty a, const char *lit, size_t lit_len, jp_arena_ty *arena)
{
	jp_buf_ty b;

	jp_buf_init(&b);
	jp_buf_putstr(&b, a);
	jp_buf_append(&b, lit, lit_len);
	return jp_buf_commit(&b, arena);
}

static jp_str_ty
jp_join_params(const jp_sigparam_ty *p, size_t n, jp_arena_ty *arena)
{
	size_t i;
	jp_buf_ty b;

	jp_buf_init(&b);
	for (i = 0; i < n; i++) {
		if (i)
			jp_buf_append(&b, ", ", 2);
		jp_buf_putstr(&b, p[i].text);
	}
	return jp_buf_commit(&b, arena);
}

static jp_str_ty
jp_raw_attrs(const char *src, const jp_tokens_ty *toks, const jp_function_ty *fn,
             jp_arena_ty *arena)
{
	jp_buf_ty b;
	size_t i;
	unsigned int prev_line = 0;
	int first = 1;

	jp_buf_init(&b);
	for (i = fn->attrs_begin; i < fn->attrs_end; i++) {
		const jp_token_ty *t = &toks->data[i];
		size_t len = t->end - t->start;
		const char *text = src + t->start;

		if (t->kind == JP_TK_COMMENT || t->kind == JP_TK_PP)
			continue;
		if (t->kind == JP_TK_IDENT && len >= 16 &&
		    memcmp(text, "JSTR_ATTR_ACCESS", 16) == 0) {
			size_t next = i + 1;

			while (next < fn->attrs_end &&
			       (toks->data[next].kind == JP_TK_COMMENT ||
			        toks->data[next].kind == JP_TK_PP))
				next++;
			if (next < fn->attrs_end && jp_tok_punct(src, &toks->data[next], '(')) {
				size_t rp = jp_match_delim(src, toks, next, '(', ')', fn->attrs_end);

				if (rp != JP_NPOS)
					i = rp;
			}
			continue;
		}
		if (!first) {
			if (t->line == prev_line)
				jp_buf_putc(&b, ' ');
			else
				jp_buf_putc(&b, '\n');
		}
		jp_buf_append(&b, text, len);
		prev_line = t->line;
		first = 0;
	}
	return jp_buf_commit(&b, arena);
}

static jp_str_ty
jp_rettype_text(const char *src, const jp_tokens_ty *toks, const jp_function_ty *fn,
                jp_arena_ty *arena)
{
	jp_buf_ty b;
	size_t i;
	int first = 1;

	jp_buf_init(&b);
	for (i = fn->ret_begin; i < fn->ret_end; i++) {
		const jp_token_ty *t = &toks->data[i];

		if (t->kind == JP_TK_COMMENT || t->kind == JP_TK_PP)
			continue;
		if (!first)
			jp_buf_putc(&b, ' ');
		jp_buf_append(&b, src + t->start, t->end - t->start);
		first = 0;
	}
	return jp_buf_commit(&b, arena);
}

static jp_str_ty
jp_clean_attr(jp_str_ty raw, int ret_nonnull_to_void, jp_arena_ty *arena)
{
	jp_buf_ty b;
	int has_inline;

	jp_buf_init(&b);
	jp_buf_append(&b, raw.data, raw.len);
	if (ret_nonnull_to_void)
		jp_str_replace_all(&b, JP_LIT("JSTR_FUNC_RET_NONNULL"), JP_LIT("JSTR_FUNC_VOID"));
	has_inline = jp_buf_contains(&b, JP_LIT("JSTR_ATTR_INLINE")) ||
	             jp_buf_contains(&b, JP_LIT("static"));
	if (!has_inline) {
		jp_str_replace_all(&b, JP_LIT("JSTR_ATTR_NOINLINE"), "", 0);
		if (b.len)
			jp_buf_putc(&b, '\n');
		jp_buf_append(&b, JP_LIT("static JSTR_ATTR_INLINE"));
	}
	return jp_buf_commit(&b, arena);
}

static void
jp_sig_from_fn(const char *src, const jp_tokens_ty *toks, const jp_function_ty *fn,
               jp_arena_ty *arena, jp_sig_ty *sig)
{
	size_t i;

	memset(sig, 0, sizeof(*sig));
	sig->name = jp_trimmed_span(src,
	                            (jp_span_ty){toks->data[fn->name_idx].start,
	                                         toks->data[fn->name_idx].end},
	                            arena);
	sig->raw_attrs = jp_raw_attrs(src, toks, fn, arena);
	sig->rettype = jp_rettype_text(src, toks, fn, arena);
	sig->variadic = fn->variadic;
	sig->params = jp_arena_alloc(arena, (fn->nparams ? fn->nparams : 1) * sizeof(*sig->params));
	if (!sig->params)
		return;
	for (i = 0; i < fn->nparams; i++) {
		jp_sigparam_ty *p = &sig->params[i];
		const jp_param_ty *q = &fn->params[i];

		p->text = jp_trimmed_span(src, q->span, arena);
		p->var = jp_trimmed_span(src, q->name, arena);
		p->is_ptr = q->is_ptr;
		p->is_ptr_ptr = q->is_ptr_ptr;
		p->is_const = q->is_const;
		p->has_size_t = q->has_size_t;
	}
	sig->nparams = fn->nparams;
}

/* ── generation helpers ───────────────────────────────────────────────── */

static int
jp_arg_append(jp_buf_ty *b, jp_str_ty s, int *first)
{
	if (!*first) {
		if (jp_buf_append(b, JP_LIT(", ")) != 0)
			return -1;
	}
	if (jp_buf_putstr(b, s) != 0)
		return -1;
	*first = 0;
	return 0;
}

static int
jp_append_strlen_arg(jp_buf_ty *args, jp_str_ty var, int *first)
{
	jp_buf_ty tmp;
	int rc = -1;

	jp_buf_init(&tmp);
	if (jp_buf_append(&tmp, JP_LIT("strlen((const char *)")) != 0)
		goto out;
	if (jp_buf_putstr(&tmp, var) != 0)
		goto out;
	if (jp_buf_putc(&tmp, ')') != 0)
		goto out;
	rc = jp_arg_append(args, (jp_str_ty){tmp.data, tmp.len}, first);
out:
	jp_buf_free(&tmp);
	return rc;
}

static size_t
jp_find_param_by_var(const jp_sig_ty *sig, jp_str_ty var)
{
	size_t i;

	for (i = 0; i < sig->nparams; i++) {
		if (jp_str_eq(sig->params[i].var, var))
			return i;
	}
	return JP_NPOS;
}

static size_t
jp_find_param_suffix(const jp_sig_ty *sig, jp_str_ty base_var)
{
	size_t i;

	for (i = 0; i < sig->nparams; i++) {
		if (jp_ends_with(sig->params[i].text, base_var.data, base_var.len))
			return i;
	}
	return JP_NPOS;
}

static size_t
jp_find_sz_buf(const jp_sig_ty *sig, size_t sz_idx)
{
	size_t i;

	for (i = 0; i < sig->nparams; i++) {
		if (JP_EQ(sig->params[i].var, "s") && !sig->params[i].has_size_t)
			return i;
	}
	for (i = sz_idx; i > 0; i--) {
		const jp_sigparam_ty *p = &sig->params[i - 1];

		if (p->is_ptr && JP_CONTAINS(p->text, "char"))
			return i - 1;
	}
	for (i = sz_idx; i > 0; i--) {
		if (sig->params[i - 1].is_ptr)
			return i - 1;
	}
	return JP_NPOS;
}

static size_t
jp_find_data_param(const jp_sig_ty *sig)
{
	size_t i;

	for (i = 0; i < sig->nparams; i++) {
		if (JP_EQ(sig->params[i].var, "s"))
			return i;
	}
	for (i = 0; i < sig->nparams; i++) {
		const jp_sigparam_ty *p = &sig->params[i];

		if (p->is_ptr && !p->has_size_t && !JP_EQ(p->var, "sz") && !JP_EQ(p->var, "cap"))
			return i;
	}
	return JP_NPOS;
}

/* ── pass 1: *_len() -> convenience wrapper ───────────────────────────── */

static int
jp_pass1(const jp_sig_ty *in, jp_names_ty *declared, jp_arena_ty *arena, jp_sig_ty *out_sig,
         jp_buf_ty *text)
{
	jp_str_ty base;
	jp_sigparam_ty *remaining;
	size_t nrem = 0;
	size_t i;
	int did_rewrite = 0;
	int first_arg = 1;
	jp_buf_ty args;
	jp_str_ty attrs;
	jp_str_ty params_text;
	int rc = 0;

	if (!jp_is_jstr_name(in->name) || in->variadic || in->nparams == 0)
		return 0;
	if (!JP_CONTAINS(in->name, "_len") || JP_ENDS(in->name, "_j"))
		return 0;
	base = jp_remove_seg(in->name, JP_LIT("_len"), arena);
	if (!base.data)
		return -1;
	if (jp_names_has(declared, base))
		return 0;

	remaining = jp_arena_alloc(arena, in->nparams * sizeof(*remaining));
	if (!remaining)
		return -1;
	jp_buf_init(&args);
	jp_buf_init(text);
	for (i = 0; i < in->nparams; i++) {
		const jp_sigparam_ty *p = &in->params[i];
		size_t buf_idx = JP_NPOS;

		if (p->has_size_t && JP_ENDS(p->var, "_len")) {
			jp_str_ty base_var = jp_remove_seg(p->var, JP_LIT("_len"), arena);

			if (!base_var.data)
				goto fail;
			buf_idx = jp_find_param_by_var(in, base_var);
			if (buf_idx == JP_NPOS)
				buf_idx = jp_find_param_suffix(in, base_var);
		} else if (p->has_size_t && JP_EQ(p->var, "sz") && !p->is_ptr) {
			buf_idx = jp_find_sz_buf(in, i);
		}
		if (buf_idx != JP_NPOS) {
			did_rewrite = 1;
			if (jp_append_strlen_arg(&args, in->params[buf_idx].var, &first_arg) != 0)
				goto fail;
			continue;
		}
		remaining[nrem++] = *p;
		if (jp_arg_append(&args, p->var, &first_arg) != 0)
			goto fail;
	}
	if (!did_rewrite)
		goto no_match;

	attrs = jp_clean_attr(in->raw_attrs, 0, arena);
	params_text = jp_join_params(remaining, nrem, arena);
	if (!attrs.data || !params_text.data)
		goto fail;
	if (jp_buf_putstr(text, attrs) != 0
	    || jp_buf_putc(text, '\n') != 0
	    || jp_buf_putstr(text, in->rettype) != 0
	    || jp_buf_putc(text, '\n') != 0
	    || jp_buf_putstr(text, base) != 0
	    || jp_buf_putc(text, '(') != 0
	    || jp_buf_putstr(text, params_text) != 0
	    || jp_buf_append(text, JP_LIT(") { ")) != 0)
		goto fail;
	if (!JP_EQ(in->rettype, "void") && jp_buf_append(text, JP_LIT("return ")) != 0)
		goto fail;
	if (jp_buf_putstr(text, in->name) != 0
	    || jp_buf_putc(text, '(') != 0
	    || jp_buf_append(text, args.data ? args.data : "", args.len) != 0
	    || jp_buf_append(text, JP_LIT("); }")) != 0)
		goto fail;
	jp_buf_free(&args);

	memset(out_sig, 0, sizeof(*out_sig));
	out_sig->name = base;
	out_sig->raw_attrs = in->raw_attrs;
	out_sig->rettype = in->rettype;
	out_sig->params = remaining;
	out_sig->nparams = nrem;
	out_sig->variadic = 0;
	return 1;

no_match:
	jp_buf_free(&args);
	jp_buf_free(text);
	jp_buf_init(text);
	return rc;
fail:
	jp_buf_free(&args);
	jp_buf_free(text);
	jp_buf_init(text);
	return -1;
}

/* ── pass 2: (s, sz, cap) -> jstr_ty method ───────────────────────────── */

static int
jp_pass2_has_size_or_cap(const jp_sig_ty *in)
{
	size_t i;

	for (i = 0; i < in->nparams; i++) {
		if (JP_ENDS(in->params[i].text, "sz") || JP_ENDS(in->params[i].text, "cap"))
			return 1;
	}
	return 0;
}

static int
jp_pass2_append_j_member(jp_buf_ty *args, const jp_sigparam_ty *p, int *first)
{
	jp_buf_ty tmp;
	jp_str_ty prefix = p->is_ptr ? JP_SLIT("&j->") : JP_SLIT("j->");
	jp_str_ty member = JP_EQ(p->var, "sz") ? JP_SLIT("size") : JP_SLIT("capacity");
	int rc = -1;

	jp_buf_init(&tmp);
	if (jp_buf_putstr(&tmp, prefix) != 0)
		goto out;
	if (jp_buf_putstr(&tmp, member) != 0)
		goto out;
	rc = jp_arg_append(args, (jp_str_ty){tmp.data, tmp.len}, first);
out:
	jp_buf_free(&tmp);
	return rc;
}

static int
jp_pass2(const jp_sig_ty *in, jp_names_ty *used, jp_arena_ty *arena, jp_buf_ty *text)
{
	jp_sigparam_ty *remaining;
	size_t nrem = 0;
	size_t i;
	size_t data_idx;
	int returns_end_ptr = 0;
	int first_arg = 1;
	int ret_is_void;
	jp_str_ty new_ret;
	jp_str_ty j_name;
	jp_str_ty new_name;
	jp_buf_ty call;
	jp_str_ty attrs;
	jp_str_ty params_text;

	if (!jp_is_jstr_name(in->name) || JP_ENDS(in->name, "_j") || in->nparams == 0)
		return 0;
	if (JP_CONTAINS(in->name, "unsafe") || in->variadic)
		return 0;
	if (!jp_pass2_has_size_or_cap(in))
		return 0;
	data_idx = jp_find_data_param(in);
	if (data_idx == JP_NPOS)
		return 0;

	j_name = jp_concat_lit(in->name, JP_LIT("_j"), arena);
	if (!j_name.data)
		return -1;
	if (jp_names_has(used, j_name))
		return 0;

	ret_is_void = JP_EQ(in->rettype, "void");
	new_ret = in->rettype;
	if (!ret_is_void) {
		if (jp_has_end_ptr_suffix(in->name)) {
			returns_end_ptr = 1;
			new_ret = JP_SLIT("void");
		} else {
			jp_str_ty pname = jp_concat_lit(in->name, JP_LIT("_p"), arena);

			if (!pname.data)
				return -1;
			if (jp_names_has(used, pname))
				return 0;
		}
	}

	remaining = jp_arena_alloc(arena, in->nparams * sizeof(*remaining));
	if (!remaining)
		return -1;
	jp_buf_init(&call);
	jp_buf_init(text);

	if (!ret_is_void && returns_end_ptr) {
		if (jp_buf_append(&call, JP_LIT("j->size = JSTR_DIFF(")) != 0)
			goto fail;
	} else if (!ret_is_void) {
		if (jp_buf_append(&call, JP_LIT("return ")) != 0)
			goto fail;
	}
	if (jp_buf_putstr(&call, in->name) != 0 || jp_buf_putc(&call, '(') != 0)
		goto fail;

	for (i = 0; i < in->nparams; i++) {
		const jp_sigparam_ty *p = &in->params[i];

		if (i == data_idx) {
			jp_str_ty arg = p->is_ptr_ptr ? JP_SLIT("&j->data") : JP_SLIT("j->data");

			if (jp_arg_append(&call, arg, &first_arg) != 0)
				goto fail;
			remaining[nrem].text = p->is_const ? JP_SLIT("const jstr_ty *JSTR_RESTRICT j")
			                                  : JP_SLIT("jstr_ty *JSTR_RESTRICT j");
			remaining[nrem].var = JP_SLIT("j");
			remaining[nrem].is_ptr = 1;
			remaining[nrem].is_ptr_ptr = 0;
			remaining[nrem].is_const = p->is_const;
			remaining[nrem].has_size_t = 0;
			nrem++;
			continue;
		}
		if (JP_EQ(p->var, "sz") || JP_EQ(p->var, "cap")) {
			if (jp_pass2_append_j_member(&call, p, &first_arg) != 0)
				goto fail;
			continue;
		}
		remaining[nrem++] = *p;
		if (jp_arg_append(&call, p->var, &first_arg) != 0)
			goto fail;
	}
	if (jp_buf_putc(&call, ')') != 0)
		goto fail;
	if (returns_end_ptr && jp_buf_append(&call, JP_LIT(", j->data)")) != 0)
		goto fail;
	if (jp_buf_putc(&call, ';') != 0)
		goto fail;

	attrs = jp_clean_attr(in->raw_attrs, 1, arena);
	if (!attrs.data)
		goto fail;
	if (returns_end_ptr) {
		attrs = jp_replace_bare_func(attrs, arena);
		if (!attrs.data)
			goto fail;
	}
	new_name = jp_remove_seg(j_name, JP_LIT("_p"), arena);
	params_text = jp_join_params(remaining, nrem, arena);
	if (!new_name.data || !params_text.data)
		goto fail;
	if (jp_buf_putstr(text, attrs) != 0
	    || jp_buf_putc(text, '\n') != 0
	    || jp_buf_putstr(text, new_ret) != 0
	    || jp_buf_putc(text, '\n') != 0
	    || jp_buf_putstr(text, new_name) != 0
	    || jp_buf_putc(text, '(') != 0
	    || jp_buf_putstr(text, params_text) != 0
	    || jp_buf_append(text, JP_LIT(") { ")) != 0
	    || jp_buf_append(text, call.data ? call.data : "", call.len) != 0
	    || jp_buf_append(text, JP_LIT(" }")) != 0)
		goto fail;
	jp_buf_free(&call);
	return 1;

fail:
	jp_buf_free(&call);
	jp_buf_free(text);
	jp_buf_init(text);
	return -1;
}

/* ── generation pipeline ──────────────────────────────────────────────── */

typedef struct jp_gen_item {
	jp_function_ty fn;
	jp_sig_ty sig;
	jp_buf_ty pass1;
	jp_sig_ty sig_pass1;
	int has_pass1;
	jp_buf_ty pass2;
	int has_pass2;
	jp_buf_ty pass2w1;
	int has_pass2w1;
} jp_gen_item_ty;

static void
jp_gen_item_free(jp_gen_item_ty *it)
{
	jp_buf_free(&it->pass1);
	jp_buf_free(&it->pass2);
	jp_buf_free(&it->pass2w1);
}

static void
jp_gen_items_free(jp_gen_item_ty *items, size_t nitems)
{
	size_t i;

	for (i = 0; i < nitems; i++)
		jp_gen_item_free(&items[i]);
	free(items);
}

static int
jp_gen_items_push(jp_gen_item_ty **items, size_t *nitems, size_t *cap, jp_gen_item_ty **out)
{
	if (*nitems == *cap) {
		size_t ncap = *cap ? *cap * 2 : 32;
		jp_gen_item_ty *np = realloc(*items, ncap * sizeof(*np));

		if (!np)
			return -1;
		*items = np;
		*cap = ncap;
	}
	*out = &(*items)[(*nitems)++];
	memset(*out, 0, sizeof(**out));
	return 0;
}

static int
jp_collect_functions(const char *src, const jp_tokens_ty *toks, jp_arena_ty *arena,
                     jp_names_ty *declared, jp_names_ty *used, jp_gen_item_ty **items,
                     size_t *nitems)
{
	size_t i = 0;
	size_t cap = 0;

	while (i < toks->len) {
		const jp_token_ty *t = &toks->data[i];
		jp_decl_result_ty res;

		if (t->kind == JP_TK_EOF)
			break;
		if (t->kind == JP_TK_COMMENT || t->kind == JP_TK_PP ||
		    (t->kind == JP_TK_PUNCT && t->end - t->start == 1 && src[t->start] == ';')) {
			i++;
			continue;
		}
		if (jp_tok_punct(src, t, '{')) {
			size_t rb = jp_match_delim(src, toks, i, '{', '}', toks->len);

			i = (rb == JP_NPOS) ? toks->len : rb + 1;
			continue;
		}
		memset(&res, 0, sizeof(res));
		(void)jp_parse_function(src, toks, i, arena, &res);
		if (res.kind == JP_DECL_FUNCTION) {
			jp_gen_item_ty *it;

			if (jp_gen_items_push(items, nitems, &cap, &it) != 0)
				return -1;
			it->fn = res.fn;
			jp_sig_from_fn(src, toks, &it->fn, arena, &it->sig);
			if (jp_names_add(declared, arena, it->sig.name) != 0)
				return -1;
			if (jp_is_jstr_name(it->sig.name) && !it->sig.variadic && it->sig.nparams > 0) {
				if (jp_names_add(used, arena, it->sig.name) != 0)
					return -1;
			}
		} else if (res.kind == JP_DECL_PROTOTYPE) {
			jp_str_ty name =
				jp_trimmed_span(src,
			                        (jp_span_ty){toks->data[res.fn.name_idx].start,
			                                     toks->data[res.fn.name_idx].end},
			                        arena);

			if (!name.data || jp_names_add(declared, arena, name) != 0)
				return -1;
		}
		i = (res.end_tok > i) ? res.end_tok : i + 1;
	}
	return 0;
}

static int
jp_emit_wrapper(jp_buf_ty *out, const jp_buf_ty *text, int *inserted)
{
	if (jp_buf_append(out, JP_LIT("\n\n")) != 0)
		return -1;
	if (jp_buf_append(out, text->data, text->len) != 0)
		return -1;
	*inserted = 1;
	return 0;
}

static int
jp_apply_pass2(const jp_sig_ty *sig, jp_names_ty *used, jp_arena_ty *arena, jp_buf_ty *dst,
               int *has)
{
	jp_buf_ty text;
	int rc;

	jp_buf_init(&text);
	rc = jp_pass2(sig, used, arena, &text);
	if (rc < 0) {
		jp_buf_free(&text);
		return -1;
	}
	if (rc == 0) {
		jp_buf_free(&text);
		return 0;
	}
	*dst = text;
	*has = 1;
	{
		jp_str_ty jname = jp_concat_lit(sig->name, JP_LIT("_j"), arena);

		if (!jname.data || jp_names_add(used, arena, jname) != 0)
			return -1;
	}
	return 0;
}

static int
jp_run_passes(jp_gen_item_ty *items, size_t nitems, jp_names_ty *declared, jp_names_ty *used,
              jp_arena_ty *arena)
{
	size_t i;
	int rc;

	for (i = 0; i < nitems; i++) {
		rc = jp_pass1(&items[i].sig, declared, arena, &items[i].sig_pass1, &items[i].pass1);
		if (rc < 0)
			return -1;
		if (rc > 0) {
			items[i].has_pass1 = 1;
			if (jp_names_add(used, arena, items[i].sig_pass1.name) != 0)
				return -1;
		}
	}
	for (i = 0; i < nitems; i++) {
		if (jp_apply_pass2(&items[i].sig, used, arena, &items[i].pass2, &items[i].has_pass2) != 0)
			return -1;
		if (items[i].has_pass1) {
			if (jp_apply_pass2(&items[i].sig_pass1, used, arena, &items[i].pass2w1,
			                   &items[i].has_pass2w1) != 0)
				return -1;
		}
	}
	return 0;
}

static int
jp_assemble(const char *src, size_t len, jp_gen_item_ty *items, size_t nitems, jp_buf_ty *out)
{
	size_t i;
	size_t pos = 0;

	jp_buf_init(out);
	for (i = 0; i < nitems; i++) {
		size_t end = items[i].fn.end_byte;
		int inserted = 0;

		if (end < pos || end > len)
			continue;
		if (jp_buf_append(out, src + pos, end - pos) != 0)
			return -1;
		if (items[i].has_pass2 && jp_emit_wrapper(out, &items[i].pass2, &inserted) != 0)
			return -1;
		if (items[i].has_pass1 && jp_emit_wrapper(out, &items[i].pass1, &inserted) != 0)
			return -1;
		if (items[i].has_pass2w1 && jp_emit_wrapper(out, &items[i].pass2w1, &inserted) != 0)
			return -1;
		if (inserted && end < len && src[end] != '\n' && jp_buf_putc(out, '\n') != 0)
			return -1;
		pos = end;
	}
	if (jp_buf_append(out, src + pos, len - pos) != 0)
		return -1;
	if (out->len == 0 || out->data[out->len - 1] != '\n') {
		if (jp_buf_putc(out, '\n') != 0)
			return -1;
	}
	return 0;
}

int
jp_generate(const char *src, size_t len, jp_buf_ty *out)
{
	jp_tokens_ty toks;
	jp_arena_ty arena;
	jp_names_ty declared;
	jp_names_ty used;
	jp_gen_item_ty *items = NULL;
	size_t nitems = 0;
	int rc;

	rc = jp_lex(src, len, &toks);
	if (rc != 0)
		return rc;
	jp_arena_init(&arena);
	jp_names_init(&declared);
	jp_names_init(&used);

	if (jp_collect_functions(src, &toks, &arena, &declared, &used, &items, &nitems) != 0)
		goto fail;
	if (jp_run_passes(items, nitems, &declared, &used, &arena) != 0)
		goto fail;
	if (jp_assemble(src, len, items, nitems, out) != 0)
		goto fail;

	jp_gen_items_free(items, nitems);
	jp_names_free(&declared);
	jp_names_free(&used);
	jp_arena_free(&arena);
	jp_tokens_free(&toks);
	return 0;

fail:
	jp_gen_items_free(items, nitems);
	jp_names_free(&declared);
	jp_names_free(&used);
	jp_arena_free(&arena);
	jp_tokens_free(&toks);
	jp_buf_free(out);
	return -1;
}

/* ── namespace macro renaming ─────────────────────────────────────────── */

static int
jp_ns_should_ignore(jp_str_ty s, const jp_names_ty *ignore)
{
	size_t i;

	for (i = 0; i < ignore->len; i++) {
		if (jp_starts_with(s, ignore->data[i].data, ignore->data[i].len))
			return 1;
	}
	return 0;
}

static int
jp_ns_ident_start(char c)
{
	return (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') || c == '_';
}

static int
jp_ns_ident_char(char c)
{
	return jp_ns_ident_start(c) || (c >= '0' && c <= '9');
}

static void
jp_ns_rewrite_pp(const char *src, size_t start, size_t end, jp_str_ty prefix,
                 const jp_names_ty *names, jp_buf_ty *out)
{
	size_t i = start;

	while (i < end) {
		char c = src[i];

		if (c == '/' && i + 1 < end && src[i + 1] == '/') {
			size_t b = i;

			while (b < end && src[b] != '\n')
				b++;
			jp_buf_append(out, src + i, b - i);
			i = b;
			continue;
		}
		if (c == '/' && i + 1 < end && src[i + 1] == '*') {
			size_t b = i + 2;

			while (b + 1 < end && !(src[b] == '*' && src[b + 1] == '/'))
				b++;
			if (b + 1 < end)
				b += 2;
			jp_buf_append(out, src + i, b - i);
			i = b;
			continue;
		}
		if (c == '"' || c == '\'') {
			char quote = c;
			size_t b = i + 1;

			while (b < end) {
				if (src[b] == '\\' && b + 2 < end && src[b + 1] == '\r' &&
				    src[b + 2] == '\n') {
					b += 3;
					continue;
				}
				if (src[b] == '\\' && b + 1 < end && src[b + 1] == '\n') {
					b += 2;
					continue;
				}
				if (src[b] == '\\' && b + 1 < end) {
					b += 2;
					continue;
				}
				if (src[b] == quote) {
					b++;
					break;
				}
				if (src[b] == '\n')
					break;
				b++;
			}
			jp_buf_append(out, src + i, b - i);
			i = b;
			continue;
		}
		if (jp_ns_ident_start(c)) {
			size_t b = i + 1;
			jp_str_ty word;

			while (b < end && jp_ns_ident_char(src[b]))
				b++;
			word.data = src + i;
			word.len = b - i;
			if (jp_names_has(names, word))
				jp_buf_putstr(out, prefix);
			jp_buf_append(out, src + i, b - i);
			i = b;
			continue;
		}
		jp_buf_putc(out, c);
		i++;
	}
}

static void
jp_ns_scan(const char *src, size_t len, const jp_tokens_ty *toks, jp_str_ty prefix,
           const jp_names_ty *names, jp_buf_ty *out)
{
	size_t pos = 0;
	size_t i;

	for (i = 0; i < toks->len; i++) {
		const jp_token_ty *t = &toks->data[i];

		if (t->start > pos)
			jp_buf_append(out, src + pos, t->start - pos);
		if (t->kind == JP_TK_PP) {
			jp_ns_rewrite_pp(src, t->start, t->end, prefix, names, out);
		} else {
			if (t->kind == JP_TK_IDENT &&
			    jp_names_has(names, (jp_str_ty){src + t->start, t->end - t->start}))
				jp_buf_putstr(out, prefix);
			jp_buf_append(out, src + t->start, t->end - t->start);
		}
		pos = t->end;
	}
	if (pos < len)
		jp_buf_append(out, src + pos, len - pos);
}

int
jp_namespace(const char *src, size_t len, jp_str_ty prefix, jp_buf_ty *out)
{
	jp_tokens_ty toks;
	jp_arena_ty arena;
	jp_names_ty names;
	jp_names_ty ignore;
	size_t i;
	int rc;

	rc = jp_lex(src, len, &toks);
	if (rc != 0)
		return rc;
	jp_arena_init(&arena);
	jp_names_init(&names);
	jp_names_init(&ignore);
	jp_names_add(&ignore, &arena, JP_SLIT("JSTR"));
	jp_names_add(&ignore, &arena, JP_SLIT("jstr"));

	for (i = 0; i < toks.len; i++) {
		jp_span_ty name;

		if (toks.data[i].kind != JP_TK_PP)
			continue;
		if (!jp_pp_undef_name(src, &toks.data[i], &name))
			continue;
		{
			jp_str_ty macro;
			size_t k;
			int valid = 1;

			macro.data = src + name.start;
			macro.len = name.end - name.start;
			for (k = 0; k < macro.len; k++) {
				char c = macro.data[k];
				if (!((c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') || c == '_')) {
					valid = 0;
					break;
				}
			}
			if (!valid || macro.len == 0)
				continue;
			if (!jp_ns_should_ignore(macro, &ignore))
				jp_names_add(&names, &arena, macro);
		}
	}

	jp_buf_init(out);
	jp_ns_scan(src, len, &toks, prefix, &names, out);
	jp_names_free(&names);
	jp_names_free(&ignore);
	jp_arena_free(&arena);
	jp_tokens_free(&toks);
	return 0;
}
