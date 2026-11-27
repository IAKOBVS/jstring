#ifndef JSTRGEN_H
#define JSTRGEN_H

#include <stddef.h>

/*
 * jstrgen — source-preserving C lexer + recursive-descent declaration parser
 * used to generate jstr wrappers. No regular expressions are used anywhere.
 *
 * All internal types use the repository's `_ty` typedef convention.
 */

typedef struct jp_span {
	size_t start;
	size_t end;
} jp_span_ty;

/* Borrowed or arena-owned byte string with an explicit length. */
typedef struct jp_str {
	const char *data;
	size_t len;
} jp_str_ty;

#define JP_LIT(s) (s), (sizeof(s) - 1)
#define JP_STR_LIT(s)                                                                              \
	{                                                                                              \
		(s), sizeof(s) - 1                                                                         \
	}
#define JP_NPOS ((size_t)-1)

typedef size_t jp_tokidx_ty;
typedef size_t jp_off_ty;

/* ── growable byte buffer ─────────────────────────────────────────────── */

typedef struct jp_buf {
	char *data;
	size_t len;
	size_t cap;
} jp_buf_ty;

void jp_buf_init(jp_buf_ty *b);
void jp_buf_free(jp_buf_ty *b);
int jp_buf_reserve(jp_buf_ty *b, size_t extra);
int jp_buf_append(jp_buf_ty *b, const char *s, size_t n);
int jp_buf_putc(jp_buf_ty *b, char c);
int jp_buf_putstr(jp_buf_ty *b, jp_str_ty s);

/* ── arena ────────────────────────────────────────────────────────────── */

typedef struct jp_arena_block jp_arena_block_ty;
typedef struct jp_arena {
	jp_arena_block_ty *head;
} jp_arena_ty;

void jp_arena_init(jp_arena_ty *a);
void jp_arena_free(jp_arena_ty *a);
void *jp_arena_alloc(jp_arena_ty *a, size_t n);
char *jp_arena_strndup(jp_arena_ty *a, const char *s, size_t n);

/* ── tokens ───────────────────────────────────────────────────────────── */

typedef enum jp_tok_kind {
	JP_TK_EOF,
	JP_TK_IDENT,
	JP_TK_NUMBER,
	JP_TK_STRING,
	JP_TK_CHAR,
	JP_TK_PUNCT,
	JP_TK_COMMENT,
	JP_TK_PP
} jp_tok_kind_ty;

typedef struct jp_token {
	jp_tok_kind_ty kind;
	jp_off_ty start;
	jp_off_ty end;
	unsigned int line;
} jp_token_ty;

typedef struct jp_tokens {
	jp_token_ty *data;
	size_t len;
	size_t cap;
} jp_tokens_ty;

void jp_tokens_init(jp_tokens_ty *t);
void jp_tokens_free(jp_tokens_ty *t);
int jp_lex(const char *src, size_t len, jp_tokens_ty *out);

int jp_tok_punct(const char *src, const jp_token_ty *t, char c);
jp_off_ty jp_tok_byte_end(const jp_tokens_ty *t, size_t tok_idx);
size_t jp_match_delim(const char *src, const jp_tokens_ty *toks, size_t open_idx, char open,
                      char close, size_t limit);

int jp_word_eq_n(const char *s, size_t n, const char *word, size_t word_len);
int jp_byte_prefix(const char *s, size_t n, const char *prefix, size_t prefix_len);
#define JP_WORD_EQ(s, n, lit) jp_word_eq_n((s), (n), JP_LIT(lit))
#define JP_PREFIX(s, n, lit) jp_byte_prefix((s), (n), JP_LIT(lit))

/* ── parsed declarations ──────────────────────────────────────────────── */

typedef struct jp_param {
	jp_span_ty span; /* full parameter declaration text */
	jp_span_ty name; /* identifier, end == start when absent */
	int is_ptr;
	int is_ptr_ptr;
	int is_const;
	int has_size_t;
} jp_param_ty;

typedef struct jp_function {
	jp_span_ty full; /* whole top-level item */
	jp_tokidx_ty attrs_begin;
	jp_tokidx_ty attrs_end;
	jp_tokidx_ty ret_begin;
	jp_tokidx_ty ret_end;
	jp_tokidx_ty name_idx;
	jp_tokidx_ty lparen_idx;
	jp_tokidx_ty rparen_idx;
	jp_tokidx_ty lbrace_idx;
	jp_tokidx_ty rbrace_idx;
	jp_off_ty end_byte; /* insertion offset after any trailing conditionals */
	jp_param_ty *params;
	size_t nparams;
	int variadic;
} jp_function_ty;

enum {
	JP_DECL_NONE = 0,
	JP_DECL_FUNCTION = 1,
	JP_DECL_PROTOTYPE = 2
};

typedef struct jp_decl_result {
	int kind;
	jp_function_ty fn;
	jp_tokidx_ty end_tok;
} jp_decl_result_ty;

int jp_parse_function(const char *src, const jp_tokens_ty *toks, size_t start, jp_arena_ty *arena,
                      jp_decl_result_ty *out);

/* ── preprocessor helpers ─────────────────────────────────────────────── */

int jp_pp_is_n(const char *src, const jp_token_ty *tok, const char *word, size_t word_len);
#define jp_pp_is(src, tok, lit) jp_pp_is_n((src), (tok), JP_LIT(lit))
int jp_pp_undef_name(const char *src, const jp_token_ty *tok, jp_span_ty *name);

/* ── generators ───────────────────────────────────────────────────────── */

int jp_generate(const char *src, size_t len, jp_buf_ty *out);
int jp_namespace(const char *src, size_t len, jp_str_ty prefix, jp_buf_ty *out);
int jp_read_file(const char *path, jp_buf_ty *out);

#endif /* JSTRGEN_H */
