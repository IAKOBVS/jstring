# API Documentation Plan



Generated staging file. Each entry will be analyzed and filled before editing `include/`.




## include/builder.h


### Macros


#### `JSTR_BUILDER_H` (line 6)

- Kind: macro

- Definition:
```c
#	define JSTR_BUILDER_H 1
```

- Existing comment:
```c
/* \brief Macro JSTR_BUILDER_H. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_BUILDER_H. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_IMPLEMENTATION` (line 28)

- Kind: macro

- Definition:
```c
#define JSTR_IMPLEMENTATION 1
```

- Planned Doxygen:
```c
/** \brief JSTR_IMPLEMENTATION. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `R` (line 31)

- Kind: macro

- Definition:
```c
#	define R JSTR_RESTRICT
```

- Planned Doxygen:
```c
/** \brief R. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_GROWTH` (line 34)

- Kind: macro

- Definition:
```c
#	define JSTR_GROWTH 2
```

- Existing comment:
```c
/* \brief Macro JSTR_GROWTH. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_GROWTH. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_INIT` (line 37)

- Kind: macro

- Definition:
```c
#	define JSTR_INIT {0}
```

- Existing comment:
```c
/* \brief Macro JSTR_INIT. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_INIT. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_foreach` (line 40)

- Kind: macro

- Definition:
```c
#	define jstr_foreach(j, p) \
		for (char *p = ((j)->data), *_jstr_internal_foreach_end_##p = ((j)->data) + ((j)->size); p < _jstr_internal_foreach_end_##p; ++p)
```

- Existing comment:
```c
/* \brief Macro jstr_foreach. */
```

- Planned Doxygen:
```c
/** \brief Macro jstr_foreach. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_foreachi` (line 43)

- Kind: macro

- Definition:
```c
#	define jstr_foreachi(j, i) \
		for (size_t i = 0, const _jstr_internal_foreachi_end_##i = ((j)->size); i < _jstr_internal_foreachi_end_##i; ++i)
```

- Existing comment:
```c
/* \brief Macro jstr_foreachi. */
```

- Planned Doxygen:
```c
/** \brief Macro jstr_foreachi. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_index` (line 46)

- Kind: macro

- Definition:
```c
#	define jstr_index(j, curr) JSTR_DIFF(curr, (j)->data)
```

- Existing comment:
```c
/* \brief Macro jstr_index. */
```

- Planned Doxygen:
```c
/** \brief Macro jstr_index. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_internal_at` (line 48)

- Kind: macro

- Definition:
```c
#	define jstr_internal_at(j, i)      ((j)->data + (i))
```

- Existing comment:
```c
/* \brief Macro jstr_internal_at. */
```

- Planned Doxygen:
```c
/** \brief Macro jstr_internal_at. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_start` (line 50)

- Kind: macro

- Definition:
```c
#	define jstr_start(j)       ((j)->data)
```

- Existing comment:
```c
/* \brief Macro jstr_start. */
```

- Planned Doxygen:
```c
/** \brief Macro jstr_start. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_end` (line 52)

- Kind: macro

- Definition:
```c
#	define jstr_end(j)         ((j)->data + (j)->size)
```

- Existing comment:
```c
/* \brief Macro jstr_end. */
```

- Planned Doxygen:
```c
/** \brief Macro jstr_end. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_at` (line 54)

- Kind: macro

- Definition:
```c
#		define jstr_at(j, i) \
			((i <= (j)->size) ? ((j)->data + (i)) : assert(i <= (j)->size), ((j)->data))
```

- Planned Doxygen:
```c
/** \brief jstr_at. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_at` (line 57)

- Kind: macro

- Definition:
```c
#		define jstr_at(j, i) ((j)->data + (i))
```

- Planned Doxygen:
```c
/** \brief jstr_at. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_SNPRINTF_STRLEN` (line 671)

- Kind: macro

- Definition:
```c
#		define JSTR_HAVE_SNPRINTF_STRLEN 1
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_SNPRINTF_STRLEN. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_SNPRINTF_STRLEN` (line 673)

- Kind: macro

- Definition:
```c
#		define JSTR_HAVE_SNPRINTF_STRLEN 0
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_SNPRINTF_STRLEN. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_INTERNAL_COUNTDIGITS` (line 693)

- Kind: macro

- Definition:
```c
#		define JSTR_INTERNAL_COUNTDIGITS(lflag, base)               \
			if (lflag == L_INT)                          \
				arg_len += INT / base;               \
			else {                                       \
				if (lflag == L_LONG)                 \
					arg_len += LONG / base;      \
				else if (lflag == L_LONG_LONG)       \
					arg_len += LONG_LONG / base; \
				else                                 \
					goto einval;                 \
				lflag = L_INT;                       \
			}
```

- Planned Doxygen:
```c
/** \brief JSTR_INTERNAL_COUNTDIGITS. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_INTERNAL_GETMAXDIGITS` (line 705)

- Kind: macro

- Definition:
```c
#		define JSTR_INTERNAL_GETMAXDIGITS(length)                                         \
			do {                                                               \
				if (base == B_DEC)                                         \
					arg_len                                            \
					+= (is_thousep) ? DEC_##length : 2 * DEC_##length; \
				else if (base == B_HEX)                                    \
					arg_len                                            \
					+= (is_thousep) ? HEX_##length : 2 * DEC_##length; \
				else                                                       \
					arg_len                                            \
					+= (is_thousep) ? OCT_##length : 2 * DEC_##length; \
			} while (0)
```

- Planned Doxygen:
```c
/** \brief JSTR_INTERNAL_GETMAXDIGITS. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


### Types


#### `unknown` (line 717)

- Kind: type

- Definition:
```c
	typedef enum {
		B_DEC = 10,
		B_OCT = 8,
		B_HEX = 16,
	} base_ty; /* base */
```

- Planned Doxygen:
```c
/** \brief unknown. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


### Functions


#### `jstr_empty` (line 62)

- Kind: function

- Definition:
```c
/** Set first char to NUL and size to zero. */
JSTR_FUNC_VOID
static JSTR_ATTR_INLINE
void
jstr_empty(char *R s, size_t *R sz) JSTR_NOEXCEPT
{
	if (jstr_likely(s != NULL))
		*s = '\0';
	*sz = 0;
}
```

- Planned Doxygen:
```c
/** \brief jstr_empty. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_debug` (line 73)

- Kind: function

- Definition:
```c
/* \brief jstr_ret_ty. */
JSTR_FUNC_VOID
jstr_ret_ty
/* \brief jstr_debug. */
jstr_debug(const jstr_ty *j) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	int ret;
	ret = fprintf(stderr, "size       :%zu.\n"
	                      "capacity     :%zu.\n",
	              j->size,
	              j->capacity);
	if (jstr_unlikely(ret < 0)) {
		JSTR_RETURN_ERR(JSTR_RET_ERR);
	}
	const char *data;
	size_t size;
	if (jstr_likely(j->data != NULL)) {
		data = j->data;
		/* The struct's size field is authoritative; strlen here would
		 * rescan the whole buffer (and lie about embedded NULs). */
		size = j->size;
	} else {
		data = "(null)";
		size = 0;
	}
	ret = fprintf(stderr, "strlen.  :%zu.\n", size);
	if (jstr_unlikely(ret < 0)) {
		JSTR_RETURN_ERR(JSTR_RET_ERR);
	}
	ret = fprintf(stderr, "data puts:%s.\n", data);
	if (jstr_unlikely(ret < 0)) {
		JSTR_RETURN_ERR(JSTR_RET_ERR);
	}
	ret = fputs("data     :", stderr);
	if (jstr_unlikely(ret < 0)) {
		JSTR_RETURN_ERR(JSTR_RET_ERR);
	}
/* \brief jstr_io_fwrite. */
	jstr_io_fwrite(j->data, 1, j->size, stderr);
	if (jstr_unlikely(ferror(stderr)))
		JSTR_RETURN_ERR(JSTR_RET_ERR);
	ret = fputs(".\n", stderr);
	if (jstr_unlikely(ret < 0)) {
		JSTR_RETURN_ERR(JSTR_RET_ERR);
	}
	return JSTR_RET_SUCC;
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_debug. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_free` (line 125)

- Kind: function

- Definition:
```c
/** free(p) and set p to NULL. */
JSTR_FUNC_VOID
void
jstr_free(char *R *R s, size_t *R sz, size_t *R cap) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	free(*s);
	*s = NULL;
	*cap = 0;
	*sz = 0;
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_free. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_free_j` (line 140)

- Kind: function

- Definition:
```c
/** free(p) and set p to NULL. */
JSTR_FUNC_VOID
void
jstr_free_j(jstr_ty *j) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
/* \brief jstr_free. */
	jstr_free(&j->data, &j->size, &j->capacity);
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_free_j. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_reservealways` (line 153)

- Kind: function

- Definition:
```c
/** Return JSTR_RET_ERR on malloc error.
 * NEW_CAP must include NUL. */
JSTR_FUNC
jstr_ret_ty
/* \brief jstr_reservealways. */
jstr_reservealways(char *R *R s, size_t *R sz, size_t *R cap, size_t new_cap) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	size_t old_cap = JSTR_MAX(*cap, JSTR_MIN_CAP);
	while (old_cap < new_cap)
		old_cap *= JSTR_GROWTH;
	char *tmp = (char *)realloc(*s, old_cap);
	if (jstr_nullchk(tmp))
		JSTR_RETURN_ERR(JSTR_RET_ERR);
	*cap = old_cap;
	*s = tmp;
	return JSTR_RET_SUCC;
	(void)sz;
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_reservealways. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_reserve` (line 176)

- Kind: function

- Definition:
```c
/** Do nothing if new_cap < cap.
 * Return JSTR_RET_ERR on malloc error.
 * NEW_CAP must include NUL. */
JSTR_FUNC
jstr_ret_ty
/* \brief jstr_reserve. */
jstr_reserve(char *R *R s, size_t *R sz, size_t *R cap, size_t new_cap) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	if (new_cap <= *cap)
		return JSTR_RET_SUCC;
	return jstr_reservealways(s, sz, cap, new_cap);
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_reserve. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_reserveexactalways` (line 193)

- Kind: function

- Definition:
```c
/** Return JSTR_RET_ERR on malloc error.
 * NEW_CAP must include NUL. */
JSTR_FUNC
jstr_ret_ty
/* \brief jstr_reserveexactalways. */
jstr_reserveexactalways(char *R *R s, size_t *R sz, size_t *R cap, size_t new_cap) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	if (jstr_likely(new_cap != 0)) {
		*cap = new_cap;
		char *tmp = (char *)realloc(*s, *cap);
		if (jstr_nullchk(tmp))
			JSTR_RETURN_ERR(JSTR_RET_ERR);
		*s = tmp;
	}
	return JSTR_RET_SUCC;
	(void)sz;
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_reserveexactalways. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_reserveexact` (line 215)

- Kind: function

- Definition:
```c
/** Do nothing if new_cap < cap.
 * Return JSTR_RET_ERR on malloc error.
 * NEW_CAP must include NUL. */
JSTR_FUNC
jstr_ret_ty
/* \brief jstr_reserveexact. */
jstr_reserveexact(char *R *R s, size_t *R sz, size_t *R cap, size_t new_cap) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	if (new_cap < *cap)
		return JSTR_RET_SUCC;
	return jstr_reserveexactalways(s, sz, cap, new_cap);
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_reserveexact. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_shrink_to_fit` (line 232)

- Kind: function

- Definition:
```c
/* \brief jstr_ret_ty. */
JSTR_FUNC
jstr_ret_ty
/* \brief jstr_shrink_to_fit. */
jstr_shrink_to_fit(char *R *R s, size_t *R sz, size_t *R cap) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	return jstr_reserveexactalways(s, sz, cap, *sz + 1);
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_shrink_to_fit. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_io_print` (line 245)

- Kind: function

- Definition:
```c
/* \brief jstr_ret_ty. */
JSTR_FUNC
static JSTR_ATTR_INLINE
jstr_ret_ty
/* \brief jstr_io_print. */
jstr_io_print(const jstr_ty *j) JSTR_NOEXCEPT
{
	return jstr_io_fwrite(j->data, 1, j->size, stdout) == j->size ? JSTR_RET_SUCC : JSTR_RET_ERR;
}
```

- Planned Doxygen:
```c
/** \brief jstr_io_print. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_io_println` (line 255)

- Kind: function

- Definition:
```c
/* \brief jstr_ret_ty. */
JSTR_FUNC
jstr_ret_ty
/* \brief jstr_io_println. */
jstr_io_println(const jstr_ty *j) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	if (jstr_unlikely(jstr_io_fwrite(j->data, 1, j->size, stdout) != j->size))
		JSTR_RETURN_ERR(JSTR_RET_ERR);
	if (jstr_unlikely(jstr_io_putchar('\n') == EOF))
		JSTR_RETURN_ERR(JSTR_RET_ERR);
	return JSTR_RET_SUCC;
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_io_println. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_internal_cat` (line 272)

- Kind: function

- Definition:
```c
/* \brief jstr_ret_ty. */
JSTR_FUNC
jstr_ret_ty
/* \brief jstr_internal_cat. */
jstr_internal_cat(char *R *R s, size_t *R sz, size_t *R cap, va_list ap, size_t arg_len) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	char *p;
	if (jstr_chk(jstr_reserve(s, sz, cap, *sz + arg_len + 1)))
		JSTR_RETURN_ERR(JSTR_RET_ERR);
	p = *s + *sz;
	*sz += arg_len;
	const char *arg;
	for (; (arg = va_arg(ap, const char *)); p = jstr_stpcpy(p, arg)) {}
	return JSTR_RET_SUCC;
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_internal_cat. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_cat` (line 292)

- Kind: function

- Definition:
```c
/** ARGS must point to an array of jstr_cat_arg_ty.
 * LAST must have .ptr == NULL. */
JSTR_FUNC_MAY_NULL
JSTR_ATTR_ACCESS((__read_only__, 4, 5))
JSTR_NONNULL((1))
JSTR_NONNULL((2))
JSTR_NONNULL((3))
static JSTR_ATTR_INLINE
jstr_ret_ty
/* \brief jstr_cat. */
jstr_cat(char *R *R s, size_t *R sz, size_t *R cap, const jstr_cat_arg_ty *args, size_t nargs) JSTR_NOEXCEPT
{
	size_t total = 0;
	for (size_t i = 0; i < nargs; i++)
		total += args[i].size;
	if (jstr_unlikely(total == 0))
		return JSTR_RET_SUCC;
	if (jstr_chk(jstr_reserve(s, sz, cap, *sz + total + 1)))
		JSTR_RETURN_ERR(JSTR_RET_ERR);
	char *p = *s + *sz;
	*sz += total;
	for (size_t i = 0; i < nargs; i++) {
		memcpy(p, args[i].ptr, args[i].size);
		p += args[i].size;
	}
	*p = '\0';
	return JSTR_RET_SUCC;
}
```

- Planned Doxygen:
```c
/** \brief jstr_cat. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_cat_j` (line 321)

- Kind: function

- Definition:
```c
/** ARGS must point to an array of jstr_cat_arg_ty.
 * LAST must have .ptr == NULL. */
JSTR_FUNC_MAY_NULL
JSTR_NONNULL((1))
static JSTR_ATTR_INLINE
jstr_ret_ty
/* \brief jstr_cat_j. */
jstr_cat_j(jstr_ty *j, const jstr_cat_arg_ty *args, size_t nargs) JSTR_NOEXCEPT
{
	return jstr_cat(&j->data, &j->size, &j->capacity, args, nargs);
}
```

- Planned Doxygen:
```c
/** \brief jstr_cat_j. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_append_len_unsafe_p` (line 333)

- Kind: function

- Definition:
```c
/* Return ptr to '\0' in S. */
JSTR_ATTR_ACCESS((__read_only__, 3, 4))
JSTR_FUNC
char *
jstr_append_len_unsafe_p(char *R s, size_t sz, const char *R src, size_t src_len) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	return jstr_stpcpy_len(s + sz, src, src_len);
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_append_len_unsafe_p. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_append_unsafe` (line 346)

- Kind: function

- Definition:
```c
/* \brief jstr_append_unsafe. */
JSTR_FUNC_VOID
static JSTR_ATTR_INLINE
void
jstr_append_unsafe(char *R s, size_t sz, const char *R src) JSTR_NOEXCEPT
{
	strcpy(s + sz, src);
}
```

- Planned Doxygen:
```c
/** \brief jstr_append_unsafe. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_append_unsafe_p` (line 355)

- Kind: function

- Definition:
```c
/* Return ptr to '\0' in S. */
JSTR_FUNC
char *
jstr_append_unsafe_p(char *R s, size_t sz, const char *R src) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	return jstr_stpcpy(s + sz, src);
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_append_unsafe_p. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_append_len` (line 367)

- Kind: function

- Definition:
```c
/** Append SRC to DST.
 * Return value:
 * JSTR_RET_ERR on malloc error.
 * Otherwise, JSTR_RET_SUCC. */
JSTR_FUNC
jstr_ret_ty
/* \brief jstr_append_len. */
jstr_append_len(char *R *R s, size_t *R sz, size_t *R cap, const char *R src, size_t src_len) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	if (jstr_chk(jstr_reserve(s, sz, cap, *sz + src_len + 1)))
		JSTR_RETURN_ERR(JSTR_RET_ERR);
	*sz = JSTR_DIFF(jstr_append_len_unsafe_p(*s, *sz, src, src_len), *s);
	return JSTR_RET_SUCC;
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_append_len. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_strset` (line 386)

- Kind: function

- Definition:
```c
/* \brief jstr_strset. */
JSTR_FUNC_VOID
static JSTR_ATTR_INLINE
void
jstr_strset(char *s, int c) JSTR_NOEXCEPT
{
	memset(s, c, strlen(s));
}
```

- Planned Doxygen:
```c
/** \brief jstr_strset. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_assignnchr_unsafe_p` (line 395)

- Kind: function

- Definition:
```c
/* \brief jstr_assignnchr_unsafe_p. */
JSTR_FUNC
char *
jstr_assignnchr_unsafe_p(char *s, int c, size_t n) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	memset(s, c, n);
	*(s + n) = '\0';
	return s + n;
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_assignnchr_unsafe_p. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_assignnchr` (line 409)

- Kind: function

- Definition:
```c
/* \brief jstr_ret_ty. */
JSTR_FUNC
jstr_ret_ty
/* \brief jstr_assignnchr. */
jstr_assignnchr(char *R *R s, size_t *R sz, size_t *R cap, int c, size_t n) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	if (jstr_unlikely(n > *sz)) {
		if (jstr_chk(jstr_reservealways(s, sz, cap, n + 1)))
			JSTR_RETURN_ERR(JSTR_RET_ERR);
	}
	memset(*s, c, n);
	*(*s + n) = '\0';
	*sz = n;
	return JSTR_RET_SUCC;
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_assignnchr. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_pushbackn_len_unsafe_p` (line 429)

- Kind: function

- Definition:
```c
/** Append N Cs to end of S. */
JSTR_FUNC
static JSTR_ATTR_INLINE
char *
jstr_pushbackn_len_unsafe_p(char *s, size_t sz, int c, size_t n) JSTR_NOEXCEPT
{
	return (char *)memset(s + sz, c, n) + n;
}
```

- Planned Doxygen:
```c
/** \brief jstr_pushbackn_len_unsafe_p. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_pushbackn` (line 438)

- Kind: function

- Definition:
```c
/** Append N Cs to end of S. */
JSTR_FUNC
jstr_ret_ty
/* \brief jstr_pushbackn. */
jstr_pushbackn(char *R *R s, size_t *R sz, size_t *R cap, int c, size_t n) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	if (jstr_chk(jstr_reserve(s, sz, cap, *sz + n + 1)))
		JSTR_RETURN_ERR(JSTR_RET_ERR);
	*sz = JSTR_DIFF(jstr_pushbackn_len_unsafe_p(*s, *sz, c, n), *s);
	return JSTR_RET_SUCC;
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_pushbackn. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_pushfrontn_len_unsafe_p` (line 454)

- Kind: function

- Definition:
```c
/** Prepend N Cs to S. */
JSTR_FUNC
char *
jstr_pushfrontn_len_unsafe_p(char *s, size_t sz, int c, size_t n) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
/* \brief jstr_strmove_len. */
	jstr_strmove_len(s + n, s, sz);
	return (char *)jstr_mempset(s, c, n) + sz;
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_pushfrontn_len_unsafe_p. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_pushfrontn` (line 468)

- Kind: function

- Definition:
```c
/** Prepend N Cs to S. */
JSTR_FUNC
jstr_ret_ty
/* \brief jstr_pushfrontn. */
jstr_pushfrontn(char *R *R s, size_t *R sz, size_t *R cap, int c, size_t n) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	if (jstr_chk(jstr_reserve(s, sz, cap, *sz + n + 1)))
		JSTR_RETURN_ERR(JSTR_RET_ERR);
	*sz = JSTR_DIFF(jstr_pushfrontn_len_unsafe_p(*s, *sz, c, n), *s);
	return JSTR_RET_SUCC;
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_pushfrontn. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_prepend_len_unsafe_p` (line 484)

- Kind: function

- Definition:
```c
/** Only prepend NUL if S is empty.
 * Return value:
 * JSTR_RET_ERR on malloc error.
 * Otherwise, JSTR_RET_SUCC. */
JSTR_ATTR_ACCESS((__read_only__, 3, 4))
JSTR_FUNC
char *
jstr_prepend_len_unsafe_p(char *R s, size_t sz, const char *R src, size_t src_len) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	if (jstr_likely(sz != 0))
/* \brief jstr_strmove_len. */
		jstr_strmove_len(s + src_len, s, sz);
	else
		*(s + src_len) = '\0';
	memcpy(s, src, src_len);
	return s + sz + src_len;
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_prepend_len_unsafe_p. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_prepend_len` (line 506)

- Kind: function

- Definition:
```c
/** Only prepend NUL if S is empty.
 * Return value:
 * JSTR_RET_ERR on malloc error.
 * Otherwise, JSTR_RET_SUCC. */
JSTR_FUNC
jstr_ret_ty
/* \brief jstr_prepend_len. */
jstr_prepend_len(char *R *R s, size_t *R sz, size_t *R cap, const char *R src, size_t src_len) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	if (jstr_chk(jstr_reserve(s, sz, cap, *sz + src_len + 1)))
		JSTR_RETURN_ERR(JSTR_RET_ERR);
	*sz = JSTR_DIFF(jstr_prepend_len_unsafe_p(*s, *sz, src, src_len), *s);
	return JSTR_RET_SUCC;
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_prepend_len. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_assign_len_unsafe_p` (line 525)

- Kind: function

- Definition:
```c
/* Assign SRC to DST.
 * S is NUL terminated.
 * Return ptr to '\0' in S. */
JSTR_FUNC
char *
jstr_assign_len_unsafe_p(char *R s, const char *R src, size_t src_len) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	return jstr_stpcpy_len(s, src, src_len);
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_assign_len_unsafe_p. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_assign_len` (line 539)

- Kind: function

- Definition:
```c
/** Assign SRC to DST.
 * S is NUL terminated.
 * Return value:
 * JSTR_RET_ERR on malloc error
 * Otherwise, JSTR_RET_SUCC. */
JSTR_FUNC
jstr_ret_ty
/* \brief jstr_assign_len. */
jstr_assign_len(char *R *R s, size_t *R sz, size_t *R cap, const char *R src, size_t src_len) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	if (jstr_chk(jstr_reserve(s, sz, cap, *sz + src_len + 1)))
		JSTR_RETURN_ERR(JSTR_RET_ERR);
/* \brief jstr_strcpy_len. */
	jstr_strcpy_len(*s, src, src_len);
	*sz = src_len;
	return JSTR_RET_SUCC;
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_assign_len. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_pushback_unsafe_p` (line 561)

- Kind: function

- Definition:
```c
/* \brief jstr_pushback_unsafe_p. */
JSTR_FUNC
char *
jstr_pushback_unsafe_p(char *s, size_t sz, char c) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	s += sz;
	*s = c;
	*++s = '\0';
	return s;
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_pushback_unsafe_p. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_pushback` (line 576)

- Kind: function

- Definition:
```c
/** Push C to end of S.
 * S is NUL terminated.
 * Return value:
 * JSTR_RET_ERR on malloc error.
 * Otherwise, JSTR_RET_SUCC. */
JSTR_FUNC
jstr_ret_ty
/* \brief jstr_pushback. */
jstr_pushback(char *R *R s, size_t *R sz, size_t *R cap, char c) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	if (jstr_chk(jstr_reserve(s, sz, cap, *sz + 1 + 1)))
		JSTR_RETURN_ERR(JSTR_RET_ERR);
	*sz = JSTR_DIFF(jstr_pushback_unsafe_p(*s, *sz, c), *s);
	return JSTR_RET_SUCC;
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_pushback. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_pushfront_unsafe_p` (line 596)

- Kind: function

- Definition:
```c
/* \brief jstr_pushfront_unsafe_p. */
JSTR_FUNC_VOID
char *
jstr_pushfront_unsafe_p(char *s, size_t sz, char c) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
/* \brief jstr_strmove_len. */
	jstr_strmove_len(s + 1, s, sz);
	*s = c;
	return s + sz + 1;
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_pushfront_unsafe_p. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_pushfront` (line 611)

- Kind: function

- Definition:
```c
/** Push C to end of S.
 * S is NUL terminated.
 * Return value:
 * JSTR_RET_ERR on malloc error.
 * Otherwise, JSTR_RET_SUCC. */
JSTR_FUNC
jstr_ret_ty
/* \brief jstr_pushfront. */
jstr_pushfront(char *R *R s, size_t *R sz, size_t *R cap, char c) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	if (jstr_chk(jstr_reserve(s, sz, cap, *sz + 1 + 1)))
		JSTR_RETURN_ERR(JSTR_RET_ERR);
	*sz = JSTR_DIFF(jstr_pushfront_unsafe_p(*s, *sz, c), *s);
	return JSTR_RET_SUCC;
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_pushfront. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_popback_p` (line 631)

- Kind: function

- Definition:
```c
/* Pop S[size - 1].
 * Return value:
 * ptr to '\0' in S.
 * Otherwise, S. */
JSTR_FUNC_VOID
char *
jstr_popback_p(char *s, size_t sz) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	if (jstr_likely(sz != 0)) {
		*(s + sz - 1) = '\0';
		return s + sz - 1;
	}
	return s;
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_popback_p. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_popfront_p` (line 650)

- Kind: function

- Definition:
```c
/* Pop s[0].
 * Return value:
 * ptr to '\0' in S.
 * Otherwise, S. */
JSTR_FUNC_VOID
char *
jstr_popfront_p(char *s, size_t sz) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	if (jstr_likely(sz != 0)) {
		memmove(s, s + 1, sz);
		return s + sz - 1;
	}
	return s;
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_popfront_p. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_vsprintf_maxlen` (line 676)

- Kind: function

- Definition:
```c
/** Return maximum size of allocation needed for sprintf.
 * The NUL terminator is included.
 * Return value:
 * size of allocation.
 * -1 on error and errno is set. */
JSTR_FUNC
JSTR_ATTR_FORMAT(printf, 2, 0)
int
jstr_vsprintf_maxlen(va_list ap, const char *fmt) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
#	if JSTR_HAVE_SNPRINTF_STRLEN && !JSTR_TEST
	const int ret = vsnprintf(NULL, 0, fmt, ap);
	if (jstr_likely(ret > 0) || ret == 0)
		return ret + 1;
	JSTR_RETURN_ERR(-1);
#	else
#		define JSTR_INTERNAL_COUNTDIGITS(lflag, base)               \
			if (lflag == L_INT)                          \
				arg_len += INT / base;               \
			else {                                       \
				if (lflag == L_LONG)                 \
					arg_len += LONG / base;      \
				else if (lflag == L_LONG_LONG)       \
					arg_len += LONG_LONG / base; \
				else                                 \
					goto einval;                 \
				lflag = L_INT;                       \
			}
#		define JSTR_INTERNAL_GETMAXDIGITS(length)                                         \
			do {                                                               \
				if (base == B_DEC)                                         \
					arg_len                                            \
					+= (is_thousep) ? DEC_##length : 2 * DEC_##length; \
				else if (base == B_HEX)                                    \
					arg_len                                            \
					+= (is_thousep) ? HEX_##length : 2 * DEC_##length; \
				else                                                       \
					arg_len                                            \
					+= (is_thousep) ? OCT_##length : 2 * DEC_##length; \
			} while (0)
	typedef enum {
		B_DEC = 10,
		B_OCT = 8,
		B_HEX = 16,
	} base_ty; /* base */
	enum {
		L_INT = 0,
		L_LONG,
		L_LONG_LONG,
	}; /* lflag */
	enum {
		WINT = CHAR_BIT * sizeof(wint_t),
		INT = CHAR_BIT * sizeof(int),
		LONG = CHAR_BIT * sizeof(long),
		LONG_LONG = CHAR_BIT * sizeof(long long),
		SIZE = CHAR_BIT * sizeof(size_t),
		UINTPTR = CHAR_BIT * sizeof(uintptr_t),
		FLOAT = 1 + CHAR_BIT * sizeof(float),
		DOUBLE = 1 + CHAR_BIT * sizeof(double),
		DOUBLE_LONG = 1 + CHAR_BIT * sizeof(long double),
		DEC_WINT = 1 + WINT / 10,
		DEC_INT = 1 + INT / 10,
		DEC_LONG = 1 + LONG / 10,
		DEC_LONG_LONG = 1 + LONG_LONG / 10,
		DEC_SIZE = 1 + SIZE / 10,
		DEC_UINTPTR = 1 + UINTPTR / 10,
		OCT_WINT = 1 + WINT / 8,
		OCT_INT = 1 + INT / 8,
		OCT_LONG = 1 + LONG / 8,
		OCT_LONG_LONG = 1 + LONG_LONG / 8,
		OCT_SIZE = 1 + SIZE / 8,
		OCT_UINTPTR = 1 + UINTPTR / 8,
		HEX_WINT = 1 + WINT / 16,
		HEX_INT = 1 + INT / 16,
		HEX_LONG = 1 + LONG / 16,
		HEX_LONG_LONG = 1 + LONG_LONG / 16,
		HEX_SIZE = 1 + SIZE / 16,
		HEX_UINTPTR = 1 + UINTPTR / 16,
	}; /* sizeof */
	/* Use size_t because we are calculating the length for the
	 * buffer conservatively and it may be much larger than the
	 * actual length. */
	const char *arg;
	size_t arg_len = 0;
	unsigned int errno_len = 0;
	int lflag = L_INT;
	int is_pad = 0;
	int is_thousep = 0;
	unsigned int pad_len;
	base_ty base;
	for (;; ++fmt) {
		if (*fmt == '%') {
cont_switch:
			switch (*++fmt) {
			case 's':
				arg = va_arg(ap, const char *);
				arg_len += jstr_likely(arg != NULL) ? strlen(arg) : sizeof("(null)") - 1;
				break;
			case 'c':
				if (jstr_likely(lflag == L_INT)) {
					++arg_len;
				} else if (lflag == L_LONG) {
					arg_len += INT;
					lflag = L_INT;
				} else {
					goto einval;
				}
				goto get_arg;
				/* int */
			case 'u':
			case 'd':
			case 'i': base = B_DEC; goto check_integer;
			case 'x':
			case 'X': base = B_HEX; goto check_integer;
			case 'o':
				base = B_OCT;
				goto check_integer;
check_integer:
				if (lflag == L_INT) {
					JSTR_INTERNAL_GETMAXDIGITS(INT);
				} else {
					if (lflag == L_LONG)
						JSTR_INTERNAL_GETMAXDIGITS(LONG);
					else if (lflag == L_LONG_LONG)
						JSTR_INTERNAL_GETMAXDIGITS(LONG_LONG);
					else
						goto einval;
					lflag = L_INT;
				}
				goto get_arg;
				/* ptr */
			case 'p':
				/* max + 2 to make room for the 0x at
				 * the start of the number. */
				arg_len += jstr_likely(va_arg(ap, const void *) != NULL) ? (HEX_UINTPTR + sizeof("0x") - 1) : sizeof("(nil)") - 1;
				break;
				/* chars written */
			case 'n':
				arg_len += INT;
				break;
				/* double */
			case 'a':
			case 'A':
			case 'e':
			case 'E':
			case 'f':
			case 'F':
			case 'g':
			case 'G':
				if (lflag == L_INT) {
					arg_len += (is_thousep) ? DOUBLE * 2 : DOUBLE;
				} else if (lflag == L_LONG) {
					arg_len += (is_thousep) ? DOUBLE_LONG * 2 : DOUBLE_LONG;
					lflag = L_INT;
				} else {
					goto einval;
				}
				goto get_arg;
			case '%': arg_len += 2; break;
			case 'm':
				if (errno_len == 0)
					arg_len += strlen(strerror(errno));
				else
					arg_len += errno_len;
				break;
			/* padding */
			case '*':
				/* Get length of padding from argument. */
				arg_len += (size_t)va_arg(ap, int);
				goto cont_switch;
			case '-': is_pad = 1; pad_len = 1;
			/* flags */
			case '+':
			case '#':
			case '0':
			case ' ': goto cont_switch;
			case '\'': is_thousep = 1; goto cont_switch;
			/* precision */
			case '.':
				is_pad = 1;
				pad_len = 1;
				goto cont_switch;
			/* length modifier */
			case 'l': ++lflag; goto cont_switch;
			case 't': lflag = UINTPTR; goto cont_switch;
			case 'z': lflag = SIZE; goto cont_switch;
			case 'h':
			case 'j': goto cont_switch;
			case '1':
			case '2':
			case '3':
			case '4':
			case '5':
			case '6':
			case '7':
			case '8':
			case '9':
				if (is_pad) {
					const unsigned char *p = (const unsigned char *)fmt;
					if (!jstr_isdigit(*p)) {
						pad_len = 0;
						goto cont_switch;
					}
					pad_len = *p++ - '0';
					for (; jstr_isdigit(*p); ++p)
						pad_len = (pad_len * 10)
						          + (*p - '0');
					fmt = (char *)p - 1;
					if (jstr_unlikely(pad_len > INT_MAX)) {
						errno = EOVERFLOW;
						JSTR_RETURN_ERR(-1);
					}
					arg_len += pad_len;
				}
				goto cont_switch;
			/* case '\0': */
			default:
einval:
				errno = EINVAL;
				JSTR_RETURN_ERR(-1);
get_arg:
				va_arg(ap, void *);
				break;
			}
			lflag = L_INT;
			is_pad = 0;
			is_thousep = 0;
		} else {
			++arg_len;
			if (jstr_unlikely(*fmt == '\0'))
				break;
		}
	}
	++arg_len;
	if (jstr_unlikely(arg_len > INT_MAX))
		arg_len = INT_MAX;
	return arg_len;
#	endif
#	undef JSTR_INTERNAL_COUNTDIGITS
#	undef JSTR_INTERNAL_GETMAXDIGITS
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_vsprintf_maxlen. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_asprintf` (line 924)

- Kind: function

- Definition:
```c
/** Return JSTR_RET_ERR on error.
 * Referencing arguments with $ is not supported.
 * Supported conversions:
   %s - string.
   %c - char.
   %% - %.
   %d, %i, %u, %o, %x, %X - int.
   %a, %A, %e, %E, %f, %F, %g, %G - float/double.
   %zu - size_t.
   %l - long.
   %ll - long long.
   %lu - unsigned long.
   %llu - unsigned long long.
   %p - ptr.
   %n - chars written.
   %m - errno string.
 * Otherwise, JSTR_RET_ERR and set errno to EINVAL. */
JSTR_ATTR_FORMAT(printf, 4, 5)
JSTR_FUNC
jstr_ret_ty
/* \brief jstr_asprintf. */
jstr_asprintf(char *R *R s, size_t *R sz, size_t *R cap, const char *R fmt, ...) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	va_list ap;
	va_start(ap, fmt);
	int arg_len = jstr_vsprintf_maxlen(ap, fmt);
	va_end(ap);
	if (jstr_unlikely(arg_len < 0))
		JSTR_RETURN_ERR(JSTR_RET_ERR);
	if (jstr_chk(jstr_reserveexact(s, sz, cap, (size_t)arg_len)))
		JSTR_RETURN_ERR(JSTR_RET_ERR);
	va_start(ap, fmt);
	arg_len = vsprintf(*s, fmt, ap);
	va_end(ap);
	if (jstr_unlikely(arg_len < 0))
		JSTR_RETURN_ERR(JSTR_RET_ERR);
	*sz = (size_t)arg_len;
	return JSTR_RET_SUCC;
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_asprintf. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_asprintf_j` (line 968)

- Kind: function

- Definition:
```c
/** Return JSTR_RET_ERR on error.
 * Supports only some conversions: see jstr_asprintf.
 * Otherwise, JSTR_RET_ERR and set errno to EINVAL. */
JSTR_ATTR_FORMAT(printf, 2, 3)
JSTR_FUNC
jstr_ret_ty
/* \brief jstr_asprintf_j. */
jstr_asprintf_j(jstr_ty *R j, const char *R fmt, ...) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	va_list ap;
	va_start(ap, fmt);
	int ret = jstr_vsprintf_maxlen(ap, fmt);
	va_end(ap);
	if (jstr_unlikely(ret < 0))
		JSTR_RETURN_ERR(JSTR_RET_ERR);
	if (jstr_chk(jstr_reserveexact(&j->data, &j->size, &j->capacity, (size_t)ret)))
		JSTR_RETURN_ERR(JSTR_RET_ERR);
	va_start(ap, fmt);
	ret = vsprintf(j->data, fmt, ap);
	va_end(ap);
	if (jstr_unlikely(ret < 0))
		JSTR_RETURN_ERR(JSTR_RET_ERR);
	j->size = (size_t)ret;
	return JSTR_RET_SUCC;
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_asprintf_j. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_asprintf_append` (line 998)

- Kind: function

- Definition:
```c
/** Append ... to end of S.
 * Return JSTR_RET_ERR on error.
 * Supports only some conversions: see jstr_asprintf.
 * Otherwise, JSTR_RET_ERR and set errno to EINVAL. */
JSTR_ATTR_FORMAT(printf, 4, 5)
JSTR_FUNC
jstr_ret_ty
/* \brief jstr_asprintf_append. */
jstr_asprintf_append(char *R *R s, size_t *R sz, size_t *R cap, const char *R fmt, ...) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	va_list ap;
	va_start(ap, fmt);
	int ret = jstr_vsprintf_maxlen(ap, fmt);
	va_end(ap);
	if (jstr_unlikely(ret < 0))
		JSTR_RETURN_ERR(JSTR_RET_ERR);
	if (jstr_chk(jstr_reserve(s, sz, cap, *sz + (size_t)ret)))
		JSTR_RETURN_ERR(JSTR_RET_ERR);
	va_start(ap, fmt);
	ret = vsprintf(*s + *sz, fmt, ap);
	va_end(ap);
	if (jstr_unlikely(ret < 0))
		JSTR_RETURN_ERR(JSTR_RET_ERR);
	*sz += (size_t)ret;
	return JSTR_RET_SUCC;
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_asprintf_append. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_asprintf_append_j` (line 1029)

- Kind: function

- Definition:
```c
/** Append ... to end of S.
 * Return JSTR_RET_ERR on error.
 * Supports only some conversions: see jstr_asprintf.
 * Otherwise, JSTR_RET_ERR and set errno to EINVAL. */
JSTR_ATTR_FORMAT(printf, 2, 3)
JSTR_FUNC
jstr_ret_ty
/* \brief jstr_asprintf_append_j. */
jstr_asprintf_append_j(jstr_ty *R j, const char *R fmt, ...) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	va_list ap;
	va_start(ap, fmt);
	int ret = jstr_vsprintf_maxlen(ap, fmt);
	va_end(ap);
	if (jstr_unlikely(ret < 0))
		JSTR_RETURN_ERR(JSTR_RET_ERR);
	if (jstr_chk(jstr_reserve(&j->data, &j->size, &j->capacity, j->size + (size_t)ret)))
		JSTR_RETURN_ERR(JSTR_RET_ERR);
	va_start(ap, fmt);
	ret = vsprintf(j->data + j->size, fmt, ap);
	va_end(ap);
	if (jstr_unlikely(ret < 0))
		JSTR_RETURN_ERR(JSTR_RET_ERR);
	j->size += (size_t)ret;
	return JSTR_RET_SUCC;
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_asprintf_append_j. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_asprintf_from` (line 1060)

- Kind: function

- Definition:
```c
/** Return JSTR_RET_ERR on error.
 * Supports only some conversions: see jstr_asprintf.
 * Otherwise, JSTR_RET_ERR and set errno to EINVAL. */
JSTR_ATTR_FORMAT(printf, 5, 6)
JSTR_FUNC
jstr_ret_ty
/* \brief jstr_asprintf_from. */
jstr_asprintf_from(char *R *R s, size_t *R sz, size_t *R cap, size_t start_idx, const char *R fmt, ...) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	va_list ap;
	va_start(ap, fmt);
	int ret = jstr_vsprintf_maxlen(ap, fmt);
	va_end(ap);
	if (jstr_unlikely(ret < 0))
		JSTR_RETURN_ERR(JSTR_RET_ERR);
	if (jstr_chk(jstr_reserve(s, sz, cap, start_idx + (size_t)ret)))
		JSTR_RETURN_ERR(JSTR_RET_ERR);
	va_start(ap, fmt);
	ret = vsprintf(*s + start_idx, fmt, ap);
	va_end(ap);
	if (jstr_unlikely(ret < 0))
		JSTR_RETURN_ERR(JSTR_RET_ERR);
	*sz = (size_t)ret + start_idx;
	return JSTR_RET_SUCC;
	(void)cap;
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_asprintf_from. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_asprintf_from_j` (line 1091)

- Kind: function

- Definition:
```c
/** Return JSTR_RET_ERR on error.
 * Supports only some conversions: see jstr_asprintf.
 * Otherwise, JSTR_RET_ERR and set errno to EINVAL. */
JSTR_ATTR_FORMAT(printf, 3, 4)
JSTR_FUNC
jstr_ret_ty
/* \brief jstr_asprintf_from_j. */
jstr_asprintf_from_j(jstr_ty *R j, size_t start_idx, const char *R fmt, ...) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	va_list ap;
	va_start(ap, fmt);
	int ret = jstr_vsprintf_maxlen(ap, fmt);
	va_end(ap);
	if (jstr_unlikely(ret < 0))
		JSTR_RETURN_ERR(JSTR_RET_ERR);
	if (jstr_chk(jstr_reserve(&j->data, &j->size, &j->capacity, start_idx + (size_t)ret)))
		JSTR_RETURN_ERR(JSTR_RET_ERR);
	va_start(ap, fmt);
	ret = vsprintf(j->data + start_idx, fmt, ap);
	va_end(ap);
	if (jstr_unlikely(ret < 0))
		JSTR_RETURN_ERR(JSTR_RET_ERR);
	j->size = (size_t)ret + start_idx;
	return JSTR_RET_SUCC;
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_asprintf_from_j. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_sprintf` (line 1123)

- Kind: function

- Definition:
```c
/** Assume that S has enough space.
 * Use jstr_asprintf.to grow S. */
JSTR_ATTR_FORMAT(printf, 4, 5)
JSTR_FUNC
jstr_ret_ty
/* \brief jstr_sprintf. */
jstr_sprintf(char *R *R s, size_t *R sz, size_t *R cap, const char *R fmt, ...) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	va_list ap;
	va_start(ap, fmt);
	const int ret = vsprintf(*s, fmt, ap);
	va_end(ap);
	if (jstr_unlikely(ret < 0))
		JSTR_RETURN_ERR(JSTR_RET_ERR);
	*sz = (size_t)ret;
	return JSTR_RET_SUCC;
	(void)cap;
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_sprintf. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_sprintf_j` (line 1146)

- Kind: function

- Definition:
```c
/** Assume that S has enough space.
 * Use jstr_asprintf.to grow S. */
JSTR_ATTR_FORMAT(printf, 2, 3)
JSTR_FUNC
jstr_ret_ty
/* \brief jstr_sprintf_j. */
jstr_sprintf_j(jstr_ty *R j, const char *R fmt, ...) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	va_list ap;
	va_start(ap, fmt);
	const int ret = vsprintf(j->data, fmt, ap);
	va_end(ap);
	if (jstr_unlikely(ret < 0))
		JSTR_RETURN_ERR(JSTR_RET_ERR);
	j->size = (size_t)ret;
	return JSTR_RET_SUCC;
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_sprintf_j. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_sprintf_from` (line 1168)

- Kind: function

- Definition:
```c
/** Assume that S has enough space.
 * Use jstr_asprintf.to grow S. */
JSTR_ATTR_FORMAT(printf, 5, 6)
JSTR_FUNC
jstr_ret_ty
/* \brief jstr_sprintf_from. */
jstr_sprintf_from(char *R *R s, size_t *R sz, size_t *R cap, size_t start_idx, const char *R fmt, ...) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	va_list ap;
	va_start(ap, fmt);
	const int ret = vsprintf(*s + start_idx, fmt, ap);
	va_end(ap);
	if (jstr_unlikely(ret < 0))
		JSTR_RETURN_ERR(JSTR_RET_ERR);
	*sz = (size_t)ret + start_idx;
	return JSTR_RET_SUCC;
	(void)cap;
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_sprintf_from. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_sprintf_from_j` (line 1191)

- Kind: function

- Definition:
```c
/** Assume that S has enough space.
 * Use jstr_asprintf.to grow S. */
JSTR_ATTR_FORMAT(printf, 3, 4)
JSTR_FUNC
jstr_ret_ty
/* \brief jstr_sprintf_from_j. */
jstr_sprintf_from_j(jstr_ty *R j, size_t start_idx, const char *R fmt, ...) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	va_list ap;
	va_start(ap, fmt);
	const int ret = vsprintf(j->data + start_idx, fmt, ap);
	va_end(ap);
	if (jstr_unlikely(ret < 0))
		JSTR_RETURN_ERR(JSTR_RET_ERR);
	j->size = (size_t)ret + start_idx;
	return JSTR_RET_SUCC;
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_sprintf_from_j. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


## include/config.h


### Macros


#### `JSTR_CONFIG_H` (line 6)

- Kind: macro

- Definition:
```c
#	define JSTR_CONFIG_H 1
```

- Existing comment:
```c
/* \brief Macro JSTR_CONFIG_H. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_CONFIG_H. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_PANIC` (line 10)

- Kind: macro

- Definition:
```c
#		define JSTR_PANIC 0
```

- Planned Doxygen:
```c
/** \brief JSTR_PANIC. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_DEBUG` (line 15)

- Kind: macro

- Definition:
```c
#		define JSTR_DEBUG 0
```

- Planned Doxygen:
```c
/** \brief JSTR_DEBUG. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_USE_UNLOCKED_IO` (line 21)

- Kind: macro

- Definition:
```c
#		define JSTR_USE_UNLOCKED_IO 0
```

- Planned Doxygen:
```c
/** \brief JSTR_USE_UNLOCKED_IO. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_USE_UNLOCKED_IO_READ` (line 25)

- Kind: macro

- Definition:
```c
#		define JSTR_USE_UNLOCKED_IO_READ 0
```

- Planned Doxygen:
```c
/** \brief JSTR_USE_UNLOCKED_IO_READ. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_USE_UNLOCKED_IO_WRITE` (line 29)

- Kind: macro

- Definition:
```c
#		define JSTR_USE_UNLOCKED_IO_WRITE 0
```

- Planned Doxygen:
```c
/** \brief JSTR_USE_UNLOCKED_IO_WRITE. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_MIN_CAP` (line 34)

- Kind: macro

- Definition:
```c
#		define JSTR_MIN_CAP ((sizeof(size_t) == 8) ? 24 : 12)
```

- Planned Doxygen:
```c
/** \brief JSTR_MIN_CAP. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_MALLOC_ALIGNMENT` (line 39)

- Kind: macro

- Definition:
```c
#		define JSTR_MALLOC_ALIGNMENT (sizeof(size_t) + sizeof(size_t))
```

- Planned Doxygen:
```c
/** \brief JSTR_MALLOC_ALIGNMENT. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


### Types


### Functions


## include/ctype.h


### Macros


#### `JSTR_CTYPE_H` (line 8)

- Kind: macro

- Definition:
```c
#	define JSTR_CTYPE_H 1
```

- Existing comment:
```c
/* \brief Macro JSTR_CTYPE_H. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_CTYPE_H. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_SIMD` (line 15)

- Kind: macro

- Definition:
```c
#			define JSTR_HAVE_SIMD 1
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_SIMD. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_IMPLEMENTATION` (line 21)

- Kind: macro

- Definition:
```c
#		define JSTR_IMPLEMENTATION 1
```

- Planned Doxygen:
```c
/** \brief JSTR_IMPLEMENTATION. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `R` (line 25)

- Kind: macro

- Definition:
```c
#	define R JSTR_RESTRICT
```

- Planned Doxygen:
```c
/** \brief R. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_TOLOWER_AUTOVECTORIZATION` (line 91)

- Kind: macro

- Definition:
```c
#		define JSTR_HAVE_TOLOWER_AUTOVECTORIZATION 1
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_TOLOWER_AUTOVECTORIZATION. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_TOUPPER_AUTOVECTORIZATION` (line 92)

- Kind: macro

- Definition:
```c
#		define JSTR_HAVE_TOUPPER_AUTOVECTORIZATION 1
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_TOUPPER_AUTOVECTORIZATION. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_TOLOWER_AUTOVECTORIZATION` (line 94)

- Kind: macro

- Definition:
```c
#		define JSTR_HAVE_TOLOWER_AUTOVECTORIZATION 0
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_TOLOWER_AUTOVECTORIZATION. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_TOUPPER_AUTOVECTORIZATION` (line 95)

- Kind: macro

- Definition:
```c
#		define JSTR_HAVE_TOUPPER_AUTOVECTORIZATION 0
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_TOUPPER_AUTOVECTORIZATION. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


### Types


### Functions


#### `jstr_toupperstr_p` (line 29)

- Kind: function

- Definition:
```c
/* \brief Convert an ASCII string in place to uppercase; return pointer to NUL. */
/* ASCII. */
JSTR_FUNC_VOID
char *
jstr_toupperstr_p(char *s) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
#	if JSTR_HAVE_SIMD && defined CMPGT8 && defined CMPLT8
	return jstr_internal_simd_toupperstr_p(s);
#	else
	unsigned char *p = (unsigned char *)s;
	for (; (*p = jstr_toupper(*p)); ++p) {}
	return (char *)p;
#	endif
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_toupperstr_p. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_tolowerstr_p` (line 48)

- Kind: function

- Definition:
```c
/* \brief Convert an ASCII string in place to lowercase; return pointer to NUL. */
/* ASCII. */
JSTR_FUNC_VOID
char *
jstr_tolowerstr_p(char *s) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
#	if JSTR_HAVE_SIMD && defined CMPGT8 && defined CMPLT8
	return jstr_internal_simd_tolowerstr_p(s);
#	else
	unsigned char *p = (unsigned char *)s;
	for (; (*p = jstr_tolower(*p)); ++p) {}
	return (char *)p;
#	endif
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_tolowerstr_p. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_tolowerstr_len` (line 67)

- Kind: function

- Definition:
```c
/* \brief Convert the first n bytes of an ASCII string in place to lowercase. */
/* Auto-vectorized at -O2 by GCC >= 15.1 and Clang >= 3.6. */
/* ASCII. */
JSTR_FUNC_VOID
void
jstr_tolowerstr_len(char *s, size_t n) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
#	if JSTR_HAVE_SIMD && defined CMPGT8 && defined CMPLT8
	jstr_internal_simd_tolowerstr_len(s, n);
	return;
#	else
	unsigned char *p = (unsigned char *)s;
	for (; n--; ++p)
		*p = jstr_tolower(*p);
	return;
#	endif
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_tolowerstr_len. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_tolowerstrcpy_len` (line 98)

- Kind: function

- Definition:
```c
/* \brief Copy and lowercase up to n bytes from src to dst (NUL-terminated). */
/* Auto-vectorized at -O2 by GCC >= 15.1 and Clang >= 3.6. */
/* ASCII. */
JSTR_FUNC_VOID void
jstr_tolowerstrcpy_len(char *R dst, char *R src, size_t n) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	if (n) {
		unsigned char *d = (unsigned char *)dst;
		const unsigned char *s = (unsigned char *)src;
		while (n--)
			*d++ = jstr_tolower(*s++);
		*d = '\0';
	}
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_tolowerstrcpy_len. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_toupperstr_len` (line 117)

- Kind: function

- Definition:
```c
/* \brief Convert the first n bytes of an ASCII string in place to uppercase. */
/* Auto-vectorized at -O2 by GCC >= 15.1 and Clang >= 3.6. */
/* ASCII. */
JSTR_FUNC_VOID
void
jstr_toupperstr_len(char *s, size_t n) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
#	if JSTR_HAVE_SIMD && defined CMPGT8 && defined CMPLT8
	jstr_internal_simd_toupperstr_len(s, n);
	return;
#	else
	unsigned char *p = (unsigned char *)s;
	for (; n--; ++p)
		*p = jstr_toupper(*p);
	return;
#	endif
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_toupperstr_len. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_toupperstrcpy_len` (line 139)

- Kind: function

- Definition:
```c
/* \brief Copy and uppercase up to n bytes from src to dst (NUL-terminated). */
/* Auto-vectorized at -O2 by GCC >= 15.1 and Clang >= 3.6. */
/* ASCII. */
JSTR_FUNC_VOID
void
jstr_toupperstrcpy_len(char *R dst, char *R src, size_t n) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	if (n) {
		unsigned char *d = (unsigned char *)dst;
		const unsigned char *s = (unsigned char *)src;
		while (n--)
			*d++ = jstr_toupper(*s++);
		*d = '\0';
	}
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_toupperstrcpy_len. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_toupperstrcpy_p` (line 159)

- Kind: function

- Definition:
```c
/* \brief Copy src to dst uppercased; return pointer to NUL in dst. */
/* Copy SRC to DST touppered.
 * Return ptr to '\0' in DST. */
JSTR_FUNC
char *
jstr_toupperstrcpy_p(char *R dst, const char *R src) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	unsigned char *d = (unsigned char *)dst;
	const unsigned char *s = (const unsigned char *)src;
	while ((*d++ = jstr_toupper(*s++))) {}
	return (char *)d - 1;
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_toupperstrcpy_p. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_tolowerstrcpy_p` (line 176)

- Kind: function

- Definition:
```c
/* \brief Copy src to dst lowercased; return pointer to NUL in dst. */
/* Copy SRC to DST tolowered.
 * Return ptr to '\0' in DST. */
JSTR_FUNC
char *
jstr_tolowerstrcpy_p(char *R dst, const char *R src) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	unsigned char *d = (unsigned char *)dst;
	const unsigned char *s = (const unsigned char *)src;
	while ((*d++ = jstr_tolower(*s++))) {}
	return (char *)d - 1;
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_tolowerstrcpy_p. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


## include/io.h


### Macros


#### `JSTR_IO_H` (line 6)

- Kind: macro

- Definition:
```c
#	define JSTR_IO_H 1
```

- Existing comment:
```c
/* \brief Macro JSTR_IO_H. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_IO_H. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_IMPLEMENTATION` (line 29)

- Kind: macro

- Definition:
```c
#		define JSTR_IMPLEMENTATION 1
```

- Planned Doxygen:
```c
/** \brief JSTR_IMPLEMENTATION. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `R` (line 32)

- Kind: macro

- Definition:
```c
#	define R JSTR_RESTRICT
```

- Planned Doxygen:
```c
/** \brief R. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_IO_PATH_MAX` (line 43)

- Kind: macro

- Definition:
```c
#	define JSTR_IO_PATH_MAX JSTR_IO_PATH_MAX
```

- Existing comment:
```c
/* \brief Macro JSTR_IO_PATH_MAX. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_IO_PATH_MAX. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_IO_NAME_MAX` (line 50)

- Kind: macro

- Definition:
```c
#	define JSTR_IO_NAME_MAX JSTR_IO_NAME_MAX
```

- Existing comment:
```c
/* \brief Macro JSTR_IO_NAME_MAX. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_IO_NAME_MAX. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `FORM_FEED_IS_BINARY` (line 79)

- Kind: macro

- Definition:
```c
#		define FORM_FEED_IS_BINARY 0
```

- Planned Doxygen:
```c
/** \brief FORM_FEED_IS_BINARY. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `FORM_FEED_IS_BINARY` (line 81)

- Kind: macro

- Definition:
```c
#		define FORM_FEED_IS_BINARY 1
```

- Planned Doxygen:
```c
/** \brief FORM_FEED_IS_BINARY. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_DIRENT_D_EXACT_NAMLEN` (line 719)

- Kind: macro

- Definition:
```c
#			define JSTR_DIRENT_D_EXACT_NAMLEN(d) ((d)->d_namlen)
```

- Planned Doxygen:
```c
/** \brief JSTR_DIRENT_D_EXACT_NAMLEN. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_DIRENT_D_EXACT_NAMLEN` (line 721)

- Kind: macro

- Definition:
```c
#			define JSTR_DIRENT_D_EXACT_NAMLEN(d) _D_EXACT_NAMLEN(d)
```

- Planned Doxygen:
```c
/** \brief JSTR_DIRENT_D_EXACT_NAMLEN. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_DIRENT_D_ALLOC_NAMLEN` (line 724)

- Kind: macro

- Definition:
```c
#			define JSTR_DIRENT_D_ALLOC_NAMLEN(d) \
				(JSTR_DIRENT_D_EXACT_NAMLEN(d) + 1)
```

- Planned Doxygen:
```c
/** \brief JSTR_DIRENT_D_ALLOC_NAMLEN. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_DIRENT_D_ALLOC_NAMLEN` (line 727)

- Kind: macro

- Definition:
```c
#			define JSTR_DIRENT_D_ALLOC_NAMLEN(d) _D_ALLOC_NAMLEN(d)
```

- Planned Doxygen:
```c
/** \brief JSTR_DIRENT_D_ALLOC_NAMLEN. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_DIRENT_D_EXACT_NAMLEN` (line 731)

- Kind: macro

- Definition:
```c
#			define JSTR_DIRENT_D_EXACT_NAMLEN(d) (strlen((d)->d_name))
```

- Planned Doxygen:
```c
/** \brief JSTR_DIRENT_D_EXACT_NAMLEN. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_DIRENT_D_EXACT_NAMLEN` (line 733)

- Kind: macro

- Definition:
```c
#			define JSTR_DIRENT_D_EXACT_NAMLEN(d) _D_EXACT_NAMLEN(d)
```

- Planned Doxygen:
```c
/** \brief JSTR_DIRENT_D_EXACT_NAMLEN. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_DIRENT_D_ALLOC_NAMLEN` (line 736)

- Kind: macro

- Definition:
```c
#			define JSTR_DIRENT_D_ALLOC_NAMLEN(d) _D_ALLOC_NAMLEN(d)
```

- Planned Doxygen:
```c
/** \brief JSTR_DIRENT_D_ALLOC_NAMLEN. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_DIRENT_D_ALLOC_NAMLEN` (line 739)

- Kind: macro

- Definition:
```c
#				define JSTR_DIRENT_D_ALLOC_NAMLEN(d) \
					(((char *)(d) + (d)->d_reclen) - &(d)->d_name[0])
```

- Planned Doxygen:
```c
/** \brief JSTR_DIRENT_D_ALLOC_NAMLEN. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_DIRENT_D_ALLOC_NAMLEN` (line 742)

- Kind: macro

- Definition:
```c
#				define JSTR_DIRENT_D_ALLOC_NAMLEN(d) \
					(sizeof(d)->d_name > 1 ? sizeof(d)->d_name : JSTR_DIRENT_D_EXACT_NAMLEN(d) + 1)
```

- Planned Doxygen:
```c
/** \brief JSTR_DIRENT_D_ALLOC_NAMLEN. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_IO_FTW_RET_STOP` (line 752)

- Kind: macro

- Definition:
```c
#	define JSTR_IO_FTW_RET_STOP JSTR_IO_FTW_RET_STOP
```

- Existing comment:
```c
/* \brief Macro JSTR_IO_FTW_RET_STOP. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_IO_FTW_RET_STOP. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_IO_FTW_RET_CONTINUE` (line 755)

- Kind: macro

- Definition:
```c
#	define JSTR_IO_FTW_RET_CONTINUE JSTR_IO_FTW_RET_CONTINUE
```

- Existing comment:
```c
/* \brief Macro JSTR_IO_FTW_RET_CONTINUE. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_IO_FTW_RET_CONTINUE. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_IO_FTW_RET_SKIP_SIBLINGS` (line 759)

- Kind: macro

- Definition:
```c
#	define JSTR_IO_FTW_RET_SKIP_SIBLINGS JSTR_IO_FTW_RET_SKIP_SIBLINGS
```

- Existing comment:
```c
/* \brief Macro JSTR_IO_FTW_RET_SKIP_SIBLINGS. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_IO_FTW_RET_SKIP_SIBLINGS. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_IO_FTW_RET_SKIP_SUBTREE` (line 763)

- Kind: macro

- Definition:
```c
#	define JSTR_IO_FTW_RET_SKIP_SUBTREE JSTR_IO_FTW_RET_SKIP_SUBTREE
```

- Existing comment:
```c
/* \brief Macro JSTR_IO_FTW_RET_SKIP_SUBTREE. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_IO_FTW_RET_SKIP_SUBTREE. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_IO_FTW_MATCHPATH` (line 770)

- Kind: macro

- Definition:
```c
#	define JSTR_IO_FTW_MATCHPATH JSTR_IO_FTW_MATCHPATH
```

- Existing comment:
```c
/* \brief Macro JSTR_IO_FTW_MATCHPATH. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_IO_FTW_MATCHPATH. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_IO_FTW_REG` (line 774)

- Kind: macro

- Definition:
```c
#	define JSTR_IO_FTW_REG JSTR_IO_FTW_REG
```

- Existing comment:
```c
/* \brief Macro JSTR_IO_FTW_REG. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_IO_FTW_REG. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_IO_FTW_DIR` (line 778)

- Kind: macro

- Definition:
```c
#	define JSTR_IO_FTW_DIR JSTR_IO_FTW_DIR
```

- Existing comment:
```c
/* \brief Macro JSTR_IO_FTW_DIR. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_IO_FTW_DIR. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_IO_FTW_NOSUBDIR` (line 782)

- Kind: macro

- Definition:
```c
#	define JSTR_IO_FTW_NOSUBDIR JSTR_IO_FTW_NOSUBDIR
```

- Existing comment:
```c
/* \brief Macro JSTR_IO_FTW_NOSUBDIR. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_IO_FTW_NOSUBDIR. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_IO_FTW_NOSTAT` (line 786)

- Kind: macro

- Definition:
```c
#	define JSTR_IO_FTW_NOSTAT JSTR_IO_FTW_NOSTAT
```

- Existing comment:
```c
/* \brief Macro JSTR_IO_FTW_NOSTAT. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_IO_FTW_NOSTAT. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_IO_FTW_STATREG` (line 790)

- Kind: macro

- Definition:
```c
#	define JSTR_IO_FTW_STATREG JSTR_IO_FTW_STATREG
```

- Existing comment:
```c
/* \brief Macro JSTR_IO_FTW_STATREG. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_IO_FTW_STATREG. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_IO_FTW_NOHIDDEN` (line 794)

- Kind: macro

- Definition:
```c
#	define JSTR_IO_FTW_NOHIDDEN JSTR_IO_FTW_NOHIDDEN
```

- Existing comment:
```c
/* \brief Macro JSTR_IO_FTW_NOHIDDEN. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_IO_FTW_NOHIDDEN. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_IO_FTW_ACTIONRETVAL` (line 798)

- Kind: macro

- Definition:
```c
#	define JSTR_IO_FTW_ACTIONRETVAL JSTR_IO_FTW_ACTIONRETVAL
```

- Existing comment:
```c
/* \brief Macro JSTR_IO_FTW_ACTIONRETVAL. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_IO_FTW_ACTIONRETVAL. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `USE_ATFILE` (line 802)

- Kind: macro

- Definition:
```c
#		define USE_ATFILE 1
```

- Planned Doxygen:
```c
/** \brief USE_ATFILE. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `USE_ATFILE` (line 804)

- Kind: macro

- Definition:
```c
#		define USE_ATFILE 0
```

- Planned Doxygen:
```c
/** \brief USE_ATFILE. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `NONFATAL_ERR` (line 807)

- Kind: macro

- Definition:
```c
#	define NONFATAL_ERR() \
		(jstr_likely(errno == EACCES) || jstr_likely(errno == ENOENT))
```

- Planned Doxygen:
```c
/** \brief NONFATAL_ERR. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `FILL_PATH_ALWAYS` (line 812)

- Kind: macro

- Definition:
```c
#		define FILL_PATH_ALWAYS(newpath_len, dirpath, dirpath_len, ep)                           \
			do {                                                                              \
				*(dirpath + dirpath_len) = '/';                                           \
/* \brief jstr_strcpy_len. */
```

- Planned Doxygen:
```c
/** \brief FILL_PATH_ALWAYS. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `FILL_PATH_ALWAYS` (line 821)

- Kind: macro

- Definition:
```c
#		define FILL_PATH_ALWAYS(newpath_len, dirpath, dirpath_len, ep)                                         \
			do {                                                                                            \
				*(dirpath + dirpath_len) = '/';                                                         \
				newpath_len = JSTR_DIFF(jstr_stpcpy(dirpath + dirpath_len + 1, (ep)->d_name), dirpath); \
			} while (0)
```

- Planned Doxygen:
```c
/** \brief FILL_PATH_ALWAYS. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `OPENDIR` (line 830)

- Kind: macro

- Definition:
```c
#		define OPENDIR(fd, fname) fdopendir(fd)
```

- Planned Doxygen:
```c
/** \brief OPENDIR. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `STAT_DO` (line 831)

- Kind: macro

- Definition:
```c
#		define STAT_DO(st, fd, ep, dirpath, do_on_nonfatal_err)               \
			do {                                                           \
				if (jstr_unlikely(fstatat(fd, (ep)->d_name, st, 0))) { \
					if (NONFATAL_ERR()) {                          \
						do_on_nonfatal_err;                    \
					}                                              \
					closedir(dp);                                  \
					JSTR_RETURN_ERR(JSTR_RET_ERR);                 \
				}                                                      \
			} while (0)
```

- Planned Doxygen:
```c
/** \brief STAT_DO. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `STAT_ALWAYS` (line 841)

- Kind: macro

- Definition:
```c
#		define STAT_ALWAYS(st, fd, ep, dirpath) \
			STAT_DO(st, fd, ep, dirpath = JSTR_IO_FTW_STATE_NS; goto do_fn)
```

- Planned Doxygen:
```c
/** \brief STAT_ALWAYS. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `OPENAT` (line 843)

- Kind: macro

- Definition:
```c
#		define OPENAT(dstfd, srcfd, file, oflag, do_on_err)                           \
			do {                                                                   \
				if (jstr_unlikely((dstfd = openat(srcfd, file, oflag)) < 0)) { \
					do_on_err;                                             \
				}                                                              \
			} while (0)
```

- Planned Doxygen:
```c
/** \brief OPENAT. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `OPEN` (line 849)

- Kind: macro

- Definition:
```c
#		define OPEN(fd, file, oflag, do_on_err)                           \
			do {                                                       \
				if (jstr_unlikely((fd = open(file, oflag)) < 0)) { \
					do_on_err;                                 \
				}                                                  \
			} while (0)
```

- Planned Doxygen:
```c
/** \brief OPEN. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `CLOSE` (line 855)

- Kind: macro

- Definition:
```c
#		define CLOSE(fd, do_on_err)                            \
			do {                                            \
				if (fd != -1) {                         \
					if (jstr_unlikely(close(fd))) { \
						do_on_err;              \
					}                               \
					fd = -1;                        \
				}                                       \
			} while (0)
```

- Planned Doxygen:
```c
/** \brief CLOSE. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `OPENDIR` (line 866)

- Kind: macro

- Definition:
```c
#		define OPENDIR(fd, fname) opendir(fname)
```

- Planned Doxygen:
```c
/** \brief OPENDIR. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `STAT_DO` (line 867)

- Kind: macro

- Definition:
```c
#		define STAT_DO(st, fd, ep, dirpath, do_on_nonfatal_err) \
			do {                                             \
				if (jstr_unlikely(stat(dirpath, st))) {  \
					if (NONFATAL_ERR()) {            \
						do_on_nonfatal_err;      \
					}                                \
					closedir(dp);                    \
					JSTR_RETURN_ERR(JSTR_RET_ERR);   \
				}                                        \
			} while (0)
```

- Planned Doxygen:
```c
/** \brief STAT_DO. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `STAT_ALWAYS` (line 877)

- Kind: macro

- Definition:
```c
#		define STAT_ALWAYS(st, fd, ep, dirpath) \
			STAT_DO(st, fd, ep, dirpath = JSTR_IO_FTW_STATE_NS; goto do_fn)
```

- Planned Doxygen:
```c
/** \brief STAT_ALWAYS. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `OPENAT` (line 879)

- Kind: macro

- Definition:
```c
#		define OPENAT(dstfd, srcfd, file, oflag, do_on_err) \
			do {                                         \
			} while (0)
```

- Planned Doxygen:
```c
/** \brief OPENAT. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `OPEN` (line 882)

- Kind: macro

- Definition:
```c
#		define OPEN(fd, file, oflag, do_on_err) \
			do {                             \
			} while (0)
```

- Planned Doxygen:
```c
/** \brief OPEN. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `CLOSE` (line 885)

- Kind: macro

- Definition:
```c
#		define CLOSE(fd, do_on_err) \
			do {                 \
			} while (0)
```

- Planned Doxygen:
```c
/** \brief CLOSE. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `IS_DIR` (line 892)

- Kind: macro

- Definition:
```c
#		define IS_DIR(ep, st)    ((ep)->d_type == DT_DIR)
```

- Planned Doxygen:
```c
/** \brief IS_DIR. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `IS_REG` (line 893)

- Kind: macro

- Definition:
```c
#		define IS_REG(ep, st)    ((ep)->d_type == DT_REG)
```

- Planned Doxygen:
```c
/** \brief IS_REG. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `STAT_MODE` (line 894)

- Kind: macro

- Definition:
```c
#		define STAT_MODE(st, ep) ((void)((st)->st_mode = DTTOIF((ep)->d_type)))
```

- Planned Doxygen:
```c
/** \brief STAT_MODE. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `FILL_PATH` (line 895)

- Kind: macro

- Definition:
```c
#		define FILL_PATH(newpath_len, dirpath, dirpath_len, ep) \
			FILL_PATH_ALWAYS(newpath_len, dirpath, dirpath_len, ep)
```

- Planned Doxygen:
```c
/** \brief FILL_PATH. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `STAT` (line 897)

- Kind: macro

- Definition:
```c
#		define STAT(st, fd, ep, dirpath) STAT_ALWAYS(st, fd, ep, dirpath)
```

- Planned Doxygen:
```c
/** \brief STAT. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `STAT_OR_MODE` (line 898)

- Kind: macro

- Definition:
```c
#		define STAT_OR_MODE(st, fd, ep, dirpath)          \
			do {                                       \
				if (FLAG(JSTR_IO_FTW_NOSTAT))      \
					STAT_MODE(st, ep);         \
				else                               \
					STAT(st, fd, ep, dirpath); \
			} while (0)
```

- Planned Doxygen:
```c
/** \brief STAT_OR_MODE. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `IS_DIR` (line 907)

- Kind: macro

- Definition:
```c
#		define IS_DIR(ep, st) S_ISDIR((st)->st_mode)
```

- Planned Doxygen:
```c
/** \brief IS_DIR. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `IS_REG` (line 908)

- Kind: macro

- Definition:
```c
#		define IS_REG(ep, st) S_ISREG((st)->st_mode)
```

- Planned Doxygen:
```c
/** \brief IS_REG. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `FILL_PATH` (line 910)

- Kind: macro

- Definition:
```c
#			define FILL_PATH(newpath_len, dirpath, dirpath_len, ep) \
				FILL_PATH_ALWAYS(newpath_len, dirpath, dirpath_len, ep)
```

- Planned Doxygen:
```c
/** \brief FILL_PATH. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `FILL_PATH` (line 913)

- Kind: macro

- Definition:
```c
#			define FILL_PATH(newpath_len, dirpath, dirpath_len, ep) \
				do {                                             \
				} while (0)
```

- Planned Doxygen:
```c
/** \brief FILL_PATH. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `STAT` (line 917)

- Kind: macro

- Definition:
```c
#		define STAT(st, fd, ep, dirpath) \
			do {                      \
			} while (0)
```

- Planned Doxygen:
```c
/** \brief STAT. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `STAT_MODE` (line 920)

- Kind: macro

- Definition:
```c
#		define STAT_MODE(st, ep) \
			do {              \
			} while (0)
```

- Planned Doxygen:
```c
/** \brief STAT_MODE. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `STAT_OR_MODE` (line 923)

- Kind: macro

- Definition:
```c
#		define STAT_OR_MODE(st, fd, ep, dirpath) \
			do {                              \
			} while (0)
```

- Planned Doxygen:
```c
/** \brief STAT_OR_MODE. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_IO_FTW_FUNC` (line 957)

- Kind: macro

- Definition:
```c
#	define JSTR_IO_FTW_FUNC(func_name, ftw, func_args) \
		int func_name(const struct JSTR_IO_FTW *ftw, const void *func_args)
```

- Existing comment:
```c
/* \brief Macro JSTR_IO_FTW_FUNC. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_IO_FTW_FUNC. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_IO_FTW_FUNC_MATCH` (line 961)

- Kind: macro

- Definition:
```c
#	define JSTR_IO_FTW_FUNC_MATCH(func_name, filename, filename_len, args) \
		int func_name(const char *filename, jstr_io_path_size_ty filename_len, const void *args)
```

- Existing comment:
```c
/* \brief Macro JSTR_IO_FTW_FUNC_MATCH. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_IO_FTW_FUNC_MATCH. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_INTERNAL_IO_O_DIRECTORY` (line 965)

- Kind: macro

- Definition:
```c
#		define JSTR_INTERNAL_IO_O_DIRECTORY O_DIRECTORY
```

- Planned Doxygen:
```c
/** \brief JSTR_INTERNAL_IO_O_DIRECTORY. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_INTERNAL_IO_O_DIRECTORY` (line 967)

- Kind: macro

- Definition:
```c
#		define JSTR_INTERNAL_IO_O_DIRECTORY 0
```

- Planned Doxygen:
```c
/** \brief JSTR_INTERNAL_IO_O_DIRECTORY. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `FLAG` (line 970)

- Kind: macro

- Definition:
```c
#	define FLAG(x) ((a)->ftw_flags & (x))
```

- Planned Doxygen:
```c
/** \brief FLAG. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `FLAG` (line 1189)

- Kind: macro

- Definition:
```c
#	define FLAG(x) (jstr_io_ftw_flags & (x))
```

- Planned Doxygen:
```c
/** \brief FLAG. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


### Types


#### `jstr_io_ftw_actionretval_ty` (line 749)

- Kind: type

- Definition:
```c
typedef enum jstr_io_ftw_actionretval_ty {
	JSTR_IO_FTW_RET_STOP = 0,
/* \brief Macro JSTR_IO_FTW_RET_STOP. */
#	define JSTR_IO_FTW_RET_STOP JSTR_IO_FTW_RET_STOP
	JSTR_IO_FTW_RET_CONTINUE,
/* \brief Macro JSTR_IO_FTW_RET_CONTINUE. */
#	define JSTR_IO_FTW_RET_CONTINUE JSTR_IO_FTW_RET_CONTINUE
	/* Skip sibling entries. */
	JSTR_IO_FTW_RET_SKIP_SIBLINGS,
/* \brief Macro JSTR_IO_FTW_RET_SKIP_SIBLINGS. */
#	define JSTR_IO_FTW_RET_SKIP_SIBLINGS JSTR_IO_FTW_RET_SKIP_SIBLINGS
	/* Skip subdirectories. */
	JSTR_IO_FTW_RET_SKIP_SUBTREE
/* \brief Macro JSTR_IO_FTW_RET_SKIP_SUBTREE. */
#	define JSTR_IO_FTW_RET_SKIP_SUBTREE JSTR_IO_FTW_RET_SKIP_SUBTREE
} jstr_io_ftw_actionretval_ty;
```

- Existing comment:
```c
/* If JSTR_IO_ACTION_RETVAL is passed, use these as return values of FUNC. */
```

- Planned Doxygen:
```c
/** If JSTR_IO_ACTION_RETVAL is passed, use these as return values of FUNC. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_io_ftw_flag_ty` (line 766)

- Kind: type

- Definition:
```c
typedef enum jstr_io_ftw_flag_ty {
	/* Match glob with FULPATH instead of d_name. */
	JSTR_IO_FTW_MATCHPATH = (1),
/* \brief Macro JSTR_IO_FTW_MATCHPATH. */
#	define JSTR_IO_FTW_MATCHPATH JSTR_IO_FTW_MATCHPATH
	/* Call FUNC on regular files. */
	JSTR_IO_FTW_REG = (JSTR_IO_FTW_MATCHPATH << 1),
/* \brief Macro JSTR_IO_FTW_REG. */
#	define JSTR_IO_FTW_REG JSTR_IO_FTW_REG
	/* Call FUNC on directories. */
	JSTR_IO_FTW_DIR = (JSTR_IO_FTW_REG << 1),
/* \brief Macro JSTR_IO_FTW_DIR. */
#	define JSTR_IO_FTW_DIR JSTR_IO_FTW_DIR
	/* Do not traverse subdirectories. */
	JSTR_IO_FTW_NOSUBDIR = (JSTR_IO_FTW_DIR << 1),
/* \brief Macro JSTR_IO_FTW_NOSUBDIR. */
#	define JSTR_IO_FTW_NOSUBDIR JSTR_IO_FTW_NOSUBDIR
	/* Do not call stat. Only st.st_mode is defined. */
	JSTR_IO_FTW_NOSTAT = (JSTR_IO_FTW_NOSUBDIR << 1),
/* \brief Macro JSTR_IO_FTW_NOSTAT. */
#	define JSTR_IO_FTW_NOSTAT JSTR_IO_FTW_NOSTAT
	/* Only call stat on regular files. */
	JSTR_IO_FTW_STATREG = (JSTR_IO_FTW_NOSTAT << 1),
/* \brief Macro JSTR_IO_FTW_STATREG. */
#	define JSTR_IO_FTW_STATREG JSTR_IO_FTW_STATREG
	/* Ignore hidden entries. */
	JSTR_IO_FTW_NOHIDDEN = (JSTR_IO_FTW_STATREG << 1),
/* \brief Macro JSTR_IO_FTW_NOHIDDEN. */
#	define JSTR_IO_FTW_NOHIDDEN JSTR_IO_FTW_NOHIDDEN
	/* Handle FUNC return value according to jstr_io_ftw_actionretval_ty. */
	JSTR_IO_FTW_ACTIONRETVAL = (JSTR_IO_FTW_NOHIDDEN << 1)
/* \brief Macro JSTR_IO_FTW_ACTIONRETVAL. */
#	define JSTR_IO_FTW_ACTIONRETVAL JSTR_IO_FTW_ACTIONRETVAL
} jstr_io_ftw_flag_ty;
```

- Planned Doxygen:
```c
/** \brief jstr_io_ftw_flag_ty. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_io_path_size_ty` (line 929)

- Kind: type

- Definition:
```c
typedef uint16_t jstr_io_path_size_ty;
```

- Planned Doxygen:
```c
/** \brief jstr_io_path_size_ty. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_io_path_size_ty` (line 931)

- Kind: type

- Definition:
```c
typedef uint32_t jstr_io_path_size_ty;
```

- Planned Doxygen:
```c
/** \brief jstr_io_path_size_ty. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_io_path_size_ty` (line 933)

- Kind: type

- Definition:
```c
typedef size_t jstr_io_path_size_ty;
```

- Planned Doxygen:
```c
/** \brief jstr_io_path_size_ty. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `unknown` (line 943)

- Kind: type

- Definition:
```c
typedef int (*jstr_io_ftw_func_ty)(const struct JSTR_IO_FTW *ftw, const void *args);
```

- Planned Doxygen:
```c
/** \brief unknown. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `unknown` (line 944)

- Kind: type

- Definition:
```c
typedef int (*jstr_io_ftw_func_match_ty)(const char *fname, jstr_io_path_size_ty fname_len, const void *args);
```

- Planned Doxygen:
```c
/** \brief unknown. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `struct JSTR_IO_FTW` (line 936)

- Kind: struct

- Definition:
```c
struct JSTR_IO_FTW {
	const char *dirpath;
	const struct stat *st;
	const struct dirent *ep;
	jstr_io_path_size_ty dirpath_len;
};
```

- Planned Doxygen:
```c
/** \brief struct JSTR_IO_FTW. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `struct jstr_internal_io_ftw_data` (line 946)

- Kind: struct

- Definition:
```c
struct jstr_internal_io_ftw_data {
	jstr_io_ftw_func_ty func;
	const void *func_args;
	jstr_io_ftw_func_match_ty func_match;
	const void *func_match_args;
	struct JSTR_IO_FTW ftw;
	int ftw_flags;
	int action_stop;
};
```

- Planned Doxygen:
```c
/** \brief struct jstr_internal_io_ftw_data. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


### Functions


#### `jstr_internal_io_isbinarysignature` (line 54)

- Kind: function

- Definition:
```c
/* \brief jstr_internal_io_isbinarysignature. */
JSTR_FUNC
int
jstr_internal_io_isbinarysignature(const char *buf, size_t sz) JSTR_NOEXCEPT
#	ifdef JSTR_IMPLEMENTATION
{
	const unsigned char *p = (const unsigned char *)buf;
	if (jstr_likely(sz >= 4)) {
		/* ELF */
		if (p[0] == 0x7F && p[1] == 'E' && p[2] == 'L' && p[3] == 'F')
			return 1;
check_utf:;
		/* UTF */
		if (p[0] == 0xEF && p[1] == 0xBB && p[2] == 0xBF)
			return 0;
	} else if (sz == 3) {
		goto check_utf;
	}
	return -1;
}
#	else
;
#	endif
```

- Planned Doxygen:
```c
/** \brief jstr_internal_io_isbinarysignature. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_io_isbinary_maybe` (line 84)

- Kind: function

- Definition:
```c
/** Check if the first JSTR_IO_BINARY_CHECK_MAX bytes or fewer contain any
 * unprintable char. */
JSTR_FUNC
int
jstr_io_isbinary_maybe(const char *buf, size_t sz) JSTR_NOEXCEPT
#	ifdef JSTR_IMPLEMENTATION
{
	if (jstr_unlikely(sz == 0))
		return 0;
	const int ret = jstr_internal_io_isbinarysignature(buf, sz);
	if (ret != -1)
		return ret;
	sz = JSTR_MIN(sz, JSTR_IO_BINARY_CHECK_MAX);
	const unsigned char *s = (unsigned char *)buf;
	for (; sz--; ++s)
		if ((*s < ' ' && jstr_unlikely(*s != '\t' && *s != '\n')) || jstr_unlikely(*s == 127))
			return 1;
	return 0;
}
#	else
;
#	endif
```

- Planned Doxygen:
```c
/** \brief jstr_io_isbinary_maybe. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_io_isbinary` (line 107)

- Kind: function

- Definition:
```c
/** Check the whole file for a NUL byte.
 * File must be nul terminated. */
JSTR_FUNC_PURE
int
jstr_io_isbinary(const char *buf, size_t sz) JSTR_NOEXCEPT
#	ifdef JSTR_IMPLEMENTATION
{
	const int ret = jstr_internal_io_isbinarysignature(buf, sz);
	if (ret != -1)
		return ret;
	return strlen(buf) != sz;
}
#	else
;
#	endif
```

- Planned Doxygen:
```c
/** \brief jstr_io_isbinary. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_io_isbinary_atleast` (line 123)

- Kind: function

- Definition:
```c
/** Check the first MIN(N, SZ) bytes for a NUL byte.
 * File must be nul terminated. */
JSTR_FUNC_PURE
int
jstr_io_isbinary_atleast(const char *buf, size_t sz, size_t n) JSTR_NOEXCEPT
#	ifdef JSTR_IMPLEMENTATION
{
	const int ret = jstr_internal_io_isbinarysignature(buf, sz);
	if (ret != -1)
		return ret;
	return memchr(buf, '\0', JSTR_MIN(n, sz)) != NULL;
}
#	else
;
#	endif
```

- Planned Doxygen:
```c
/** \brief jstr_io_isbinary_atleast. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_isbinary` (line 139)

- Kind: function

- Definition:
```c
/** Check MIN(N, SZ) bytes for any unprintable char. */
JSTR_FUNC
int
jstr_isbinary(const char *buf, size_t sz, size_t n) JSTR_NOEXCEPT
#	ifdef JSTR_IMPLEMENTATION
{
	if (jstr_unlikely(sz == 0))
		return 0;
	const unsigned char *s = (const unsigned char *)buf;
	for (n = JSTR_MIN(n, sz); n--; ++s)
		if ((*s < ' ' && jstr_unlikely(*s != '\t' && *s != '\n')) || jstr_unlikely(*s == 127))
			return 1;
	return 0;
}
#	else
;
#	endif
```

- Planned Doxygen:
```c
/** \brief jstr_isbinary. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_io_writefilefd_len` (line 157)

- Kind: function

- Definition:
```c
/* \brief jstr_ret_ty. */
JSTR_FUNC
jstr_ret_ty
/* \brief jstr_io_writefilefd_len. */
jstr_io_writefilefd_len(const char *s, size_t sz, int fd) JSTR_NOEXCEPT
#	ifdef JSTR_IMPLEMENTATION
{
	if (jstr_unlikely(sz == 0))
		return JSTR_RET_SUCC;
#		if JSTR_HAVE_WRITEV
	struct iovec iov[] = {
		{ .iov_base = (void *)s,    .iov_len = sz                          },
		{ .iov_base = (void *)"\n", .iov_len = (s[sz - 1] != '\n') ? 1 : 0 }
	};
	const struct iovec *iop = iov;
	int iol = JSTR_ARRAY_COUNT(iov);
	ssize_t write_sz;
	size_t left = iov[0].iov_len + iov[1].iov_len;
	/* Handle partial writev */
	for (;;) {
		write_sz = writev(fd, iop, iol);
		/* Error */
		if (jstr_unlikely(write_sz < 0))
			JSTR_RETURN_ERR(JSTR_RET_ERR);
		left -= (size_t)write_sz;
		/* Update iov */
		if (jstr_likely(left == 0)) {
			break;
		} else if (left > 1) {
			iov[0].iov_base = (unsigned char *)iov[0].iov_base + write_sz;
			iov[0].iov_len -= (size_t)write_sz;
		} else { /* left == 1 */
			++iop;
			--iol;
		}
	}
	return JSTR_RET_SUCC;
#		else
	ssize_t write_sz;
	size_t left = sz;
	const char *src = s;
	/* Handle partial write */
	for (; left; left -= (size_t)write_sz, src += write_sz) {
		write_sz = write(fd, src, left);
		/* Error */
		if (jstr_unlikely(write_sz < 0))
			JSTR_RETURN_ERR(JSTR_RET_ERR);
	}
	if (s[sz - 1] != '\n')
		do {
			write_sz = write(fd, "\n", 1);
			if (jstr_unlikely(write_sz < 0))
				JSTR_RETURN_ERR(JSTR_RET_ERR);
		} while (write_sz != 1);
	return JSTR_RET_SUCC;
#		endif
}
#	else
;
#	endif
```

- Planned Doxygen:
```c
/** \brief jstr_io_writefilefd_len. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_io_writefile_len` (line 218)

- Kind: function

- Definition:
```c
/** MODE is used to specify the file permission when using O_CREAT.
 * Otherwise, MODE is ignored. */
JSTR_FUNC
jstr_ret_ty
/* \brief jstr_io_writefile_len. */
jstr_io_writefile_len(const char *R s, size_t sz, const char *R fname, int oflag, int mode) JSTR_NOEXCEPT
#	ifdef JSTR_IMPLEMENTATION
{
	const int fd = open(fname, oflag | O_WRONLY, mode);
	if (jstr_unlikely(fd < 0))
		JSTR_RETURN_ERR(JSTR_RET_ERR);
	if (jstr_chk(jstr_io_writefilefd_len(s, sz, fd))) {
		close(fd);
		JSTR_RETURN_ERR(JSTR_RET_ERR);
	}
	if (jstr_unlikely(close(fd)))
		JSTR_RETURN_ERR(JSTR_RET_ERR);
	return JSTR_RET_SUCC;
}
#	else
;
#	endif
```

- Planned Doxygen:
```c
/** \brief jstr_io_writefile_len. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_io_fwritefilefp_len` (line 241)

- Kind: function

- Definition:
```c
/* \brief jstr_ret_ty. */
JSTR_FUNC
jstr_ret_ty
/* \brief jstr_io_fwritefilefp_len. */
jstr_io_fwritefilefp_len(const char *R s, size_t sz, FILE *fp) JSTR_NOEXCEPT
#	ifdef JSTR_IMPLEMENTATION
{
	if (jstr_unlikely(sz == 0))
		return JSTR_RET_SUCC;
	if (jstr_unlikely(jstr_io_fwrite(s, 1, sz, fp) != sz))
		JSTR_RETURN_ERR(JSTR_RET_ERR);
	if (s[sz - 1] != '\n' && jstr_io_putc('\n', fp) == EOF)
		JSTR_RETURN_ERR(JSTR_RET_ERR);
	return JSTR_RET_SUCC;
}
#	else
;
#	endif
```

- Planned Doxygen:
```c
/** \brief jstr_io_fwritefilefp_len. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_io_fwritefile_len` (line 260)

- Kind: function

- Definition:
```c
/* \brief jstr_ret_ty. */
JSTR_FUNC
jstr_ret_ty
/* \brief jstr_io_fwritefile_len. */
jstr_io_fwritefile_len(const char *R s, size_t sz, const char *R fname, const char *R modes) JSTR_NOEXCEPT
#	ifdef JSTR_IMPLEMENTATION
{
	FILE *R fp = fopen(fname, modes);
	if (jstr_nullchk(fp))
		JSTR_RETURN_ERR(JSTR_RET_ERR);
	if (jstr_unlikely(jstr_io_fwritefilefp_len(s, sz, fp))) {
		fclose(fp);
		JSTR_RETURN_ERR(JSTR_RET_ERR);
	}
	if (jstr_unlikely(fclose(fp)))
		JSTR_RETURN_ERR(JSTR_RET_ERR);
	return JSTR_RET_SUCC;
}
#	else
;
#	endif
```

- Planned Doxygen:
```c
/** \brief jstr_io_fwritefile_len. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_io_readfilefd_len` (line 282)

- Kind: function

- Definition:
```c
/* \brief jstr_ret_ty. */
JSTR_FUNC
jstr_ret_ty
/* \brief jstr_io_readfilefd_len. */
jstr_io_readfilefd_len(char *R *R s, size_t *R sz, size_t *R cap, int fd, size_t file_size) JSTR_NOEXCEPT
#	ifdef JSTR_IMPLEMENTATION
{
	if (jstr_chk(jstr_reserve(s, sz, cap, file_size + 1)))
		JSTR_RETURN_ERR(JSTR_RET_ERR);
	char *dst = *s;
	size_t left = file_size;
	ssize_t read_sz;
	for (; left; dst += read_sz, left -= (size_t)read_sz) {
		read_sz = read(fd, dst, left);
		/* Error */
		if (jstr_unlikely(read_sz < 0))
			JSTR_RETURN_ERR(JSTR_RET_ERR);
		/* EOF */
		if (jstr_unlikely(read_sz == 0))
			JSTR_RETURN_ERR(JSTR_RET_ERR);
	}
	*(*s + file_size) = '\0';
	*sz = file_size;
	return JSTR_RET_SUCC;
}
#	else
;
#	endif
```

- Planned Doxygen:
```c
/** \brief jstr_io_readfilefd_len. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_io_readfilefd` (line 311)

- Kind: function

- Definition:
```c
/* \brief jstr_ret_ty. */
JSTR_FUNC
jstr_ret_ty
/* \brief jstr_io_readfilefd. */
jstr_io_readfilefd(char *R *R s, size_t *R sz, size_t *R cap, int fd, struct stat *st) JSTR_NOEXCEPT
#	ifdef JSTR_IMPLEMENTATION
{
	if (jstr_unlikely(fstat(fd, st)))
		JSTR_RETURN_ERR(JSTR_RET_ERR);
	return jstr_io_readfilefd_len(s, sz, cap, fd, (size_t)st->st_size);
}
#	else
;
#	endif
```

- Planned Doxygen:
```c
/** \brief jstr_io_readfilefd. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_io_freadfilefp_len` (line 326)

- Kind: function

- Definition:
```c
/* \brief jstr_ret_ty. */
JSTR_FUNC
jstr_ret_ty
/* \brief jstr_io_freadfilefp_len. */
jstr_io_freadfilefp_len(char *R *R s, size_t *R sz, size_t *R cap, FILE *fp, size_t file_size) JSTR_NOEXCEPT
#	ifdef JSTR_IMPLEMENTATION
{
	if (jstr_chk(jstr_reserve(s, sz, cap, file_size + 1)))
		JSTR_RETURN_ERR(JSTR_RET_ERR);
	if (jstr_unlikely(file_size != (size_t)jstr_io_fread(*s, 1, file_size, fp)))
		JSTR_RETURN_ERR(JSTR_RET_ERR);
	*(*s + file_size) = '\0';
	*sz = file_size;
	return JSTR_RET_SUCC;
}
#	else
;
#	endif
```

- Planned Doxygen:
```c
/** \brief jstr_io_freadfilefp_len. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_io_freadfilefp` (line 345)

- Kind: function

- Definition:
```c
/* \brief jstr_ret_ty. */
JSTR_FUNC
jstr_ret_ty
/* \brief jstr_io_freadfilefp. */
jstr_io_freadfilefp(char *R *R s, size_t *R sz, size_t *R cap, const char *R fname, FILE *fp, struct stat *st) JSTR_NOEXCEPT
#	ifdef JSTR_IMPLEMENTATION
{
#		if JSTR_HAVE_FILENO
	const int fd = jstr_io_fileno(fp);
	if (jstr_unlikely(fd < 0))
		JSTR_RETURN_ERR(JSTR_RET_ERR);
	if (jstr_unlikely(fstat(fd, st)))
		JSTR_RETURN_ERR(JSTR_RET_ERR);
#		else
	if (jstr_unlikely(stat(fname, st)))
		JSTR_RETURN_ERR(JSTR_RET_ERR);
#		endif
	return jstr_io_freadfilefp_len(s, sz, cap, fp, (size_t)st->st_size);
	(void)fname;
}
#	else
;
#	endif
```

- Planned Doxygen:
```c
/** \brief jstr_io_freadfilefp. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_io_freadfile_len` (line 369)

- Kind: function

- Definition:
```c
/* \brief jstr_ret_ty. */
JSTR_FUNC
jstr_ret_ty
/* \brief jstr_io_freadfile_len. */
jstr_io_freadfile_len(char *R *R s, size_t *R sz, size_t *R cap, const char *R fname, const char *R modes, const size_t file_size) JSTR_NOEXCEPT
#	ifdef JSTR_IMPLEMENTATION
{
	FILE *fp = fopen(fname, modes);
	if (jstr_nullchk(fp))
		JSTR_RETURN_ERR(JSTR_RET_ERR);
	if (jstr_chk(jstr_io_freadfilefp_len(s, sz, cap, fp, (size_t)file_size))) {
		fclose(fp);
		JSTR_RETURN_ERR(JSTR_RET_ERR);
	}
	if (jstr_unlikely(fclose(fp)))
		JSTR_RETURN_ERR(JSTR_RET_ERR);
	return JSTR_RET_SUCC;
}
#	else
;
#	endif
```

- Planned Doxygen:
```c
/** \brief jstr_io_freadfile_len. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_io_freadfile` (line 391)

- Kind: function

- Definition:
```c
/* \brief jstr_ret_ty. */
JSTR_FUNC
jstr_ret_ty
/* \brief jstr_io_freadfile. */
jstr_io_freadfile(char *R *R s, size_t *R sz, size_t *R cap, const char *R fname, const char *R modes, struct stat *st) JSTR_NOEXCEPT
#	ifdef JSTR_IMPLEMENTATION
{
	FILE *fp = fopen(fname, modes);
	if (jstr_nullchk(fp))
		JSTR_RETURN_ERR(JSTR_RET_ERR);
#		if JSTR_HAVE_FILENO
	int fd;
	fd = jstr_io_fileno(fp);
	if (jstr_unlikely(fd < 0)) {
		fclose(fp);
		JSTR_RETURN_ERR(JSTR_RET_ERR);
	}
	if (jstr_unlikely(fstat(fd, st))) {
		fclose(fp);
		JSTR_RETURN_ERR(JSTR_RET_ERR);
	}
#		else
	if (jstr_unlikely(stat(fname, st))) {
		fclose(fp);
		JSTR_RETURN_ERR(JSTR_RET_ERR);
	}
#		endif
	if (jstr_chk(jstr_io_freadfilefp_len(s, sz, cap, fp, (size_t)st->st_size))) {
		fclose(fp);
		JSTR_RETURN_ERR(JSTR_RET_ERR);
	}
	if (jstr_unlikely(fclose(fp)))
		JSTR_RETURN_ERR(JSTR_RET_ERR);
	return JSTR_RET_SUCC;
}
#	else
;
#	endif
```

- Planned Doxygen:
```c
/** \brief jstr_io_freadfile. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_io_readfile_len` (line 430)

- Kind: function

- Definition:
```c
/* \brief jstr_ret_ty. */
JSTR_FUNC
jstr_ret_ty
/* \brief jstr_io_readfile_len. */
jstr_io_readfile_len(char *R *R s, size_t *R sz, size_t *R cap, const char *R fname, int oflag, size_t file_size) JSTR_NOEXCEPT
#	ifdef JSTR_IMPLEMENTATION
{
	const int fd = open(fname, oflag | O_RDONLY);
	if (jstr_unlikely(fd < 0))
		JSTR_RETURN_ERR(JSTR_RET_ERR);
	if (jstr_chk(jstr_io_readfilefd_len(s, sz, cap, fd, file_size))) {
		close(fd);
		JSTR_RETURN_ERR(JSTR_RET_ERR);
	}
	if (jstr_unlikely(close(fd)))
		JSTR_RETURN_ERR(JSTR_RET_ERR);
	return JSTR_RET_SUCC;
}
#	else
;
#	endif
```

- Planned Doxygen:
```c
/** \brief jstr_io_readfile_len. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_io_readfile` (line 452)

- Kind: function

- Definition:
```c
/** Return value:
 * JSTR_RET_ERR on error.
 * Otherwise, JSTR_RET_SUCC. */
JSTR_FUNC
jstr_ret_ty
/* \brief jstr_io_readfile. */
jstr_io_readfile(char *R *R s, size_t *R sz, size_t *R cap, const char *R fname, int oflag) JSTR_NOEXCEPT
#	ifdef JSTR_IMPLEMENTATION
{
	int fd = open(fname, oflag | O_RDONLY);
	if (jstr_unlikely(fd < 0))
		JSTR_RETURN_ERR(JSTR_RET_ERR);
#		if JSTR_HAVE_PREAD
	const off_t file_size = lseek(fd, 0, SEEK_END);
	if (jstr_unlikely(file_size < 0)) {
		close(fd);
		JSTR_RETURN_ERR(JSTR_RET_ERR);
	}
	if (jstr_chk(jstr_reserve(s, sz, cap, (size_t)file_size + 1))) {
		close(fd);
		JSTR_RETURN_ERR(JSTR_RET_ERR);
	}
	char *dst = *s;
	size_t off = 0;
	size_t left = (size_t)file_size;
	ssize_t read_sz;
	for (; left; dst += read_sz, left -= (size_t)read_sz, off += (long unsigned int)read_sz) {
		read_sz = pread(fd, dst, left, (ssize_t)off);
		/* Error */
		if (jstr_unlikely(read_sz < 0)) {
			close(fd);
			JSTR_RETURN_ERR(JSTR_RET_ERR);
		}
		/* EOF */
		if (jstr_unlikely(read_sz == 0)) {
			close(fd);
			JSTR_RETURN_ERR(JSTR_RET_ERR);
		}
	}
	if (jstr_unlikely(close(fd) < 0))
		JSTR_RETURN_ERR(JSTR_RET_ERR);
	*(*s + file_size) = '\0';
	*sz = (size_t)file_size;
	return JSTR_RET_SUCC;
#		else
	struct stat st;
	if (jstr_unlikely(fstat(fd, &st))) {
		close(fd);
		JSTR_RETURN_ERR(JSTR_RET_ERR);
	}
	if (jstr_chk(jstr_io_readfilefd_len(s, sz, cap, fd, (size_t)st.st_size))) {
		close(fd);
		JSTR_RETURN_ERR(JSTR_RET_ERR);
	}
	if (jstr_unlikely(close(fd) < 0))
		JSTR_RETURN_ERR(JSTR_RET_ERR);
	return JSTR_RET_SUCC;
#		endif
}
#	else
;
#	endif
```

- Planned Doxygen:
```c
/** \brief jstr_io_readfile. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_io_expandtildefirst_len_unsafe_p` (line 515)

- Kind: function

- Definition:
```c
/* Expand ~/some_dir to /home/username/some_dir,
 * ~ being the first character.
 * Assume that S has enough space.
 * Return value:
 * ptr to '\0' in S.
 * NULL on error. */
JSTR_FUNC
char *
jstr_io_expandtildefirst_len_unsafe_p(char *s, size_t sz) JSTR_NOEXCEPT
#	ifdef JSTR_IMPLEMENTATION
{
	if (*s != '~')
		return s + sz;
	const char *home = getenv("HOME");
	if (jstr_nullchk(home))
		JSTR_RETURN_ERR_P(NULL);
	const size_t len = strlen(home);
	const size_t remaining = strlen(s + 1) + 1;
/* \brief jstr_strmove_len. */
	jstr_strmove_len(s + len, s + 1, remaining);
	memcpy(s, home, len);
	return s + len + remaining - 1;
}
#	else
;
#	endif
```

- Planned Doxygen:
```c
/** \brief jstr_io_expandtildefirst_len_unsafe_p. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_io_expandtildefirst` (line 542)

- Kind: function

- Definition:
```c
/* Expand ~/some_dir to /home/username/some_dir,
 * ~ being the first character.
 * Return value:
 * ptr to '\0' in S.
 * NULL on error. */
JSTR_FUNC
jstr_ret_ty
/* \brief jstr_io_expandtildefirst. */
jstr_io_expandtildefirst(char *R *R s, size_t *R sz, size_t *R cap) JSTR_NOEXCEPT
#	ifdef JSTR_IMPLEMENTATION
{
	if (**s != '~')
		return JSTR_RET_SUCC;
	const char *home = getenv("HOME");
	if (jstr_nullchk(home))
		JSTR_RETURN_ERR(JSTR_RET_ERR);
	const size_t len = strlen(home);
	if (jstr_chk(jstr_reserve(s, sz, cap, *sz + len + 1)))
		JSTR_RETURN_ERR(JSTR_RET_ERR);
/* \brief jstr_strmove_len. */
	jstr_strmove_len(*s + len, *s + 1, JSTR_DIFF(*s + *sz, *s + 1));
	memcpy(*s, home, len);
	*sz += len;
	return JSTR_RET_SUCC;
}
#	else
;
#	endif
```

- Planned Doxygen:
```c
/** \brief jstr_io_expandtildefirst. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_io_readsystem` (line 573)

- Kind: function

- Definition:
```c
/* \brief jstr_ret_ty. */
JSTR_FUNC
jstr_ret_ty
/* \brief jstr_io_readsystem. */
jstr_io_readsystem(char *R *R s, size_t *R sz, size_t *R cap, const char *R cmd) JSTR_NOEXCEPT
#		ifdef JSTR_IMPLEMENTATION
{
	enum { MINBUF = JSTR_PAGE_SIZE };
	FILE *fp = popen(cmd, "r");
	if (jstr_nullchk(fp))
		JSTR_RETURN_ERR(JSTR_RET_ERR);
	char buf[MINBUF];
	size_t read_sz = jstr_io_fread(buf, 1, sizeof(buf), fp);
	if (jstr_unlikely(read_sz == 0)) {
		pclose(fp);
		JSTR_RETURN_ERR(JSTR_RET_ERR);
	}
	const size_t initialsz = (size_t)read_sz == sizeof(buf) ? read_sz * JSTR_GROWTH : read_sz + 1;
	if (jstr_chk(jstr_reserve(s, sz, cap, initialsz))) {
		pclose(fp);
		JSTR_RETURN_ERR(JSTR_RET_ERR);
	}
	memcpy(*s, buf, read_sz);
	*sz = read_sz;
	if (jstr_unlikely(read_sz == MINBUF)) {
		size_t requested_sz;
		for (;;) {
			requested_sz = *cap - *sz;
			read_sz = jstr_io_fread(*s + *sz, 1, requested_sz, fp);
			if (jstr_unlikely(read_sz == (size_t)-1)) {
				pclose(fp);
				JSTR_RETURN_ERR(JSTR_RET_ERR);
			}
			*sz += read_sz;
			if (read_sz < requested_sz) {
				/* EOF */
				if (feof(fp))
					break;
				if (jstr_unlikely(ferror(fp))) {
					clearerr(fp);
					pclose(fp);
					JSTR_RETURN_ERR(JSTR_RET_ERR);
				}
			}
			if (*sz == *cap)
				if (jstr_chk(jstr_reserveexactalways(s, sz, cap, (size_t)(*cap * JSTR_GROWTH)))) {
					pclose(fp);
					JSTR_RETURN_ERR(JSTR_RET_ERR);
				}
		}
	}
	*(*s + *sz) = '\0';
	if (jstr_unlikely(pclose(fp) < 0))
		JSTR_RETURN_ERR(JSTR_RET_ERR);
	return JSTR_RET_SUCC;
}
#		else
;
#		endif
```

- Planned Doxygen:
```c
/** \brief jstr_io_readsystem. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_io_readstdin` (line 635)

- Kind: function

- Definition:
```c
/* \brief jstr_ret_ty. */
JSTR_FUNC
jstr_ret_ty
/* \brief jstr_io_readstdin. */
jstr_io_readstdin(char *R *R s, size_t *R sz, size_t *R cap) JSTR_NOEXCEPT
#	ifdef JSTR_IMPLEMENTATION
{
	char buf[BUFSIZ];
	ssize_t read_sz = read(STDIN_FILENO, buf, sizeof(buf));
	if (jstr_unlikely(read_sz == (ssize_t)-1))
		JSTR_RETURN_ERR(JSTR_RET_ERR);
	const size_t initialsz = (size_t)(read_sz == sizeof(buf) ? read_sz * JSTR_GROWTH : read_sz + 1);
	if (jstr_chk(jstr_reserve(s, sz, cap, (size_t)initialsz)))
		JSTR_RETURN_ERR(JSTR_RET_ERR);
	memcpy(*s, buf, (size_t)read_sz);
	*sz = (size_t)read_sz;
	if (jstr_unlikely(read_sz == BUFSIZ)) {
		ssize_t requested_sz;
		for (;;) {
			requested_sz = (ssize_t)(*cap - *sz);
			read_sz = read(STDIN_FILENO, *s + *sz, (size_t)requested_sz);
			if (jstr_unlikely(read_sz == (ssize_t)-1))
				JSTR_RETURN_ERR(JSTR_RET_ERR);
			*sz += (size_t)read_sz;
			if (read_sz < requested_sz)
				break;
			if (*sz == *cap)
				if (jstr_chk(jstr_reserveexactalways(s, sz, cap, (size_t)(*cap * JSTR_GROWTH))))
					JSTR_RETURN_ERR(JSTR_RET_ERR);
		}
	}
	*(*s + *sz) = '\0';
	return JSTR_RET_SUCC;
}
#	else
;
#	endif
```

- Planned Doxygen:
```c
/** \brief jstr_io_readstdin. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_io_appendpath_len_p` (line 673)

- Kind: function

- Definition:
```c
/* \brief jstr_io_appendpath_len_p. */
JSTR_FUNC_RET_NONNULL
char *
jstr_io_appendpath_len_p(char *R path, size_t sz, const char *R fname, size_t fname_len) JSTR_NOEXCEPT
#	ifdef JSTR_IMPLEMENTATION
{
	*(path + sz) = '/';
/* \brief jstr_strcpy_len. */
	jstr_strcpy_len(path + sz + 1, fname, fname_len);
	return path + sz + 1 + fname_len;
}
#	else
;
#	endif
```

- Planned Doxygen:
```c
/** \brief jstr_io_appendpath_len_p. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_io_appendpath_p` (line 688)

- Kind: function

- Definition:
```c
/* \brief jstr_io_appendpath_p. */
JSTR_FUNC_RET_NONNULL
char *
jstr_io_appendpath_p(char *R path, size_t sz, const char *R fname) JSTR_NOEXCEPT
#	ifdef JSTR_IMPLEMENTATION
{
	*(path + sz) = '/';
	return jstr_stpcpy(path + sz + 1, fname);
}
#	else
;
#	endif
```

- Planned Doxygen:
```c
/** \brief jstr_io_appendpath_p. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_io_appendpath_len` (line 701)

- Kind: function

- Definition:
```c
/* \brief jstr_ret_ty. */
JSTR_FUNC
jstr_ret_ty
/* \brief jstr_io_appendpath_len. */
jstr_io_appendpath_len(char *R *R s, size_t *R sz, size_t *R cap, const char *R fname, size_t fname_len) JSTR_NOEXCEPT
#	ifdef JSTR_IMPLEMENTATION
{
	if (jstr_chk(jstr_reserve(s, sz, cap, *sz + fname_len + 2)))
		JSTR_RETURN_ERR(JSTR_RET_ERR);
	*sz = JSTR_DIFF(jstr_io_appendpath_len_p(*s, *sz, fname, fname_len), *s);
	return JSTR_RET_SUCC;
}
#	else
;
#	endif
```

- Planned Doxygen:
```c
/** \brief jstr_io_appendpath_len. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_internal_io_ftw_len` (line 972)

- Kind: function

- Definition:
```c
/** We try to avoid stat when d_type is available, and avoid constructing the
 * full path when we can use *_at functions. */
JSTR_FUNC_MAY_NULL
JSTR_NONNULL((1))
int
jstr_internal_io_ftw_len(struct jstr_internal_io_ftw_data *a, jstr_io_path_size_ty dirpath_len, int dirfd) JSTR_NOEXCEPT
#	ifdef JSTR_IMPLEMENTATION
{
	(void)dirfd;
	DIR *dp = OPENDIR(dirfd, a->ftw.dirpath);
	if (jstr_nullchk(dp)) {
#	if USE_ATFILE
		close(dirfd);
#	endif
		if (NONFATAL_ERR()) {
			if (FLAG(JSTR_IO_FTW_REG))
				if (!FLAG(JSTR_IO_FTW_DIR))
					return JSTR_RET_SUCC;
			if (a->func_match && a->func_match(a->ftw.dirpath, a->ftw.dirpath_len, a->func_match_args))
				return JSTR_RET_SUCC;
			a->ftw.dirpath_len = dirpath_len;
			a->func(&a->ftw, a->func_args);
			return JSTR_RET_SUCC;
		}
		JSTR_RETURN_ERR(JSTR_RET_ERR);
	}
	int tmp;
	while ((a->ftw.ep = readdir(dp))) {
		/* Ignore hidden files. */
		if (FLAG(JSTR_IO_FTW_NOHIDDEN)) {
			if (a->ftw.ep->d_name[0] == '.')
				goto next_entry;
			/* Ignore "." and "..". */
		} else {
			if (a->ftw.ep->d_name[0] == '.' && (a->ftw.ep->d_name[1] == '\0' || (a->ftw.ep->d_name[1] == '.' && a->ftw.ep->d_name[2] == '\0')))
				goto next_entry;
		}
		/* Stop processing if DIRPATH is longer than PATH_MAX.
		   If we don't have d_namlen, try to estimate the length. */
#		if JSTR_HAVE_DIRENT_D_NAMLEN
		if (jstr_unlikely(dirpath_len + JSTR_DIRENT_D_EXACT_NAMLEN(a->ftw.ep) >= JSTR_IO_PATH_MAX)) {
			errno = ENAMETOOLONG;
			closedir(dp);
			JSTR_RETURN_ERR(JSTR_RET_ERR);
		}
#		else
		if (jstr_unlikely(dirpath_len >= JSTR_IO_PATH_MAX - JSTR_IO_NAME_MAX) && jstr_unlikely(dirpath_len + JSTR_DIRENT_D_EXACT_NAMLEN(a->ftw.ep) >= JSTR_IO_PATH_MAX)) {
			errno = ENAMETOOLONG;
			closedir(dp);
			JSTR_RETURN_ERR(JSTR_RET_ERR);
		}
#		endif
		/* We must stat to get the type if we don't have d_type. */
#		if !JSTR_HAVE_DIRENT_D_TYPE
		/* We must construct the full path for stat if we
		 * don't have *_at functions. */
		if (!USE_ATFILE)
			FILL_PATH_ALWAYS(a->ftw.dirpath_len, (char *)a->ftw.dirpath, dirpath_len, a->ftw.ep);
		STAT_DO((struct stat *)a->ftw.st,
		        dirfd,
		        a->ftw.ep,
		        a->ftw.dirpath,
		        /* If stat fails. */
		        if (FLAG(JSTR_IO_FTW_DIR | JSTR_IO_FTW_REG)) goto next_entry;
		        else goto func;);
#		endif
		if (IS_REG(a->ftw.ep, a->ftw.st))
			goto reg;
		if (IS_DIR(a->ftw.ep, a->ftw.st))
			goto dir;
		/* If true, ignore other types of files. */
		if (FLAG(JSTR_IO_FTW_DIR | JSTR_IO_FTW_REG))
			goto next_entry;
		goto do_reg;
reg:
		if (FLAG(JSTR_IO_FTW_DIR))
			if (!(FLAG(JSTR_IO_FTW_REG)))
				goto next_entry;
do_reg:
		if (a->func_match) {
			if (FLAG(JSTR_IO_FTW_MATCHPATH)) {
				/* FILL_PATH will construct the full path if
				 * either *_at functions or d_type aren't
				 * available. */
				FILL_PATH(a->ftw.dirpath_len, (char *)a->ftw.dirpath, dirpath_len, a->ftw.ep);
				if (a->func_match(a->ftw.dirpath, a->ftw.dirpath_len, a->func_match_args))
					goto next_entry;
			} else {
				const size_t fname_len = JSTR_DIRENT_D_EXACT_NAMLEN(a->ftw.ep);
				if (a->func_match(a->ftw.ep->d_name, fname_len, a->func_match_args))
					goto next_entry;
				/* We haven't constructed the full path since we
				 * have *_at functions. */
				if (USE_ATFILE)
					a->ftw.dirpath_len = jstr_io_appendpath_len_p((char *)a->ftw.dirpath, dirpath_len, a->ftw.ep->d_name, fname_len) - a->ftw.dirpath;
			}
		} else {
			/* Construct the full path when needed. If we don't have
			 * *_at functions, we have already constructed it and
			 * this will be a no-op. */
			FILL_PATH(a->ftw.dirpath_len, (char *)a->ftw.dirpath, dirpath_len, a->ftw.ep);
		}
		if (FLAG(JSTR_IO_FTW_STATREG)) {
			/* We must stat. */
			if (IS_REG(a->ftw.ep, a->ftw.st))
				STAT((struct stat *)a->ftw.st, dirfd, a->ftw.ep, a->ftw.dirpath);
			/* Only the st_mode is guaranteed to be initialized.
			 * This is so that we can avoid the stat when d_type is
			 * available. */
			else
				STAT_MODE((struct stat *)a->ftw.st, a->ftw.ep);
		} else {
			/* If the NOSTAT flag is passed, only guarantee st_mode. */
			STAT_OR_MODE((struct stat *)a->ftw.st, dirfd, a->ftw.ep, a->ftw.dirpath);
		}
func:
		tmp = a->func(&a->ftw, a->func_args);
		/* ACTIONRETVAL according to glibc ftw. */
		if (FLAG(JSTR_IO_FTW_ACTIONRETVAL)) {
			if (tmp == JSTR_IO_FTW_RET_CONTINUE || tmp == JSTR_IO_FTW_RET_SKIP_SUBTREE) {
				goto next_entry;
			} else if (tmp == JSTR_IO_FTW_RET_SKIP_SIBLINGS) {
				break;
			} else /* tmp == RET_STOP (== JSTR_RET_SUCC == 0) */ {
				/* RET_STOP and JSTR_RET_SUCC are both 0, so the stop
				 * cannot travel through the return value. Record it in
				 * the shared walk data instead. */
				a->action_stop = 1;
				closedir(dp);
				return JSTR_RET_SUCC;
			}
		} else {
			if (jstr_chk(tmp)) {
				closedir(dp);
				JSTR_RETURN_ERR(JSTR_RET_ERR);
			}
		}
		goto next_entry;
dir:
		/* Go to next entry if we don't traverse subdirectories and
		 * don't need to call FUNC on directories. */
		if (FLAG(JSTR_IO_FTW_NOSUBDIR) && FLAG(JSTR_IO_FTW_REG) && !FLAG(JSTR_IO_FTW_DIR))
			goto next_entry;
		FILL_PATH(a->ftw.dirpath_len, (char *)a->ftw.dirpath, dirpath_len, a->ftw.ep);
		if (FLAG(JSTR_IO_FTW_STATREG))
			STAT_MODE(a->ftw.st, a->ftw.ep);
		else
			STAT_OR_MODE(a->ftw.st, dirfd, a->ftw.ep, a->ftw.dirpath);
		/* Don't call FUNC on directory if we don't need to. */
		if (FLAG(JSTR_IO_FTW_REG) && !FLAG(JSTR_IO_FTW_DIR))
			goto skip_fn;
		tmp = a->func(&a->ftw, a->func_args);
		if (FLAG(JSTR_IO_FTW_ACTIONRETVAL)) {
			if (tmp == JSTR_IO_FTW_RET_CONTINUE) {
				/* Recurse into this directory. */
				goto skip_fn;
			} else if (tmp == JSTR_IO_FTW_RET_SKIP_SUBTREE) {
				/* Don't recurse, but keep processing siblings. */
				goto next_entry;
			} else if (tmp == JSTR_IO_FTW_RET_SKIP_SIBLINGS) {
				/* Don't recurse; abort sibling iteration. */
				break;
			} else /* tmp == RET_STOP (== JSTR_RET_SUCC == 0) */ {
				a->action_stop = 1;
				closedir(dp);
				return JSTR_RET_SUCC;
			}
		} else {
			if (jstr_chk(tmp)) {
				closedir(dp);
				JSTR_RETURN_ERR(JSTR_RET_ERR);
			}
		}
skip_fn:
		/* Don't traverse subdirectories when we don't need to. */
		if (FLAG(JSTR_IO_FTW_NOSUBDIR))
			goto next_entry;
		/* If we have *_at functions, open d_name to get the fd.
		 * Otherwise, no-op. */
		int filefd = -1;
		(void)filefd;
		OPENAT(filefd, dirfd, a->ftw.ep->d_name, O_RDONLY | JSTR_INTERNAL_IO_O_DIRECTORY, goto next_entry);
		tmp = jstr_internal_io_ftw_len(a, a->ftw.dirpath_len, filefd);
		if (FLAG(JSTR_IO_FTW_ACTIONRETVAL)) {
			if (jstr_unlikely(a->action_stop)) {
				closedir(dp);
				return JSTR_RET_SUCC;
			}
		} else {
			if (jstr_chk(tmp)) {
				closedir(dp);
				JSTR_RETURN_ERR(JSTR_RET_ERR);
			}
		}
next_entry:;
	}
	closedir(dp);
	return JSTR_RET_SUCC;
}
#	else
;
#	endif
```

- Planned Doxygen:
```c
/** \brief jstr_internal_io_ftw_len. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_io_ftw_len` (line 1191)

- Kind: function

- Definition:
```c
/** Call FUNC on files found recursively where FUNC_MATCH returns 0.
 * If FUNC_MATCH is NULL, it behaves as if it matches.
 * If FUNC returns JSTR_RET_ERR, stop processing.
 * Return value:
 * JSTR_RET_ERR on error.
 * JSTR_RET_SUCC on success or non-fatal errors (EACCES or ENOENT) encountered
 * on some entries. JSTR_RET_STOP if FUNC returns RET_STOP and
 * JSTR_IO_FTW_ACTIONRETVAL is used. or the return value of FUNC if DIRPATH is
 * not a directory and FUNC is executed. If a non-fatal error is encountered,
 * continue processing other entries. */
JSTR_FUNC_MAY_NULL
JSTR_NONNULL((1))
JSTR_NONNULL((4))
int
jstr_io_ftw_len(const char *R dirpath, jstr_io_path_size_ty dirpath_len, jstr_io_ftw_func_ty func, const void *func_args, int jstr_io_ftw_flags, jstr_io_ftw_func_match_ty func_match, const void *func_match_args) JSTR_NOEXCEPT
#	ifdef JSTR_IMPLEMENTATION
{
	if (jstr_unlikely(dirpath_len == 0)) {
		errno = ENOENT;
		JSTR_RETURN_ERR(JSTR_RET_ERR);
	}
	if (jstr_unlikely(dirpath_len >= JSTR_IO_PATH_MAX)) {
		errno = ENAMETOOLONG;
		JSTR_RETURN_ERR(JSTR_RET_ERR);
	}
	/* Don't copy trailing // to FULPATH. */
	for (; dirpath_len != 1 && dirpath[dirpath_len - 1] == '/'; --dirpath_len) {}
	char fulpath[JSTR_IO_PATH_MAX];
/* \brief jstr_strcpy_len. */
	jstr_strcpy_len(fulpath, dirpath, dirpath_len);
	int dirfd = -1;
	(void)dirfd;
	OPEN(dirfd, fulpath, O_RDONLY, JSTR_RETURN_ERR(JSTR_RET_ERR));
	struct stat st;
	struct jstr_internal_io_ftw_data data;
	data.ftw.dirpath = fulpath;
	data.ftw.st = &st;
	data.ftw.ep = NULL;
	/* This will avoid things like //some/path if DIRPATH is /. */
	if (jstr_unlikely(dirpath_len == 1) && jstr_unlikely(*dirpath == '/')) {
		data.ftw.dirpath_len = 0;
		goto ftw;
	}
	data.ftw.dirpath_len = dirpath_len;
#		if USE_ATFILE
	if (jstr_unlikely(fstat(dirfd, &st))) {
		CLOSE(dirfd, );
		JSTR_RETURN_ERR(JSTR_RET_ERR);
	}
#		else
	if (jstr_unlikely(stat(fulpath, &st)))
		JSTR_RETURN_ERR(JSTR_RET_ERR);
#		endif
	/* If DIRPATH is a directory, call FUNC on directory when needed and
	 * call ftw. */
	if (jstr_likely(S_ISDIR(data.ftw.st->st_mode))) {
ftw:;
		if (FLAG(JSTR_IO_FTW_REG))
			if (!FLAG(JSTR_IO_FTW_DIR))
				goto file;
		int tmp;
		tmp = func(&data.ftw, func_args);
		if (FLAG(JSTR_IO_FTW_ACTIONRETVAL)) {
			if (tmp == JSTR_IO_FTW_RET_STOP) {
				CLOSE(dirfd, );
				return (jstr_ret_ty)tmp;
			}
			/* SKIP_SUBTREE/SKIP_SIBLINGS at root mean continue
			 * (no parent/siblings to skip, recursion hasn't started) */
			if (jstr_unlikely(tmp != JSTR_IO_FTW_RET_CONTINUE &&
					 tmp != JSTR_IO_FTW_RET_SKIP_SUBTREE &&
					 tmp != JSTR_IO_FTW_RET_SKIP_SIBLINGS)) {
				CLOSE(dirfd, );
				JSTR_RETURN_ERR(JSTR_RET_ERR);
			}
		} else {
			if (jstr_chk(tmp)) {
				CLOSE(dirfd, );
				JSTR_RETURN_ERR(JSTR_RET_ERR);
			}
		}
file:;
		data.func = func;
		data.func_args = func_args;
		data.func_match = func_match;
		data.ftw_flags = jstr_io_ftw_flags;
		data.func_match_args = func_match_args;
		data.action_stop = 0;
		tmp = jstr_internal_io_ftw_len(&data, dirpath_len, dirfd);
		return tmp;
	}
	/* DIRPATH is not a directory. */
	CLOSE(dirfd, JSTR_RETURN_ERR(JSTR_RET_ERR));
	if (FLAG(JSTR_IO_FTW_REG))
		if (jstr_unlikely(!S_ISREG(data.ftw.st->st_mode)))
			return JSTR_RET_SUCC;
	if (func_match) {
		if (FLAG(JSTR_IO_FTW_MATCHPATH)) {
			if (func_match(fulpath, dirpath_len, func_match_args))
				return JSTR_RET_SUCC;
		} else {
			dirpath = (char *)jstr_memrchr(fulpath, '/', dirpath_len);
			const char *end = (char *)dirpath + dirpath_len;
			if (dirpath) {
				if (*++dirpath && func_match(dirpath, end - dirpath, func_match_args))
					return JSTR_RET_SUCC;
			} else {
				if (func_match(fulpath, dirpath_len, func_match_args))
					return JSTR_RET_SUCC;
			}
		}
	}
	return (jstr_ret_ty)func(&data.ftw, func_args);
}
#	else
;
#	endif
```

- Planned Doxygen:
```c
/** \brief jstr_io_ftw_len. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


## include/itoa.h


### Macros


#### `JSTR_ITOA_H` (line 6)

- Kind: macro

- Definition:
```c
#	define JSTR_ITOA_H 1
```

- Existing comment:
```c
/* \brief Macro JSTR_ITOA_H. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_ITOA_H. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_IMPLEMENTATION` (line 21)

- Kind: macro

- Definition:
```c
#		define JSTR_IMPLEMENTATION 1
```

- Planned Doxygen:
```c
/** \brief JSTR_IMPLEMENTATION. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `R` (line 24)

- Kind: macro

- Definition:
```c
#	define R JSTR_RESTRICT
```

- Planned Doxygen:
```c
/** \brief R. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_INTERNAL_DEFINE_ITOA_COUNTUDIGITS` (line 43)

- Kind: macro

- Definition:
```c
#	define JSTR_INTERNAL_DEFINE_ITOA_COUNTUDIGITS(T, name, is_thousep)                                       \
		JSTR_FUNC                                                                                         \
		static size_t jstr_internal_itoa_countudigits_##name(T number, unsigned int base)                 \
		JSTR_NOEXCEPT                                                                                     \
		{                                                                                                 \
			size_t bits = (size_t)sizeof(T) * (size_t)CHAR_BIT;                                       \
			size_t l2;                                                                                \
			size_t dmax;                                                                              \
			(void)number;                                                                             \
			switch (base) {                                                                           \
			case 2: l2 = 1; break;                                                                    \
			case 8: l2 = 3; break;                                                                    \
			case 10: l2 = 3; break;                                                                   \
			case 16: l2 = 4; break;                                                                   \
			default:                                                                                  \
				l2 = 0;                                                                           \
				while ((((size_t)1 << (l2 + 1)) <= (size_t)base) && (l2 < bits)) ++l2;            \
				if (jstr_unlikely(l2 == 0)) l2 = 1;                                               \
				break;                                                                            \
			}                                                                                         \
			dmax = bits / l2 + 1;                                                                     \
			return dmax + (is_thousep ? dmax / 3 : 0);                                                \
		}
```

- Existing comment:
```c
/* \brief Macro JSTR_INTERNAL_DEFINE_ITOA_COUNTUDIGITS. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_INTERNAL_DEFINE_ITOA_COUNTUDIGITS. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `LOOP_BASE` (line 86)

- Kind: macro

- Definition:
```c
#		define LOOP_BASE(base)                                          \
			do                                                        \
				*buf++ = jstr_internal_itoa_digit(number % base); \
			while ((number /= base) != 0);                            \
			break
```

- Planned Doxygen:
```c
/** \brief LOOP_BASE. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_INTERNAL_ULLTOA` (line 140)

- Kind: macro

- Definition:
```c
#	define JSTR_INTERNAL_ULLTOA(type, name, u)                                         \
		/* Return value:                                                          \
		   ptr to '\0' after the last digit in the DEST string. */ \
		JSTR_FUNC                                                                   \
		JSTR_ATTR_RETURNS_NONNULL                                                   \
		static char *jstr_##name##_p(type number, char *R buf, unsigned int base)   \
		JSTR_NOEXCEPT                                                               \
		{                                                                           \
			return jstr_##u##lltoa_p(number, buf, base);                        \
		}
```

- Existing comment:
```c
/* \brief Generate a thin wrapper delegating to jstr_*lltoa_p. */
```

- Planned Doxygen:
```c
/** \brief Generate a thin wrapper delegating to jstr_*lltoa_p. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `CONV` (line 168)

- Kind: macro

- Definition:
```c
#		define CONV(base)                                        \
			c = (int)jstr_internal_itoa_digit(number % base); \
			loop = number /= base;                            \
			break
```

- Planned Doxygen:
```c
/** \brief CONV. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_INTERNAL_ULLTOA_SEP` (line 231)

- Kind: macro

- Definition:
```c
#	define JSTR_INTERNAL_ULLTOA_SEP(type, name, u)                                                             \
		/* Convert number to string with thousand separator.                                              \
		   Return value:                                                                                  \
		   ptr to '\0' after the last digit in the DEST string. */ \
		JSTR_FUNC                                                                                           \
		JSTR_ATTR_RETURNS_NONNULL                                                                           \
		static char *jstr_##name##_thousep_p(type number, char *R buf, unsigned int base, char separator)   \
		JSTR_NOEXCEPT                                                                                       \
		{                                                                                                   \
			return jstr_##u##lltoa_thousep_p(number, buf, base, separator);                             \
		}
```

- Existing comment:
```c
/* \brief Generate a thin wrapper delegating to jstr_*lltoa_thousep_p. */
```

- Planned Doxygen:
```c
/** \brief Generate a thin wrapper delegating to jstr_*lltoa_thousep_p. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_INTERNAL_itoa_chk_base` (line 251)

- Kind: macro

- Definition:
```c
#		define JSTR_INTERNAL_itoa_chk_base(base)                          \
			do {                                                        \
				if (jstr_unlikely((base) < 2 || (base) > 36))       \
					JSTR_RETURN_ERR(JSTR_RET_ERR);              \
			} while (0)
```

- Planned Doxygen:
```c
/** \brief JSTR_INTERNAL_itoa_chk_base. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_INTERNAL_DEFINE_UTOA_SAFE` (line 257)

- Kind: macro

- Definition:
```c
#		define JSTR_INTERNAL_DEFINE_UTOA_SAFE(T, name)                                                                         \
			JSTR_FUNC                                                                                                       \
			jstr_ret_ty jstr_##name(char *R *R s, size_t *R sz, size_t *R cap, T number, unsigned int base) JSTR_NOEXCEPT   \
			{                                                                                                               \
				JSTR_INTERNAL_itoa_chk_base(base);                                                                      \
				if (jstr_chk(jstr_reserve(s, sz, cap, *sz + jstr_internal_itoa_countudigits_##name(number, base) + 1))) \
					JSTR_RETURN_ERR(JSTR_RET_ERR);                                                                            \
				*sz = JSTR_DIFF(jstr_##name##_p(number, *s + *sz, base), *s);                                           \
				return JSTR_RET_SUCC;                                                                                   \
			}
```

- Existing comment:
```c
/* \brief Generate a jstr_utoa-style safe (growing) converter for an unsigned type. */
```

- Planned Doxygen:
```c
/** \brief Generate a jstr_utoa-style safe (growing) converter for an unsigned type. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_INTERNAL_DEFINE_UTOA_SAFE` (line 269)

- Kind: macro

- Definition:
```c
#		define JSTR_INTERNAL_DEFINE_UTOA_SAFE(T, name) \
			JSTR_FUNC                               \
			jstr_ret_ty jstr_##name(char *R *R s, size_t *R sz, size_t *R cap, T number, unsigned int base) JSTR_NOEXCEPT;
```

- Existing comment:
```c
/* \brief Declaration of a jstr_utoa-style safe (growing) converter for an unsigned type. */
```

- Planned Doxygen:
```c
/** \brief Declaration of a jstr_utoa-style safe (growing) converter for an unsigned type. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_INTERNAL_DEFINE_ITOA_SAFE` (line 282)

- Kind: macro

- Definition:
```c
#		define JSTR_INTERNAL_DEFINE_ITOA_SAFE(T, name, func_name)                                                                                                                      \
			JSTR_FUNC                                                                                                                                                               \
			jstr_ret_ty jstr_##name(char *R *R s, size_t *R sz, size_t *R cap, T number, unsigned int base) JSTR_NOEXCEPT                                                    \
			{                                                                                                                                                                       \
				JSTR_INTERNAL_itoa_chk_base(base);                                                                                                                              \
				if (jstr_chk(jstr_reserve(s, sz, cap, *sz + jstr_internal_itoa_countudigits_##func_name((number < 0) ? ((unsigned T)0 - (unsigned T)number) : (unsigned T)number, base) + 1))) \
					JSTR_RETURN_ERR(JSTR_RET_ERR);                                                                                                                                    \
				*sz = JSTR_DIFF(jstr_##name##_p(number, *s + *sz, base), *s);                                                                                                   \
				return JSTR_RET_SUCC;                                                                                                                                           \
			}
```

- Existing comment:
```c
/* \brief Generate a jstr_itoa-style safe (growing) converter for a signed type. */
```

- Planned Doxygen:
```c
/** \brief Generate a jstr_itoa-style safe (growing) converter for a signed type. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_INTERNAL_DEFINE_ITOA_SAFE` (line 294)

- Kind: macro

- Definition:
```c
#		define JSTR_INTERNAL_DEFINE_ITOA_SAFE(T, name, func_name) \
			JSTR_FUNC                                          \
			jstr_ret_ty jstr_##name(char *R *R s, size_t *R sz, size_t *R cap, T number, unsigned int base) JSTR_NOEXCEPT;
```

- Existing comment:
```c
/* \brief Declaration of a jstr_itoa-style safe (growing) converter for a signed type. */
```

- Planned Doxygen:
```c
/** \brief Declaration of a jstr_itoa-style safe (growing) converter for a signed type. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_INTERNAL_DEFINE_UTOA_THOUSEP_SAFE` (line 307)

- Kind: macro

- Definition:
```c
#		define JSTR_INTERNAL_DEFINE_UTOA_THOUSEP_SAFE(T, name)                                                                                      \
			JSTR_FUNC                                                                                                                            \
			jstr_ret_ty jstr_##name(char *R *R s, size_t *R sz, size_t *R cap, T number, unsigned int base, char separator) JSTR_NOEXCEPT \
			{                                                                                                                                    \
				JSTR_INTERNAL_itoa_chk_base(base);                                                                                           \
				if (jstr_chk(jstr_reserve(s, sz, cap, *sz + jstr_internal_itoa_countudigits_##name(number, base) + 1)))                      \
					JSTR_RETURN_ERR(JSTR_RET_ERR);                                                                                                 \
				*sz = JSTR_DIFF(jstr_##name##_p(number, *s + *sz, base, separator), *s);                                                     \
				return JSTR_RET_SUCC;                                                                                                        \
			}
```

- Existing comment:
```c
/* \brief Generate a jstr_utoa_thousep-style safe converter for an unsigned type. */
```

- Planned Doxygen:
```c
/** \brief Generate a jstr_utoa_thousep-style safe converter for an unsigned type. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_INTERNAL_DEFINE_UTOA_THOUSEP_SAFE` (line 319)

- Kind: macro

- Definition:
```c
#		define JSTR_INTERNAL_DEFINE_UTOA_THOUSEP_SAFE(T, name) \
			JSTR_FUNC                                       \
			jstr_ret_ty jstr_##name(char *R *R s, size_t *R sz, size_t *R cap, T number, unsigned int base, char separator) JSTR_NOEXCEPT;
```

- Existing comment:
```c
/* \brief Declaration of a jstr_utoa_thousep-style safe converter for an unsigned type. */
```

- Planned Doxygen:
```c
/** \brief Declaration of a jstr_utoa_thousep-style safe converter for an unsigned type. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_INTERNAL_DEFINE_ITOA_THOUSEP_SAFE` (line 332)

- Kind: macro

- Definition:
```c
#		define JSTR_INTERNAL_DEFINE_ITOA_THOUSEP_SAFE(T, name, func_name)                                                                                                              \
			JSTR_FUNC                                                                                                                                                               \
			jstr_ret_ty jstr_##name(char *R *R s, size_t *R sz, size_t *R cap, T number, unsigned int base, char separator) JSTR_NOEXCEPT                                    \
			{                                                                                                                                                                       \
				JSTR_INTERNAL_itoa_chk_base(base);                                                                                                                              \
				if (jstr_chk(jstr_reserve(s, sz, cap, *sz + jstr_internal_itoa_countudigits_##func_name((number < 0) ? ((unsigned T)0 - (unsigned T)number) : (unsigned T)number, base) + 1))) \
					JSTR_RETURN_ERR(JSTR_RET_ERR);                                                                                                                                    \
				*sz = JSTR_DIFF(jstr_##name##_p(number, *s + *sz, base, separator), *s);                                                                                        \
				return JSTR_RET_SUCC;                                                                                                                                           \
			}
```

- Existing comment:
```c
/* \brief Generate a jstr_itoa_thousep-style safe converter for a signed type. */
```

- Planned Doxygen:
```c
/** \brief Generate a jstr_itoa_thousep-style safe converter for a signed type. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_INTERNAL_DEFINE_ITOA_THOUSEP_SAFE` (line 344)

- Kind: macro

- Definition:
```c
#		define JSTR_INTERNAL_DEFINE_ITOA_THOUSEP_SAFE(T, name, func_name) \
			JSTR_FUNC                                                  \
			jstr_ret_ty jstr_##name(char *R *R s, size_t *R sz, size_t *R cap, T number, unsigned int base, char separator) JSTR_NOEXCEPT;
```

- Existing comment:
```c
/* \brief Declaration of a jstr_itoa_thousep-style safe converter for a signed type. */
```

- Planned Doxygen:
```c
/** \brief Declaration of a jstr_itoa_thousep-style safe converter for a signed type. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_INTERNAL_DEFINE_ATOU` (line 358)

- Kind: macro

- Definition:
```c
#		define JSTR_INTERNAL_DEFINE_ATOU(T, func_name)                                   \
			JSTR_FUNC                                                                 \
			T jstr_##func_name##_len(const char *R s, size_t sz) JSTR_NOEXCEPT \
			{                                                                         \
				if (jstr_unlikely(sz == 0))                                       \
					return 0;                                                 \
				T n = (T)(*s++ - '0');                                            \
				while (--sz)                                                      \
					n = (n * 10) + (T)(*s++ - '0');                           \
				return n;                                                         \
			}
```

- Existing comment:
```c
/* \brief Generate an atou-style parser (unsigned) over a fixed length. */
```

- Planned Doxygen:
```c
/** \brief Generate an atou-style parser (unsigned) over a fixed length. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_INTERNAL_DEFINE_ATOU` (line 371)

- Kind: macro

- Definition:
```c
#		define JSTR_INTERNAL_DEFINE_ATOU(T, func_name) \
			JSTR_FUNC                               \
			T jstr_##func_name##_len(const char *R s, size_t sz) JSTR_NOEXCEPT;
```

- Existing comment:
```c
/* \brief Declaration of an atou-style parser (unsigned) over a fixed length. */
```

- Planned Doxygen:
```c
/** \brief Declaration of an atou-style parser (unsigned) over a fixed length. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_INTERNAL_DEFINE_ATOI` (line 384)

- Kind: macro

- Definition:
```c
#		define JSTR_INTERNAL_DEFINE_ATOI(T, func_name)                                   \
			JSTR_FUNC                                                                 \
			T jstr_##func_name##_len(const char *R s, size_t sz) JSTR_NOEXCEPT \
			{                                                                         \
				if (jstr_unlikely(sz == 0))                                       \
					return 0;                                                 \
				T n;                                                              \
				if (*s == '-') {                                                  \
					if (jstr_unlikely(sz == 1))                               \
						return 0;                                         \
					--sz;                                                     \
					n = -(*s++ - '0');                                        \
				} else {                                                          \
					n = (T)(*s++ - '0');                                      \
				}                                                                 \
				while (--sz)                                                      \
					n = (n * 10) + (T)(*s++ - '0');                           \
				return n;                                                         \
			}
```

- Existing comment:
```c
/* \brief Generate an atoi-style parser (signed) over a fixed length. */
```

- Planned Doxygen:
```c
/** \brief Generate an atoi-style parser (signed) over a fixed length. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_INTERNAL_DEFINE_ATOI` (line 405)

- Kind: macro

- Definition:
```c
#		define JSTR_INTERNAL_DEFINE_ATOI(T, func_name) \
			JSTR_FUNC                               \
			T jstr_##func_name##_len(const char *R s, size_t sz) JSTR_NOEXCEPT;
```

- Existing comment:
```c
/* \brief Declaration of an atoi-style parser (signed) over a fixed length. */
```

- Planned Doxygen:
```c
/** \brief Declaration of an atoi-style parser (signed) over a fixed length. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


### Types


### Functions


#### `jstr_internal_itoa_digit` (line 28)

- Kind: function

- Definition:
```c
/* \brief Render a digit 0..base-1 (base<=36) as a lowercase alphanumeric char. */
/* Render digit D (0..base-1, base <= 36) as a lowercase alnum char. */
JSTR_FUNC
static char
jstr_internal_itoa_digit(unsigned long long d) JSTR_NOEXCEPT
{
	return (char)((d < 10) ? '0' + (int)d : 'a' + (int)d - 10);
}
```

- Planned Doxygen:
```c
/** \brief jstr_internal_itoa_digit. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_unlikely` (line 37)

- Kind: function

- Definition:
```c
/* \brief Generate a digit-count helper for an unsigned type. */
/* Maximum digit count for T in BASE (worst case value), plus thousand
 * separator slots when IS_THOUSEP. NUMBER is unused; kept so call sites
 * can pass the value through unchanged.
 * digits_max = ceil(bits / log2(base)) is upper-bounded by bits/floor_log2(base) + 1. */
/* \brief Macro JSTR_INTERNAL_DEFINE_ITOA_COUNTUDIGITS. */
#	define JSTR_INTERNAL_DEFINE_ITOA_COUNTUDIGITS(T, name, is_thousep)                                       \
		JSTR_FUNC                                                                                         \
		static size_t jstr_internal_itoa_countudigits_##name(T number, unsigned int base)                 \
		JSTR_NOEXCEPT                                                                                     \
		{                                                                                                 \
			size_t bits = (size_t)sizeof(T) * (size_t)CHAR_BIT;                                       \
			size_t l2;                                                                                \
			size_t dmax;                                                                              \
			(void)number;                                                                             \
			switch (base) {                                                                           \
			case 2: l2 = 1; break;                                                                    \
			case 8: l2 = 3; break;                                                                    \
			case 10: l2 = 3; break;                                                                   \
			case 16: l2 = 4; break;                                                                   \
			default:                                                                                  \
				l2 = 0;                                                                           \
				while ((((size_t)1 << (l2 + 1)) <= (size_t)base) && (l2 < bits)) ++l2;            \
				if (jstr_unlikely(l2 == 0)) l2 = 1;                                               \
				break;                                                                            \
			}                                                                                         \
			dmax = bits / l2 + 1;                                                                     \
			return dmax + (is_thousep ? dmax / 3 : 0);                                                \
		}
```

- Planned Doxygen:
```c
/** \brief jstr_unlikely. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_ulltoa_p` (line 77)

- Kind: function

- Definition:
```c
/* \brief Render an unsigned long long in base 2..36; return pointer to NUL. */
/* Return value:
 * ptr to '\0' after the last digit in the DEST string. */
JSTR_FUNC
JSTR_ATTR_RETURNS_NONNULL
char *
jstr_ulltoa_p(unsigned long long number, char *R buf, unsigned int base) JSTR_NOEXCEPT
#	ifdef JSTR_IMPLEMENTATION
{
#		define LOOP_BASE(base)                                          \
			do                                                        \
				*buf++ = jstr_internal_itoa_digit(number % base); \
			while ((number /= base) != 0);                            \
			break
	char *start = buf;
	switch (base) {
	case 10:
		if (number <= 9) {
			*buf = number + '0';
			*(buf + 1) = '\0';
			return buf + 1;
		}
		LOOP_BASE(10);
	case 16: LOOP_BASE(16);
	case 2: LOOP_BASE(2);
	case 8: LOOP_BASE(8);
	default: LOOP_BASE(base);
	}
	char *end = buf;
	*buf-- = '\0';
	int c;
	for (; start < buf;) {
		c = *start;
		*start++ = *buf;
		*buf-- = c;
	}
	return (char *)end;
#		undef LOOP_BASE
}
#	else
;
#	endif
```

- Planned Doxygen:
```c
/** \brief jstr_ulltoa_p. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_lltoa_p` (line 120)

- Kind: function

- Definition:
```c
/* \brief Render a signed long long in base 2..36; return pointer to NUL. */
/* Return value:
 * ptr to '\0' after the last digit in the DEST string. */
JSTR_FUNC
JSTR_ATTR_RETURNS_NONNULL
char *
jstr_lltoa_p(long long number, char *R buf, unsigned int base) JSTR_NOEXCEPT
#	ifdef JSTR_IMPLEMENTATION
{
	if (number < 0) {
		number = (long long)-(unsigned long long)number;
		*buf++ = '-';
	}
	return jstr_ulltoa_p((unsigned long long)number, buf, base);
}
#	else
;
#	endif
```

- Planned Doxygen:
```c
/** \brief jstr_lltoa_p. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_ulltoa_thousep_p` (line 158)

- Kind: function

- Definition:
```c
/* \brief Render unsigned long long with thousand separators; return pointer to NUL. */
/* Convert number to string with thousand separator.
 * Return value:
 * ptr to '\0' after the last digit in the DEST string. */
JSTR_FUNC
JSTR_ATTR_RETURNS_NONNULL
char *
jstr_ulltoa_thousep_p(unsigned long long number, char *R buf, unsigned int base, char separator) JSTR_NOEXCEPT
#	ifdef JSTR_IMPLEMENTATION
{
#		define CONV(base)                                        \
			c = (int)jstr_internal_itoa_digit(number % base); \
			loop = number /= base;                            \
			break
	if (number <= 999)
		return jstr_ulltoa_p(number, buf, base);
	char *start = buf;
	int n = 0;
	int c;
	for (unsigned long long loop;;) {
		switch (base) {
		case 10: CONV(10);
		case 16: CONV(16);
		case 2: CONV(2);
		case 8: CONV(8);
		default: CONV(base);
		}
		if (++n != 3) {
			*buf++ = c;
			if (loop == 0)
				break;
		} else {
			*buf++ = c;
			if (loop == 0)
				break;
			*buf++ = separator;
			n = 0;
		}
	}
	const char *end = buf;
	*buf-- = '\0';
	while (start < buf) {
		c = *start;
		*start++ = *buf;
		*buf-- = c;
	}
	return (char *)end;
#		undef CONV
}
#	else
;
#	endif
```

- Planned Doxygen:
```c
/** \brief jstr_ulltoa_thousep_p. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_lltoa_thousep_p` (line 211)

- Kind: function

- Definition:
```c
/* \brief Render signed long long with thousand separators; return pointer to NUL. */
/* Convert number to string with thousand separator.
 * Return value:
 * ptr to '\0' after the last digit in the DEST string. */
JSTR_FUNC
char *
jstr_lltoa_thousep_p(long long number, char *R buf, unsigned int base, char separator) JSTR_NOEXCEPT
#	ifdef JSTR_IMPLEMENTATION
{
	if (number < 0) {
		number = (long long)-(unsigned long long)number;
		*buf++ = '-';
	}
	return jstr_ulltoa_thousep_p((unsigned long long)number, buf, base, separator);
}
#	else
;
#	endif
```

- Planned Doxygen:
```c
/** \brief jstr_lltoa_thousep_p. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_unlikely` (line 250)

- Kind: function

- Definition:
```c
#	ifdef JSTR_IMPLEMENTATION
#		define JSTR_INTERNAL_itoa_chk_base(base)                          \
			do {                                                        \
				if (jstr_unlikely((base) < 2 || (base) > 36))       \
					JSTR_RETURN_ERR(JSTR_RET_ERR);              \
			} while (0)
/* \brief Generate a jstr_utoa-style safe (growing) converter for an unsigned type. */
#		define JSTR_INTERNAL_DEFINE_UTOA_SAFE(T, name)                                                                         \
			JSTR_FUNC                                                                                                       \
			jstr_ret_ty jstr_##name(char *R *R s, size_t *R sz, size_t *R cap, T number, unsigned int base) JSTR_NOEXCEPT   \
			{                                                                                                               \
				JSTR_INTERNAL_itoa_chk_base(base);                                                                      \
				if (jstr_chk(jstr_reserve(s, sz, cap, *sz + jstr_internal_itoa_countudigits_##name(number, base) + 1))) \
					JSTR_RETURN_ERR(JSTR_RET_ERR);                                                                            \
				*sz = JSTR_DIFF(jstr_##name##_p(number, *s + *sz, base), *s);                                           \
				return JSTR_RET_SUCC;                                                                                   \
			}
#	else
/* \brief Declaration of a jstr_utoa-style safe (growing) converter for an unsigned type. */
#		define JSTR_INTERNAL_DEFINE_UTOA_SAFE(T, name) \
			JSTR_FUNC                               \
			jstr_ret_ty jstr_##name(char *R *R s, size_t *R sz, size_t *R cap, T number, unsigned int base) JSTR_NOEXCEPT;
#	endif
```

- Planned Doxygen:
```c
/** \brief jstr_unlikely. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_chk` (line 280)

- Kind: function

- Definition:
```c
#	ifdef JSTR_IMPLEMENTATION
/* \brief Generate a jstr_itoa-style safe (growing) converter for a signed type. */
#		define JSTR_INTERNAL_DEFINE_ITOA_SAFE(T, name, func_name)                                                                                                                      \
			JSTR_FUNC                                                                                                                                                               \
			jstr_ret_ty jstr_##name(char *R *R s, size_t *R sz, size_t *R cap, T number, unsigned int base) JSTR_NOEXCEPT                                                    \
			{                                                                                                                                                                       \
				JSTR_INTERNAL_itoa_chk_base(base);                                                                                                                              \
				if (jstr_chk(jstr_reserve(s, sz, cap, *sz + jstr_internal_itoa_countudigits_##func_name((number < 0) ? ((unsigned T)0 - (unsigned T)number) : (unsigned T)number, base) + 1))) \
					JSTR_RETURN_ERR(JSTR_RET_ERR);                                                                                                                                    \
				*sz = JSTR_DIFF(jstr_##name##_p(number, *s + *sz, base), *s);                                                                                                   \
				return JSTR_RET_SUCC;                                                                                                                                           \
			}
#	else
/* \brief Declaration of a jstr_itoa-style safe (growing) converter for a signed type. */
#		define JSTR_INTERNAL_DEFINE_ITOA_SAFE(T, name, func_name) \
			JSTR_FUNC                                          \
			jstr_ret_ty jstr_##name(char *R *R s, size_t *R sz, size_t *R cap, T number, unsigned int base) JSTR_NOEXCEPT;
#	endif
```

- Planned Doxygen:
```c
/** \brief jstr_chk. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_chk` (line 305)

- Kind: function

- Definition:
```c
#	ifdef JSTR_IMPLEMENTATION
/* \brief Generate a jstr_utoa_thousep-style safe converter for an unsigned type. */
#		define JSTR_INTERNAL_DEFINE_UTOA_THOUSEP_SAFE(T, name)                                                                                      \
			JSTR_FUNC                                                                                                                            \
			jstr_ret_ty jstr_##name(char *R *R s, size_t *R sz, size_t *R cap, T number, unsigned int base, char separator) JSTR_NOEXCEPT \
			{                                                                                                                                    \
				JSTR_INTERNAL_itoa_chk_base(base);                                                                                           \
				if (jstr_chk(jstr_reserve(s, sz, cap, *sz + jstr_internal_itoa_countudigits_##name(number, base) + 1)))                      \
					JSTR_RETURN_ERR(JSTR_RET_ERR);                                                                                                 \
				*sz = JSTR_DIFF(jstr_##name##_p(number, *s + *sz, base, separator), *s);                                                     \
				return JSTR_RET_SUCC;                                                                                                        \
			}
#	else
/* \brief Declaration of a jstr_utoa_thousep-style safe converter for an unsigned type. */
#		define JSTR_INTERNAL_DEFINE_UTOA_THOUSEP_SAFE(T, name) \
			JSTR_FUNC                                       \
			jstr_ret_ty jstr_##name(char *R *R s, size_t *R sz, size_t *R cap, T number, unsigned int base, char separator) JSTR_NOEXCEPT;
#	endif
```

- Planned Doxygen:
```c
/** \brief jstr_chk. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_chk` (line 330)

- Kind: function

- Definition:
```c
#	ifdef JSTR_IMPLEMENTATION
/* \brief Generate a jstr_itoa_thousep-style safe converter for a signed type. */
#		define JSTR_INTERNAL_DEFINE_ITOA_THOUSEP_SAFE(T, name, func_name)                                                                                                              \
			JSTR_FUNC                                                                                                                                                               \
			jstr_ret_ty jstr_##name(char *R *R s, size_t *R sz, size_t *R cap, T number, unsigned int base, char separator) JSTR_NOEXCEPT                                    \
			{                                                                                                                                                                       \
				JSTR_INTERNAL_itoa_chk_base(base);                                                                                                                              \
				if (jstr_chk(jstr_reserve(s, sz, cap, *sz + jstr_internal_itoa_countudigits_##func_name((number < 0) ? ((unsigned T)0 - (unsigned T)number) : (unsigned T)number, base) + 1))) \
					JSTR_RETURN_ERR(JSTR_RET_ERR);                                                                                                                                    \
				*sz = JSTR_DIFF(jstr_##name##_p(number, *s + *sz, base, separator), *s);                                                                                        \
				return JSTR_RET_SUCC;                                                                                                                                           \
			}
#	else
/* \brief Declaration of a jstr_itoa_thousep-style safe converter for a signed type. */
#		define JSTR_INTERNAL_DEFINE_ITOA_THOUSEP_SAFE(T, name, func_name) \
			JSTR_FUNC                                                  \
			jstr_ret_ty jstr_##name(char *R *R s, size_t *R sz, size_t *R cap, T number, unsigned int base, char separator) JSTR_NOEXCEPT;
#	endif
```

- Planned Doxygen:
```c
/** \brief jstr_chk. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_unlikely` (line 356)

- Kind: function

- Definition:
```c
#	ifdef JSTR_IMPLEMENTATION
/* \brief Generate an atou-style parser (unsigned) over a fixed length. */
#		define JSTR_INTERNAL_DEFINE_ATOU(T, func_name)                                   \
			JSTR_FUNC                                                                 \
			T jstr_##func_name##_len(const char *R s, size_t sz) JSTR_NOEXCEPT \
			{                                                                         \
				if (jstr_unlikely(sz == 0))                                       \
					return 0;                                                 \
				T n = (T)(*s++ - '0');                                            \
				while (--sz)                                                      \
					n = (n * 10) + (T)(*s++ - '0');                           \
				return n;                                                         \
			}
#	else
/* \brief Declaration of an atou-style parser (unsigned) over a fixed length. */
#		define JSTR_INTERNAL_DEFINE_ATOU(T, func_name) \
			JSTR_FUNC                               \
			T jstr_##func_name##_len(const char *R s, size_t sz) JSTR_NOEXCEPT;
#	endif
```

- Planned Doxygen:
```c
/** \brief jstr_unlikely. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_unlikely` (line 382)

- Kind: function

- Definition:
```c
#	ifdef JSTR_IMPLEMENTATION
/* \brief Generate an atoi-style parser (signed) over a fixed length. */
#		define JSTR_INTERNAL_DEFINE_ATOI(T, func_name)                                   \
			JSTR_FUNC                                                                 \
			T jstr_##func_name##_len(const char *R s, size_t sz) JSTR_NOEXCEPT \
			{                                                                         \
				if (jstr_unlikely(sz == 0))                                       \
					return 0;                                                 \
				T n;                                                              \
				if (*s == '-') {                                                  \
					if (jstr_unlikely(sz == 1))                               \
						return 0;                                         \
					--sz;                                                     \
					n = -(*s++ - '0');                                        \
				} else {                                                          \
					n = (T)(*s++ - '0');                                      \
				}                                                                 \
				while (--sz)                                                      \
					n = (n * 10) + (T)(*s++ - '0');                           \
				return n;                                                         \
			}
#	else
/* \brief Declaration of an atoi-style parser (signed) over a fixed length. */
#		define JSTR_INTERNAL_DEFINE_ATOI(T, func_name) \
			JSTR_FUNC                               \
			T jstr_##func_name##_len(const char *R s, size_t sz) JSTR_NOEXCEPT;
#	endif
```

- Planned Doxygen:
```c
/** \brief jstr_unlikely. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


## include/jstr.h


### Macros


#### `JSTR_H` (line 6)

- Kind: macro

- Definition:
```c
#	define JSTR_H 1
```

- Existing comment:
```c
/* \brief Macro JSTR_H. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_H. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


### Types


### Functions


## include/macros-arch.h


### Macros


#### `JSTR_MACROS_ARCH_H` (line 5)

- Kind: macro

- Definition:
```c
#define JSTR_MACROS_ARCH_H 1
```

- Planned Doxygen:
```c
/** \brief JSTR_MACROS_ARCH_H. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ARCH_X86_32` (line 9)

- Kind: macro

- Definition:
```c
#	define JSTR_ARCH_X86_32 1
```

- Existing comment:
```c
/* \brief Macro JSTR_ARCH_X86_32. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_ARCH_X86_32. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ARCH_X86_64` (line 15)

- Kind: macro

- Definition:
```c
#	define JSTR_ARCH_X86_64 1
```

- Existing comment:
```c
/* \brief Macro JSTR_ARCH_X86_64. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_ARCH_X86_64. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ARCH_ARM64` (line 18)

- Kind: macro

- Definition:
```c
#	define JSTR_ARCH_ARM64 1
```

- Existing comment:
```c
/* \brief Macro JSTR_ARCH_ARM64. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_ARCH_ARM64. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ARCH_ARM` (line 23)

- Kind: macro

- Definition:
```c
#	define JSTR_ARCH_ARM 1
```

- Existing comment:
```c
/* \brief Macro JSTR_ARCH_ARM. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_ARCH_ARM. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ARCH_ARM2` (line 25)

- Kind: macro

- Definition:
```c
#		define JSTR_ARCH_ARM2 1
```

- Planned Doxygen:
```c
/** \brief JSTR_ARCH_ARM2. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ARCH_ARM3` (line 27)

- Kind: macro

- Definition:
```c
#		define JSTR_ARCH_ARM3 1
```

- Planned Doxygen:
```c
/** \brief JSTR_ARCH_ARM3. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ARCH_ARM4T` (line 29)

- Kind: macro

- Definition:
```c
#		define JSTR_ARCH_ARM4T 1
```

- Planned Doxygen:
```c
/** \brief JSTR_ARCH_ARM4T. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ARCH_ARM5` (line 33)

- Kind: macro

- Definition:
```c
#		define JSTR_ARCH_ARM5 1
```

- Planned Doxygen:
```c
/** \brief JSTR_ARCH_ARM5. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ARCH_ARM6T2` (line 35)

- Kind: macro

- Definition:
```c
#		define JSTR_ARCH_ARM6T2 1
```

- Planned Doxygen:
```c
/** \brief JSTR_ARCH_ARM6T2. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ARCH_ARM6` (line 39)

- Kind: macro

- Definition:
```c
#		define JSTR_ARCH_ARM6 1
```

- Planned Doxygen:
```c
/** \brief JSTR_ARCH_ARM6. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ARCH_ARM7` (line 43)

- Kind: macro

- Definition:
```c
#		define JSTR_ARCH_ARM7 1
```

- Planned Doxygen:
```c
/** \brief JSTR_ARCH_ARM7. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ARCH_MIPS` (line 48)

- Kind: macro

- Definition:
```c
#	define JSTR_ARCH_MIPS 1
```

- Existing comment:
```c
/* \brief Macro JSTR_ARCH_MIPS. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_ARCH_MIPS. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ARCH_SH` (line 51)

- Kind: macro

- Definition:
```c
#	define JSTR_ARCH_SH 1
```

- Existing comment:
```c
/* \brief Macro JSTR_ARCH_SH. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_ARCH_SH. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ARCH_SH1` (line 53)

- Kind: macro

- Definition:
```c
#		define JSTR_ARCH_SH1 1
```

- Planned Doxygen:
```c
/** \brief JSTR_ARCH_SH1. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ARCH_SH2` (line 55)

- Kind: macro

- Definition:
```c
#		define JSTR_ARCH_SH2 1
```

- Planned Doxygen:
```c
/** \brief JSTR_ARCH_SH2. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ARCH_SH3` (line 57)

- Kind: macro

- Definition:
```c
#		define JSTR_ARCH_SH3 1
```

- Planned Doxygen:
```c
/** \brief JSTR_ARCH_SH3. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ARCH_SH4` (line 59)

- Kind: macro

- Definition:
```c
#		define JSTR_ARCH_SH4 1
```

- Planned Doxygen:
```c
/** \brief JSTR_ARCH_SH4. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ARCH_SH5` (line 61)

- Kind: macro

- Definition:
```c
#		define JSTR_ARCH_SH5 1
```

- Planned Doxygen:
```c
/** \brief JSTR_ARCH_SH5. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ARCH_POWERPC` (line 67)

- Kind: macro

- Definition:
```c
#	define JSTR_ARCH_POWERPC 1
```

- Existing comment:
```c
/* \brief Macro JSTR_ARCH_POWERPC. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_ARCH_POWERPC. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ARCH_POWERPC64` (line 71)

- Kind: macro

- Definition:
```c
#	define JSTR_ARCH_POWERPC64 1
```

- Existing comment:
```c
/* \brief Macro JSTR_ARCH_POWERPC64. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_ARCH_POWERPC64. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ARCH_POWERPC4` (line 74)

- Kind: macro

- Definition:
```c
#	define JSTR_ARCH_POWERPC4 1
```

- Existing comment:
```c
/* \brief Macro JSTR_ARCH_POWERPC4. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_ARCH_POWERPC4. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ARCH_POWERPC5X` (line 77)

- Kind: macro

- Definition:
```c
#	define JSTR_ARCH_POWERPC5X 1
```

- Existing comment:
```c
/* \brief Macro JSTR_ARCH_POWERPC5X. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_ARCH_POWERPC5X. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ARCH_POWERPC6` (line 80)

- Kind: macro

- Definition:
```c
#	define JSTR_ARCH_POWERPC6 1
```

- Existing comment:
```c
/* \brief Macro JSTR_ARCH_POWERPC6. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_ARCH_POWERPC6. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ARCH_POWERPC7` (line 83)

- Kind: macro

- Definition:
```c
#	define JSTR_ARCH_POWERPC7 1
```

- Existing comment:
```c
/* \brief Macro JSTR_ARCH_POWERPC7. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_ARCH_POWERPC7. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ARCH_POWERPC8` (line 86)

- Kind: macro

- Definition:
```c
#	define JSTR_ARCH_POWERPC8 1
```

- Existing comment:
```c
/* \brief Macro JSTR_ARCH_POWERPC8. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_ARCH_POWERPC8. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ARCH_POWERPC9` (line 89)

- Kind: macro

- Definition:
```c
#	define JSTR_ARCH_POWERPC9 1
```

- Existing comment:
```c
/* \brief Macro JSTR_ARCH_POWERPC9. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_ARCH_POWERPC9. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ARCH_SPARC` (line 92)

- Kind: macro

- Definition:
```c
#	define JSTR_ARCH_SPARC 1
```

- Existing comment:
```c
/* \brief Macro JSTR_ARCH_SPARC. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_ARCH_SPARC. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ARCH_SPARCV8` (line 94)

- Kind: macro

- Definition:
```c
#		define JSTR_ARCH_SPARCV8 1
```

- Planned Doxygen:
```c
/** \brief JSTR_ARCH_SPARCV8. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ARCH_SPARCV9` (line 96)

- Kind: macro

- Definition:
```c
#		define JSTR_ARCH_SPARCV9 1
```

- Planned Doxygen:
```c
/** \brief JSTR_ARCH_SPARCV9. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ARCH_M68K` (line 100)

- Kind: macro

- Definition:
```c
#	define JSTR_ARCH_M68K 1
```

- Existing comment:
```c
/* \brief Macro JSTR_ARCH_M68K. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_ARCH_M68K. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ARCH_ALPHA` (line 103)

- Kind: macro

- Definition:
```c
#	define JSTR_ARCH_ALPHA 1
```

- Existing comment:
```c
/* \brief Macro JSTR_ARCH_ALPHA. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_ARCH_ALPHA. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ARCH_ALPHA` (line 105)

- Kind: macro

- Definition:
```c
#		define JSTR_ARCH_ALPHA 1
```

- Planned Doxygen:
```c
/** \brief JSTR_ARCH_ALPHA. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ARCH_HPPA` (line 111)

- Kind: macro

- Definition:
```c
#	define JSTR_ARCH_HPPA 1
```

- Existing comment:
```c
/* \brief Macro JSTR_ARCH_HPPA. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_ARCH_HPPA. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ARCH_HPPA_RISC1_0` (line 113)

- Kind: macro

- Definition:
```c
#		define JSTR_ARCH_HPPA_RISC1_0 1
```

- Planned Doxygen:
```c
/** \brief JSTR_ARCH_HPPA_RISC1_0. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ARCH_HPPA_RISC1_1` (line 115)

- Kind: macro

- Definition:
```c
#		define JSTR_ARCH_HPPA_RISC1_1 1
```

- Planned Doxygen:
```c
/** \brief JSTR_ARCH_HPPA_RISC1_1. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ARCH_HPPA_RISC2_0` (line 118)

- Kind: macro

- Definition:
```c
#		define JSTR_ARCH_HPPA_RISC2_0 1
```

- Planned Doxygen:
```c
/** \brief JSTR_ARCH_HPPA_RISC2_0. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ARCH_RISCV` (line 122)

- Kind: macro

- Definition:
```c
#	define JSTR_ARCH_RISCV 1
```

- Existing comment:
```c
/* \brief Macro JSTR_ARCH_RISCV. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_ARCH_RISCV. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ARCH_S390` (line 125)

- Kind: macro

- Definition:
```c
#	define JSTR_ARCH_S390 1
```

- Existing comment:
```c
/* \brief Macro JSTR_ARCH_S390. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_ARCH_S390. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ARCH_IA64` (line 130)

- Kind: macro

- Definition:
```c
#	define JSTR_ARCH_IA64 1
```

- Existing comment:
```c
/* \brief Macro JSTR_ARCH_IA64. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_ARCH_IA64. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ARCH_I386` (line 134)

- Kind: macro

- Definition:
```c
#	define JSTR_ARCH_I386 1
```

- Existing comment:
```c
/* \brief Macro JSTR_ARCH_I386. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_ARCH_I386. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ARCH_LOONGARCH64` (line 137)

- Kind: macro

- Definition:
```c
#	define JSTR_ARCH_LOONGARCH64 1
```

- Existing comment:
```c
/* \brief Macro JSTR_ARCH_LOONGARCH64. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_ARCH_LOONGARCH64. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ARCH_LOONGARCH` (line 140)

- Kind: macro

- Definition:
```c
#	define JSTR_ARCH_LOONGARCH 1
```

- Existing comment:
```c
/* \brief Macro JSTR_ARCH_LOONGARCH. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_ARCH_LOONGARCH. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ARCH_CSKY` (line 143)

- Kind: macro

- Definition:
```c
#	define JSTR_ARCH_CSKY 1
```

- Existing comment:
```c
/* \brief Macro JSTR_ARCH_CSKY. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_ARCH_CSKY. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ARCH_X86_32` (line 148)

- Kind: macro

- Definition:
```c
#	define JSTR_ARCH_X86_32 0
```

- Existing comment:
```c
/* \brief Macro JSTR_ARCH_X86_32. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_ARCH_X86_32. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ARCH_X86_64` (line 152)

- Kind: macro

- Definition:
```c
#	define JSTR_ARCH_X86_64 0
```

- Existing comment:
```c
/* \brief Macro JSTR_ARCH_X86_64. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_ARCH_X86_64. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ARCH_ARM64` (line 156)

- Kind: macro

- Definition:
```c
#	define JSTR_ARCH_ARM64 0
```

- Existing comment:
```c
/* \brief Macro JSTR_ARCH_ARM64. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_ARCH_ARM64. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ARCH_ARM` (line 160)

- Kind: macro

- Definition:
```c
#	define JSTR_ARCH_ARM 0
```

- Existing comment:
```c
/* \brief Macro JSTR_ARCH_ARM. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_ARCH_ARM. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ARCH_ARM2` (line 164)

- Kind: macro

- Definition:
```c
#	define JSTR_ARCH_ARM2 0
```

- Existing comment:
```c
/* \brief Macro JSTR_ARCH_ARM2. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_ARCH_ARM2. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ARCH_ARM3` (line 168)

- Kind: macro

- Definition:
```c
#	define JSTR_ARCH_ARM3 0
```

- Existing comment:
```c
/* \brief Macro JSTR_ARCH_ARM3. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_ARCH_ARM3. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ARCH_ARM4T` (line 172)

- Kind: macro

- Definition:
```c
#	define JSTR_ARCH_ARM4T 0
```

- Existing comment:
```c
/* \brief Macro JSTR_ARCH_ARM4T. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_ARCH_ARM4T. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ARCH_ARM5` (line 176)

- Kind: macro

- Definition:
```c
#	define JSTR_ARCH_ARM5 0
```

- Existing comment:
```c
/* \brief Macro JSTR_ARCH_ARM5. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_ARCH_ARM5. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ARCH_ARM6T2` (line 180)

- Kind: macro

- Definition:
```c
#	define JSTR_ARCH_ARM6T2 0
```

- Existing comment:
```c
/* \brief Macro JSTR_ARCH_ARM6T2. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_ARCH_ARM6T2. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ARCH_ARM6` (line 184)

- Kind: macro

- Definition:
```c
#	define JSTR_ARCH_ARM6 0
```

- Existing comment:
```c
/* \brief Macro JSTR_ARCH_ARM6. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_ARCH_ARM6. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ARCH_ARM7` (line 188)

- Kind: macro

- Definition:
```c
#	define JSTR_ARCH_ARM7 0
```

- Existing comment:
```c
/* \brief Macro JSTR_ARCH_ARM7. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_ARCH_ARM7. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ARCH_MIPS` (line 192)

- Kind: macro

- Definition:
```c
#	define JSTR_ARCH_MIPS 0
```

- Existing comment:
```c
/* \brief Macro JSTR_ARCH_MIPS. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_ARCH_MIPS. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ARCH_SH` (line 196)

- Kind: macro

- Definition:
```c
#	define JSTR_ARCH_SH 0
```

- Existing comment:
```c
/* \brief Macro JSTR_ARCH_SH. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_ARCH_SH. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ARCH_SH1` (line 200)

- Kind: macro

- Definition:
```c
#	define JSTR_ARCH_SH1 0
```

- Existing comment:
```c
/* \brief Macro JSTR_ARCH_SH1. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_ARCH_SH1. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ARCH_SH2` (line 204)

- Kind: macro

- Definition:
```c
#	define JSTR_ARCH_SH2 0
```

- Existing comment:
```c
/* \brief Macro JSTR_ARCH_SH2. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_ARCH_SH2. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ARCH_SH3` (line 208)

- Kind: macro

- Definition:
```c
#	define JSTR_ARCH_SH3 0
```

- Existing comment:
```c
/* \brief Macro JSTR_ARCH_SH3. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_ARCH_SH3. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ARCH_SH4` (line 212)

- Kind: macro

- Definition:
```c
#	define JSTR_ARCH_SH4 0
```

- Existing comment:
```c
/* \brief Macro JSTR_ARCH_SH4. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_ARCH_SH4. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ARCH_SH5` (line 216)

- Kind: macro

- Definition:
```c
#	define JSTR_ARCH_SH5 0
```

- Existing comment:
```c
/* \brief Macro JSTR_ARCH_SH5. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_ARCH_SH5. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ARCH_POWERPC` (line 220)

- Kind: macro

- Definition:
```c
#	define JSTR_ARCH_POWERPC 0
```

- Existing comment:
```c
/* \brief Macro JSTR_ARCH_POWERPC. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_ARCH_POWERPC. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ARCH_POWERPC64` (line 224)

- Kind: macro

- Definition:
```c
#	define JSTR_ARCH_POWERPC64 0
```

- Existing comment:
```c
/* \brief Macro JSTR_ARCH_POWERPC64. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_ARCH_POWERPC64. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ARCH_POWERPC4` (line 228)

- Kind: macro

- Definition:
```c
#	define JSTR_ARCH_POWERPC4 0
```

- Existing comment:
```c
/* \brief Macro JSTR_ARCH_POWERPC4. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_ARCH_POWERPC4. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ARCH_POWERPC5X` (line 232)

- Kind: macro

- Definition:
```c
#	define JSTR_ARCH_POWERPC5X 0
```

- Existing comment:
```c
/* \brief Macro JSTR_ARCH_POWERPC5X. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_ARCH_POWERPC5X. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ARCH_POWERPC6` (line 236)

- Kind: macro

- Definition:
```c
#	define JSTR_ARCH_POWERPC6 0
```

- Existing comment:
```c
/* \brief Macro JSTR_ARCH_POWERPC6. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_ARCH_POWERPC6. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ARCH_POWERPC7` (line 240)

- Kind: macro

- Definition:
```c
#	define JSTR_ARCH_POWERPC7 0
```

- Existing comment:
```c
/* \brief Macro JSTR_ARCH_POWERPC7. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_ARCH_POWERPC7. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ARCH_POWERPC8` (line 244)

- Kind: macro

- Definition:
```c
#	define JSTR_ARCH_POWERPC8 0
```

- Existing comment:
```c
/* \brief Macro JSTR_ARCH_POWERPC8. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_ARCH_POWERPC8. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ARCH_POWERPC9` (line 248)

- Kind: macro

- Definition:
```c
#	define JSTR_ARCH_POWERPC9 0
```

- Existing comment:
```c
/* \brief Macro JSTR_ARCH_POWERPC9. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_ARCH_POWERPC9. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ARCH_SPARC` (line 252)

- Kind: macro

- Definition:
```c
#	define JSTR_ARCH_SPARC 0
```

- Existing comment:
```c
/* \brief Macro JSTR_ARCH_SPARC. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_ARCH_SPARC. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ARCH_SPARCV8` (line 256)

- Kind: macro

- Definition:
```c
#	define JSTR_ARCH_SPARCV8 0
```

- Existing comment:
```c
/* \brief Macro JSTR_ARCH_SPARCV8. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_ARCH_SPARCV8. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ARCH_SPARCV9` (line 260)

- Kind: macro

- Definition:
```c
#	define JSTR_ARCH_SPARCV9 0
```

- Existing comment:
```c
/* \brief Macro JSTR_ARCH_SPARCV9. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_ARCH_SPARCV9. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ARCH_M68K` (line 264)

- Kind: macro

- Definition:
```c
#	define JSTR_ARCH_M68K 0
```

- Existing comment:
```c
/* \brief Macro JSTR_ARCH_M68K. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_ARCH_M68K. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ARCH_ALPHA` (line 268)

- Kind: macro

- Definition:
```c
#	define JSTR_ARCH_ALPHA 0
```

- Existing comment:
```c
/* \brief Macro JSTR_ARCH_ALPHA. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_ARCH_ALPHA. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ARCH_ALPHA` (line 272)

- Kind: macro

- Definition:
```c
#	define JSTR_ARCH_ALPHA 0
```

- Existing comment:
```c
/* \brief Macro JSTR_ARCH_ALPHA. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_ARCH_ALPHA. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ARCH_HPPA` (line 276)

- Kind: macro

- Definition:
```c
#	define JSTR_ARCH_HPPA 0
```

- Existing comment:
```c
/* \brief Macro JSTR_ARCH_HPPA. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_ARCH_HPPA. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ARCH_HPPA_RISC1_0` (line 280)

- Kind: macro

- Definition:
```c
#	define JSTR_ARCH_HPPA_RISC1_0 0
```

- Existing comment:
```c
/* \brief Macro JSTR_ARCH_HPPA_RISC1_0. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_ARCH_HPPA_RISC1_0. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ARCH_HPPA_RISC1_1` (line 284)

- Kind: macro

- Definition:
```c
#	define JSTR_ARCH_HPPA_RISC1_1 0
```

- Existing comment:
```c
/* \brief Macro JSTR_ARCH_HPPA_RISC1_1. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_ARCH_HPPA_RISC1_1. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ARCH_HPPA_RISC2_0` (line 288)

- Kind: macro

- Definition:
```c
#	define JSTR_ARCH_HPPA_RISC2_0 0
```

- Existing comment:
```c
/* \brief Macro JSTR_ARCH_HPPA_RISC2_0. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_ARCH_HPPA_RISC2_0. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ARCH_RISCV` (line 292)

- Kind: macro

- Definition:
```c
#	define JSTR_ARCH_RISCV 0
```

- Existing comment:
```c
/* \brief Macro JSTR_ARCH_RISCV. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_ARCH_RISCV. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ARCH_S390` (line 296)

- Kind: macro

- Definition:
```c
#	define JSTR_ARCH_S390 0
```

- Existing comment:
```c
/* \brief Macro JSTR_ARCH_S390. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_ARCH_S390. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ARCH_IA64` (line 300)

- Kind: macro

- Definition:
```c
#	define JSTR_ARCH_IA64 0
```

- Existing comment:
```c
/* \brief Macro JSTR_ARCH_IA64. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_ARCH_IA64. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ARCH_I386` (line 304)

- Kind: macro

- Definition:
```c
#	define JSTR_ARCH_I386 0
```

- Existing comment:
```c
/* \brief Macro JSTR_ARCH_I386. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_ARCH_I386. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ARCH_LOONGARCH64` (line 308)

- Kind: macro

- Definition:
```c
#	define JSTR_ARCH_LOONGARCH64 0
```

- Existing comment:
```c
/* \brief Macro JSTR_ARCH_LOONGARCH64. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_ARCH_LOONGARCH64. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ARCH_LOONGARCH` (line 312)

- Kind: macro

- Definition:
```c
#	define JSTR_ARCH_LOONGARCH 0
```

- Existing comment:
```c
/* \brief Macro JSTR_ARCH_LOONGARCH. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_ARCH_LOONGARCH. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ARCH_CSKY` (line 316)

- Kind: macro

- Definition:
```c
#	define JSTR_ARCH_CSKY 0
```

- Existing comment:
```c
/* \brief Macro JSTR_ARCH_CSKY. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_ARCH_CSKY. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


### Types


### Functions


## include/macros-os.h


### Macros


#### `JSTR_MACROS_OS_H` (line 5)

- Kind: macro

- Definition:
```c
#define JSTR_MACROS_OS_H 1
```

- Planned Doxygen:
```c
/** \brief JSTR_MACROS_OS_H. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_OS_LINUX` (line 9)

- Kind: macro

- Definition:
```c
#	define JSTR_OS_LINUX 1
```

- Existing comment:
```c
/* \brief Macro JSTR_OS_LINUX. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_OS_LINUX. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_OS_GNULINUX` (line 13)

- Kind: macro

- Definition:
```c
#	define JSTR_OS_GNULINUX 1
```

- Existing comment:
```c
/* \brief Macro JSTR_OS_GNULINUX. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_OS_GNULINUX. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_OS_ANDROID` (line 17)

- Kind: macro

- Definition:
```c
#	define JSTR_OS_ANDROID 1
```

- Existing comment:
```c
/* \brief Macro JSTR_OS_ANDROID. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_OS_ANDROID. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_OS_FREEBSD` (line 21)

- Kind: macro

- Definition:
```c
#	define JSTR_OS_FREEBSD 1
```

- Existing comment:
```c
/* \brief Macro JSTR_OS_FREEBSD. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_OS_FREEBSD. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_OS_NETBSD` (line 25)

- Kind: macro

- Definition:
```c
#	define JSTR_OS_NETBSD 1
```

- Existing comment:
```c
/* \brief Macro JSTR_OS_NETBSD. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_OS_NETBSD. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_OS_OPENBSD` (line 29)

- Kind: macro

- Definition:
```c
#	define JSTR_OS_OPENBSD 1
```

- Existing comment:
```c
/* \brief Macro JSTR_OS_OPENBSD. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_OS_OPENBSD. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_OS_BSDI` (line 33)

- Kind: macro

- Definition:
```c
#	define JSTR_OS_BSDI 1
```

- Existing comment:
```c
/* \brief Macro JSTR_OS_BSDI. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_OS_BSDI. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_OS_DRAGONFLYBSD` (line 37)

- Kind: macro

- Definition:
```c
#	define JSTR_OS_DRAGONFLYBSD 1
```

- Existing comment:
```c
/* \brief Macro JSTR_OS_DRAGONFLYBSD. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_OS_DRAGONFLYBSD. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_OS_AIX` (line 41)

- Kind: macro

- Definition:
```c
#	define JSTR_OS_AIX 1
```

- Existing comment:
```c
/* \brief Macro JSTR_OS_AIX. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_OS_AIX. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_OS_UTS` (line 45)

- Kind: macro

- Definition:
```c
#	define JSTR_OS_UTS 1
```

- Existing comment:
```c
/* \brief Macro JSTR_OS_UTS. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_OS_UTS. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_OS_AMIGA` (line 49)

- Kind: macro

- Definition:
```c
#	define JSTR_OS_AMIGA 1
```

- Existing comment:
```c
/* \brief Macro JSTR_OS_AMIGA. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_OS_AMIGA. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_OS_APOLLOAEGIS` (line 53)

- Kind: macro

- Definition:
```c
#	define JSTR_OS_APOLLOAEGIS 1
```

- Existing comment:
```c
/* \brief Macro JSTR_OS_APOLLOAEGIS. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_OS_APOLLOAEGIS. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_OS_APOLLODOMAIN` (line 57)

- Kind: macro

- Definition:
```c
#	define JSTR_OS_APOLLODOMAIN 1
```

- Existing comment:
```c
/* \brief Macro JSTR_OS_APOLLODOMAIN. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_OS_APOLLODOMAIN. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_OS_BE` (line 61)

- Kind: macro

- Definition:
```c
#	define JSTR_OS_BE 1
```

- Existing comment:
```c
/* \brief Macro JSTR_OS_BE. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_OS_BE. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_OS_BLUEGENE` (line 65)

- Kind: macro

- Definition:
```c
#	define JSTR_OS_BLUEGENE 1
```

- Existing comment:
```c
/* \brief Macro JSTR_OS_BLUEGENE. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_OS_BLUEGENE. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_OS_CONVEX` (line 69)

- Kind: macro

- Definition:
```c
#	define JSTR_OS_CONVEX 1
```

- Existing comment:
```c
/* \brief Macro JSTR_OS_CONVEX. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_OS_CONVEX. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_OS_DGUX` (line 73)

- Kind: macro

- Definition:
```c
#	define JSTR_OS_DGUX 1
```

- Existing comment:
```c
/* \brief Macro JSTR_OS_DGUX. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_OS_DGUX. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_OS_DYNIXPTX` (line 77)

- Kind: macro

- Definition:
```c
#	define JSTR_OS_DYNIXPTX 1
```

- Existing comment:
```c
/* \brief Macro JSTR_OS_DYNIXPTX. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_OS_DYNIXPTX. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_OS_EMX` (line 81)

- Kind: macro

- Definition:
```c
#	define JSTR_OS_EMX 1
```

- Existing comment:
```c
/* \brief Macro JSTR_OS_EMX. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_OS_EMX. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_OS_GNUHURD` (line 85)

- Kind: macro

- Definition:
```c
#	define JSTR_OS_GNUHURD 1
```

- Existing comment:
```c
/* \brief Macro JSTR_OS_GNUHURD. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_OS_GNUHURD. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_OS_GNUKFREEBSD` (line 89)

- Kind: macro

- Definition:
```c
#	define JSTR_OS_GNUKFREEBSD 1
```

- Existing comment:
```c
/* \brief Macro JSTR_OS_GNUKFREEBSD. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_OS_GNUKFREEBSD. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_OS_HIUXMPP` (line 93)

- Kind: macro

- Definition:
```c
#	define JSTR_OS_HIUXMPP 1
```

- Existing comment:
```c
/* \brief Macro JSTR_OS_HIUXMPP. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_OS_HIUXMPP. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_OS_HPUX` (line 97)

- Kind: macro

- Definition:
```c
#	define JSTR_OS_HPUX 1
```

- Existing comment:
```c
/* \brief Macro JSTR_OS_HPUX. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_OS_HPUX. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_OS_IBMOS400` (line 101)

- Kind: macro

- Definition:
```c
#	define JSTR_OS_IBMOS400 1
```

- Existing comment:
```c
/* \brief Macro JSTR_OS_IBMOS400. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_OS_IBMOS400. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_OS_IRIX` (line 105)

- Kind: macro

- Definition:
```c
#	define JSTR_OS_IRIX 1
```

- Existing comment:
```c
/* \brief Macro JSTR_OS_IRIX. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_OS_IRIX. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_OS_LYNX` (line 109)

- Kind: macro

- Definition:
```c
#	define JSTR_OS_LYNX 1
```

- Existing comment:
```c
/* \brief Macro JSTR_OS_LYNX. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_OS_LYNX. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_OS_MAC` (line 113)

- Kind: macro

- Definition:
```c
#	define JSTR_OS_MAC 1
```

- Existing comment:
```c
/* \brief Macro JSTR_OS_MAC. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_OS_MAC. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_OS_MINIX` (line 117)

- Kind: macro

- Definition:
```c
#	define JSTR_OS_MINIX 1
```

- Existing comment:
```c
/* \brief Macro JSTR_OS_MINIX. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_OS_MINIX. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_OS_MORPH` (line 121)

- Kind: macro

- Definition:
```c
#	define JSTR_OS_MORPH 1
```

- Existing comment:
```c
/* \brief Macro JSTR_OS_MORPH. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_OS_MORPH. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_OS_MPEIX` (line 125)

- Kind: macro

- Definition:
```c
#	define JSTR_OS_MPEIX 1
```

- Existing comment:
```c
/* \brief Macro JSTR_OS_MPEIX. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_OS_MPEIX. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_OS_MSDOS` (line 129)

- Kind: macro

- Definition:
```c
#	define JSTR_OS_MSDOS 1
```

- Existing comment:
```c
/* \brief Macro JSTR_OS_MSDOS. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_OS_MSDOS. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_OS_NONSTOP` (line 133)

- Kind: macro

- Definition:
```c
#	define JSTR_OS_NONSTOP 1
```

- Existing comment:
```c
/* \brief Macro JSTR_OS_NONSTOP. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_OS_NONSTOP. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_OS_OS2` (line 137)

- Kind: macro

- Definition:
```c
#	define JSTR_OS_OS2 1
```

- Existing comment:
```c
/* \brief Macro JSTR_OS_OS2. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_OS_OS2. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_OS_PALM` (line 141)

- Kind: macro

- Definition:
```c
#	define JSTR_OS_PALM 1
```

- Existing comment:
```c
/* \brief Macro JSTR_OS_PALM. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_OS_PALM. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_OS_PLAN9` (line 145)

- Kind: macro

- Definition:
```c
#	define JSTR_OS_PLAN9 1
```

- Existing comment:
```c
/* \brief Macro JSTR_OS_PLAN9. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_OS_PLAN9. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_OS_PYRAMIDDCOSX` (line 149)

- Kind: macro

- Definition:
```c
#	define JSTR_OS_PYRAMIDDCOSX 1
```

- Existing comment:
```c
/* \brief Macro JSTR_OS_PYRAMIDDCOSX. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_OS_PYRAMIDDCOSX. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_OS_QNSX` (line 153)

- Kind: macro

- Definition:
```c
#	define JSTR_OS_QNSX 1
```

- Existing comment:
```c
/* \brief Macro JSTR_OS_QNSX. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_OS_QNSX. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_OS_RELIANTUNIX` (line 157)

- Kind: macro

- Definition:
```c
#	define JSTR_OS_RELIANTUNIX 1
```

- Existing comment:
```c
/* \brief Macro JSTR_OS_RELIANTUNIX. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_OS_RELIANTUNIX. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_OS_SCOOPENSERVER` (line 161)

- Kind: macro

- Definition:
```c
#	define JSTR_OS_SCOOPENSERVER 1
```

- Existing comment:
```c
/* \brief Macro JSTR_OS_SCOOPENSERVER. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_OS_SCOOPENSERVER. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_OS_SOLARIS` (line 165)

- Kind: macro

- Definition:
```c
#	define JSTR_OS_SOLARIS 1
```

- Existing comment:
```c
/* \brief Macro JSTR_OS_SOLARIS. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_OS_SOLARIS. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_OS_SUNOS` (line 169)

- Kind: macro

- Definition:
```c
#	define JSTR_OS_SUNOS   1
```

- Existing comment:
```c
/* \brief Macro JSTR_OS_SUNOS. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_OS_SUNOS. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_OS_STRATUSVOX` (line 173)

- Kind: macro

- Definition:
```c
#	define JSTR_OS_STRATUSVOX 1
```

- Existing comment:
```c
/* \brief Macro JSTR_OS_STRATUSVOX. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_OS_STRATUSVOX. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_OS_SYLLABLE` (line 177)

- Kind: macro

- Definition:
```c
#	define JSTR_OS_SYLLABLE 1
```

- Existing comment:
```c
/* \brief Macro JSTR_OS_SYLLABLE. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_OS_SYLLABLE. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_OS_SYMBIAN` (line 181)

- Kind: macro

- Definition:
```c
#	define JSTR_OS_SYMBIAN 1
```

- Existing comment:
```c
/* \brief Macro JSTR_OS_SYMBIAN. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_OS_SYMBIAN. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_OS_TRU64OSF1` (line 185)

- Kind: macro

- Definition:
```c
#	define JSTR_OS_TRU64OSF1 1
```

- Existing comment:
```c
/* \brief Macro JSTR_OS_TRU64OSF1. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_OS_TRU64OSF1. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_OS_ULTRIX` (line 189)

- Kind: macro

- Definition:
```c
#	define JSTR_OS_ULTRIX 1
```

- Existing comment:
```c
/* \brief Macro JSTR_OS_ULTRIX. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_OS_ULTRIX. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_OS_UNIC` (line 193)

- Kind: macro

- Definition:
```c
#	define JSTR_OS_UNIC 1
```

- Existing comment:
```c
/* \brief Macro JSTR_OS_UNIC. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_OS_UNIC. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_OS_UNIXWARE` (line 197)

- Kind: macro

- Definition:
```c
#	define JSTR_OS_UNIXWARE 1
```

- Existing comment:
```c
/* \brief Macro JSTR_OS_UNIXWARE. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_OS_UNIXWARE. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_OS_VMS` (line 201)

- Kind: macro

- Definition:
```c
#	define JSTR_OS_VMS 1
```

- Existing comment:
```c
/* \brief Macro JSTR_OS_VMS. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_OS_VMS. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_OS_VXWORKS` (line 205)

- Kind: macro

- Definition:
```c
#	define JSTR_OS_VXWORKS 1
```

- Existing comment:
```c
/* \brief Macro JSTR_OS_VXWORKS. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_OS_VXWORKS. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_OS_WINDOWS` (line 209)

- Kind: macro

- Definition:
```c
#	define JSTR_OS_WINDOWS 1
```

- Existing comment:
```c
/* \brief Macro JSTR_OS_WINDOWS. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_OS_WINDOWS. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_OS_WINDOWSCE` (line 213)

- Kind: macro

- Definition:
```c
#	define JSTR_OS_WINDOWSCE 1
```

- Existing comment:
```c
/* \brief Macro JSTR_OS_WINDOWSCE. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_OS_WINDOWSCE. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_OS_WINDU` (line 217)

- Kind: macro

- Definition:
```c
#	define JSTR_OS_WINDU 1
```

- Existing comment:
```c
/* \brief Macro JSTR_OS_WINDU. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_OS_WINDU. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_OS_Z` (line 221)

- Kind: macro

- Definition:
```c
#	define JSTR_OS_Z 1
```

- Existing comment:
```c
/* \brief Macro JSTR_OS_Z. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_OS_Z. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ENV_UNIX` (line 225)

- Kind: macro

- Definition:
```c
#	define JSTR_ENV_UNIX 1
```

- Existing comment:
```c
/* \brief Macro JSTR_ENV_UNIX. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_ENV_UNIX. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ENV_BSD` (line 229)

- Kind: macro

- Definition:
```c
#	define JSTR_ENV_BSD 1
```

- Existing comment:
```c
/* \brief Macro JSTR_ENV_BSD. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_ENV_BSD. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ENV_CYGWIN` (line 233)

- Kind: macro

- Definition:
```c
#	define JSTR_ENV_CYGWIN 1
```

- Existing comment:
```c
/* \brief Macro JSTR_ENV_CYGWIN. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_ENV_CYGWIN. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ENV_INTERIX` (line 237)

- Kind: macro

- Definition:
```c
#	define JSTR_ENV_INTERIX 1
```

- Existing comment:
```c
/* \brief Macro JSTR_ENV_INTERIX. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_ENV_INTERIX. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ENV_SVR4` (line 241)

- Kind: macro

- Definition:
```c
#	define JSTR_ENV_SVR4 1
```

- Existing comment:
```c
/* \brief Macro JSTR_ENV_SVR4. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_ENV_SVR4. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ENV_UWIN` (line 245)

- Kind: macro

- Definition:
```c
#	define JSTR_ENV_UWIN 1
```

- Existing comment:
```c
/* \brief Macro JSTR_ENV_UWIN. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_ENV_UWIN. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_OS_LINUX` (line 250)

- Kind: macro

- Definition:
```c
#	define JSTR_OS_LINUX 0
```

- Existing comment:
```c
/* \brief Macro JSTR_OS_LINUX. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_OS_LINUX. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_OS_GNULINUX` (line 254)

- Kind: macro

- Definition:
```c
#	define JSTR_OS_GNULINUX 0
```

- Existing comment:
```c
/* \brief Macro JSTR_OS_GNULINUX. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_OS_GNULINUX. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_OS_ANDROID` (line 258)

- Kind: macro

- Definition:
```c
#	define JSTR_OS_ANDROID 0
```

- Existing comment:
```c
/* \brief Macro JSTR_OS_ANDROID. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_OS_ANDROID. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_OS_FREEBSD` (line 262)

- Kind: macro

- Definition:
```c
#	define JSTR_OS_FREEBSD 0
```

- Existing comment:
```c
/* \brief Macro JSTR_OS_FREEBSD. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_OS_FREEBSD. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_OS_NETBSD` (line 266)

- Kind: macro

- Definition:
```c
#	define JSTR_OS_NETBSD 0
```

- Existing comment:
```c
/* \brief Macro JSTR_OS_NETBSD. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_OS_NETBSD. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_OS_OPENBSD` (line 270)

- Kind: macro

- Definition:
```c
#	define JSTR_OS_OPENBSD 0
```

- Existing comment:
```c
/* \brief Macro JSTR_OS_OPENBSD. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_OS_OPENBSD. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_OS_BSDI` (line 274)

- Kind: macro

- Definition:
```c
#	define JSTR_OS_BSDI 0
```

- Existing comment:
```c
/* \brief Macro JSTR_OS_BSDI. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_OS_BSDI. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_OS_DRAGONFLYBSD` (line 278)

- Kind: macro

- Definition:
```c
#	define JSTR_OS_DRAGONFLYBSD 0
```

- Existing comment:
```c
/* \brief Macro JSTR_OS_DRAGONFLYBSD. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_OS_DRAGONFLYBSD. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_OS_AIX` (line 282)

- Kind: macro

- Definition:
```c
#	define JSTR_OS_AIX 0
```

- Existing comment:
```c
/* \brief Macro JSTR_OS_AIX. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_OS_AIX. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_OS_UTS` (line 286)

- Kind: macro

- Definition:
```c
#	define JSTR_OS_UTS 0
```

- Existing comment:
```c
/* \brief Macro JSTR_OS_UTS. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_OS_UTS. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_OS_AMIGA` (line 290)

- Kind: macro

- Definition:
```c
#	define JSTR_OS_AMIGA 0
```

- Existing comment:
```c
/* \brief Macro JSTR_OS_AMIGA. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_OS_AMIGA. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_OS_APOLLOAEGIS` (line 294)

- Kind: macro

- Definition:
```c
#	define JSTR_OS_APOLLOAEGIS 0
```

- Existing comment:
```c
/* \brief Macro JSTR_OS_APOLLOAEGIS. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_OS_APOLLOAEGIS. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_OS_APOLLODOMAIN` (line 298)

- Kind: macro

- Definition:
```c
#	define JSTR_OS_APOLLODOMAIN 0
```

- Existing comment:
```c
/* \brief Macro JSTR_OS_APOLLODOMAIN. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_OS_APOLLODOMAIN. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_OS_BE` (line 302)

- Kind: macro

- Definition:
```c
#	define JSTR_OS_BE 0
```

- Existing comment:
```c
/* \brief Macro JSTR_OS_BE. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_OS_BE. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_OS_BLUEGENE` (line 306)

- Kind: macro

- Definition:
```c
#	define JSTR_OS_BLUEGENE 0
```

- Existing comment:
```c
/* \brief Macro JSTR_OS_BLUEGENE. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_OS_BLUEGENE. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_OS_CONVEX` (line 310)

- Kind: macro

- Definition:
```c
#	define JSTR_OS_CONVEX 0
```

- Existing comment:
```c
/* \brief Macro JSTR_OS_CONVEX. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_OS_CONVEX. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_OS_DGUX` (line 314)

- Kind: macro

- Definition:
```c
#	define JSTR_OS_DGUX 0
```

- Existing comment:
```c
/* \brief Macro JSTR_OS_DGUX. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_OS_DGUX. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_OS_DYNIXPTX` (line 318)

- Kind: macro

- Definition:
```c
#	define JSTR_OS_DYNIXPTX 0
```

- Existing comment:
```c
/* \brief Macro JSTR_OS_DYNIXPTX. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_OS_DYNIXPTX. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_OS_EMX` (line 322)

- Kind: macro

- Definition:
```c
#	define JSTR_OS_EMX 0
```

- Existing comment:
```c
/* \brief Macro JSTR_OS_EMX. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_OS_EMX. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_OS_GNUHURD` (line 326)

- Kind: macro

- Definition:
```c
#	define JSTR_OS_GNUHURD 0
```

- Existing comment:
```c
/* \brief Macro JSTR_OS_GNUHURD. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_OS_GNUHURD. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_OS_GNUKFREEBSD` (line 330)

- Kind: macro

- Definition:
```c
#	define JSTR_OS_GNUKFREEBSD 0
```

- Existing comment:
```c
/* \brief Macro JSTR_OS_GNUKFREEBSD. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_OS_GNUKFREEBSD. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_OS_HIUXMPP` (line 334)

- Kind: macro

- Definition:
```c
#	define JSTR_OS_HIUXMPP 0
```

- Existing comment:
```c
/* \brief Macro JSTR_OS_HIUXMPP. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_OS_HIUXMPP. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_OS_HPUX` (line 338)

- Kind: macro

- Definition:
```c
#	define JSTR_OS_HPUX 0
```

- Existing comment:
```c
/* \brief Macro JSTR_OS_HPUX. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_OS_HPUX. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_OS_IBMOS400` (line 342)

- Kind: macro

- Definition:
```c
#	define JSTR_OS_IBMOS400 0
```

- Existing comment:
```c
/* \brief Macro JSTR_OS_IBMOS400. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_OS_IBMOS400. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_OS_IRIX` (line 346)

- Kind: macro

- Definition:
```c
#	define JSTR_OS_IRIX 0
```

- Existing comment:
```c
/* \brief Macro JSTR_OS_IRIX. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_OS_IRIX. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_OS_LYNX` (line 350)

- Kind: macro

- Definition:
```c
#	define JSTR_OS_LYNX 0
```

- Existing comment:
```c
/* \brief Macro JSTR_OS_LYNX. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_OS_LYNX. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_OS_MAC` (line 354)

- Kind: macro

- Definition:
```c
#	define JSTR_OS_MAC 0
```

- Existing comment:
```c
/* \brief Macro JSTR_OS_MAC. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_OS_MAC. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_OS_MINIX` (line 358)

- Kind: macro

- Definition:
```c
#	define JSTR_OS_MINIX 0
```

- Existing comment:
```c
/* \brief Macro JSTR_OS_MINIX. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_OS_MINIX. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_OS_MORPH` (line 362)

- Kind: macro

- Definition:
```c
#	define JSTR_OS_MORPH 0
```

- Existing comment:
```c
/* \brief Macro JSTR_OS_MORPH. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_OS_MORPH. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_OS_MPEIX` (line 366)

- Kind: macro

- Definition:
```c
#	define JSTR_OS_MPEIX 0
```

- Existing comment:
```c
/* \brief Macro JSTR_OS_MPEIX. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_OS_MPEIX. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_OS_MSDOS` (line 370)

- Kind: macro

- Definition:
```c
#	define JSTR_OS_MSDOS 0
```

- Existing comment:
```c
/* \brief Macro JSTR_OS_MSDOS. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_OS_MSDOS. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_OS_NONSTOP` (line 374)

- Kind: macro

- Definition:
```c
#	define JSTR_OS_NONSTOP 0
```

- Existing comment:
```c
/* \brief Macro JSTR_OS_NONSTOP. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_OS_NONSTOP. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_OS_OS2` (line 378)

- Kind: macro

- Definition:
```c
#	define JSTR_OS_OS2 0
```

- Existing comment:
```c
/* \brief Macro JSTR_OS_OS2. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_OS_OS2. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_OS_PALM` (line 382)

- Kind: macro

- Definition:
```c
#	define JSTR_OS_PALM 0
```

- Existing comment:
```c
/* \brief Macro JSTR_OS_PALM. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_OS_PALM. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_OS_PLAN9` (line 386)

- Kind: macro

- Definition:
```c
#	define JSTR_OS_PLAN9 0
```

- Existing comment:
```c
/* \brief Macro JSTR_OS_PLAN9. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_OS_PLAN9. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_OS_PYRAMIDDCOSX` (line 390)

- Kind: macro

- Definition:
```c
#	define JSTR_OS_PYRAMIDDCOSX 0
```

- Existing comment:
```c
/* \brief Macro JSTR_OS_PYRAMIDDCOSX. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_OS_PYRAMIDDCOSX. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_OS_QNSX` (line 394)

- Kind: macro

- Definition:
```c
#	define JSTR_OS_QNSX 0
```

- Existing comment:
```c
/* \brief Macro JSTR_OS_QNSX. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_OS_QNSX. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_OS_RELIANTUNIX` (line 398)

- Kind: macro

- Definition:
```c
#	define JSTR_OS_RELIANTUNIX 0
```

- Existing comment:
```c
/* \brief Macro JSTR_OS_RELIANTUNIX. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_OS_RELIANTUNIX. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_OS_SCOOPENSERVER` (line 402)

- Kind: macro

- Definition:
```c
#	define JSTR_OS_SCOOPENSERVER 0
```

- Existing comment:
```c
/* \brief Macro JSTR_OS_SCOOPENSERVER. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_OS_SCOOPENSERVER. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_OS_STRATUSVOX` (line 406)

- Kind: macro

- Definition:
```c
#	define JSTR_OS_STRATUSVOX 0
```

- Existing comment:
```c
/* \brief Macro JSTR_OS_STRATUSVOX. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_OS_STRATUSVOX. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_OS_SYLLABLE` (line 410)

- Kind: macro

- Definition:
```c
#	define JSTR_OS_SYLLABLE 0
```

- Existing comment:
```c
/* \brief Macro JSTR_OS_SYLLABLE. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_OS_SYLLABLE. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_OS_SYMBIAN` (line 414)

- Kind: macro

- Definition:
```c
#	define JSTR_OS_SYMBIAN 0
```

- Existing comment:
```c
/* \brief Macro JSTR_OS_SYMBIAN. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_OS_SYMBIAN. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_OS_TRU64OSF1` (line 418)

- Kind: macro

- Definition:
```c
#	define JSTR_OS_TRU64OSF1 0
```

- Existing comment:
```c
/* \brief Macro JSTR_OS_TRU64OSF1. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_OS_TRU64OSF1. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_OS_ULTRIX` (line 422)

- Kind: macro

- Definition:
```c
#	define JSTR_OS_ULTRIX 0
```

- Existing comment:
```c
/* \brief Macro JSTR_OS_ULTRIX. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_OS_ULTRIX. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_OS_UNIC` (line 426)

- Kind: macro

- Definition:
```c
#	define JSTR_OS_UNIC 0
```

- Existing comment:
```c
/* \brief Macro JSTR_OS_UNIC. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_OS_UNIC. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_OS_UNIXWARE` (line 430)

- Kind: macro

- Definition:
```c
#	define JSTR_OS_UNIXWARE 0
```

- Existing comment:
```c
/* \brief Macro JSTR_OS_UNIXWARE. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_OS_UNIXWARE. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_OS_VMS` (line 434)

- Kind: macro

- Definition:
```c
#	define JSTR_OS_VMS 0
```

- Existing comment:
```c
/* \brief Macro JSTR_OS_VMS. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_OS_VMS. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_OS_VXWORKS` (line 438)

- Kind: macro

- Definition:
```c
#	define JSTR_OS_VXWORKS 0
```

- Existing comment:
```c
/* \brief Macro JSTR_OS_VXWORKS. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_OS_VXWORKS. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_OS_WINDOWS` (line 442)

- Kind: macro

- Definition:
```c
#	define JSTR_OS_WINDOWS 0
```

- Existing comment:
```c
/* \brief Macro JSTR_OS_WINDOWS. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_OS_WINDOWS. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_OS_WINDOWSCE` (line 446)

- Kind: macro

- Definition:
```c
#	define JSTR_OS_WINDOWSCE 0
```

- Existing comment:
```c
/* \brief Macro JSTR_OS_WINDOWSCE. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_OS_WINDOWSCE. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_OS_WINDU` (line 450)

- Kind: macro

- Definition:
```c
#	define JSTR_OS_WINDU 0
```

- Existing comment:
```c
/* \brief Macro JSTR_OS_WINDU. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_OS_WINDU. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_OS_Z` (line 454)

- Kind: macro

- Definition:
```c
#	define JSTR_OS_Z 0
```

- Existing comment:
```c
/* \brief Macro JSTR_OS_Z. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_OS_Z. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_OS_SOLARIS` (line 458)

- Kind: macro

- Definition:
```c
#	define JSTR_OS_SOLARIS 0
```

- Existing comment:
```c
/* \brief Macro JSTR_OS_SOLARIS. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_OS_SOLARIS. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_OS_SUNOS` (line 462)

- Kind: macro

- Definition:
```c
#	define JSTR_OS_SUNOS 0
```

- Existing comment:
```c
/* \brief Macro JSTR_OS_SUNOS. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_OS_SUNOS. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ENV_UNIX` (line 467)

- Kind: macro

- Definition:
```c
#	define JSTR_ENV_UNIX 0
```

- Existing comment:
```c
/* \brief Macro JSTR_ENV_UNIX. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_ENV_UNIX. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ENV_BSD` (line 471)

- Kind: macro

- Definition:
```c
#	define JSTR_ENV_BSD 0
```

- Existing comment:
```c
/* \brief Macro JSTR_ENV_BSD. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_ENV_BSD. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ENV_CYGWIN` (line 475)

- Kind: macro

- Definition:
```c
#	define JSTR_ENV_CYGWIN 0
```

- Existing comment:
```c
/* \brief Macro JSTR_ENV_CYGWIN. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_ENV_CYGWIN. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ENV_INTERIX` (line 479)

- Kind: macro

- Definition:
```c
#	define JSTR_ENV_INTERIX 0
```

- Existing comment:
```c
/* \brief Macro JSTR_ENV_INTERIX. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_ENV_INTERIX. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ENV_SVR4` (line 483)

- Kind: macro

- Definition:
```c
#	define JSTR_ENV_SVR4 0
```

- Existing comment:
```c
/* \brief Macro JSTR_ENV_SVR4. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_ENV_SVR4. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ENV_UWIN` (line 487)

- Kind: macro

- Definition:
```c
#	define JSTR_ENV_UWIN 0
```

- Existing comment:
```c
/* \brief Macro JSTR_ENV_UWIN. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_ENV_UWIN. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


### Types


### Functions


## include/macros.h


### Macros


#### `JSTR_MACROS_H` (line 6)

- Kind: macro

- Definition:
```c
#	define JSTR_MACROS_H 1
```

- Existing comment:
```c
/* \brief Macro JSTR_MACROS_H. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_MACROS_H. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_INTERNAL_BEGIN_DECLS` (line 14)

- Kind: macro

- Definition:
```c
#		define JSTR_INTERNAL_BEGIN_DECLS extern "C" {
```

- Planned Doxygen:
```c
/** \brief JSTR_INTERNAL_BEGIN_DECLS. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_INTERNAL_END_DECLS` (line 15)

- Kind: macro

- Definition:
```c
#		define JSTR_INTERNAL_END_DECLS   }
```

- Planned Doxygen:
```c
/** \brief JSTR_INTERNAL_END_DECLS. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_INTERNAL_BEGIN_DECLS` (line 17)

- Kind: macro

- Definition:
```c
#		define JSTR_INTERNAL_BEGIN_DECLS
```

- Planned Doxygen:
```c
/** \brief JSTR_INTERNAL_BEGIN_DECLS. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_INTERNAL_END_DECLS` (line 18)

- Kind: macro

- Definition:
```c
#		define JSTR_INTERNAL_END_DECLS
```

- Planned Doxygen:
```c
/** \brief JSTR_INTERNAL_END_DECLS. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_LP64` (line 31)

- Kind: macro

- Definition:
```c
#		define JSTR_LP64 1
```

- Planned Doxygen:
```c
/** \brief JSTR_LP64. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_LP32` (line 33)

- Kind: macro

- Definition:
```c
#		define JSTR_LP32 1
```

- Planned Doxygen:
```c
/** \brief JSTR_LP32. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_LP_UNKNOWN` (line 35)

- Kind: macro

- Definition:
```c
#		define JSTR_LP_UNKNOWN 1
```

- Planned Doxygen:
```c
/** \brief JSTR_LP_UNKNOWN. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_GLIBC_PREREQ` (line 60)

- Kind: macro

- Definition:
```c
#		define JSTR_GLIBC_PREREQ(maj, min) __GLIBC_PREREQ(maj, min)
```

- Planned Doxygen:
```c
/** \brief JSTR_GLIBC_PREREQ. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_GLIBC_PREREQ` (line 62)

- Kind: macro

- Definition:
```c
#		define JSTR_GLIBC_PREREQ(maj, min) ((__GLIBC__ << 16) + __GLIBC_MINOR__ >= ((maj) << 16) + (min))
```

- Planned Doxygen:
```c
/** \brief JSTR_GLIBC_PREREQ. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_GLIBC_PREREQ` (line 64)

- Kind: macro

- Definition:
```c
#		define JSTR_GLIBC_PREREQ(maj, min) 0
```

- Planned Doxygen:
```c
/** \brief JSTR_GLIBC_PREREQ. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_GNUC_PREREQ` (line 68)

- Kind: macro

- Definition:
```c
#		define JSTR_GNUC_PREREQ(maj, min) __GNUC_PREREQ(maj, min)
```

- Planned Doxygen:
```c
/** \brief JSTR_GNUC_PREREQ. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_GNUC_PREREQ` (line 70)

- Kind: macro

- Definition:
```c
#		define JSTR_GNUC_PREREQ(maj, min) ((__GNUC__ << 16) + __GNUC_MINOR__ >= ((maj) << 16) + (min))
```

- Planned Doxygen:
```c
/** \brief JSTR_GNUC_PREREQ. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_GNUC_PREREQ` (line 72)

- Kind: macro

- Definition:
```c
#		define JSTR_GNUC_PREREQ(maj, min) (0)
```

- Planned Doxygen:
```c
/** \brief JSTR_GNUC_PREREQ. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_PANIC` (line 89)

- Kind: macro

- Definition:
```c
#		define JSTR_PANIC 1
```

- Planned Doxygen:
```c
/** \brief JSTR_PANIC. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_SWAP` (line 93)

- Kind: macro

- Definition:
```c
#	define JSTR_SWAP(T, x, y)        \
		do {                      \
			T const _TMP = x; \
			x = y;            \
			y = _TMP;         \
		} while (0)
```

- Existing comment:
```c
/* \brief Macro JSTR_SWAP. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_SWAP. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_WORD_ORDER` (line 101)

- Kind: macro

- Definition:
```c
#		define JSTR_WORD_ORDER __BYTE_ORDER
```

- Planned Doxygen:
```c
/** \brief JSTR_WORD_ORDER. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_WORD_ORDER` (line 103)

- Kind: macro

- Definition:
```c
#		define JSTR_WORD_ORDER _BYTE_ORDER
```

- Planned Doxygen:
```c
/** \brief JSTR_WORD_ORDER. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_BIG_ENDIAN` (line 107)

- Kind: macro

- Definition:
```c
#		define JSTR_BIG_ENDIAN __BIG_ENDIAN
```

- Planned Doxygen:
```c
/** \brief JSTR_BIG_ENDIAN. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_BIG_ENDIAN` (line 109)

- Kind: macro

- Definition:
```c
#		define JSTR_BIG_ENDIAN _BIG_ENDIAN
```

- Planned Doxygen:
```c
/** \brief JSTR_BIG_ENDIAN. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_LITTLE_ENDIAN` (line 113)

- Kind: macro

- Definition:
```c
#		define JSTR_LITTLE_ENDIAN __LITTLE_ENDIAN
```

- Planned Doxygen:
```c
/** \brief JSTR_LITTLE_ENDIAN. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_LITTLE_ENDIAN` (line 115)

- Kind: macro

- Definition:
```c
#		define JSTR_LITTLE_ENDIAN _LITTLE_ENDIAN
```

- Planned Doxygen:
```c
/** \brief JSTR_LITTLE_ENDIAN. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ENDIAN_BIG` (line 125)

- Kind: macro

- Definition:
```c
#			define JSTR_ENDIAN_BIG 1
```

- Planned Doxygen:
```c
/** \brief JSTR_ENDIAN_BIG. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ENDIAN_LITTLE` (line 132)

- Kind: macro

- Definition:
```c
#			define JSTR_ENDIAN_LITTLE 1
```

- Planned Doxygen:
```c
/** \brief JSTR_ENDIAN_LITTLE. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ENDIAN_UNKNOWN` (line 137)

- Kind: macro

- Definition:
```c
#		define JSTR_ENDIAN_UNKNOWN 1
```

- Planned Doxygen:
```c
/** \brief JSTR_ENDIAN_UNKNOWN. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_err` (line 141)

- Kind: macro

- Definition:
```c
#	define jstr_err(fmt, ...)    jstr_internal_err(JSTR_ASSERT_FILE, JSTR_ASSERT_LINE, JSTR_ASSERT_FUNC, fmt, __VA_ARGS__)
```

- Existing comment:
```c
/* \brief Macro jstr_err. */
```

- Planned Doxygen:
```c
/** \brief Macro jstr_err. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_errdie` (line 143)

- Kind: macro

- Definition:
```c
#	define jstr_errdie(fmt, ...) jstr_internal_errdie(JSTR_ASSERT_FILE, JSTR_ASSERT_LINE, JSTR_ASSERT_FUNC, fmt, __VA_ARGS__)
```

- Existing comment:
```c
/* \brief Macro jstr_errdie. */
```

- Planned Doxygen:
```c
/** \brief Macro jstr_errdie. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_chk` (line 146)

- Kind: macro

- Definition:
```c
#	define jstr_chk(ret)                     jstr_unlikely(ret == -1)
```

- Existing comment:
```c
/* \brief Macro jstr_chk. */
```

- Planned Doxygen:
```c
/** \brief Macro jstr_chk. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_nullchk` (line 148)

- Kind: macro

- Definition:
```c
#	define jstr_nullchk(p)                   jstr_unlikely((p) == NULL)
```

- Existing comment:
```c
/* \brief Macro jstr_nullchk. */
```

- Planned Doxygen:
```c
/** \brief Macro jstr_nullchk. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_PAGE_SIZE` (line 149)

- Kind: macro

- Definition:
```c
#define JSTR_PAGE_SIZE 4096
```

- Planned Doxygen:
```c
/** \brief JSTR_PAGE_SIZE. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ARRAY_COUNT` (line 151)

- Kind: macro

- Definition:
```c
#	define JSTR_ARRAY_COUNT(array)           (sizeof(array) / sizeof(array[0]))
```

- Existing comment:
```c
/* \brief Macro JSTR_ARRAY_COUNT. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_ARRAY_COUNT. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_INTERNAL_CONCAT_HELPER` (line 153)

- Kind: macro

- Definition:
```c
#	define JSTR_INTERNAL_CONCAT_HELPER(x, y) x##y
```

- Existing comment:
```c
/* \brief Macro JSTR_INTERNAL_CONCAT_HELPER. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_INTERNAL_CONCAT_HELPER. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_CONCAT` (line 155)

- Kind: macro

- Definition:
```c
#	define JSTR_CONCAT(x, y)                 JSTR_INTERNAL_CONCAT_HELPER(x, y)
```

- Existing comment:
```c
/* \brief Macro JSTR_CONCAT. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_CONCAT. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_STRING` (line 157)

- Kind: macro

- Definition:
```c
#	define JSTR_STRING(x)                    #x
```

- Existing comment:
```c
/* \brief Macro JSTR_STRING. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_STRING. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_MAX` (line 160)

- Kind: macro

- Definition:
```c
#	define JSTR_MAX(x, y)        (((x) > (y)) ? (x) : (y))
```

- Existing comment:
```c
/* \brief Macro JSTR_MAX. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_MAX. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_MIN` (line 162)

- Kind: macro

- Definition:
```c
#	define JSTR_MIN(x, y)        (((x) < (y)) ? (x) : (y))
```

- Existing comment:
```c
/* \brief Macro JSTR_MIN. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_MIN. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_BETWEEN` (line 164)

- Kind: macro

- Definition:
```c
#	define JSTR_BETWEEN(x, a, b) (((a) <= (x)) && ((x) <= (b)))
```

- Existing comment:
```c
/* \brief Macro JSTR_BETWEEN. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_BETWEEN. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_MIN3` (line 166)

- Kind: macro

- Definition:
```c
#	define JSTR_MIN3(x, y, z)    (((x) < (y)) ? (((x) < (z)) ? (x) : (z)) : (((y) < (z)) ? (y) : (z)))
```

- Existing comment:
```c
/* \brief Macro JSTR_MIN3. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_MIN3. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_MAX3` (line 168)

- Kind: macro

- Definition:
```c
#	define JSTR_MAX3(x, y, z)    (((x) > (y)) ? (((x) > (z)) ? (x) : (z)) : (((y) > (z)) ? (y) : (z)))
```

- Existing comment:
```c
/* \brief Macro JSTR_MAX3. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_MAX3. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_MID3` (line 170)

- Kind: macro

- Definition:
```c
#	define JSTR_MID3(x, y, z)    (((x) > (y)) ? (((x) < (z)) ? (x) : (z)) : (((y) < (z)) ? (y) : (z)))
```

- Existing comment:
```c
/* \brief Macro JSTR_MID3. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_MID3. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_IO_KB` (line 173)

- Kind: macro

- Definition:
```c
#	define JSTR_IO_KB ((size_t)1000)
```

- Existing comment:
```c
/* \brief Macro JSTR_IO_KB. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_IO_KB. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_IO_MB` (line 175)

- Kind: macro

- Definition:
```c
#	define JSTR_IO_MB (JSTR_IO_KB * JSTR_IO_KB)
```

- Existing comment:
```c
/* \brief Macro JSTR_IO_MB. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_IO_MB. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_IO_GB` (line 177)

- Kind: macro

- Definition:
```c
#	define JSTR_IO_GB (JSTR_IO_MB * JSTR_IO_KB)
```

- Existing comment:
```c
/* \brief Macro JSTR_IO_GB. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_IO_GB. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_IO_TB` (line 179)

- Kind: macro

- Definition:
```c
#	define JSTR_IO_TB (JSTR_IO_GB * JSTR_IO_KB)
```

- Existing comment:
```c
/* \brief Macro JSTR_IO_TB. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_IO_TB. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_IO_PB` (line 181)

- Kind: macro

- Definition:
```c
#	define JSTR_IO_PB (JSTR_IO_TB * JSTR_IO_KB)
```

- Existing comment:
```c
/* \brief Macro JSTR_IO_PB. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_IO_PB. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_IO_EB` (line 183)

- Kind: macro

- Definition:
```c
#	define JSTR_IO_EB (JSTR_IO_PB * JSTR_IO_KB)
```

- Existing comment:
```c
/* \brief Macro JSTR_IO_EB. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_IO_EB. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_IO_ZB` (line 185)

- Kind: macro

- Definition:
```c
#	define JSTR_IO_ZB (JSTR_IO_EB * JSTR_IO_KB)
```

- Existing comment:
```c
/* \brief Macro JSTR_IO_ZB. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_IO_ZB. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_IO_YB` (line 187)

- Kind: macro

- Definition:
```c
#	define JSTR_IO_YB (JSTR_IO_ZB * JSTR_IO_KB)
```

- Existing comment:
```c
/* \brief Macro JSTR_IO_YB. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_IO_YB. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_IO_RB` (line 189)

- Kind: macro

- Definition:
```c
#	define JSTR_IO_RB (JSTR_IO_YB * JSTR_IO_KB)
```

- Existing comment:
```c
/* \brief Macro JSTR_IO_RB. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_IO_RB. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_IO_QB` (line 191)

- Kind: macro

- Definition:
```c
#	define JSTR_IO_QB (JSTR_IO_RB * JSTR_IO_KB)
```

- Existing comment:
```c
/* \brief Macro JSTR_IO_QB. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_IO_QB. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_IO_KIB` (line 194)

- Kind: macro

- Definition:
```c
#	define JSTR_IO_KIB ((size_t)1024)
```

- Existing comment:
```c
/* \brief Macro JSTR_IO_KIB. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_IO_KIB. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_IO_MIB` (line 196)

- Kind: macro

- Definition:
```c
#	define JSTR_IO_MIB (JSTR_IO_KIB * JSTR_IO_KIB)
```

- Existing comment:
```c
/* \brief Macro JSTR_IO_MIB. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_IO_MIB. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_IO_GIB` (line 198)

- Kind: macro

- Definition:
```c
#	define JSTR_IO_GIB (JSTR_IO_MIB * JSTR_IO_KIB)
```

- Existing comment:
```c
/* \brief Macro JSTR_IO_GIB. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_IO_GIB. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_IO_TIB` (line 200)

- Kind: macro

- Definition:
```c
#	define JSTR_IO_TIB (JSTR_IO_GIB * JSTR_IO_KIB)
```

- Existing comment:
```c
/* \brief Macro JSTR_IO_TIB. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_IO_TIB. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_IO_PIB` (line 202)

- Kind: macro

- Definition:
```c
#	define JSTR_IO_PIB (JSTR_IO_TIB * JSTR_IO_KIB)
```

- Existing comment:
```c
/* \brief Macro JSTR_IO_PIB. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_IO_PIB. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_IO_EIB` (line 204)

- Kind: macro

- Definition:
```c
#	define JSTR_IO_EIB (JSTR_IO_PIB * JSTR_IO_KIB)
```

- Existing comment:
```c
/* \brief Macro JSTR_IO_EIB. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_IO_EIB. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_IO_ZIB` (line 206)

- Kind: macro

- Definition:
```c
#	define JSTR_IO_ZIB (JSTR_IO_EIB * JSTR_IO_KIB)
```

- Existing comment:
```c
/* \brief Macro JSTR_IO_ZIB. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_IO_ZIB. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_IO_YIB` (line 208)

- Kind: macro

- Definition:
```c
#	define JSTR_IO_YIB (JSTR_IO_ZIB * JSTR_IO_KIB)
```

- Existing comment:
```c
/* \brief Macro JSTR_IO_YIB. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_IO_YIB. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_IO_RIB` (line 210)

- Kind: macro

- Definition:
```c
#	define JSTR_IO_RIB (JSTR_IO_YIB * JSTR_IO_KIB)
```

- Existing comment:
```c
/* \brief Macro JSTR_IO_RIB. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_IO_RIB. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_IO_QIB` (line 212)

- Kind: macro

- Definition:
```c
#	define JSTR_IO_QIB (JSTR_IO_RIB * JSTR_IO_KIB)
```

- Existing comment:
```c
/* \brief Macro JSTR_IO_QIB. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_IO_QIB. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ALPHA_VOWEL_LOWER_STR` (line 215)

- Kind: macro

- Definition:
```c
#	define JSTR_ALPHA_VOWEL_LOWER_STR     "aiueo"
```

- Existing comment:
```c
/* \brief Macro JSTR_ALPHA_VOWEL_LOWER_STR. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_ALPHA_VOWEL_LOWER_STR. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ALPHA_VOWEL_UPPER_STR` (line 217)

- Kind: macro

- Definition:
```c
#	define JSTR_ALPHA_VOWEL_UPPER_STR     "AIUEO"
```

- Existing comment:
```c
/* \brief Macro JSTR_ALPHA_VOWEL_UPPER_STR. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_ALPHA_VOWEL_UPPER_STR. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ALPHA_CONSONANT_LOWER_STR` (line 219)

- Kind: macro

- Definition:
```c
#	define JSTR_ALPHA_CONSONANT_LOWER_STR "bcdfghjklmnpqrstvwxyz"
```

- Existing comment:
```c
/* \brief Macro JSTR_ALPHA_CONSONANT_LOWER_STR. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_ALPHA_CONSONANT_LOWER_STR. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ALPHA_CONSONANT_UPPER_STR` (line 221)

- Kind: macro

- Definition:
```c
#	define JSTR_ALPHA_CONSONANT_UPPER_STR "BCDFGHJKLMNPQRSTVWXYZ"
```

- Existing comment:
```c
/* \brief Macro JSTR_ALPHA_CONSONANT_UPPER_STR. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_ALPHA_CONSONANT_UPPER_STR. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_DIGIT_STR` (line 223)

- Kind: macro

- Definition:
```c
#	define JSTR_DIGIT_STR                 "0123456789"
```

- Existing comment:
```c
/* \brief Macro JSTR_DIGIT_STR. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_DIGIT_STR. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_SPACE_STR` (line 225)

- Kind: macro

- Definition:
```c
#	define JSTR_SPACE_STR                 " \t\n\r\f\v"
```

- Existing comment:
```c
/* \brief Macro JSTR_SPACE_STR. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_SPACE_STR. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_PUNCT_STR` (line 227)

- Kind: macro

- Definition:
```c
#	define JSTR_PUNCT_STR                 "!\"#$%&\()*+,-./:;<=>?@[\\]^_`{|}~";
```

- Existing comment:
```c
/* \brief Macro JSTR_PUNCT_STR. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_PUNCT_STR. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_XDIGIT_LOWER_STR` (line 229)

- Kind: macro

- Definition:
```c
#	define JSTR_XDIGIT_LOWER_STR          JSTR_DIGIT_STR "abcdef"
```

- Existing comment:
```c
/* \brief Macro JSTR_XDIGIT_LOWER_STR. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_XDIGIT_LOWER_STR. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_XDIGIT_UPPER_STR` (line 231)

- Kind: macro

- Definition:
```c
#	define JSTR_XDIGIT_UPPER_STR          JSTR_DIGIT_STR "ABCDEF"
```

- Existing comment:
```c
/* \brief Macro JSTR_XDIGIT_UPPER_STR. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_XDIGIT_UPPER_STR. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_XDIGIT_STR` (line 233)

- Kind: macro

- Definition:
```c
#	define JSTR_XDIGIT_STR                JSTR_DIGIT_STR "abcdefABCDEF"
```

- Existing comment:
```c
/* \brief Macro JSTR_XDIGIT_STR. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_XDIGIT_STR. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ALPHA_VOWEL_STR` (line 235)

- Kind: macro

- Definition:
```c
#	define JSTR_ALPHA_VOWEL_STR           JSTR_ALPHA_VOWEL_LOWER_STR JSTR_ALPHA_VOWEL_UPPER_STR
```

- Existing comment:
```c
/* \brief Macro JSTR_ALPHA_VOWEL_STR. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_ALPHA_VOWEL_STR. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ALPHA_CONSONANT_STR` (line 237)

- Kind: macro

- Definition:
```c
#	define JSTR_ALPHA_CONSONANT_STR       JSTR_ALPHA_CONSONANT_LOWER_STR JSTR_ALPHA_CONSONANT_UPPER_STR
```

- Existing comment:
```c
/* \brief Macro JSTR_ALPHA_CONSONANT_STR. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_ALPHA_CONSONANT_STR. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ALPHA_LOWER_STR` (line 239)

- Kind: macro

- Definition:
```c
#	define JSTR_ALPHA_LOWER_STR           JSTR_ALPHA_VOWEL_LOWER_STR JSTR_ALPHA_CONSONANT_LOWER_STR
```

- Existing comment:
```c
/* \brief Macro JSTR_ALPHA_LOWER_STR. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_ALPHA_LOWER_STR. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ALPHA_UPPER_STR` (line 241)

- Kind: macro

- Definition:
```c
#	define JSTR_ALPHA_UPPER_STR           JSTR_ALPHA_VOWEL_UPPER_STR JSTR_ALPHA_CONSONANT_UPPER_STR
```

- Existing comment:
```c
/* \brief Macro JSTR_ALPHA_UPPER_STR. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_ALPHA_UPPER_STR. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ALPHA_STR` (line 243)

- Kind: macro

- Definition:
```c
#	define JSTR_ALPHA_STR                 JSTR_ALPHA_LOWER_STR JSTR_ALPHA_UPPER_STR
```

- Existing comment:
```c
/* \brief Macro JSTR_ALPHA_STR. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_ALPHA_STR. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ALNUM_LOWER_STR` (line 245)

- Kind: macro

- Definition:
```c
#	define JSTR_ALNUM_LOWER_STR           JSTR_ALPHA_LOWER_STR JSTR_DIGIT_STR
```

- Existing comment:
```c
/* \brief Macro JSTR_ALNUM_LOWER_STR. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_ALNUM_LOWER_STR. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ALNUM_UPPER_STR` (line 247)

- Kind: macro

- Definition:
```c
#	define JSTR_ALNUM_UPPER_STR           JSTR_ALPHA_UPPER_STR JSTR_DIGIT_STR
```

- Existing comment:
```c
/* \brief Macro JSTR_ALNUM_UPPER_STR. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_ALNUM_UPPER_STR. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ALNUM_STR` (line 249)

- Kind: macro

- Definition:
```c
#	define JSTR_ALNUM_STR                 JSTR_ALPHA_STR JSTR_DIGIT_STR
```

- Existing comment:
```c
/* \brief Macro JSTR_ALNUM_STR. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_ALNUM_STR. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_DIGIT_CASE` (line 251)

- Kind: macro

- Definition:
```c
#	define JSTR_DIGIT_CASE \
	case '0':               \
	case '1':               \
	case '2':               \
	case '3':               \
	case '4':               \
	case '5':               \
	case '6':               \
	case '7':               \
	case '8':               \
	case '9':
```

- Existing comment:
```c
/* \brief Macro JSTR_DIGIT_CASE. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_DIGIT_CASE. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ALPHA_VOWEL_LOWER_CASE` (line 263)

- Kind: macro

- Definition:
```c
#	define JSTR_ALPHA_VOWEL_LOWER_CASE \
	case 'a':                           \
	case 'i':                           \
	case 'u':                           \
	case 'e':                           \
	case 'o':
```

- Existing comment:
```c
/* \brief Macro JSTR_ALPHA_VOWEL_LOWER_CASE. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_ALPHA_VOWEL_LOWER_CASE. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ALPHA_VOWEL_UPPER_CASE` (line 270)

- Kind: macro

- Definition:
```c
#	define JSTR_ALPHA_VOWEL_UPPER_CASE \
	case 'A':                           \
	case 'I':                           \
	case 'U':                           \
	case 'E':                           \
	case 'O':
```

- Existing comment:
```c
/* \brief Macro JSTR_ALPHA_VOWEL_UPPER_CASE. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_ALPHA_VOWEL_UPPER_CASE. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ALPHA_CONSONANT_LOWER_CASE` (line 277)

- Kind: macro

- Definition:
```c
#	define JSTR_ALPHA_CONSONANT_LOWER_CASE \
	case 'b':                               \
	case 'c':                               \
	case 'd':                               \
	case 'f':                               \
	case 'g':                               \
	case 'h':                               \
	case 'j':                               \
	case 'k':                               \
	case 'l':                               \
	case 'm':                               \
	case 'n':                               \
	case 'p':                               \
	case 'q':                               \
	case 'r':                               \
	case 's':                               \
	case 't':                               \
	case 'v':                               \
	case 'w':                               \
	case 'x':                               \
	case 'y':                               \
	case 'z':
```

- Existing comment:
```c
/* \brief Macro JSTR_ALPHA_CONSONANT_LOWER_CASE. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_ALPHA_CONSONANT_LOWER_CASE. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ALPHA_CONSONANT_UPPER_CASE` (line 300)

- Kind: macro

- Definition:
```c
#	define JSTR_ALPHA_CONSONANT_UPPER_CASE \
	case 'B':                               \
	case 'C':                               \
	case 'D':                               \
	case 'F':                               \
	case 'G':                               \
	case 'H':                               \
	case 'J':                               \
	case 'K':                               \
	case 'L':                               \
	case 'M':                               \
	case 'N':                               \
	case 'P':                               \
	case 'Q':                               \
	case 'R':                               \
	case 'S':                               \
	case 'T':                               \
	case 'V':                               \
	case 'W':                               \
	case 'X':                               \
	case 'Y':                               \
	case 'Z':
```

- Existing comment:
```c
/* \brief Macro JSTR_ALPHA_CONSONANT_UPPER_CASE. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_ALPHA_CONSONANT_UPPER_CASE. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_XDIGIT_CASE` (line 323)

- Kind: macro

- Definition:
```c
#	define JSTR_XDIGIT_CASE  \
	JSTR_DIGIT_CASE case 'a': \
	case 'b':                 \
	case 'c':                 \
	case 'd':                 \
	case 'e':                 \
	case 'f':                 \
	case 'A':                 \
	case 'B':                 \
	case 'C':                 \
	case 'D':                 \
	case 'E':                 \
	case 'F':
```

- Existing comment:
```c
/* \brief Macro JSTR_XDIGIT_CASE. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_XDIGIT_CASE. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_BLANK_CASE` (line 337)

- Kind: macro

- Definition:
```c
#	define JSTR_BLANK_CASE \
	case '\t':              \
	case ' ':
```

- Existing comment:
```c
/* \brief Macro JSTR_BLANK_CASE. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_BLANK_CASE. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_SPACE_CASE` (line 341)

- Kind: macro

- Definition:
```c
#	define JSTR_SPACE_CASE    \
	JSTR_BLANK_CASE case '\n': \
	case '\v':                 \
	case '\f':                 \
	case '\r':
```

- Existing comment:
```c
/* \brief Macro JSTR_SPACE_CASE. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_SPACE_CASE. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_GRAPH_CASE` (line 347)

- Kind: macro

- Definition:
```c
#	define JSTR_GRAPH_CASE \
	case 33:                \
	case 34:                \
	case 35:                \
	case 36:                \
	case 37:                \
	case 38:                \
	case 39:                \
	case 40:                \
	case 41:                \
	case 42:                \
	case 43:                \
	case 44:                \
	case 45:                \
	case 46:                \
	case 47:                \
	case 48:                \
	case 49:                \
	case 50:                \
	case 51:                \
	case 52:                \
	case 53:                \
	case 54:                \
	case 55:                \
	case 56:                \
	case 57:                \
	case 58:                \
	case 59:                \
	case 60:                \
	case 61:                \
	case 62:                \
	case 63:                \
	case 64:                \
	case 65:                \
	case 66:                \
	case 67:                \
	case 68:                \
	case 69:                \
	case 70:                \
	case 71:                \
	case 72:                \
	case 73:                \
	case 74:                \
	case 75:                \
	case 76:                \
	case 77:                \
	case 78:                \
	case 79:                \
	case 80:                \
	case 81:                \
	case 82:                \
	case 83:                \
	case 84:                \
	case 85:                \
	case 86:                \
	case 87:                \
	case 88:                \
	case 89:                \
	case 90:                \
	case 91:                \
	case 92:                \
	case 93:                \
	case 94:                \
	case 95:                \
	case 96:                \
	case 97:                \
	case 98:                \
	case 99:                \
	case 100:               \
	case 101:               \
	case 102:               \
	case 103:               \
	case 104:               \
	case 105:               \
	case 106:               \
	case 107:               \
	case 108:               \
	case 109:               \
	case 110:               \
	case 111:               \
	case 112:               \
	case 113:               \
	case 114:               \
	case 115:               \
	case 116:               \
	case 117:               \
	case 118:               \
	case 119:               \
	case 120:               \
	case 121:               \
	case 122:               \
	case 123:               \
	case 124:               \
	case 125:               \
	case 126:
```

- Existing comment:
```c
/* \brief Macro JSTR_GRAPH_CASE. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_GRAPH_CASE. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_PRINT_CASE` (line 443)

- Kind: macro

- Definition:
```c
#	define JSTR_PRINT_CASE JSTR_GRAPH_CASE case 32:
```

- Existing comment:
```c
/* \brief Macro JSTR_PRINT_CASE. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_PRINT_CASE. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_CNTRL_CASE` (line 445)

- Kind: macro

- Definition:
```c
#	define JSTR_CNTRL_CASE \
	case 0:                 \
	case 1:                 \
	case 2:                 \
	case 3:                 \
	case 4:                 \
	case 5:                 \
	case 6:                 \
	case 7:                 \
	case 8:                 \
	case 9:                 \
	case 10:                \
	case 11:                \
	case 12:                \
	case 13:                \
	case 14:                \
	case 15:                \
	case 16:                \
	case 17:                \
	case 18:                \
	case 19:                \
	case 20:                \
	case 21:                \
	case 22:                \
	case 23:                \
	case 24:                \
	case 25:                \
	case 26:                \
	case 27:                \
	case 28:                \
	case 29:                \
	case 30:                \
	case 31:                \
	case 127:
```

- Existing comment:
```c
/* \brief Macro JSTR_CNTRL_CASE. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_CNTRL_CASE. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_PUNCT_CASE` (line 480)

- Kind: macro

- Definition:
```c
#	define JSTR_PUNCT_CASE \
	case '!':               \
	case '"':               \
	case '#':               \
	case '$':               \
	case '%':               \
	case '&':               \
	case '\'':              \
	case '(':               \
	case ')':               \
	case '*':               \
	case '+':               \
	case ',':               \
	case '-':               \
	case '.':               \
	case '/':               \
	case ':':               \
	case ';':               \
	case '<':               \
	case '=':               \
	case '>':               \
	case '?':               \
	case '@':               \
	case '[':               \
	case '\\':              \
	case ']':               \
	case '^':               \
	case '_':               \
	case '`':               \
	case '{':               \
	case '|':               \
	case '}':               \
	case '~':
```

- Existing comment:
```c
/* \brief Macro JSTR_PUNCT_CASE. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_PUNCT_CASE. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ALPHA_LOWER_CASE` (line 514)

- Kind: macro

- Definition:
```c
#	define JSTR_ALPHA_LOWER_CASE JSTR_VOWEL_LOWER_CASE JSTR_CONSONANT_LOWER_CASE
```

- Existing comment:
```c
/* \brief Macro JSTR_ALPHA_LOWER_CASE. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_ALPHA_LOWER_CASE. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ALPHA_UPPER_CASE` (line 516)

- Kind: macro

- Definition:
```c
#	define JSTR_ALPHA_UPPER_CASE JSTR_VOWEL_UPPER_CASE JSTR_CONSONANT_UPPER_CASE
```

- Existing comment:
```c
/* \brief Macro JSTR_ALPHA_UPPER_CASE. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_ALPHA_UPPER_CASE. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_VOWEL_CASE` (line 518)

- Kind: macro

- Definition:
```c
#	define JSTR_VOWEL_CASE       JSTR_VOWEL_ALPHA_UPPER_CASE JSTR_VOWEL_ALPHA_LOWER_CASE
```

- Existing comment:
```c
/* \brief Macro JSTR_VOWEL_CASE. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_VOWEL_CASE. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_CONSONANT_CASE` (line 520)

- Kind: macro

- Definition:
```c
#	define JSTR_CONSONANT_CASE   JSTR_CONSONANT_ALPHA_UPPER_CASE JSTR_CONSONANT_ALPHA_LOWER_CASE
```

- Existing comment:
```c
/* \brief Macro JSTR_CONSONANT_CASE. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_CONSONANT_CASE. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ALPHA_CASE` (line 522)

- Kind: macro

- Definition:
```c
#	define JSTR_ALPHA_CASE       JSTR_ALPHA_LOWER_CASE JSTR_ALPHA_UPPER_CASE
```

- Existing comment:
```c
/* \brief Macro JSTR_ALPHA_CASE. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_ALPHA_CASE. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ALNUM_CASE` (line 524)

- Kind: macro

- Definition:
```c
#	define JSTR_ALNUM_CASE       JSTR_DIGIT_CASE JSTR_ALPHA_CASE
```

- Existing comment:
```c
/* \brief Macro JSTR_ALNUM_CASE. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_ALNUM_CASE. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_MEMSET_ARRAY` (line 527)

- Kind: macro

- Definition:
```c
#	define JSTR_MEMSET_ARRAY(array, c) ((sizeof(array) == 256) ? (memset((array), (c), 64), memset((array) + 64, (c), 64), memset((array) + 64 + 64, (c), 64), memset((array) + 64 + 64 + 64, (c), 64)) : memset((array), (c), sizeof((array))))
```

- Existing comment:
```c
/* \brief Macro JSTR_MEMSET_ARRAY. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_MEMSET_ARRAY. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_BZERO_ARRAY` (line 529)

- Kind: macro

- Definition:
```c
#	define JSTR_BZERO_ARRAY(array)     JSTR_MEMSET_ARRAY(array, 0)
```

- Existing comment:
```c
/* \brief Macro JSTR_BZERO_ARRAY. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_BZERO_ARRAY. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_STATIC_ASSERT` (line 532)

- Kind: macro

- Definition:
```c
#		define JSTR_HAVE_STATIC_ASSERT       1
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_STATIC_ASSERT. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_STATIC_ASSERT` (line 533)

- Kind: macro

- Definition:
```c
#		define JSTR_STATIC_ASSERT(expr, msg) static_assert(expr, msg)
```

- Planned Doxygen:
```c
/** \brief JSTR_STATIC_ASSERT. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_STATIC_ASSERT` (line 535)

- Kind: macro

- Definition:
```c
#		define JSTR_HAVE_STATIC_ASSERT       1
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_STATIC_ASSERT. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_STATIC_ASSERT` (line 536)

- Kind: macro

- Definition:
```c
#		define JSTR_STATIC_ASSERT(expr, msg) _Static_assert(expr, msg)
```

- Planned Doxygen:
```c
/** \brief JSTR_STATIC_ASSERT. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_STATIC_ASSERT` (line 538)

- Kind: macro

- Definition:
```c
#		define JSTR_STATIC_ASSERT(expr, msg)
```

- Planned Doxygen:
```c
/** \brief JSTR_STATIC_ASSERT. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ASSERT_DEBUG` (line 542)

- Kind: macro

- Definition:
```c
#		define JSTR_ASSERT_DEBUG(expr, msg)           \
			do {                                   \
				if (jstr_unlikely(!(expr))) {  \
					jstr_err("%s\n", msg); \
					assert(expr);          \
				}                              \
			} while (0)
```

- Planned Doxygen:
```c
/** \brief JSTR_ASSERT_DEBUG. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ASSERT_DEBUG_PRINTF` (line 549)

- Kind: macro

- Definition:
```c
#		define JSTR_ASSERT_DEBUG_PRINTF(expr, ...)           \
			do {                                          \
				if (jstr_unlikely(!(expr))) {         \
					jstr_err("%s", "");           \
					fprintf(stderr, __VA_ARGS__); \
					assert(expr);                 \
				}                                     \
			} while (0)
```

- Planned Doxygen:
```c
/** \brief JSTR_ASSERT_DEBUG_PRINTF. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_DEBUG_PRINT` (line 557)

- Kind: macro

- Definition:
```c
#		define JSTR_DEBUG_PRINT(fmt, ...) fprintf(stderr, fmt, __VA_ARGS__)
```

- Planned Doxygen:
```c
/** \brief JSTR_DEBUG_PRINT. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_DEBUG_JSTRING` (line 558)

- Kind: macro

- Definition:
```c
#		define JSTR_DEBUG_JSTRING(s, sz, cap)          \
			do {                                    \
				fprintf(stderr, "%s.\n", s);    \
				fprintf(stderr, "%zu.\n", sz);  \
				fprintf(stderr, "%zu.\n", cap); \
			} while (0)
```

- Planned Doxygen:
```c
/** \brief JSTR_DEBUG_JSTRING. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ASSERT_DEBUG` (line 565)

- Kind: macro

- Definition:
```c
#		define JSTR_ASSERT_DEBUG(expr, msg) \
			do {                         \
			} while (0)
```

- Planned Doxygen:
```c
/** \brief JSTR_ASSERT_DEBUG. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ASSERT_DEBUG_PRINTF` (line 568)

- Kind: macro

- Definition:
```c
#		define JSTR_ASSERT_DEBUG_PRINTF(expr, ...) \
			do {                                \
			} while (0)
```

- Planned Doxygen:
```c
/** \brief JSTR_ASSERT_DEBUG_PRINTF. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_DEBUG_JSTRING` (line 571)

- Kind: macro

- Definition:
```c
#		define JSTR_DEBUG_JSTRING(s, sz, cap) \
			do {                           \
			} while (0)
```

- Planned Doxygen:
```c
/** \brief JSTR_DEBUG_JSTRING. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_DEBUG_PRINT` (line 574)

- Kind: macro

- Definition:
```c
#		define JSTR_DEBUG_PRINT(fmt, ...) \
			do {                       \
			} while (0)
```

- Planned Doxygen:
```c
/** \brief JSTR_DEBUG_PRINT. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_RETURN_ERR` (line 580)

- Kind: macro

- Definition:
```c
#		define JSTR_RETURN_ERR(errcode)                                   \
			do {                                                       \
				jstr_errdie("Returns error (%d)\n", (int)errcode); \
				return errcode;                                    \
			} while (0)
```

- Planned Doxygen:
```c
/** \brief JSTR_RETURN_ERR. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_RETURN_ERR_P` (line 585)

- Kind: macro

- Definition:
```c
#		define JSTR_RETURN_ERR_P(errcode)                                    \
			do {                                                          \
				jstr_errdie("Returns error (%p)\n", (void *)errcode); \
				return errcode;                                       \
			} while (0)
```

- Planned Doxygen:
```c
/** \brief JSTR_RETURN_ERR_P. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_RETURN_ERR_ZU` (line 590)

- Kind: macro

- Definition:
```c
#		define JSTR_RETURN_ERR_ZU(errcode)                                    \
			do {                                                           \
				jstr_errdie("Returns error (%zu)\n", (size_t)errcode); \
				return errcode;                                        \
			} while (0)
```

- Planned Doxygen:
```c
/** \brief JSTR_RETURN_ERR_ZU. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_RETURN_ERR` (line 596)

- Kind: macro

- Definition:
```c
#		define JSTR_RETURN_ERR(errcode)    return errcode
```

- Planned Doxygen:
```c
/** \brief JSTR_RETURN_ERR. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_RETURN_ERR_P` (line 597)

- Kind: macro

- Definition:
```c
#		define JSTR_RETURN_ERR_P(errcode)  return errcode
```

- Planned Doxygen:
```c
/** \brief JSTR_RETURN_ERR_P. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_RETURN_ERR_ZU` (line 598)

- Kind: macro

- Definition:
```c
#		define JSTR_RETURN_ERR_ZU(errcode) return errcode
```

- Planned Doxygen:
```c
/** \brief JSTR_RETURN_ERR_ZU. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_INTERNAL_CAST` (line 609)

- Kind: macro

- Definition:
```c
#		define JSTR_INTERNAL_CAST(T, other) (other)
```

- Planned Doxygen:
```c
/** \brief JSTR_INTERNAL_CAST. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_VLA` (line 613)

- Kind: macro

- Definition:
```c
#		define JSTR_HAVE_VLA 1
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_VLA. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_ALLOCA` (line 621)

- Kind: macro

- Definition:
```c
#		define JSTR_HAVE_ALLOCA 1
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_ALLOCA. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_GENERIC` (line 625)

- Kind: macro

- Definition:
```c
#		define JSTR_HAVE_GENERIC 1
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_GENERIC. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_TYPEOF` (line 630)

- Kind: macro

- Definition:
```c
#		define JSTR_HAVE_TYPEOF 1
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_TYPEOF. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_SAME_TYPE` (line 634)

- Kind: macro

- Definition:
```c
#		define JSTR_SAME_TYPE(x, y)        _Generic((x), __typeof__(y): 1, default: 0)
```

- Planned Doxygen:
```c
/** \brief JSTR_SAME_TYPE. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_INTERNAL_IS_TYPE` (line 635)

- Kind: macro

- Definition:
```c
#		define JSTR_INTERNAL_IS_TYPE(T, x) _Generic((x), T: 1, default: 0)
```

- Planned Doxygen:
```c
/** \brief JSTR_INTERNAL_IS_TYPE. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_SAME_TYPE` (line 637)

- Kind: macro

- Definition:
```c
#		define JSTR_SAME_TYPE(x, y)        1
```

- Planned Doxygen:
```c
/** \brief JSTR_SAME_TYPE. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_INTERNAL_IS_TYPE` (line 638)

- Kind: macro

- Definition:
```c
#		define JSTR_INTERNAL_IS_TYPE(T, x) 1
```

- Planned Doxygen:
```c
/** \brief JSTR_INTERNAL_IS_TYPE. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_GENERIC_CASE_SIZE` (line 642)

- Kind: macro

- Definition:
```c
#		define JSTR_GENERIC_CASE_SIZE(bool_)               int : bool_, unsigned int : bool_, size_t : bool_, long : bool_, long long : bool_, unsigned long long : bool_
```

- Planned Doxygen:
```c
/** \brief JSTR_GENERIC_CASE_SIZE. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_GENERIC_CASE_STR` (line 643)

- Kind: macro

- Definition:
```c
#		define JSTR_GENERIC_CASE_STR(bool_)                char                *: bool_, const char                *: bool_
```

- Planned Doxygen:
```c
/** \brief JSTR_GENERIC_CASE_STR. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_GENERIC_CASE_STR_STACK` (line 644)

- Kind: macro

- Definition:
```c
#		define JSTR_GENERIC_CASE_STR_STACK(bool_, s)       char (*)[sizeof(s)] : bool_, const char (*)[sizeof(s)] : bool_
```

- Planned Doxygen:
```c
/** \brief JSTR_GENERIC_CASE_STR_STACK. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_GENERIC_CASE_CHAR` (line 645)

- Kind: macro

- Definition:
```c
#		define JSTR_GENERIC_CASE_CHAR(bool_)               char : bool_, const char : bool_
```

- Planned Doxygen:
```c
/** \brief JSTR_GENERIC_CASE_CHAR. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_INTERNAL_IS_SIZE` (line 646)

- Kind: macro

- Definition:
```c
#		define JSTR_INTERNAL_IS_SIZE(expr)                 _Generic((expr), JSTR_GENERIC_CASE_SIZE(1), default: 0)
```

- Planned Doxygen:
```c
/** \brief JSTR_INTERNAL_IS_SIZE. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_INTERNAL_IS_STR` (line 647)

- Kind: macro

- Definition:
```c
#		define JSTR_INTERNAL_IS_STR(expr)                  _Generic((expr), JSTR_GENERIC_CASE_STR(1), default: 0)
```

- Planned Doxygen:
```c
/** \brief JSTR_INTERNAL_IS_STR. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_INTERNAL_IS_STR_STACK` (line 648)

- Kind: macro

- Definition:
```c
#		define JSTR_INTERNAL_IS_STR_STACK(expr)            _Generic((expr), JSTR_GENERIC_CASE_STR_STACK(1, expr), default: 0)
```

- Planned Doxygen:
```c
/** \brief JSTR_INTERNAL_IS_STR_STACK. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_INTERNAL_IS_CHAR` (line 649)

- Kind: macro

- Definition:
```c
#		define JSTR_INTERNAL_IS_CHAR(expr)                 _Generic((expr), JSTR_GENERIC_CASE_CHAR(1), default: 0)
```

- Planned Doxygen:
```c
/** \brief JSTR_INTERNAL_IS_CHAR. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_STATIC_ASSERT_IS_SIZE` (line 650)

- Kind: macro

- Definition:
```c
#		define JSTR_STATIC_ASSERT_IS_SIZE(expr)            JSTR_STATIC_ASSERT(JSTR_INTERNAL_IS_SIZE(expr), "Passing non-size_type as number argument!");
```

- Planned Doxygen:
```c
/** \brief JSTR_STATIC_ASSERT_IS_SIZE. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_STATIC_ASSERT_IS_STR` (line 651)

- Kind: macro

- Definition:
```c
#		define JSTR_STATIC_ASSERT_IS_STR(expr)             JSTR_STATIC_ASSERT(JSTR_INTERNAL_IS_STR(expr), "Passing non-string as string argument!");
```

- Planned Doxygen:
```c
/** \brief JSTR_STATIC_ASSERT_IS_STR. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_STATIC_ASSERT_IS_CHAR` (line 652)

- Kind: macro

- Definition:
```c
#		define JSTR_STATIC_ASSERT_IS_CHAR(expr)            JSTR_STATIC_ASSERT(JSTR_INTERNAL_IS_CHAR(expr), "Passing non-char as char argument!");
```

- Planned Doxygen:
```c
/** \brief JSTR_STATIC_ASSERT_IS_CHAR. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_STATIC_ASSERT_TYPECHECK` (line 653)

- Kind: macro

- Definition:
```c
#		define JSTR_STATIC_ASSERT_TYPECHECK(expr_ty, expr) JSTR_STATIC_ASSERT(JSTR_SAME_TYPE(expr_ty, expr), "Passing the wrong data type!");
```

- Planned Doxygen:
```c
/** \brief JSTR_STATIC_ASSERT_TYPECHECK. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_GENERIC_CASE_SIZE` (line 655)

- Kind: macro

- Definition:
```c
#		define JSTR_GENERIC_CASE_SIZE(bool_)
```

- Planned Doxygen:
```c
/** \brief JSTR_GENERIC_CASE_SIZE. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_GENERIC_CASE_STR` (line 656)

- Kind: macro

- Definition:
```c
#		define JSTR_GENERIC_CASE_STR(bool_)
```

- Planned Doxygen:
```c
/** \brief JSTR_GENERIC_CASE_STR. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_GENERIC_CASE_STR_STACK` (line 657)

- Kind: macro

- Definition:
```c
#		define JSTR_GENERIC_CASE_STR_STACK(bool_, s)
```

- Planned Doxygen:
```c
/** \brief JSTR_GENERIC_CASE_STR_STACK. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_GENERIC_CASE_CHAR` (line 658)

- Kind: macro

- Definition:
```c
#		define JSTR_GENERIC_CASE_CHAR(bool_)
```

- Planned Doxygen:
```c
/** \brief JSTR_GENERIC_CASE_CHAR. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_INTERNAL_IS_SIZE` (line 659)

- Kind: macro

- Definition:
```c
#		define JSTR_INTERNAL_IS_SIZE(expr)
```

- Planned Doxygen:
```c
/** \brief JSTR_INTERNAL_IS_SIZE. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_INTERNAL_IS_STR` (line 660)

- Kind: macro

- Definition:
```c
#		define JSTR_INTERNAL_IS_STR(expr)
```

- Planned Doxygen:
```c
/** \brief JSTR_INTERNAL_IS_STR. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_INTERNAL_IS_STR_STACK` (line 661)

- Kind: macro

- Definition:
```c
#		define JSTR_INTERNAL_IS_STR_STACK(expr)
```

- Planned Doxygen:
```c
/** \brief JSTR_INTERNAL_IS_STR_STACK. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_INTERNAL_IS_CHAR` (line 662)

- Kind: macro

- Definition:
```c
#		define JSTR_INTERNAL_IS_CHAR(expr)
```

- Planned Doxygen:
```c
/** \brief JSTR_INTERNAL_IS_CHAR. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_STATIC_ASSERT_IS_SIZE` (line 663)

- Kind: macro

- Definition:
```c
#		define JSTR_STATIC_ASSERT_IS_SIZE(expr)
```

- Planned Doxygen:
```c
/** \brief JSTR_STATIC_ASSERT_IS_SIZE. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_STATIC_ASSERT_IS_STR` (line 664)

- Kind: macro

- Definition:
```c
#		define JSTR_STATIC_ASSERT_IS_STR(expr)
```

- Planned Doxygen:
```c
/** \brief JSTR_STATIC_ASSERT_IS_STR. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_STATIC_ASSERT_IS_CHAR` (line 665)

- Kind: macro

- Definition:
```c
#		define JSTR_STATIC_ASSERT_IS_CHAR(expr)
```

- Planned Doxygen:
```c
/** \brief JSTR_STATIC_ASSERT_IS_CHAR. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_STATIC_ASSERT_TYPECHECK` (line 666)

- Kind: macro

- Definition:
```c
#		define JSTR_STATIC_ASSERT_TYPECHECK(expr_ty, expr)
```

- Planned Doxygen:
```c
/** \brief JSTR_STATIC_ASSERT_TYPECHECK. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_NOEXCEPT` (line 670)

- Kind: macro

- Definition:
```c
#		define JSTR_NOEXCEPT noexcept
```

- Planned Doxygen:
```c
/** \brief JSTR_NOEXCEPT. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_NOEXCEPT` (line 672)

- Kind: macro

- Definition:
```c
#		define JSTR_NOEXCEPT
```

- Planned Doxygen:
```c
/** \brief JSTR_NOEXCEPT. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ASSERT_FUNC` (line 676)

- Kind: macro

- Definition:
```c
#		define JSTR_ASSERT_FUNC __ASSERT_FUNCTION
```

- Planned Doxygen:
```c
/** \brief JSTR_ASSERT_FUNC. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ASSERT_FUNC` (line 678)

- Kind: macro

- Definition:
```c
#		define JSTR_ASSERT_FUNC __func__
```

- Planned Doxygen:
```c
/** \brief JSTR_ASSERT_FUNC. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ASSERT_FUNC` (line 680)

- Kind: macro

- Definition:
```c
#		define JSTR_ASSERT_FUNC ""
```

- Planned Doxygen:
```c
/** \brief JSTR_ASSERT_FUNC. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ASSERT_FILE` (line 684)

- Kind: macro

- Definition:
```c
#		define JSTR_ASSERT_FILE __ASSERT_FILE
```

- Planned Doxygen:
```c
/** \brief JSTR_ASSERT_FILE. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ASSERT_FILE` (line 686)

- Kind: macro

- Definition:
```c
#		define JSTR_ASSERT_FILE __FILE__
```

- Planned Doxygen:
```c
/** \brief JSTR_ASSERT_FILE. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ASSERT_LINE` (line 690)

- Kind: macro

- Definition:
```c
#		define JSTR_ASSERT_LINE __ASSERT_LINE
```

- Planned Doxygen:
```c
/** \brief JSTR_ASSERT_LINE. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ASSERT_LINE` (line 692)

- Kind: macro

- Definition:
```c
#		define JSTR_ASSERT_LINE __LINE__
```

- Planned Doxygen:
```c
/** \brief JSTR_ASSERT_LINE. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_RESTRICT` (line 696)

- Kind: macro

- Definition:
```c
#		define JSTR_RESTRICT restrict
```

- Planned Doxygen:
```c
/** \brief JSTR_RESTRICT. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_RESTRICT` (line 698)

- Kind: macro

- Definition:
```c
#		define JSTR_RESTRICT __restrict
```

- Planned Doxygen:
```c
/** \brief JSTR_RESTRICT. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_RESTRICT` (line 700)

- Kind: macro

- Definition:
```c
#		define JSTR_RESTRICT __restrict
```

- Planned Doxygen:
```c
/** \brief JSTR_RESTRICT. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_RESTRICT` (line 702)

- Kind: macro

- Definition:
```c
#		define JSTR_RESTRICT
```

- Planned Doxygen:
```c
/** \brief JSTR_RESTRICT. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAS_ATTRIBUTE` (line 706)

- Kind: macro

- Definition:
```c
#		define JSTR_HAS_ATTRIBUTE(attr) __glibc_has_attribute(attr)
```

- Planned Doxygen:
```c
/** \brief JSTR_HAS_ATTRIBUTE. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAS_ATTRIBUTE` (line 708)

- Kind: macro

- Definition:
```c
#		define JSTR_HAS_ATTRIBUTE(attr) __has_attribute(attr)
```

- Planned Doxygen:
```c
/** \brief JSTR_HAS_ATTRIBUTE. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAS_ATTRIBUTE` (line 710)

- Kind: macro

- Definition:
```c
#		define JSTR_HAS_ATTRIBUTE(attr) 0
```

- Planned Doxygen:
```c
/** \brief JSTR_HAS_ATTRIBUTE. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAS_BUILTIN` (line 714)

- Kind: macro

- Definition:
```c
#		define JSTR_HAS_BUILTIN(name) __glibc_has_builtin(name)
```

- Planned Doxygen:
```c
/** \brief JSTR_HAS_BUILTIN. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAS_BUILTIN` (line 716)

- Kind: macro

- Definition:
```c
#		define JSTR_HAS_BUILTIN(name) __has_builtin(name)
```

- Planned Doxygen:
```c
/** \brief JSTR_HAS_BUILTIN. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAS_BUILTIN` (line 718)

- Kind: macro

- Definition:
```c
#		define JSTR_HAS_BUILTIN(name) 0
```

- Planned Doxygen:
```c
/** \brief JSTR_HAS_BUILTIN. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAS_EXTENSION` (line 722)

- Kind: macro

- Definition:
```c
#		define JSTR_HAS_EXTENSION(ext) __glibc_has_extension(ext)
```

- Planned Doxygen:
```c
/** \brief JSTR_HAS_EXTENSION. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAS_EXTENSION` (line 724)

- Kind: macro

- Definition:
```c
#		define JSTR_HAS_EXTENSION(ext) __has_extension(ext)
```

- Planned Doxygen:
```c
/** \brief JSTR_HAS_EXTENSION. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAS_EXTENSION` (line 726)

- Kind: macro

- Definition:
```c
#		define JSTR_HAS_EXTENSION(ext)
```

- Planned Doxygen:
```c
/** \brief JSTR_HAS_EXTENSION. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_likely` (line 730)

- Kind: macro

- Definition:
```c
#		define jstr_likely(x)   __glibc_likely(x)
```

- Planned Doxygen:
```c
/** \brief jstr_likely. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_unlikely` (line 731)

- Kind: macro

- Definition:
```c
#		define jstr_unlikely(x) __glibc_unlikely(x)
```

- Planned Doxygen:
```c
/** \brief jstr_unlikely. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_likely` (line 733)

- Kind: macro

- Definition:
```c
#		define jstr_likely(x)   __builtin_expect((x), 1)
```

- Planned Doxygen:
```c
/** \brief jstr_likely. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_unlikely` (line 734)

- Kind: macro

- Definition:
```c
#		define jstr_unlikely(x) __builtin_expect((x), 0)
```

- Planned Doxygen:
```c
/** \brief jstr_unlikely. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_likely` (line 736)

- Kind: macro

- Definition:
```c
#		define jstr_likely(x)   (x)
```

- Planned Doxygen:
```c
/** \brief jstr_likely. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_unlikely` (line 737)

- Kind: macro

- Definition:
```c
#		define jstr_unlikely(x) (x)
```

- Planned Doxygen:
```c
/** \brief jstr_unlikely. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_INTERNAL_ATTR_INLINE` (line 742)

- Kind: macro

- Definition:
```c
#			define JSTR_INTERNAL_ATTR_INLINE __inline
```

- Planned Doxygen:
```c
/** \brief JSTR_INTERNAL_ATTR_INLINE. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_INTERNAL_ATTR_INLINE` (line 744)

- Kind: macro

- Definition:
```c
#			define JSTR_INTERNAL_ATTR_INLINE inline
```

- Planned Doxygen:
```c
/** \brief JSTR_INTERNAL_ATTR_INLINE. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_INTERNAL_ATTR_INLINE` (line 746)

- Kind: macro

- Definition:
```c
#			define JSTR_INTERNAL_ATTR_INLINE
```

- Planned Doxygen:
```c
/** \brief JSTR_INTERNAL_ATTR_INLINE. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ATTR_NOINLINE` (line 751)

- Kind: macro

- Definition:
```c
#		define JSTR_ATTR_NOINLINE __declspec(noinline)
```

- Planned Doxygen:
```c
/** \brief JSTR_ATTR_NOINLINE. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ATTR_PURE` (line 752)

- Kind: macro

- Definition:
```c
#		define JSTR_ATTR_PURE     __declspec(noalias)
```

- Planned Doxygen:
```c
/** \brief JSTR_ATTR_PURE. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ATTR_CONST` (line 753)

- Kind: macro

- Definition:
```c
#		define JSTR_ATTR_CONST    __declspec(restrict)
```

- Planned Doxygen:
```c
/** \brief JSTR_ATTR_CONST. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ATTR_NOTHROW` (line 754)

- Kind: macro

- Definition:
```c
#		define JSTR_ATTR_NOTHROW  __declspec(nothrow)
```

- Planned Doxygen:
```c
/** \brief JSTR_ATTR_NOTHROW. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ATTR_FORMAT` (line 757)

- Kind: macro

- Definition:
```c
#			define JSTR_ATTR_FORMAT(archetype, string_index, first_to_check) __attribute__((__format__(archetype, string_index, first_to_check)))
```

- Planned Doxygen:
```c
/** \brief JSTR_ATTR_FORMAT. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ATTR_INLINE` (line 760)

- Kind: macro

- Definition:
```c
#			define JSTR_ATTR_INLINE __always_inline
```

- Planned Doxygen:
```c
/** \brief JSTR_ATTR_INLINE. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ATTR_INLINE` (line 762)

- Kind: macro

- Definition:
```c
#			define JSTR_ATTR_INLINE __attribute__((__always_inline__)) JSTR_INTERNAL_ATTR_INLINE
```

- Planned Doxygen:
```c
/** \brief JSTR_ATTR_INLINE. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ATTR_NOINLINE` (line 765)

- Kind: macro

- Definition:
```c
#			define JSTR_ATTR_NOINLINE __attribute_noinline__
```

- Planned Doxygen:
```c
/** \brief JSTR_ATTR_NOINLINE. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ATTR_NOINLINE` (line 767)

- Kind: macro

- Definition:
```c
#			define JSTR_ATTR_NOINLINE __attribute__((__noinline__))
```

- Planned Doxygen:
```c
/** \brief JSTR_ATTR_NOINLINE. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ATTR_PURE` (line 770)

- Kind: macro

- Definition:
```c
#			define JSTR_ATTR_PURE __attribute_pure__
```

- Planned Doxygen:
```c
/** \brief JSTR_ATTR_PURE. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ATTR_PURE` (line 772)

- Kind: macro

- Definition:
```c
#			define JSTR_ATTR_PURE __attribute__((__pure__))
```

- Planned Doxygen:
```c
/** \brief JSTR_ATTR_PURE. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ATTR_CONST` (line 775)

- Kind: macro

- Definition:
```c
#			define JSTR_ATTR_CONST __attribute_const__
```

- Planned Doxygen:
```c
/** \brief JSTR_ATTR_CONST. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ATTR_CONST` (line 777)

- Kind: macro

- Definition:
```c
#			define JSTR_ATTR_CONST __attribute__((__const__))
```

- Planned Doxygen:
```c
/** \brief JSTR_ATTR_CONST. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ATTR_FLATTEN` (line 780)

- Kind: macro

- Definition:
```c
#			define JSTR_ATTR_FLATTEN __attribute_flatten__
```

- Planned Doxygen:
```c
/** \brief JSTR_ATTR_FLATTEN. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ATTR_FLATTEN` (line 782)

- Kind: macro

- Definition:
```c
#			define JSTR_ATTR_FLATTEN __attribute__((__flatten__))
```

- Planned Doxygen:
```c
/** \brief JSTR_ATTR_FLATTEN. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ATTR_COLD` (line 785)

- Kind: macro

- Definition:
```c
#			define JSTR_ATTR_COLD __COLD
```

- Planned Doxygen:
```c
/** \brief JSTR_ATTR_COLD. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ATTR_COLD` (line 787)

- Kind: macro

- Definition:
```c
#			define JSTR_ATTR_COLD __attribute__((__cold__))
```

- Planned Doxygen:
```c
/** \brief JSTR_ATTR_COLD. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ATTR_SENTINEL` (line 790)

- Kind: macro

- Definition:
```c
#			define JSTR_ATTR_SENTINEL __attribute__((__sentinel__))
```

- Planned Doxygen:
```c
/** \brief JSTR_ATTR_SENTINEL. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ATTR_NONNULL` (line 793)

- Kind: macro

- Definition:
```c
#			define JSTR_ATTR_NONNULL(params) __nonnull(params)
```

- Planned Doxygen:
```c
/** \brief JSTR_ATTR_NONNULL. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ATTR_NONNULL_ALL` (line 795)

- Kind: macro

- Definition:
```c
#			define JSTR_ATTR_NONNULL_ALL     __attribute__((__nonnull__))
```

- Planned Doxygen:
```c
/** \brief JSTR_ATTR_NONNULL_ALL. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ATTR_NONNULL` (line 796)

- Kind: macro

- Definition:
```c
#			define JSTR_ATTR_NONNULL(params) __attribute__((__nonnull__ params))
```

- Planned Doxygen:
```c
/** \brief JSTR_ATTR_NONNULL. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ATTR_MALLOC` (line 799)

- Kind: macro

- Definition:
```c
#			define JSTR_ATTR_MALLOC                                   __attribute__((__malloc__))
```

- Planned Doxygen:
```c
/** \brief JSTR_ATTR_MALLOC. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ATTR_MALLOC_DEALLOC` (line 800)

- Kind: macro

- Definition:
```c
#			define JSTR_ATTR_MALLOC_DEALLOC(deallocator)              __attribute__((__malloc__, deallocator))
```

- Planned Doxygen:
```c
/** \brief JSTR_ATTR_MALLOC_DEALLOC. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ATTR_MALLOC_DEALLOC_PTR` (line 801)

- Kind: macro

- Definition:
```c
#			define JSTR_ATTR_MALLOC_DEALLOC_PTR(deallocator, ptr_idx) __attribute__((__malloc__, deallocator, ptr_idx))
```

- Planned Doxygen:
```c
/** \brief JSTR_ATTR_MALLOC_DEALLOC_PTR. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ATTR_RETURNS_NONNULL` (line 804)

- Kind: macro

- Definition:
```c
#			define JSTR_ATTR_RETURNS_NONNULL __attribute__((__returns_nonnull__))
```

- Planned Doxygen:
```c
/** \brief JSTR_ATTR_RETURNS_NONNULL. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ATTR_WARN_UNUSED` (line 807)

- Kind: macro

- Definition:
```c
#			define JSTR_ATTR_WARN_UNUSED __attribute_warn_unused_result__
```

- Planned Doxygen:
```c
/** \brief JSTR_ATTR_WARN_UNUSED. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ATTR_WARN_UNUSED` (line 809)

- Kind: macro

- Definition:
```c
#			define JSTR_ATTR_WARN_UNUSED __attribute__((__warn_unused_result__))
```

- Planned Doxygen:
```c
/** \brief JSTR_ATTR_WARN_UNUSED. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ATTR_DEPRECATED` (line 812)

- Kind: macro

- Definition:
```c
#			define JSTR_ATTR_DEPRECATED(msg) __attribute__((__deprecated__(msg)))
```

- Planned Doxygen:
```c
/** \brief JSTR_ATTR_DEPRECATED. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ATTR_NOTHROW` (line 815)

- Kind: macro

- Definition:
```c
#			define JSTR_ATTR_NOTHROW __attribute__((__nothrow__))
```

- Planned Doxygen:
```c
/** \brief JSTR_ATTR_NOTHROW. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ATTR_MAY_ALIAS` (line 818)

- Kind: macro

- Definition:
```c
#			define JSTR_ATTR_MAY_ALIAS __attribute__((__may_alias__))
```

- Planned Doxygen:
```c
/** \brief JSTR_ATTR_MAY_ALIAS. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_ATTR_MAY_ALIAS` (line 820)

- Kind: macro

- Definition:
```c
#				define JSTR_HAVE_ATTR_MAY_ALIAS 1
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_ATTR_MAY_ALIAS. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ATTR_ACCESS` (line 824)

- Kind: macro

- Definition:
```c
#			define JSTR_ATTR_ACCESS(x) __attr_access(x)
```

- Planned Doxygen:
```c
/** \brief JSTR_ATTR_ACCESS. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ATTR_ACCESS` (line 826)

- Kind: macro

- Definition:
```c
#			define JSTR_ATTR_ACCESS(x) __attribute__((__access__ x))
```

- Planned Doxygen:
```c
/** \brief JSTR_ATTR_ACCESS. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ATTR_MAYBE_UNUSED` (line 829)

- Kind: macro

- Definition:
```c
#			define JSTR_ATTR_MAYBE_UNUSED __attribute_maybe_unused__
```

- Planned Doxygen:
```c
/** \brief JSTR_ATTR_MAYBE_UNUSED. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ATTR_MAYBE_UNUSED` (line 831)

- Kind: macro

- Definition:
```c
#			define JSTR_ATTR_MAYBE_UNUSED __attribute__((__unused__))
```

- Planned Doxygen:
```c
/** \brief JSTR_ATTR_MAYBE_UNUSED. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ATTR_BUILTIN_CONSTANT_P` (line 834)

- Kind: macro

- Definition:
```c
#			define JSTR_ATTR_BUILTIN_CONSTANT_P(p) __builtin_constant_p(p)
```

- Planned Doxygen:
```c
/** \brief JSTR_ATTR_BUILTIN_CONSTANT_P. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ATTR_NO_SANITIZE_ADDRESS` (line 837)

- Kind: macro

- Definition:
```c
#			define JSTR_ATTR_NO_SANITIZE_ADDRESS __attribute__((__no_sanitize_address__))
```

- Planned Doxygen:
```c
/** \brief JSTR_ATTR_NO_SANITIZE_ADDRESS. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ATTR_NO_SANITIZE_ADDRESS` (line 839)

- Kind: macro

- Definition:
```c
#			define JSTR_ATTR_NO_SANITIZE_ADDRESS __attribute__((__no_sanitize__(("address"))))
```

- Planned Doxygen:
```c
/** \brief JSTR_ATTR_NO_SANITIZE_ADDRESS. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ATTR_INLINE` (line 844)

- Kind: macro

- Definition:
```c
#		define JSTR_ATTR_INLINE JSTR_INTERNAL_ATTR_INLINE
```

- Planned Doxygen:
```c
/** \brief JSTR_ATTR_INLINE. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ATTR_NOINLINE` (line 847)

- Kind: macro

- Definition:
```c
#		define JSTR_ATTR_NOINLINE
```

- Planned Doxygen:
```c
/** \brief JSTR_ATTR_NOINLINE. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ATTR_PURE` (line 850)

- Kind: macro

- Definition:
```c
#		define JSTR_ATTR_PURE
```

- Planned Doxygen:
```c
/** \brief JSTR_ATTR_PURE. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ATTR_CONST` (line 853)

- Kind: macro

- Definition:
```c
#		define JSTR_ATTR_CONST
```

- Planned Doxygen:
```c
/** \brief JSTR_ATTR_CONST. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ATTR_NOTHROW` (line 856)

- Kind: macro

- Definition:
```c
#		define JSTR_ATTR_NOTHROW
```

- Planned Doxygen:
```c
/** \brief JSTR_ATTR_NOTHROW. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ATTR_NOINLINE` (line 859)

- Kind: macro

- Definition:
```c
#		define JSTR_ATTR_NOINLINE
```

- Planned Doxygen:
```c
/** \brief JSTR_ATTR_NOINLINE. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ATTR_FLATTEN` (line 862)

- Kind: macro

- Definition:
```c
#		define JSTR_ATTR_FLATTEN
```

- Planned Doxygen:
```c
/** \brief JSTR_ATTR_FLATTEN. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ATTR_COLD` (line 865)

- Kind: macro

- Definition:
```c
#		define JSTR_ATTR_COLD
```

- Planned Doxygen:
```c
/** \brief JSTR_ATTR_COLD. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ATTR_SENTINEL` (line 868)

- Kind: macro

- Definition:
```c
#		define JSTR_ATTR_SENTINEL
```

- Planned Doxygen:
```c
/** \brief JSTR_ATTR_SENTINEL. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ATTR_NONNULL_ALL` (line 871)

- Kind: macro

- Definition:
```c
#		define JSTR_ATTR_NONNULL_ALL
```

- Planned Doxygen:
```c
/** \brief JSTR_ATTR_NONNULL_ALL. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_NONNULL` (line 874)

- Kind: macro

- Definition:
```c
#		define JSTR_NONNULL(args)
```

- Planned Doxygen:
```c
/** \brief JSTR_NONNULL. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ATTR_MALLOC` (line 877)

- Kind: macro

- Definition:
```c
#		define JSTR_ATTR_MALLOC
```

- Planned Doxygen:
```c
/** \brief JSTR_ATTR_MALLOC. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ATTR_MALLOC_DEALLOC` (line 880)

- Kind: macro

- Definition:
```c
#		define JSTR_ATTR_MALLOC_DEALLOC(deallocator)
```

- Planned Doxygen:
```c
/** \brief JSTR_ATTR_MALLOC_DEALLOC. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ATTR_MALLOC_DEALLOC_PTR` (line 883)

- Kind: macro

- Definition:
```c
#		define JSTR_ATTR_MALLOC_DEALLOC_PTR(deallocator, ptr_idx)
```

- Planned Doxygen:
```c
/** \brief JSTR_ATTR_MALLOC_DEALLOC_PTR. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ATTR_RETURNS_NONNULL` (line 886)

- Kind: macro

- Definition:
```c
#		define JSTR_ATTR_RETURNS_NONNULL
```

- Planned Doxygen:
```c
/** \brief JSTR_ATTR_RETURNS_NONNULL. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ATTR_WARN_UNUSED` (line 889)

- Kind: macro

- Definition:
```c
#		define JSTR_ATTR_WARN_UNUSED
```

- Planned Doxygen:
```c
/** \brief JSTR_ATTR_WARN_UNUSED. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ATTR_DEPRECATED` (line 892)

- Kind: macro

- Definition:
```c
#		define JSTR_ATTR_DEPRECATED(msg, replacement)
```

- Planned Doxygen:
```c
/** \brief JSTR_ATTR_DEPRECATED. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ATTR_FORMAT` (line 895)

- Kind: macro

- Definition:
```c
#		define JSTR_ATTR_FORMAT(archetype, string_index, first_to_check)
```

- Planned Doxygen:
```c
/** \brief JSTR_ATTR_FORMAT. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ATTR_COLD` (line 898)

- Kind: macro

- Definition:
```c
#		define JSTR_ATTR_COLD
```

- Planned Doxygen:
```c
/** \brief JSTR_ATTR_COLD. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ATTR_SENTINEL` (line 901)

- Kind: macro

- Definition:
```c
#		define JSTR_ATTR_SENTINEL
```

- Planned Doxygen:
```c
/** \brief JSTR_ATTR_SENTINEL. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ATTR_NONNULL_ALL` (line 904)

- Kind: macro

- Definition:
```c
#		define JSTR_ATTR_NONNULL_ALL
```

- Planned Doxygen:
```c
/** \brief JSTR_ATTR_NONNULL_ALL. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_NONNULL` (line 907)

- Kind: macro

- Definition:
```c
#		define JSTR_NONNULL(args)
```

- Planned Doxygen:
```c
/** \brief JSTR_NONNULL. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ATTR_RETURNS_NONNULL` (line 910)

- Kind: macro

- Definition:
```c
#		define JSTR_ATTR_RETURNS_NONNULL
```

- Planned Doxygen:
```c
/** \brief JSTR_ATTR_RETURNS_NONNULL. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ATTR_WARN_UNUSED` (line 913)

- Kind: macro

- Definition:
```c
#		define JSTR_ATTR_WARN_UNUSED
```

- Planned Doxygen:
```c
/** \brief JSTR_ATTR_WARN_UNUSED. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ATTR_DEPRECATED` (line 916)

- Kind: macro

- Definition:
```c
#		define JSTR_ATTR_DEPRECATED(msg, replacement)
```

- Planned Doxygen:
```c
/** \brief JSTR_ATTR_DEPRECATED. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ATTR_MAY_ALIAS` (line 919)

- Kind: macro

- Definition:
```c
#		define JSTR_ATTR_MAY_ALIAS
```

- Planned Doxygen:
```c
/** \brief JSTR_ATTR_MAY_ALIAS. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ATTR_MAYBE_UNUSED` (line 922)

- Kind: macro

- Definition:
```c
#		define JSTR_ATTR_MAYBE_UNUSED
```

- Planned Doxygen:
```c
/** \brief JSTR_ATTR_MAYBE_UNUSED. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ATTR_ACCESS` (line 927)

- Kind: macro

- Definition:
```c
#		define JSTR_ATTR_ACCESS(x)
```

- Planned Doxygen:
```c
/** \brief JSTR_ATTR_ACCESS. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ATTR_NO_SANITIZE_ADDRESS` (line 930)

- Kind: macro

- Definition:
```c
#		define JSTR_ATTR_NO_SANITIZE_ADDRESS
```

- Planned Doxygen:
```c
/** \brief JSTR_ATTR_NO_SANITIZE_ADDRESS. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ATTR_WUR` (line 934)

- Kind: macro

- Definition:
```c
#	define JSTR_ATTR_WUR           JSTR_ATTR_WARN_UNUSED
```

- Existing comment:
```c
/* \brief Macro JSTR_ATTR_WUR. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_ATTR_WUR. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_FUNC_VOID_MAY_NULL` (line 936)

- Kind: macro

- Definition:
```c
#	define JSTR_FUNC_VOID_MAY_NULL JSTR_ATTR_NOTHROW JSTR_ATTR_MAYBE_UNUSED
```

- Existing comment:
```c
/* \brief Macro JSTR_FUNC_VOID_MAY_NULL. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_FUNC_VOID_MAY_NULL. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_FUNC_VOID` (line 938)

- Kind: macro

- Definition:
```c
#	define JSTR_FUNC_VOID          JSTR_FUNC_VOID_MAY_NULL JSTR_ATTR_NONNULL_ALL
```

- Existing comment:
```c
/* \brief Macro JSTR_FUNC_VOID. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_FUNC_VOID. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_FUNC_CONST` (line 940)

- Kind: macro

- Definition:
```c
#	define JSTR_FUNC_CONST         JSTR_FUNC_VOID JSTR_ATTR_WUR JSTR_ATTR_CONST
```

- Existing comment:
```c
/* \brief Macro JSTR_FUNC_CONST. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_FUNC_CONST. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_FUNC_PURE` (line 942)

- Kind: macro

- Definition:
```c
#	define JSTR_FUNC_PURE          JSTR_FUNC_VOID JSTR_ATTR_WUR JSTR_ATTR_PURE
```

- Existing comment:
```c
/* \brief Macro JSTR_FUNC_PURE. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_FUNC_PURE. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_FUNC_PURE_MAY_NULL` (line 944)

- Kind: macro

- Definition:
```c
#	define JSTR_FUNC_PURE_MAY_NULL JSTR_FUNC_VOID_MAY_NULL JSTR_ATTR_WUR JSTR_ATTR_PURE
```

- Existing comment:
```c
/* \brief Macro JSTR_FUNC_PURE_MAY_NULL. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_FUNC_PURE_MAY_NULL. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_FUNC_MAY_NULL` (line 946)

- Kind: macro

- Definition:
```c
#		define JSTR_FUNC_MAY_NULL    JSTR_FUNC_VOID_MAY_NULL
```

- Planned Doxygen:
```c
/** \brief JSTR_FUNC_MAY_NULL. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_FUNC` (line 947)

- Kind: macro

- Definition:
```c
#		define JSTR_FUNC             JSTR_FUNC_VOID
```

- Planned Doxygen:
```c
/** \brief JSTR_FUNC. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_FUNC_RET_NONNULL` (line 948)

- Kind: macro

- Definition:
```c
#		define JSTR_FUNC_RET_NONNULL JSTR_FUNC_VOID JSTR_ATTR_RETURNS_NONNULL
```

- Planned Doxygen:
```c
/** \brief JSTR_FUNC_RET_NONNULL. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_FUNC_MAY_NULL` (line 950)

- Kind: macro

- Definition:
```c
#		define JSTR_FUNC_MAY_NULL    JSTR_FUNC_VOID_MAY_NULL JSTR_ATTR_WUR
```

- Planned Doxygen:
```c
/** \brief JSTR_FUNC_MAY_NULL. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_FUNC` (line 951)

- Kind: macro

- Definition:
```c
#		define JSTR_FUNC             JSTR_FUNC_MAY_NULL JSTR_ATTR_NONNULL_ALL
```

- Planned Doxygen:
```c
/** \brief JSTR_FUNC. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_FUNC_RET_NONNULL` (line 952)

- Kind: macro

- Definition:
```c
#		define JSTR_FUNC_RET_NONNULL JSTR_FUNC JSTR_ATTR_RETURNS_NONNULL
```

- Planned Doxygen:
```c
/** \brief JSTR_FUNC_RET_NONNULL. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_FILENO` (line 1011)

- Kind: macro

- Definition:
```c
#		define JSTR_HAVE_FILENO 1
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_FILENO. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_STRCASECMP` (line 1018)

- Kind: macro

- Definition:
```c
#		define JSTR_HAVE_STRCASECMP  1
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_STRCASECMP. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_STRNCASECMP` (line 1019)

- Kind: macro

- Definition:
```c
#		define JSTR_HAVE_STRNCASECMP 1
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_STRNCASECMP. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_MEMCCPY` (line 1024)

- Kind: macro

- Definition:
```c
#		define JSTR_HAVE_MEMCCPY 1
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_MEMCCPY. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_MEMMEM` (line 1028)

- Kind: macro

- Definition:
```c
#		define JSTR_HAVE_MEMMEM            1
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_MEMMEM. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_MEMRCHR` (line 1029)

- Kind: macro

- Definition:
```c
#		define JSTR_HAVE_MEMRCHR           1
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_MEMRCHR. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_STRCHRNUL` (line 1030)

- Kind: macro

- Definition:
```c
#		define JSTR_HAVE_STRCHRNUL         1
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_STRCHRNUL. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_FGETS_UNLOCKED` (line 1031)

- Kind: macro

- Definition:
```c
#		define JSTR_HAVE_FGETS_UNLOCKED    1
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_FGETS_UNLOCKED. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_FPUTS_UNLOCKED` (line 1032)

- Kind: macro

- Definition:
```c
#		define JSTR_HAVE_FPUTS_UNLOCKED    1
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_FPUTS_UNLOCKED. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_GETWC_UNLOCKED` (line 1033)

- Kind: macro

- Definition:
```c
#		define JSTR_HAVE_GETWC_UNLOCKED    1
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_GETWC_UNLOCKED. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_GETWCHAR_UNLOCKED` (line 1034)

- Kind: macro

- Definition:
```c
#		define JSTR_HAVE_GETWCHAR_UNLOCKED 1
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_GETWCHAR_UNLOCKED. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_FGETWC_UNLOCKED` (line 1035)

- Kind: macro

- Definition:
```c
#		define JSTR_HAVE_FGETWC_UNLOCKED   1
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_FGETWC_UNLOCKED. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_FPUTWC_UNLOCKED` (line 1036)

- Kind: macro

- Definition:
```c
#		define JSTR_HAVE_FPUTWC_UNLOCKED   1
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_FPUTWC_UNLOCKED. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_PUTWCHAR_UNLOCKED` (line 1037)

- Kind: macro

- Definition:
```c
#		define JSTR_HAVE_PUTWCHAR_UNLOCKED 1
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_PUTWCHAR_UNLOCKED. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_FGETWS_UNLOCKED` (line 1038)

- Kind: macro

- Definition:
```c
#		define JSTR_HAVE_FGETWS_UNLOCKED   1
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_FGETWS_UNLOCKED. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_FPUTWS_UNLOCKED` (line 1039)

- Kind: macro

- Definition:
```c
#		define JSTR_HAVE_FPUTWS_UNLOCKED   1
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_FPUTWS_UNLOCKED. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_WMEMPCPY` (line 1040)

- Kind: macro

- Definition:
```c
#		define JSTR_HAVE_WMEMPCPY          1
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_WMEMPCPY. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_MEMPCPY` (line 1041)

- Kind: macro

- Definition:
```c
#		define JSTR_HAVE_MEMPCPY           1
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_MEMPCPY. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_STRCASESTR` (line 1042)

- Kind: macro

- Definition:
```c
#		define JSTR_HAVE_STRCASESTR        1
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_STRCASESTR. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_ASPRINTF` (line 1043)

- Kind: macro

- Definition:
```c
#		define JSTR_HAVE_ASPRINTF          1
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_ASPRINTF. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_VASPRINTF` (line 1044)

- Kind: macro

- Definition:
```c
#		define JSTR_HAVE_VASPRINTF         1
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_VASPRINTF. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_SNPRINTF_STRLEN` (line 1049)

- Kind: macro

- Definition:
```c
#		define JSTR_HAVE_SNPRINTF_STRLEN 1
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_SNPRINTF_STRLEN. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_SNPRINTF_STRLEN` (line 1051)

- Kind: macro

- Definition:
```c
#		define JSTR_HAVE_SNPRINTF_STRLEN 0
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_SNPRINTF_STRLEN. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_GETC_UNLOCKED` (line 1057)

- Kind: macro

- Definition:
```c
#		define JSTR_HAVE_GETC_UNLOCKED    1
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_GETC_UNLOCKED. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_GETCHAR_UNLOCKED` (line 1058)

- Kind: macro

- Definition:
```c
#		define JSTR_HAVE_GETCHAR_UNLOCKED 1
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_GETCHAR_UNLOCKED. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_PUTC_UNLOCKED` (line 1059)

- Kind: macro

- Definition:
```c
#		define JSTR_HAVE_PUTC_UNLOCKED    1
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_PUTC_UNLOCKED. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_PUTCHAR_UNLOCKED` (line 1060)

- Kind: macro

- Definition:
```c
#		define JSTR_HAVE_PUTCHAR_UNLOCKED 1
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_PUTCHAR_UNLOCKED. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_FREAD_UNLOCKED` (line 1065)

- Kind: macro

- Definition:
```c
#		define JSTR_HAVE_FREAD_UNLOCKED    1
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_FREAD_UNLOCKED. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_FWRITE_UNLOCKED` (line 1066)

- Kind: macro

- Definition:
```c
#		define JSTR_HAVE_FWRITE_UNLOCKED   1
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_FWRITE_UNLOCKED. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_FPUTC_UNLOCKED` (line 1067)

- Kind: macro

- Definition:
```c
#		define JSTR_HAVE_FPUTC_UNLOCKED    1
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_FPUTC_UNLOCKED. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_FGETC_UNLOCKED` (line 1068)

- Kind: macro

- Definition:
```c
#		define JSTR_HAVE_FGETC_UNLOCKED    1
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_FGETC_UNLOCKED. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_CLEARERR_UNLOCKED` (line 1069)

- Kind: macro

- Definition:
```c
#		define JSTR_HAVE_CLEARERR_UNLOCKED 1
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_CLEARERR_UNLOCKED. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_FEOF_UNLOCKED` (line 1070)

- Kind: macro

- Definition:
```c
#		define JSTR_HAVE_FEOF_UNLOCKED     1
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_FEOF_UNLOCKED. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_FERROR_UNLOCKED` (line 1071)

- Kind: macro

- Definition:
```c
#		define JSTR_HAVE_FERROR_UNLOCKED   1
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_FERROR_UNLOCKED. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_FILENO_UNLOCKED` (line 1072)

- Kind: macro

- Definition:
```c
#		define JSTR_HAVE_FILENO_UNLOCKED   1
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_FILENO_UNLOCKED. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_FFLUSH_UNLOCKED` (line 1073)

- Kind: macro

- Definition:
```c
#		define JSTR_HAVE_FFLUSH_UNLOCKED   1
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_FFLUSH_UNLOCKED. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_STPCPY` (line 1078)

- Kind: macro

- Definition:
```c
#		define JSTR_HAVE_STPCPY  1
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_STPCPY. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_STRNLEN` (line 1079)

- Kind: macro

- Definition:
```c
#		define JSTR_HAVE_STRNLEN 1
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_STRNLEN. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_STRNDUP` (line 1080)

- Kind: macro

- Definition:
```c
#		define JSTR_HAVE_STRNDUP 1
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_STRNDUP. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_STRDUP` (line 1086)

- Kind: macro

- Definition:
```c
#		define JSTR_HAVE_STRDUP 1
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_STRDUP. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_STRDUPA` (line 1090)

- Kind: macro

- Definition:
```c
#		define JSTR_HAVE_STRDUPA  1
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_STRDUPA. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_STRNDUPA` (line 1091)

- Kind: macro

- Definition:
```c
#		define JSTR_HAVE_STRNDUPA 1
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_STRNDUPA. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_POPEN` (line 1096)

- Kind: macro

- Definition:
```c
#		define JSTR_HAVE_POPEN  1
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_POPEN. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_PCLOSE` (line 1097)

- Kind: macro

- Definition:
```c
#		define JSTR_HAVE_PCLOSE 1
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_PCLOSE. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_READV` (line 1105)

- Kind: macro

- Definition:
```c
#		define JSTR_HAVE_READV  1
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_READV. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_WRITEV` (line 1106)

- Kind: macro

- Definition:
```c
#		define JSTR_HAVE_WRITEV 1
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_WRITEV. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_PREADV` (line 1113)

- Kind: macro

- Definition:
```c
#		define JSTR_HAVE_PREADV  1
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_PREADV. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_PWRITEV` (line 1114)

- Kind: macro

- Definition:
```c
#		define JSTR_HAVE_PWRITEV 1
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_PWRITEV. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_PREAD` (line 1120)

- Kind: macro

- Definition:
```c
#		define JSTR_HAVE_PREAD  1
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_PREAD. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_PWRITE` (line 1121)

- Kind: macro

- Definition:
```c
#		define JSTR_HAVE_PWRITE 1
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_PWRITE. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_PREADV2` (line 1125)

- Kind: macro

- Definition:
```c
#		define JSTR_HAVE_PREADV2  1
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_PREADV2. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_PWRITEV2` (line 1126)

- Kind: macro

- Definition:
```c
#		define JSTR_HAVE_PWRITEV2 1
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_PWRITEV2. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_GCVT` (line 1134)

- Kind: macro

- Definition:
```c
#		define JSTR_HAVE_GCVT 1
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_GCVT. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_ECVT` (line 1135)

- Kind: macro

- Definition:
```c
#		define JSTR_HAVE_ECVT 1
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_ECVT. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_FCVT` (line 1136)

- Kind: macro

- Definition:
```c
#		define JSTR_HAVE_FCVT 1
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_FCVT. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_QECVT` (line 1141)

- Kind: macro

- Definition:
```c
#		define JSTR_HAVE_QECVT 1
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_QECVT. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_QFCVT` (line 1142)

- Kind: macro

- Definition:
```c
#		define JSTR_HAVE_QFCVT 1
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_QFCVT. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_QGCVT` (line 1143)

- Kind: macro

- Definition:
```c
#		define JSTR_HAVE_QGCVT 1
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_QGCVT. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_QECVT_R` (line 1148)

- Kind: macro

- Definition:
```c
#		define JSTR_HAVE_QECVT_R 1
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_QECVT_R. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_QFCVT_R` (line 1149)

- Kind: macro

- Definition:
```c
#		define JSTR_HAVE_QFCVT_R 1
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_QFCVT_R. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_ECVT_R` (line 1150)

- Kind: macro

- Definition:
```c
#		define JSTR_HAVE_ECVT_R  1
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_ECVT_R. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_FCVT_R` (line 1151)

- Kind: macro

- Definition:
```c
#		define JSTR_HAVE_FCVT_R  1
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_FCVT_R. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_BCMP` (line 1155)

- Kind: macro

- Definition:
```c
#		define JSTR_HAVE_BCMP  1
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_BCMP. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_BCOPY` (line 1156)

- Kind: macro

- Definition:
```c
#		define JSTR_HAVE_BCOPY 1
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_BCOPY. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_BZERO` (line 1157)

- Kind: macro

- Definition:
```c
#		define JSTR_HAVE_BZERO 1
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_BZERO. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_ATFILE` (line 1161)

- Kind: macro

- Definition:
```c
#		define JSTR_HAVE_ATFILE 1
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_ATFILE. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_FCHDIR` (line 1165)

- Kind: macro

- Definition:
```c
#		define JSTR_HAVE_FCHDIR 1
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_FCHDIR. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_FDOPENDIR` (line 1169)

- Kind: macro

- Definition:
```c
#		define JSTR_HAVE_FDOPENDIR 1
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_FDOPENDIR. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_NANOSLEEP` (line 1173)

- Kind: macro

- Definition:
```c
#		define JSTR_HAVE_NANOSLEEP 1
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_NANOSLEEP. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_io_fread` (line 1177)

- Kind: macro

- Definition:
```c
#		define jstr_io_fread(ptr, size, n, stream) fread_unlocked(ptr, size, n, stream)
```

- Planned Doxygen:
```c
/** \brief jstr_io_fread. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_io_fread` (line 1179)

- Kind: macro

- Definition:
```c
#		define jstr_io_fread(ptr, size, n, stream) fread(ptr, size, n, stream)
```

- Planned Doxygen:
```c
/** \brief jstr_io_fread. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_io_fgetc` (line 1182)

- Kind: macro

- Definition:
```c
#		define jstr_io_fgetc(stream) fgetc_unlocked(stream)
```

- Planned Doxygen:
```c
/** \brief jstr_io_fgetc. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_io_fgetc` (line 1184)

- Kind: macro

- Definition:
```c
#		define jstr_io_fgetc(stream) fgetc(stream)
```

- Planned Doxygen:
```c
/** \brief jstr_io_fgetc. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_io_fgetws` (line 1187)

- Kind: macro

- Definition:
```c
#		define jstr_io_fgetws(ws, n, stream) fgetws_unlocked(ws, n, stream)
```

- Planned Doxygen:
```c
/** \brief jstr_io_fgetws. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_io_fgetws` (line 1189)

- Kind: macro

- Definition:
```c
#		define jstr_io_fgetws(ws, n, stream) fgetws(ws, n, stream)
```

- Planned Doxygen:
```c
/** \brief jstr_io_fgetws. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_io_getc` (line 1192)

- Kind: macro

- Definition:
```c
#		define jstr_io_getc(stream) getc_unlocked(stream)
```

- Planned Doxygen:
```c
/** \brief jstr_io_getc. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_io_getc` (line 1194)

- Kind: macro

- Definition:
```c
#		define jstr_io_getc(stream) getc(stream)
```

- Planned Doxygen:
```c
/** \brief jstr_io_getc. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_io_getchar` (line 1197)

- Kind: macro

- Definition:
```c
#		define jstr_io_getchar() getchar_unlocked()
```

- Planned Doxygen:
```c
/** \brief jstr_io_getchar. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_io_getchar` (line 1199)

- Kind: macro

- Definition:
```c
#		define jstr_io_getchar() getchar()
```

- Planned Doxygen:
```c
/** \brief jstr_io_getchar. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_io_fgets` (line 1202)

- Kind: macro

- Definition:
```c
#		define jstr_io_fgets(s, n, stream) fgets_unlocked(s, n, stream)
```

- Planned Doxygen:
```c
/** \brief jstr_io_fgets. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_io_fgets` (line 1204)

- Kind: macro

- Definition:
```c
#		define jstr_io_fgets(s, n, stream) fgets(s, n, stream)
```

- Planned Doxygen:
```c
/** \brief jstr_io_fgets. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_io_getwc` (line 1207)

- Kind: macro

- Definition:
```c
#		define jstr_io_getwc(stream) getwc_unlocked(stream)
```

- Planned Doxygen:
```c
/** \brief jstr_io_getwc. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_io_getwc` (line 1209)

- Kind: macro

- Definition:
```c
#		define jstr_io_getwc(stream) getwc(stream)
```

- Planned Doxygen:
```c
/** \brief jstr_io_getwc. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_io_getwchar` (line 1212)

- Kind: macro

- Definition:
```c
#		define jstr_io_getwchar() getwchar_unlocked()
```

- Planned Doxygen:
```c
/** \brief jstr_io_getwchar. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_io_getwchar` (line 1214)

- Kind: macro

- Definition:
```c
#		define jstr_io_getwchar() getwchar()
```

- Planned Doxygen:
```c
/** \brief jstr_io_getwchar. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_io_fgetwc` (line 1217)

- Kind: macro

- Definition:
```c
#		define jstr_io_fgetwc(stream) fgetwc_unlocked(stream)
```

- Planned Doxygen:
```c
/** \brief jstr_io_fgetwc. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_io_fgetwc` (line 1219)

- Kind: macro

- Definition:
```c
#		define jstr_io_fgetwc(stream) fgetwc(stream)
```

- Planned Doxygen:
```c
/** \brief jstr_io_fgetwc. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_io_fputwc` (line 1223)

- Kind: macro

- Definition:
```c
#		define jstr_io_fputwc(wc, stream) fputwc_unlocked(wc, stream)
```

- Planned Doxygen:
```c
/** \brief jstr_io_fputwc. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_io_fputwc` (line 1225)

- Kind: macro

- Definition:
```c
#		define jstr_io_fputwc(wc, stream) fputwc(wc, stream)
```

- Planned Doxygen:
```c
/** \brief jstr_io_fputwc. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_io_putwchar` (line 1228)

- Kind: macro

- Definition:
```c
#		define jstr_io_putwchar(wc) putwchar_unlocked(wc)
```

- Planned Doxygen:
```c
/** \brief jstr_io_putwchar. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_io_putwchar` (line 1230)

- Kind: macro

- Definition:
```c
#		define jstr_io_putwchar(wc) putwchar(wc)
```

- Planned Doxygen:
```c
/** \brief jstr_io_putwchar. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_io_fputs` (line 1233)

- Kind: macro

- Definition:
```c
#		define jstr_io_fputs(s, stream) fputs_unlocked(s, stream)
```

- Planned Doxygen:
```c
/** \brief jstr_io_fputs. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_io_fputs` (line 1235)

- Kind: macro

- Definition:
```c
#		define jstr_io_fputs(s, stream) fputs(s, stream)
```

- Planned Doxygen:
```c
/** \brief jstr_io_fputs. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_io_fputws` (line 1238)

- Kind: macro

- Definition:
```c
#		define jstr_io_fputws(ws, stream) fputws_unlocked(ws, stream)
```

- Planned Doxygen:
```c
/** \brief jstr_io_fputws. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_io_fputws` (line 1240)

- Kind: macro

- Definition:
```c
#		define jstr_io_fputws(ws, stream) fputws(ws, stream)
```

- Planned Doxygen:
```c
/** \brief jstr_io_fputws. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_io_putc` (line 1243)

- Kind: macro

- Definition:
```c
#		define jstr_io_putc(c, stream) putc_unlocked(c, stream)
```

- Planned Doxygen:
```c
/** \brief jstr_io_putc. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_io_putc` (line 1245)

- Kind: macro

- Definition:
```c
#		define jstr_io_putc(c, stream) putc(c, stream)
```

- Planned Doxygen:
```c
/** \brief jstr_io_putc. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_io_putchar` (line 1248)

- Kind: macro

- Definition:
```c
#		define jstr_io_putchar(c) putchar_unlocked(c)
```

- Planned Doxygen:
```c
/** \brief jstr_io_putchar. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_io_putchar` (line 1250)

- Kind: macro

- Definition:
```c
#		define jstr_io_putchar(c) putchar(c)
```

- Planned Doxygen:
```c
/** \brief jstr_io_putchar. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_io_fwrite` (line 1253)

- Kind: macro

- Definition:
```c
#		define jstr_io_fwrite(ptr, size, n, stream) fwrite_unlocked(ptr, size, n, stream)
```

- Planned Doxygen:
```c
/** \brief jstr_io_fwrite. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_io_fwrite` (line 1255)

- Kind: macro

- Definition:
```c
#		define jstr_io_fwrite(ptr, size, n, stream) fwrite(ptr, size, n, stream)
```

- Planned Doxygen:
```c
/** \brief jstr_io_fwrite. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_io_fputc` (line 1258)

- Kind: macro

- Definition:
```c
#		define jstr_io_fputc(c, stream) fputc_unlocked(c, stream)
```

- Planned Doxygen:
```c
/** \brief jstr_io_fputc. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_io_fputc` (line 1260)

- Kind: macro

- Definition:
```c
#		define jstr_io_fputc(c, stream) fputc(c, stream)
```

- Planned Doxygen:
```c
/** \brief jstr_io_fputc. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_io_clearerr` (line 1264)

- Kind: macro

- Definition:
```c
#		define jstr_io_clearerr(stream) clearerr_unlocked(stream)
```

- Planned Doxygen:
```c
/** \brief jstr_io_clearerr. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_io_clearerr` (line 1266)

- Kind: macro

- Definition:
```c
#		define jstr_io_clearerr(stream) clearerr(stream)
```

- Planned Doxygen:
```c
/** \brief jstr_io_clearerr. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_io_feof` (line 1269)

- Kind: macro

- Definition:
```c
#		define jstr_io_feof(stream) feof_unlocked(stream)
```

- Planned Doxygen:
```c
/** \brief jstr_io_feof. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_io_feof` (line 1271)

- Kind: macro

- Definition:
```c
#		define jstr_io_feof(stream) feof(stream)
```

- Planned Doxygen:
```c
/** \brief jstr_io_feof. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_io_ferror` (line 1274)

- Kind: macro

- Definition:
```c
#		define jstr_io_ferror(stream) ferror_unlocked(stream)
```

- Planned Doxygen:
```c
/** \brief jstr_io_ferror. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_io_ferror` (line 1276)

- Kind: macro

- Definition:
```c
#		define jstr_io_ferror(stream) ferror(stream)
```

- Planned Doxygen:
```c
/** \brief jstr_io_ferror. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_io_fileno` (line 1279)

- Kind: macro

- Definition:
```c
#		define jstr_io_fileno(stream) fileno_unlocked(stream)
```

- Planned Doxygen:
```c
/** \brief jstr_io_fileno. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_io_fileno` (line 1281)

- Kind: macro

- Definition:
```c
#		define jstr_io_fileno(stream) fileno(stream)
```

- Planned Doxygen:
```c
/** \brief jstr_io_fileno. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_io_fflush` (line 1284)

- Kind: macro

- Definition:
```c
#		define jstr_io_fflush(stream) fflush_unlocked(stream)
```

- Planned Doxygen:
```c
/** \brief jstr_io_fflush. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_io_fflush` (line 1286)

- Kind: macro

- Definition:
```c
#		define jstr_io_fflush(stream) fflush(stream)
```

- Planned Doxygen:
```c
/** \brief jstr_io_fflush. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_DIRENT_D_TYPE` (line 1291)

- Kind: macro

- Definition:
```c
#			define JSTR_HAVE_DIRENT_D_TYPE 1
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_DIRENT_D_TYPE. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_DIRENT_D_RECLEN` (line 1294)

- Kind: macro

- Definition:
```c
#			define JSTR_HAVE_DIRENT_D_RECLEN 1
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_DIRENT_D_RECLEN. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_DIRENT_D_NAMLEN` (line 1297)

- Kind: macro

- Definition:
```c
#			define JSTR_HAVE_DIRENT_D_NAMLEN 1
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_DIRENT_D_NAMLEN. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_MEMMEM_OPTIMIZED` (line 1304)

- Kind: macro

- Definition:
```c
#			define JSTR_HAVE_MEMMEM_OPTIMIZED 1
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_MEMMEM_OPTIMIZED. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_MEMCHR_OPTIMIZED` (line 1307)

- Kind: macro

- Definition:
```c
#			define JSTR_HAVE_MEMCHR_OPTIMIZED 1
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_MEMCHR_OPTIMIZED. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_STRSTR_OPTIMIZED` (line 1310)

- Kind: macro

- Definition:
```c
#			define JSTR_HAVE_STRSTR_OPTIMIZED 1
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_STRSTR_OPTIMIZED. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_STRCSPN_OPTIMIZED` (line 1313)

- Kind: macro

- Definition:
```c
#			define JSTR_HAVE_STRCSPN_OPTIMIZED 1
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_STRCSPN_OPTIMIZED. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_STRPBRK_OPTIMIZED` (line 1316)

- Kind: macro

- Definition:
```c
#			define JSTR_HAVE_STRPBRK_OPTIMIZED 1
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_STRPBRK_OPTIMIZED. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_STRCHR_OPTIMIZED` (line 1319)

- Kind: macro

- Definition:
```c
#			define JSTR_HAVE_STRCHR_OPTIMIZED 1
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_STRCHR_OPTIMIZED. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_STRCPY_OPTIMIZED` (line 1322)

- Kind: macro

- Definition:
```c
#			define JSTR_HAVE_STRCPY_OPTIMIZED 1
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_STRCPY_OPTIMIZED. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_STRLEN_OPTIMIZED` (line 1325)

- Kind: macro

- Definition:
```c
#			define JSTR_HAVE_STRLEN_OPTIMIZED 1
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_STRLEN_OPTIMIZED. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_BUILTIN_MEMCMP` (line 1330)

- Kind: macro

- Definition:
```c
#		define JSTR_HAVE_BUILTIN_MEMCMP 1
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_BUILTIN_MEMCMP. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_UNALIGNED_ACCESS` (line 1334)

- Kind: macro

- Definition:
```c
#		define JSTR_HAVE_UNALIGNED_ACCESS 1
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_UNALIGNED_ACCESS. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_LP64` (line 1338)

- Kind: macro

- Definition:
```c
#		define JSTR_LP64 0
```

- Planned Doxygen:
```c
/** \brief JSTR_LP64. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_LP32` (line 1341)

- Kind: macro

- Definition:
```c
#		define JSTR_LP32 0
```

- Planned Doxygen:
```c
/** \brief JSTR_LP32. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_LP_UNKNOWN` (line 1344)

- Kind: macro

- Definition:
```c
#		define JSTR_LP_UNKNOWN 0
```

- Planned Doxygen:
```c
/** \brief JSTR_LP_UNKNOWN. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_PANIC` (line 1347)

- Kind: macro

- Definition:
```c
#		define JSTR_PANIC 0
```

- Planned Doxygen:
```c
/** \brief JSTR_PANIC. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ENDIAN_BIG` (line 1350)

- Kind: macro

- Definition:
```c
#		define JSTR_ENDIAN_BIG 0
```

- Planned Doxygen:
```c
/** \brief JSTR_ENDIAN_BIG. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ENDIAN_LITTLE` (line 1353)

- Kind: macro

- Definition:
```c
#		define JSTR_ENDIAN_LITTLE 0
```

- Planned Doxygen:
```c
/** \brief JSTR_ENDIAN_LITTLE. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ENDIAN_UNKNOWN` (line 1356)

- Kind: macro

- Definition:
```c
#		define JSTR_ENDIAN_UNKNOWN 0
```

- Planned Doxygen:
```c
/** \brief JSTR_ENDIAN_UNKNOWN. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_STATIC_ASSERT` (line 1359)

- Kind: macro

- Definition:
```c
#		define JSTR_HAVE_STATIC_ASSERT 0
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_STATIC_ASSERT. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_STATIC_ASSERT` (line 1362)

- Kind: macro

- Definition:
```c
#		define JSTR_HAVE_STATIC_ASSERT 0
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_STATIC_ASSERT. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_VLA` (line 1365)

- Kind: macro

- Definition:
```c
#		define JSTR_HAVE_VLA 0
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_VLA. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_ALLOCA` (line 1368)

- Kind: macro

- Definition:
```c
#		define JSTR_HAVE_ALLOCA 0
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_ALLOCA. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_GENERIC` (line 1371)

- Kind: macro

- Definition:
```c
#		define JSTR_HAVE_GENERIC 0
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_GENERIC. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_TYPEOF` (line 1374)

- Kind: macro

- Definition:
```c
#		define JSTR_HAVE_TYPEOF 0
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_TYPEOF. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_ATTR_MAY_ALIAS` (line 1377)

- Kind: macro

- Definition:
```c
#		define JSTR_HAVE_ATTR_MAY_ALIAS 0
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_ATTR_MAY_ALIAS. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_FILENO` (line 1380)

- Kind: macro

- Definition:
```c
#		define JSTR_HAVE_FILENO 0
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_FILENO. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_STRCASECMP` (line 1383)

- Kind: macro

- Definition:
```c
#		define JSTR_HAVE_STRCASECMP 0
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_STRCASECMP. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_STRNCASECMP` (line 1386)

- Kind: macro

- Definition:
```c
#		define JSTR_HAVE_STRNCASECMP 0
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_STRNCASECMP. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_MEMCCPY` (line 1389)

- Kind: macro

- Definition:
```c
#		define JSTR_HAVE_MEMCCPY 0
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_MEMCCPY. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_MEMMEM` (line 1392)

- Kind: macro

- Definition:
```c
#		define JSTR_HAVE_MEMMEM 0
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_MEMMEM. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_MEMRCHR` (line 1395)

- Kind: macro

- Definition:
```c
#		define JSTR_HAVE_MEMRCHR 0
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_MEMRCHR. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_STRCHRNUL` (line 1398)

- Kind: macro

- Definition:
```c
#		define JSTR_HAVE_STRCHRNUL 0
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_STRCHRNUL. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_FGETS_UNLOCKED` (line 1401)

- Kind: macro

- Definition:
```c
#		define JSTR_HAVE_FGETS_UNLOCKED 0
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_FGETS_UNLOCKED. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_FPUTS_UNLOCKED` (line 1404)

- Kind: macro

- Definition:
```c
#		define JSTR_HAVE_FPUTS_UNLOCKED 0
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_FPUTS_UNLOCKED. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_GETWC_UNLOCKED` (line 1407)

- Kind: macro

- Definition:
```c
#		define JSTR_HAVE_GETWC_UNLOCKED 0
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_GETWC_UNLOCKED. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_GETWCHAR_UNLOCKED` (line 1410)

- Kind: macro

- Definition:
```c
#		define JSTR_HAVE_GETWCHAR_UNLOCKED 0
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_GETWCHAR_UNLOCKED. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_FGETWC_UNLOCKED` (line 1413)

- Kind: macro

- Definition:
```c
#		define JSTR_HAVE_FGETWC_UNLOCKED 0
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_FGETWC_UNLOCKED. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_FPUTWC_UNLOCKED` (line 1416)

- Kind: macro

- Definition:
```c
#		define JSTR_HAVE_FPUTWC_UNLOCKED 0
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_FPUTWC_UNLOCKED. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_PUTWCHAR_UNLOCKED` (line 1419)

- Kind: macro

- Definition:
```c
#		define JSTR_HAVE_PUTWCHAR_UNLOCKED 0
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_PUTWCHAR_UNLOCKED. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_FGETWS_UNLOCKED` (line 1422)

- Kind: macro

- Definition:
```c
#		define JSTR_HAVE_FGETWS_UNLOCKED 0
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_FGETWS_UNLOCKED. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_FPUTWS_UNLOCKED` (line 1425)

- Kind: macro

- Definition:
```c
#		define JSTR_HAVE_FPUTWS_UNLOCKED 0
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_FPUTWS_UNLOCKED. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_WMEMPCPY` (line 1428)

- Kind: macro

- Definition:
```c
#		define JSTR_HAVE_WMEMPCPY 0
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_WMEMPCPY. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_MEMPCPY` (line 1431)

- Kind: macro

- Definition:
```c
#		define JSTR_HAVE_MEMPCPY 0
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_MEMPCPY. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_STRCASESTR` (line 1434)

- Kind: macro

- Definition:
```c
#		define JSTR_HAVE_STRCASESTR 0
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_STRCASESTR. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_GETC_UNLOCKED` (line 1437)

- Kind: macro

- Definition:
```c
#		define JSTR_HAVE_GETC_UNLOCKED 0
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_GETC_UNLOCKED. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_GETCHAR_UNLOCKED` (line 1440)

- Kind: macro

- Definition:
```c
#		define JSTR_HAVE_GETCHAR_UNLOCKED 0
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_GETCHAR_UNLOCKED. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_PUTC_UNLOCKED` (line 1443)

- Kind: macro

- Definition:
```c
#		define JSTR_HAVE_PUTC_UNLOCKED 0
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_PUTC_UNLOCKED. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_PUTCHAR_UNLOCKED` (line 1446)

- Kind: macro

- Definition:
```c
#		define JSTR_HAVE_PUTCHAR_UNLOCKED 0
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_PUTCHAR_UNLOCKED. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_FREAD_UNLOCKED` (line 1449)

- Kind: macro

- Definition:
```c
#		define JSTR_HAVE_FREAD_UNLOCKED 0
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_FREAD_UNLOCKED. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_FWRITE_UNLOCKED` (line 1452)

- Kind: macro

- Definition:
```c
#		define JSTR_HAVE_FWRITE_UNLOCKED 0
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_FWRITE_UNLOCKED. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_FPUTC_UNLOCKED` (line 1455)

- Kind: macro

- Definition:
```c
#		define JSTR_HAVE_FPUTC_UNLOCKED 0
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_FPUTC_UNLOCKED. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_FGETC_UNLOCKED` (line 1458)

- Kind: macro

- Definition:
```c
#		define JSTR_HAVE_FGETC_UNLOCKED 0
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_FGETC_UNLOCKED. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_CLEARERR_UNLOCKED` (line 1461)

- Kind: macro

- Definition:
```c
#		define JSTR_HAVE_CLEARERR_UNLOCKED 0
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_CLEARERR_UNLOCKED. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_FEOF_UNLOCKED` (line 1464)

- Kind: macro

- Definition:
```c
#		define JSTR_HAVE_FEOF_UNLOCKED 0
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_FEOF_UNLOCKED. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_FERROR_UNLOCKED` (line 1467)

- Kind: macro

- Definition:
```c
#		define JSTR_HAVE_FERROR_UNLOCKED 0
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_FERROR_UNLOCKED. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_FILENO_UNLOCKED` (line 1470)

- Kind: macro

- Definition:
```c
#		define JSTR_HAVE_FILENO_UNLOCKED 0
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_FILENO_UNLOCKED. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_FFLUSH_UNLOCKED` (line 1473)

- Kind: macro

- Definition:
```c
#		define JSTR_HAVE_FFLUSH_UNLOCKED 0
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_FFLUSH_UNLOCKED. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_STPCPY` (line 1476)

- Kind: macro

- Definition:
```c
#		define JSTR_HAVE_STPCPY 0
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_STPCPY. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_STRNLEN` (line 1479)

- Kind: macro

- Definition:
```c
#		define JSTR_HAVE_STRNLEN 0
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_STRNLEN. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_STRNDUP` (line 1482)

- Kind: macro

- Definition:
```c
#		define JSTR_HAVE_STRNDUP 0
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_STRNDUP. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_STRDUP` (line 1485)

- Kind: macro

- Definition:
```c
#		define JSTR_HAVE_STRDUP 0
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_STRDUP. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_STRDUPA` (line 1488)

- Kind: macro

- Definition:
```c
#		define JSTR_HAVE_STRDUPA 0
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_STRDUPA. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_STRNDUPA` (line 1491)

- Kind: macro

- Definition:
```c
#		define JSTR_HAVE_STRNDUPA 0
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_STRNDUPA. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_POPEN` (line 1494)

- Kind: macro

- Definition:
```c
#		define JSTR_HAVE_POPEN 0
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_POPEN. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_PCLOSE` (line 1497)

- Kind: macro

- Definition:
```c
#		define JSTR_HAVE_PCLOSE 0
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_PCLOSE. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_GCVT` (line 1500)

- Kind: macro

- Definition:
```c
#		define JSTR_HAVE_GCVT 0
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_GCVT. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_ECVT` (line 1503)

- Kind: macro

- Definition:
```c
#		define JSTR_HAVE_ECVT 0
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_ECVT. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_FCVT` (line 1506)

- Kind: macro

- Definition:
```c
#		define JSTR_HAVE_FCVT 0
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_FCVT. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_QECVT` (line 1509)

- Kind: macro

- Definition:
```c
#		define JSTR_HAVE_QECVT 0
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_QECVT. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_QFCVT` (line 1512)

- Kind: macro

- Definition:
```c
#		define JSTR_HAVE_QFCVT 0
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_QFCVT. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_QGCVT` (line 1515)

- Kind: macro

- Definition:
```c
#		define JSTR_HAVE_QGCVT 0
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_QGCVT. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_QECVT_R` (line 1518)

- Kind: macro

- Definition:
```c
#		define JSTR_HAVE_QECVT_R 0
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_QECVT_R. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_QFCVT_R` (line 1521)

- Kind: macro

- Definition:
```c
#		define JSTR_HAVE_QFCVT_R 0
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_QFCVT_R. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_ECVT_R` (line 1524)

- Kind: macro

- Definition:
```c
#		define JSTR_HAVE_ECVT_R 0
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_ECVT_R. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_FCVT_R` (line 1527)

- Kind: macro

- Definition:
```c
#		define JSTR_HAVE_FCVT_R 0
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_FCVT_R. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_BCMP` (line 1530)

- Kind: macro

- Definition:
```c
#		define JSTR_HAVE_BCMP 0
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_BCMP. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_BCOPY` (line 1533)

- Kind: macro

- Definition:
```c
#		define JSTR_HAVE_BCOPY 0
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_BCOPY. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_BZERO` (line 1536)

- Kind: macro

- Definition:
```c
#		define JSTR_HAVE_BZERO 0
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_BZERO. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_ATFILE` (line 1539)

- Kind: macro

- Definition:
```c
#		define JSTR_HAVE_ATFILE 0
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_ATFILE. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_FCHDIR` (line 1542)

- Kind: macro

- Definition:
```c
#		define JSTR_HAVE_FCHDIR 0
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_FCHDIR. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_FDOPENDIR` (line 1545)

- Kind: macro

- Definition:
```c
#		define JSTR_HAVE_FDOPENDIR 0
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_FDOPENDIR. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_DIRENT_D_TYPE` (line 1548)

- Kind: macro

- Definition:
```c
#		define JSTR_HAVE_DIRENT_D_TYPE 0
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_DIRENT_D_TYPE. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_DIRENT_D_RECLEN` (line 1551)

- Kind: macro

- Definition:
```c
#		define JSTR_HAVE_DIRENT_D_RECLEN 0
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_DIRENT_D_RECLEN. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_DIRENT_D_NAMLEN` (line 1554)

- Kind: macro

- Definition:
```c
#		define JSTR_HAVE_DIRENT_D_NAMLEN 0
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_DIRENT_D_NAMLEN. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_MEMMEM_OPTIMIZED` (line 1557)

- Kind: macro

- Definition:
```c
#		define JSTR_HAVE_MEMMEM_OPTIMIZED 0
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_MEMMEM_OPTIMIZED. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_MEMCHR_OPTIMIZED` (line 1560)

- Kind: macro

- Definition:
```c
#		define JSTR_HAVE_MEMCHR_OPTIMIZED 0
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_MEMCHR_OPTIMIZED. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_STRSTR_OPTIMIZED` (line 1563)

- Kind: macro

- Definition:
```c
#		define JSTR_HAVE_STRSTR_OPTIMIZED 0
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_STRSTR_OPTIMIZED. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_STRCASESTR_OPTIMIZED` (line 1566)

- Kind: macro

- Definition:
```c
#		define JSTR_HAVE_STRCASESTR_OPTIMIZED 0
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_STRCASESTR_OPTIMIZED. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_STRCSPN_OPTIMIZED` (line 1569)

- Kind: macro

- Definition:
```c
#		define JSTR_HAVE_STRCSPN_OPTIMIZED 0
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_STRCSPN_OPTIMIZED. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_STRPBRK_OPTIMIZED` (line 1572)

- Kind: macro

- Definition:
```c
#		define JSTR_HAVE_STRPBRK_OPTIMIZED 0
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_STRPBRK_OPTIMIZED. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_STRCHR_OPTIMIZED` (line 1575)

- Kind: macro

- Definition:
```c
#		define JSTR_HAVE_STRCHR_OPTIMIZED 0
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_STRCHR_OPTIMIZED. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_STRCPY_OPTIMIZED` (line 1578)

- Kind: macro

- Definition:
```c
#		define JSTR_HAVE_STRCPY_OPTIMIZED 0
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_STRCPY_OPTIMIZED. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_STRLEN_OPTIMIZED` (line 1581)

- Kind: macro

- Definition:
```c
#		define JSTR_HAVE_STRLEN_OPTIMIZED 0
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_STRLEN_OPTIMIZED. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_BUILTIN_MEMCMP` (line 1584)

- Kind: macro

- Definition:
```c
#		define JSTR_HAVE_BUILTIN_MEMCMP 0
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_BUILTIN_MEMCMP. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_UNALIGNED_ACCESS` (line 1587)

- Kind: macro

- Definition:
```c
#		define JSTR_HAVE_UNALIGNED_ACCESS 0
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_UNALIGNED_ACCESS. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_NANOSLEEP` (line 1590)

- Kind: macro

- Definition:
```c
#		define JSTR_HAVE_NANOSLEEP 0
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_NANOSLEEP. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_ASPRINTF` (line 1593)

- Kind: macro

- Definition:
```c
#		define JSTR_HAVE_ASPRINTF 0
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_ASPRINTF. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_VASPRINTF` (line 1596)

- Kind: macro

- Definition:
```c
#		define JSTR_HAVE_VASPRINTF 0
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_VASPRINTF. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_READV` (line 1599)

- Kind: macro

- Definition:
```c
#		define JSTR_HAVE_READV 0
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_READV. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_WRITEV` (line 1602)

- Kind: macro

- Definition:
```c
#		define JSTR_HAVE_WRITEV 0
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_WRITEV. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_PREADV` (line 1605)

- Kind: macro

- Definition:
```c
#		define JSTR_HAVE_PREADV 0
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_PREADV. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_PWRITEV` (line 1608)

- Kind: macro

- Definition:
```c
#		define JSTR_HAVE_PWRITEV 0
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_PWRITEV. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_PREADV2` (line 1611)

- Kind: macro

- Definition:
```c
#		define JSTR_HAVE_PREADV2 0
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_PREADV2. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_PWRITEV2` (line 1614)

- Kind: macro

- Definition:
```c
#		define JSTR_HAVE_PWRITEV2 0
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_PWRITEV2. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_PREAD` (line 1618)

- Kind: macro

- Definition:
```c
#	define JSTR_HAVE_PREAD 0
```

- Existing comment:
```c
/* \brief Macro JSTR_HAVE_PREAD. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_HAVE_PREAD. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_PWRITE` (line 1622)

- Kind: macro

- Definition:
```c
#	define JSTR_HAVE_PWRITE 0
```

- Existing comment:
```c
/* \brief Macro JSTR_HAVE_PWRITE. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_HAVE_PWRITE. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_PREAD` (line 1626)

- Kind: macro

- Definition:
```c
#	define JSTR_HAVE_PREAD 0
```

- Existing comment:
```c
/* \brief Macro JSTR_HAVE_PREAD. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_HAVE_PREAD. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_PWRITE` (line 1630)

- Kind: macro

- Definition:
```c
#	define JSTR_HAVE_PWRITE 0
```

- Existing comment:
```c
/* \brief Macro JSTR_HAVE_PWRITE. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_HAVE_PWRITE. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_PREAD` (line 1634)

- Kind: macro

- Definition:
```c
#	define JSTR_HAVE_PREAD 0
```

- Existing comment:
```c
/* \brief Macro JSTR_HAVE_PREAD. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_HAVE_PREAD. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_PWRITE` (line 1638)

- Kind: macro

- Definition:
```c
#	define JSTR_HAVE_PWRITE 0
```

- Existing comment:
```c
/* \brief Macro JSTR_HAVE_PWRITE. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_HAVE_PWRITE. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


### Types


#### `jstr_ret_ty` (line 39)

- Kind: type

- Definition:
```c
typedef enum {
	JSTR_RET_ERR = -1,
	JSTR_RET_SUCC = 0
} jstr_ret_ty;
```

- Planned Doxygen:
```c
/** \brief jstr_ret_ty. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


### Functions


#### `jstr_internal_verr` (line 955)

- Kind: function

- Definition:
```c
/* \brief Print an errno-prefixed formatted error message; internal. */
JSTR_FUNC_VOID_MAY_NULL
JSTR_NONNULL((1))
JSTR_NONNULL((3))
JSTR_ATTR_FORMAT(printf, 4, 0)
JSTR_ATTR_NOINLINE
JSTR_ATTR_COLD
static int
jstr_internal_verr(const char *JSTR_RESTRICT filename, const unsigned int line, const char *JSTR_RESTRICT func, const char *JSTR_RESTRICT fmt, va_list args) JSTR_NOEXCEPT
{
	int err = errno;
	int ret;
	ret = fprintf(stderr, "%s:%d:%s(): errno (%d): %s: ", filename, line, func, err, strerror(err));
	if (ret < 0)
		return -1;
	ret = vfprintf(stderr, fmt, args);
	if (ret < 0)
		return -1;
	return 0;
}
```

- Planned Doxygen:
```c
/** \brief jstr_internal_verr. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_internal_err` (line 976)

- Kind: function

- Definition:
```c
/* \brief Print an errno-prefixed formatted error message (variadic); internal. */
JSTR_FUNC_VOID_MAY_NULL
JSTR_NONNULL((1))
JSTR_NONNULL((3))
JSTR_ATTR_FORMAT(printf, 4, 5)
JSTR_ATTR_NOINLINE
JSTR_ATTR_COLD
static int
jstr_internal_err(const char *JSTR_RESTRICT filename, const unsigned int line, const char *JSTR_RESTRICT func, const char *JSTR_RESTRICT fmt, ...) JSTR_NOEXCEPT
{
	va_list args;
	va_start(args, fmt);
	const int ret = jstr_internal_verr(filename, line, func, fmt, args);
	va_end(args);
	return ret > 0 ? 0 : -1;
}
```

- Planned Doxygen:
```c
/** \brief jstr_internal_err. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_internal_errdie` (line 993)

- Kind: function

- Definition:
```c
/* \brief Print an errno-prefixed formatted error message and exit; internal. */
JSTR_FUNC_VOID_MAY_NULL
JSTR_NONNULL((1))
JSTR_NONNULL((3))
JSTR_ATTR_FORMAT(printf, 4, 5)
JSTR_ATTR_NOINLINE
JSTR_ATTR_COLD
static void
jstr_internal_errdie(const char *JSTR_RESTRICT filename, const unsigned int line, const char *JSTR_RESTRICT func, const char *JSTR_RESTRICT fmt, ...) JSTR_NOEXCEPT
{
	va_list args;
	va_start(args, fmt);
	jstr_internal_verr(filename, line, func, fmt, args);
	va_end(args);
	exit(EXIT_FAILURE);
}
```

- Planned Doxygen:
```c
/** \brief jstr_internal_errdie. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


## include/pointer-arith.h


### Macros


#### `JSTR_PTR_ARITH_H` (line 6)

- Kind: macro

- Definition:
```c
#	define JSTR_PTR_ARITH_H 1
```

- Existing comment:
```c
/* \brief Pointer-arithmetic helper macro (JSTR_PTR_ARITH_H). */
```

- Planned Doxygen:
```c
/** \brief Pointer-arithmetic helper macro (JSTR_PTR_ARITH_H). */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ALIGN_DOWN` (line 11)

- Kind: macro

- Definition:
```c
#	define JSTR_ALIGN_DOWN(base, size)                          ((base) & -((size_t)(size)))
```

- Existing comment:
```c
/* \brief Pointer-arithmetic helper macro (JSTR_ALIGN_DOWN). */
```

- Planned Doxygen:
```c
/** \brief Pointer-arithmetic helper macro (JSTR_ALIGN_DOWN). */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ALIGN_UP` (line 13)

- Kind: macro

- Definition:
```c
#	define JSTR_ALIGN_UP(base, size)                            JSTR_ALIGN_DOWN((base) + (size_t)(size) - 1, (size))
```

- Existing comment:
```c
/* \brief Pointer-arithmetic helper macro (JSTR_ALIGN_UP). */
```

- Planned Doxygen:
```c
/** \brief Pointer-arithmetic helper macro (JSTR_ALIGN_UP). */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ALIGN_UP_STR` (line 15)

- Kind: macro

- Definition:
```c
#	define JSTR_ALIGN_UP_STR(base)                              ((size_t)JSTR_ALIGN_UP(base, JSTR_MALLOC_ALIGNMENT))
```

- Existing comment:
```c
/* \brief Pointer-arithmetic helper macro (JSTR_ALIGN_UP_STR). */
```

- Planned Doxygen:
```c
/** \brief Pointer-arithmetic helper macro (JSTR_ALIGN_UP_STR). */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_ALIGN_DOWN_STR` (line 17)

- Kind: macro

- Definition:
```c
#	define JSTR_ALIGN_DOWN_STR(base)                            ((size_t)JSTR_ALIGN_DOWN(base, JSTR_MALLOC_ALIGNMENT))
```

- Existing comment:
```c
/* \brief Pointer-arithmetic helper macro (JSTR_ALIGN_DOWN_STR). */
```

- Planned Doxygen:
```c
/** \brief Pointer-arithmetic helper macro (JSTR_ALIGN_DOWN_STR). */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_DIFF` (line 19)

- Kind: macro

- Definition:
```c
#	define JSTR_DIFF(p1, p2)                                    ((size_t)((uintptr_t)(p1) - (uintptr_t)(p2)))
```

- Existing comment:
```c
/* \brief Pointer-arithmetic helper macro (JSTR_DIFF). */
```

- Planned Doxygen:
```c
/** \brief Pointer-arithmetic helper macro (JSTR_DIFF). */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_PTR_TOPTR` (line 21)

- Kind: macro

- Definition:
```c
#	define JSTR_PTR_TOPTR(p)                                    ((uintptr_t)p)
```

- Existing comment:
```c
/* \brief Pointer-arithmetic helper macro (JSTR_PTR_TOPTR). */
```

- Planned Doxygen:
```c
/** \brief Pointer-arithmetic helper macro (JSTR_PTR_TOPTR). */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_PTR_DIFF` (line 23)

- Kind: macro

- Definition:
```c
#	define JSTR_PTR_DIFF(p1, p2)                                ((ptrdiff_t)((uintptr_t)(p1) - (uintptr_t)(p2)))
```

- Existing comment:
```c
/* \brief Pointer-arithmetic helper macro (JSTR_PTR_DIFF). */
```

- Planned Doxygen:
```c
/** \brief Pointer-arithmetic helper macro (JSTR_PTR_DIFF). */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_PTR_IS_NOT_ALIGNED` (line 25)

- Kind: macro

- Definition:
```c
#	define JSTR_PTR_IS_NOT_ALIGNED(base, size)                  (((uintptr_t)(base)) & ((size_t)(size) - 1))
```

- Existing comment:
```c
/* \brief Pointer-arithmetic helper macro (JSTR_PTR_IS_NOT_ALIGNED). */
```

- Planned Doxygen:
```c
/** \brief Pointer-arithmetic helper macro (JSTR_PTR_IS_NOT_ALIGNED). */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_PTR_IS_ALIGNED` (line 27)

- Kind: macro

- Definition:
```c
#	define JSTR_PTR_IS_ALIGNED(base, size)                      (!(JSTR_PTR_IS_NOT_ALIGNED((uintptr_t)base, (size_t)(size))))
```

- Existing comment:
```c
/* \brief Pointer-arithmetic helper macro (JSTR_PTR_IS_ALIGNED). */
```

- Planned Doxygen:
```c
/** \brief Pointer-arithmetic helper macro (JSTR_PTR_IS_ALIGNED). */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_PTR_ALIGN_DOWN` (line 29)

- Kind: macro

- Definition:
```c
#	define JSTR_PTR_ALIGN_DOWN(base, size)                      (uintptr_t)JSTR_ALIGN_DOWN(((uintptr_t)base), (size_t)(size))
```

- Existing comment:
```c
/* \brief Pointer-arithmetic helper macro (JSTR_PTR_ALIGN_DOWN). */
```

- Planned Doxygen:
```c
/** \brief Pointer-arithmetic helper macro (JSTR_PTR_ALIGN_DOWN). */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_PTR_ALIGN_UP` (line 31)

- Kind: macro

- Definition:
```c
#	define JSTR_PTR_ALIGN_UP(base, size)                        (uintptr_t)JSTR_ALIGN_UP(((uintptr_t)base), (size_t)(size))
```

- Existing comment:
```c
/* \brief Pointer-arithmetic helper macro (JSTR_PTR_ALIGN_UP). */
```

- Planned Doxygen:
```c
/** \brief Pointer-arithmetic helper macro (JSTR_PTR_ALIGN_UP). */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_PTR_IS_ALIGNED_STR` (line 33)

- Kind: macro

- Definition:
```c
#	define JSTR_PTR_IS_ALIGNED_STR(base)                        JSTR_PTR_IS_ALIGNED((uintptr_t)base, JSTR_MALLOC_ALIGNMENT)
```

- Existing comment:
```c
/* \brief Pointer-arithmetic helper macro (JSTR_PTR_IS_ALIGNED_STR). */
```

- Planned Doxygen:
```c
/** \brief Pointer-arithmetic helper macro (JSTR_PTR_IS_ALIGNED_STR). */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_PTR_NOT_CROSSING_PAGE` (line 35)

- Kind: macro

- Definition:
```c
#	define JSTR_PTR_NOT_CROSSING_PAGE(ptr, obj_size, page_size) ((size_t)JSTR_DIFF(JSTR_PTR_ALIGN_UP(ptr, page_size), ptr) >= (size_t)obj_size)
```

- Existing comment:
```c
/* \brief Pointer-arithmetic helper macro (JSTR_PTR_NOT_CROSSING_PAGE). */
```

- Planned Doxygen:
```c
/** \brief Pointer-arithmetic helper macro (JSTR_PTR_NOT_CROSSING_PAGE). */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


### Types


### Functions


## include/regex.h


### Macros


#### `JSTR_REGEX_H` (line 10)

- Kind: macro

- Definition:
```c
#	define JSTR_REGEX_H 1
```

- Existing comment:
```c
/* \brief Macro JSTR_REGEX_H. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_REGEX_H. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_IMPLEMENTATION` (line 30)

- Kind: macro

- Definition:
```c
#		define JSTR_IMPLEMENTATION 1
```

- Planned Doxygen:
```c
/** \brief JSTR_IMPLEMENTATION. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_re_chkcomp` (line 34)

- Kind: macro

- Definition:
```c
#	define jstr_re_chkcomp(errcode) jstr_unlikely((errcode) != JSTR_RE_RET_NOERROR)
```

- Existing comment:
```c
/* \brief Macro jstr_re_chkcomp. */
```

- Planned Doxygen:
```c
/** \brief Macro jstr_re_chkcomp. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_re_chkexec` (line 36)

- Kind: macro

- Definition:
```c
#	define jstr_re_chkexec(errcode) (jstr_re_chkcomp(errcode) && jstr_unlikely((errcode) != JSTR_RE_RET_NOMATCH))
```

- Existing comment:
```c
/* \brief Macro jstr_re_chkexec. */
```

- Planned Doxygen:
```c
/** \brief Macro jstr_re_chkexec. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_re_chk` (line 38)

- Kind: macro

- Definition:
```c
#	define jstr_re_chk(errcode)     jstr_unlikely((errcode) < 0)
```

- Existing comment:
```c
/* \brief Macro jstr_re_chk. */
```

- Planned Doxygen:
```c
/** \brief Macro jstr_re_chk. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `R` (line 40)

- Kind: macro

- Definition:
```c
#	define R JSTR_RESTRICT
```

- Planned Doxygen:
```c
/** \brief R. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_RE_CF_EXTENDED` (line 44)

- Kind: macro

- Definition:
```c
#	define JSTR_RE_CF_EXTENDED REG_EXTENDED
```

- Existing comment:
```c
/* \brief Macro JSTR_RE_CF_EXTENDED. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_RE_CF_EXTENDED. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_RE_CF_ICASE` (line 46)

- Kind: macro

- Definition:
```c
#	define JSTR_RE_CF_ICASE    REG_ICASE
```

- Existing comment:
```c
/* \brief Macro JSTR_RE_CF_ICASE. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_RE_CF_ICASE. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_RE_CF_NEWLINE` (line 48)

- Kind: macro

- Definition:
```c
#	define JSTR_RE_CF_NEWLINE  REG_NEWLINE
```

- Existing comment:
```c
/* \brief Macro JSTR_RE_CF_NEWLINE. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_RE_CF_NEWLINE. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_RE_EF_NOSUB` (line 52)

- Kind: macro

- Definition:
```c
#	define JSTR_RE_EF_NOSUB  REG_NOSUB
```

- Existing comment:
```c
/* \brief Macro JSTR_RE_EF_NOSUB. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_RE_EF_NOSUB. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_RE_EF_NOTBOL` (line 54)

- Kind: macro

- Definition:
```c
#	define JSTR_RE_EF_NOTBOL REG_NOTBOL
```

- Existing comment:
```c
/* \brief Macro JSTR_RE_EF_NOTBOL. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_RE_EF_NOTBOL. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_RE_EF_NOTEOL` (line 56)

- Kind: macro

- Definition:
```c
#	define JSTR_RE_EF_NOTEOL REG_NOTEOL
```

- Existing comment:
```c
/* \brief Macro JSTR_RE_EF_NOTEOL. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_RE_EF_NOTEOL. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_RE_EF_STARTEND` (line 60)

- Kind: macro

- Definition:
```c
#		define JSTR_RE_EF_STARTEND REG_STARTEND
```

- Planned Doxygen:
```c
/** \brief JSTR_RE_EF_STARTEND. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_RE_RET_NOERROR` (line 75)

- Kind: macro

- Definition:
```c
#	define JSTR_RE_RET_NOERROR JSTR_RE_RET_NOERROR
```

- Existing comment:
```c
/* \brief Macro JSTR_RE_RET_NOERROR. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_RE_RET_NOERROR. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_RE_RET_NOMATCH` (line 78)

- Kind: macro

- Definition:
```c
#	define JSTR_RE_RET_NOMATCH JSTR_RE_RET_NOMATCH
```

- Existing comment:
```c
/* \brief Macro JSTR_RE_RET_NOMATCH. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_RE_RET_NOMATCH. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_RE_RET_BADPAT` (line 82)

- Kind: macro

- Definition:
```c
#	define JSTR_RE_RET_BADPAT JSTR_RE_RET_BADPAT
```

- Existing comment:
```c
/* \brief Macro JSTR_RE_RET_BADPAT. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_RE_RET_BADPAT. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_RE_RET_ECOLLATE` (line 85)

- Kind: macro

- Definition:
```c
#	define JSTR_RE_RET_ECOLLATE JSTR_RE_RET_ECOLLATE
```

- Existing comment:
```c
/* \brief Macro JSTR_RE_RET_ECOLLATE. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_RE_RET_ECOLLATE. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_RE_RET_ECTYPE` (line 88)

- Kind: macro

- Definition:
```c
#	define JSTR_RE_RET_ECTYPE JSTR_RE_RET_ECTYPE
```

- Existing comment:
```c
/* \brief Macro JSTR_RE_RET_ECTYPE. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_RE_RET_ECTYPE. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_RE_RET_EESCAPE` (line 91)

- Kind: macro

- Definition:
```c
#	define JSTR_RE_RET_EESCAPE JSTR_RE_RET_EESCAPE
```

- Existing comment:
```c
/* \brief Macro JSTR_RE_RET_EESCAPE. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_RE_RET_EESCAPE. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_RE_RET_ESUBREG` (line 94)

- Kind: macro

- Definition:
```c
#	define JSTR_RE_RET_ESUBREG JSTR_RE_RET_ESUBREG
```

- Existing comment:
```c
/* \brief Macro JSTR_RE_RET_ESUBREG. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_RE_RET_ESUBREG. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_RE_RET_EBRACK` (line 97)

- Kind: macro

- Definition:
```c
#	define JSTR_RE_RET_EBRACK JSTR_RE_RET_EBRACK
```

- Existing comment:
```c
/* \brief Macro JSTR_RE_RET_EBRACK. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_RE_RET_EBRACK. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_RE_RET_EPAREN` (line 100)

- Kind: macro

- Definition:
```c
#	define JSTR_RE_RET_EPAREN JSTR_RE_RET_EPAREN
```

- Existing comment:
```c
/* \brief Macro JSTR_RE_RET_EPAREN. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_RE_RET_EPAREN. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_RE_RET_EBRACE` (line 103)

- Kind: macro

- Definition:
```c
#	define JSTR_RE_RET_EBRACE JSTR_RE_RET_EBRACE
```

- Existing comment:
```c
/* \brief Macro JSTR_RE_RET_EBRACE. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_RE_RET_EBRACE. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_RE_RET_BADBR` (line 106)

- Kind: macro

- Definition:
```c
#	define JSTR_RE_RET_BADBR JSTR_RE_RET_BADBR
```

- Existing comment:
```c
/* \brief Macro JSTR_RE_RET_BADBR. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_RE_RET_BADBR. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_RE_RET_ERANGE` (line 109)

- Kind: macro

- Definition:
```c
#	define JSTR_RE_RET_ERANGE JSTR_RE_RET_ERANGE
```

- Existing comment:
```c
/* \brief Macro JSTR_RE_RET_ERANGE. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_RE_RET_ERANGE. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_RE_RET_ESPACE` (line 112)

- Kind: macro

- Definition:
```c
#	define JSTR_RE_RET_ESPACE JSTR_RE_RET_ESPACE
```

- Existing comment:
```c
/* \brief Macro JSTR_RE_RET_ESPACE. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_RE_RET_ESPACE. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_RE_RET_BADRPT` (line 115)

- Kind: macro

- Definition:
```c
#	define JSTR_RE_RET_BADRPT JSTR_RE_RET_BADRPT
```

- Existing comment:
```c
/* \brief Macro JSTR_RE_RET_BADRPT. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_RE_RET_BADRPT. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_RE_RET_EEND` (line 120)

- Kind: macro

- Definition:
```c
#		define JSTR_RE_RET_EEND JSTR_RE_RET_EEND
```

- Planned Doxygen:
```c
/** \brief JSTR_RE_RET_EEND. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_RE_RET_ESIZE` (line 125)

- Kind: macro

- Definition:
```c
#		define JSTR_RE_RET_ESIZE REG_ESIZE
```

- Planned Doxygen:
```c
/** \brief JSTR_RE_RET_ESIZE. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_RE_RET_ERPAREN` (line 130)

- Kind: macro

- Definition:
```c
#		define JSTR_RE_RET_ERPAREN REG_ERPAREN
```

- Planned Doxygen:
```c
/** \brief JSTR_RE_RET_ERPAREN. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_INTERNAL_RE_ERR_EXEC_HANDLE_LOOP` (line 135)

- Kind: macro

- Definition:
```c
#	define JSTR_INTERNAL_RE_ERR_EXEC_HANDLE_LOOP(errcode, do_on_error) \
		if (jstr_likely(errcode == JSTR_RE_RET_NOERROR)) {          \
			;                                                   \
		} else if (errcode == JSTR_RE_RET_NOMATCH) {                \
			break;                                              \
		} else {                                                    \
			do_on_error;                                        \
		}
```

- Existing comment:
```c
/* \brief Macro JSTR_INTERNAL_RE_ERR_EXEC_HANDLE_LOOP. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_INTERNAL_RE_ERR_EXEC_HANDLE_LOOP. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_RE_RETURN_ERR` (line 145)

- Kind: macro

- Definition:
```c
#		define JSTR_RE_RETURN_ERR(errcode, preg)             \
			do {                                          \
/* \brief jstr_err. */
```

- Planned Doxygen:
```c
/** \brief JSTR_RE_RETURN_ERR. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_RE_RETURN_ERR` (line 154)

- Kind: macro

- Definition:
```c
#		define JSTR_RE_RETURN_ERR(errcode, preg) return -(errcode)
```

- Planned Doxygen:
```c
/** \brief JSTR_RE_RETURN_ERR. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `IS_NOTBOL` (line 191)

- Kind: macro

- Definition:
```c
#	define IS_NOTBOL(str, curr_idx, cflags)        jstr_internal_re_notbol(str, curr_idx, cflags)
```

- Existing comment:
```c
/* Check if *s + start_idx is the beginning of a string or beginning of a line. */
```

- Planned Doxygen:
```c
/** Check if *s + start_idx is the beginning of a string or beginning of a line. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `IS_NOTBOL_INLOOP` (line 192)

- Kind: macro

- Definition:
```c
#	define IS_NOTBOL_INLOOP(str, curr_idx, cflags) jstr_internal_re_notbol_inloop(str, curr_idx, cflags)
```

- Planned Doxygen:
```c
/** \brief IS_NOTBOL_INLOOP. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_IMPLEMENTATION` (line 293)

- Kind: macro

- Definition:
```c
#		define JSTR_IMPLEMENTATION 1
```

- Planned Doxygen:
```c
/** \brief JSTR_IMPLEMENTATION. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `NMATCH_PARAM` (line 634)

- Kind: macro

- Definition:
```c
#	define NMATCH_PARAM , size_t nmatch
```

- Existing comment:
```c
/* NMATCH is always passed: the backref engine needs it at runtime to
 * reject references beyond nmatch (not just under JSTR_DEBUG). */
```

- Planned Doxygen:
```c
/** NMATCH is always passed: the backref engine needs it at runtime to
 * reject references beyond nmatch (not just under JSTR_DEBUG). */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `NMATCH_ARG` (line 635)

- Kind: macro

- Definition:
```c
#	define NMATCH_ARG   , nmatch
```

- Planned Doxygen:
```c
/** \brief NMATCH_ARG. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `NMATCH` (line 636)

- Kind: macro

- Definition:
```c
#	define NMATCH       nmatch
```

- Planned Doxygen:
```c
/** \brief NMATCH. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


### Types


#### `jstr_re_ret_ty` (line 65)

- Kind: type

- Definition:
```c
typedef enum {
#	ifdef REG_ENOSYS
	JSTR_RE_RET_ENOSYS = REG_ENOSYS,
#	endif
#	if defined REG_NOERROR
	JSTR_RE_RET_NOERROR = REG_NOERROR,
#	else
	JSTR_RE_RET_NOERROR = 0,
#	endif
/* \brief Macro JSTR_RE_RET_NOERROR. */
#	define JSTR_RE_RET_NOERROR JSTR_RE_RET_NOERROR
	JSTR_RE_RET_NOMATCH = REG_NOMATCH,
/* \brief Macro JSTR_RE_RET_NOMATCH. */
#	define JSTR_RE_RET_NOMATCH JSTR_RE_RET_NOMATCH
	/* POSIX regcomp return values */
	JSTR_RE_RET_BADPAT = REG_BADPAT,
/* \brief Macro JSTR_RE_RET_BADPAT. */
#	define JSTR_RE_RET_BADPAT JSTR_RE_RET_BADPAT
	JSTR_RE_RET_ECOLLATE = REG_ECOLLATE,
/* \brief Macro JSTR_RE_RET_ECOLLATE. */
#	define JSTR_RE_RET_ECOLLATE JSTR_RE_RET_ECOLLATE
	JSTR_RE_RET_ECTYPE = REG_ECTYPE,
/* \brief Macro JSTR_RE_RET_ECTYPE. */
#	define JSTR_RE_RET_ECTYPE JSTR_RE_RET_ECTYPE
	JSTR_RE_RET_EESCAPE = REG_EESCAPE,
/* \brief Macro JSTR_RE_RET_EESCAPE. */
#	define JSTR_RE_RET_EESCAPE JSTR_RE_RET_EESCAPE
	JSTR_RE_RET_ESUBREG = REG_ESUBREG,
/* \brief Macro JSTR_RE_RET_ESUBREG. */
#	define JSTR_RE_RET_ESUBREG JSTR_RE_RET_ESUBREG
	JSTR_RE_RET_EBRACK = REG_EBRACK,
/* \brief Macro JSTR_RE_RET_EBRACK. */
#	define JSTR_RE_RET_EBRACK JSTR_RE_RET_EBRACK
	JSTR_RE_RET_EPAREN = REG_EPAREN,
/* \brief Macro JSTR_RE_RET_EPAREN. */
#	define JSTR_RE_RET_EPAREN JSTR_RE_RET_EPAREN
	JSTR_RE_RET_EBRACE = REG_EBRACE,
/* \brief Macro JSTR_RE_RET_EBRACE. */
#	define JSTR_RE_RET_EBRACE JSTR_RE_RET_EBRACE
	JSTR_RE_RET_BADBR = REG_BADBR,
/* \brief Macro JSTR_RE_RET_BADBR. */
#	define JSTR_RE_RET_BADBR JSTR_RE_RET_BADBR
	JSTR_RE_RET_ERANGE = REG_ERANGE,
/* \brief Macro JSTR_RE_RET_ERANGE. */
#	define JSTR_RE_RET_ERANGE JSTR_RE_RET_ERANGE
	JSTR_RE_RET_ESPACE = REG_ESPACE,
/* \brief Macro JSTR_RE_RET_ESPACE. */
#	define JSTR_RE_RET_ESPACE JSTR_RE_RET_ESPACE
	JSTR_RE_RET_BADRPT = REG_BADRPT
/* \brief Macro JSTR_RE_RET_BADRPT. */
#	define JSTR_RE_RET_BADRPT JSTR_RE_RET_BADRPT
/* GNU regcomp returns */
#	ifdef REG_EEND
	,
	JSTR_RE_RET_EEND = REG_EEND
#		define JSTR_RE_RET_EEND JSTR_RE_RET_EEND
#	endif
#	ifdef REG_ESIZE
	,
	JSTR_RE_RET_ESIZE = REG_ESIZE
#		define JSTR_RE_RET_ESIZE REG_ESIZE
#	endif
#	ifdef REG_ERPAREN
	,
	JSTR_RE_RET_ERPAREN = REG_ERPAREN
#		define JSTR_RE_RET_ERPAREN REG_ERPAREN
#	endif
} jstr_re_ret_ty;
```

- Planned Doxygen:
```c
/** \brief jstr_re_ret_ty. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_re_off_ty` (line 194)

- Kind: type

- Definition:
```c
typedef regoff_t jstr_re_off_ty;
```

- Planned Doxygen:
```c
/** \brief jstr_re_off_ty. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `reg` (line 195)

- Kind: type

- Definition:
```c
typedef struct jstr_re_ty {
	regex_t reg;
```

- Planned Doxygen:
```c
/** \brief reg. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


### Functions


#### `jstr_internal_re_notbol` (line 157)

- Kind: function

- Definition:
```c
/* \brief jstr_internal_re_notbol. */
JSTR_FUNC_PURE
int
jstr_internal_re_notbol(const char *str, size_t curr_idx, int cflags) JSTR_NOEXCEPT
#	ifdef JSTR_IMPLEMENTATION
{
	if (curr_idx) {
		if (cflags & JSTR_RE_CF_NEWLINE)
			if (*(str + curr_idx - 1) == '\n')
				return 0;
		return JSTR_RE_EF_NOTBOL;
	}
	return 0;
}
#	else
;
#	endif
```

- Planned Doxygen:
```c
/** \brief jstr_internal_re_notbol. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_internal_re_notbol_inloop` (line 175)

- Kind: function

- Definition:
```c
/* \brief jstr_internal_re_notbol_inloop. */
JSTR_FUNC_PURE
int
jstr_internal_re_notbol_inloop(const char *str, size_t curr_idx, int cflags) JSTR_NOEXCEPT
#	ifdef JSTR_IMPLEMENTATION
{
	if (cflags & JSTR_RE_CF_NEWLINE && curr_idx > 0)
		if (*(str - 1) == '\n')
			return 0;
	return JSTR_RE_EF_NOTBOL;
}
#	else
;
#	endif
```

- Planned Doxygen:
```c
/** \brief jstr_internal_re_notbol_inloop. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_re_free` (line 200)

- Kind: function

- Definition:
```c
/* \brief jstr_re_free. */
JSTR_FUNC_VOID
void
jstr_re_free(jstr_re_ty *preg) JSTR_NOEXCEPT
#	ifdef JSTR_IMPLEMENTATION
{
	regfree(&preg->reg);
}
#	else
;
#	endif
```

- Planned Doxygen:
```c
/** \brief jstr_re_free. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_re_verr` (line 212)

- Kind: function

- Definition:
```c
#	ifdef JSTR_IMPLEMENTATION
/* \brief jstr_re_verr. */
JSTR_FUNC_VOID
JSTR_ATTR_COLD
JSTR_ATTR_NOINLINE
static int
jstr_re_verr(jstr_re_ret_ty errcode, const jstr_re_ty *preg, const char *fmt, va_list args) JSTR_NOEXCEPT
{
	char buf[128];
	regerror(errcode, &preg->reg, buf, sizeof(buf));
	int ret;
	ret = fprintf(stderr, "POSIX regex error (%d): %s: ", errcode, buf);
	if (ret < 0)
		return -1;
	ret = vfprintf(stderr, fmt, args);
	return ret > 0 ? 0 : -1;
}
#	endif
```

- Planned Doxygen:
```c
/** \brief jstr_re_verr. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_re_err` (line 231)

- Kind: function

- Definition:
```c
/* \brief jstr_re_err. */
JSTR_FUNC_VOID
JSTR_ATTR_COLD
JSTR_ATTR_NOINLINE
JSTR_ATTR_FORMAT(printf, 3, 4)
int
jstr_re_err(jstr_re_ret_ty errcode, const jstr_re_ty *R preg, const char *R fmt, ...) JSTR_NOEXCEPT
#	ifdef JSTR_IMPLEMENTATION
{
	va_list args;
	va_start(args, fmt);
	const int ret = jstr_re_verr(errcode, preg, fmt, args);
	va_end(args);
	return ret < 0 ? -1 : 0;
}
#	else
;
#	endif
```

- Planned Doxygen:
```c
/** \brief jstr_re_err. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_re_errdie` (line 250)

- Kind: function

- Definition:
```c
/* \brief jstr_re_errdie. */
JSTR_FUNC_VOID
JSTR_ATTR_COLD
JSTR_ATTR_NOINLINE
JSTR_ATTR_FORMAT(printf, 3, 4)
void
jstr_re_errdie(jstr_re_ret_ty errcode, const jstr_re_ty *R preg, const char *R fmt, ...) JSTR_NOEXCEPT
#	ifdef JSTR_IMPLEMENTATION
{
	va_list args;
	va_start(args, fmt);
/* \brief jstr_re_verr. */
	jstr_re_verr(errcode, preg, fmt, args);
	va_end(args);
	exit(EXIT_FAILURE);
}
#	else
;
#	endif
```

- Planned Doxygen:
```c
/** \brief jstr_re_errdie. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_re_comp` (line 270)

- Kind: function

- Definition:
```c
/* \brief jstr_re_ret_ty. */
JSTR_FUNC
jstr_re_ret_ty
/* \brief jstr_re_comp. */
jstr_re_comp(jstr_re_ty *R preg, const char *R ptn, int cflags) JSTR_NOEXCEPT
#	ifdef JSTR_IMPLEMENTATION
{
	preg->cflags = cflags;
#		if JSTR_PANIC
	const jstr_re_ret_ty ret = (jstr_re_ret_ty)regcomp(&preg->reg, ptn, cflags);
	if (jstr_unlikely(ret != JSTR_RE_RET_NOERROR) && ret != JSTR_RE_RET_NOMATCH)
/* \brief jstr_re_errdie. */
		jstr_re_errdie(ret, preg, "regcomp(preg, pattern: \"%s\", cflags: %d) failed\n", ptn ? ptn : "(null)", cflags);
	return ret;
#		else
	return (jstr_re_ret_ty)regcomp(&preg->reg, ptn, cflags);
#		endif
}
#	else
;
#	endif
```

- Planned Doxygen:
```c
/** \brief jstr_re_comp. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_re_exec` (line 296)

- Kind: function

- Definition:
```c
/* \brief jstr_re_ret_ty. */
JSTR_NONNULL((1))
JSTR_NONNULL((2))
JSTR_ATTR_WARN_UNUSED
JSTR_FUNC_MAY_NULL
JSTR_ATTR_NOTHROW
jstr_re_ret_ty
/* \brief jstr_re_exec. */
jstr_re_exec(const jstr_re_ty *R preg, const char *R s, size_t nmatch, regmatch_t *R pmatch, int eflags) JSTR_NOEXCEPT
#	ifdef JSTR_IMPLEMENTATION
{
#		if JSTR_PANIC
	const jstr_re_ret_ty ret = (jstr_re_ret_ty)regexec(&preg->reg, s, nmatch, pmatch, eflags);
	if (jstr_unlikely(ret != JSTR_RE_RET_NOERROR) && ret != JSTR_RE_RET_NOMATCH)
/* \brief jstr_re_errdie. */
		jstr_re_errdie(ret, preg, "regexec(preg, string: \"%.128s\", nmatch: %zu, pmatch, cflags: %d) failed\n", s ? s : "(null)", nmatch, eflags);
	return ret;
#		else
	return (jstr_re_ret_ty)regexec(&preg->reg, s, nmatch, pmatch, eflags);
#		endif
}
#	else
;
#	endif
```

- Planned Doxygen:
```c
/** \brief jstr_re_exec. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_re_exec_len` (line 321)

- Kind: function

- Definition:
```c
/* \brief jstr_re_ret_ty. */
JSTR_FUNC
jstr_re_ret_ty
/* \brief jstr_re_exec_len. */
jstr_re_exec_len(const jstr_re_ty *R preg, const char *R s, size_t sz, size_t nmatch, regmatch_t *R pmatch, int eflags) JSTR_NOEXCEPT
#	ifdef JSTR_IMPLEMENTATION
{
#		ifdef JSTR_RE_EF_STARTEND
	/* A zero-width REG_STARTEND window makes glibc return NOMATCH even for
	 * epsilon-matching patterns (".*"). Match the NUL-terminated string
	 * without STARTEND instead; S always points at a terminated buffer. */
	if (jstr_unlikely(sz == 0)) {
		/* eflags may carry REG_STARTEND (set by callers like
		 * jstr_re_match_len) but there is no pmatch window to scope the
		 * match to. A stale/uninitialized pmatch would make glibc read
		 * bogus rm_so/rm_eo bounds (SEGV on empty haystacks). Match the
		 * NUL-terminated string with STARTEND cleared. */
		return (jstr_re_ret_ty)regexec(&preg->reg, s, nmatch, pmatch, eflags & ~JSTR_RE_EF_STARTEND);
	}
	pmatch->rm_so = 0;
	pmatch->rm_eo = sz;
#		endif
	return (jstr_re_ret_ty)regexec(&preg->reg, s, nmatch, pmatch, eflags | JSTR_RE_EF_STARTEND);
}
#	else
;
#	endif
```

- Planned Doxygen:
```c
/** \brief jstr_re_exec_len. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_re_match` (line 349)

- Kind: function

- Definition:
```c
/** Check if S matches precompiled regex.
 * Return return value of regexec. */
JSTR_FUNC_PURE
jstr_re_ret_ty
/* \brief jstr_re_match. */
jstr_re_match(const jstr_re_ty *R preg, const char *R s, int eflags) JSTR_NOEXCEPT
#	ifdef JSTR_IMPLEMENTATION
{
	return jstr_re_exec(preg, s, 0, NULL, eflags);
}
#	else
;
#	endif
```

- Planned Doxygen:
```c
/** \brief jstr_re_match. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_re_search` (line 363)

- Kind: function

- Definition:
```c
/** Search pattern in S.
 * Return return value of regexec.
 * Store offset of matched pattern in pmatch. */
JSTR_FUNC
jstr_re_ret_ty
/* \brief jstr_re_search. */
jstr_re_search(const jstr_re_ty *R preg, const char *R s, regmatch_t *R pmatch, int eflags) JSTR_NOEXCEPT
#	ifdef JSTR_IMPLEMENTATION
{
	return jstr_re_exec(preg, s, 1, pmatch, eflags);
}
#	else
;
#	endif
```

- Planned Doxygen:
```c
/** \brief jstr_re_search. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_re_search_len` (line 378)

- Kind: function

- Definition:
```c
/** Search pattern in S.
 * Return return value of regexec.
 * Store offset of matched pattern in pmatch. */
JSTR_FUNC
jstr_re_ret_ty
/* \brief jstr_re_search_len. */
jstr_re_search_len(const jstr_re_ty *R preg, const char *R s, size_t sz, regmatch_t *R pmatch, int eflags) JSTR_NOEXCEPT
#	ifdef JSTR_IMPLEMENTATION
{
	return jstr_re_exec_len(preg, s, sz, 1, pmatch, eflags);
}
#	else
;
#	endif
```

- Planned Doxygen:
```c
/** \brief jstr_re_search_len. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_re_match_len` (line 393)

- Kind: function

- Definition:
```c
/** Check if S matches PTN.
 * Return return value of regexec or regcomp if it fails. */
JSTR_FUNC_PURE
jstr_re_ret_ty
/* \brief jstr_re_match_len. */
jstr_re_match_len(const jstr_re_ty *R preg, const char *R s, size_t sz, int eflags) JSTR_NOEXCEPT
#	ifdef JSTR_IMPLEMENTATION
{
	regmatch_t rm;
	return jstr_re_exec_len(preg, s, sz, 0, &rm, eflags | JSTR_RE_EF_STARTEND);
}
#	else
;
#	endif
```

- Planned Doxygen:
```c
/** \brief jstr_re_match_len. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_re_rm_from_exec` (line 408)

- Kind: function

- Definition:
```c
/** Do not pass an anchored pattern (with ^ or $) to rmn/rmall/rplcn/rplcall.
 * Use rm/rplc instead.
 * Return value:
 * number of substrings replaced.
 * On error, -errcode (negative); */
JSTR_FUNC_VOID
jstr_re_off_ty
/* \brief jstr_re_rm_from_exec. */
jstr_re_rm_from_exec(const jstr_re_ty *R preg, char *R *R s, size_t *R sz, size_t *R cap, size_t start_idx, int eflags) JSTR_NOEXCEPT
#	ifdef JSTR_IMPLEMENTATION
{
	/* Allow start_idx == 0 when *sz == 0 to handle empty string haystacks. */
	if (jstr_unlikely(start_idx > *sz || (start_idx == *sz && start_idx != 0)))
		return 0;
	assert(strlen(*s) == *sz);
	assert(*cap > *sz);
	regmatch_t rm;
	int ret = jstr_re_search_len(preg, *s + start_idx, *sz - start_idx, &rm, eflags | IS_NOTBOL(*s, start_idx, preg->cflags));
	if (jstr_likely(ret == JSTR_RE_RET_NOERROR)) {
		*sz = JSTR_DIFF(jstr_rmat_len_p(*s, *sz, start_idx + (size_t)rm.rm_so, (size_t)(rm.rm_eo - rm.rm_so)), *s);
		return 1;
	} else if (ret == JSTR_RE_RET_NOMATCH) {
		return 0;
	}
	JSTR_RE_RETURN_ERR(ret, preg);
}
#	else
;
#	endif
```

- Planned Doxygen:
```c
/** \brief jstr_re_rm_from_exec. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_re_rm_exec` (line 438)

- Kind: function

- Definition:
```c
/** Do not pass an anchored pattern (with ^ or $) to rmn/rmall/rplcn/rplcall.
 * Use rm/rplc instead.
 * Return value:
 * number of substrings replaced.
 * On error, -errcode (negative). */
JSTR_FUNC_VOID
jstr_re_off_ty
/* \brief jstr_re_rm_exec. */
jstr_re_rm_exec(const jstr_re_ty *R preg, char *R *R s, size_t *R sz, size_t *R cap, int eflags) JSTR_NOEXCEPT
#	ifdef JSTR_IMPLEMENTATION
{
	return jstr_re_rm_from_exec(preg, s, sz, cap, 0, eflags);
}
#	else
;
#	endif
```

- Planned Doxygen:
```c
/** \brief jstr_re_rm_exec. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_re_rmn_from_exec` (line 455)

- Kind: function

- Definition:
```c
/** Do not pass an anchored pattern (with ^ or $) to rmn/rmall/rplcn/rplcall.
 * Use rm/rplc instead.
 * Return value:
 * number of substrings replaced.
 * On error, -errcode (negative). */
JSTR_FUNC_VOID
jstr_re_off_ty
/* \brief jstr_re_rmn_from_exec. */
jstr_re_rmn_from_exec(const jstr_re_ty *R preg, char *R *R s, size_t *R sz, size_t *R cap, size_t start_idx, int eflags, size_t n) JSTR_NOEXCEPT
#	ifdef JSTR_IMPLEMENTATION
{
	/* Allow start_idx == 0 when *sz == 0 to handle empty string haystacks. */
	if (jstr_unlikely(start_idx > *sz || (start_idx == *sz && start_idx != 0)))
		return 0;
	regmatch_t rm;
	/** i holds cursors for dst (writing cursor), src (copy cursor), and src_e (search cursor). */
	jstr_internal_inplace_ty i = JSTR_INTERNAL_INPLACE_INIT(*s + start_idx);
	const char *end = *s + *sz;
	if (jstr_unlikely(n == 0))
		return 0;
	/* If empty string haystack, process at max once. */
	if (jstr_unlikely(*sz == 0))
		n = 1;
	/* Fall back to single removal if n == 1. */
	if (n == 1)
		return jstr_re_rm_from_exec(preg, s, sz, cap, start_idx, eflags);
	jstr_re_off_ty changed = 0;
	int ret;
	/* Flag tracking if the previous match was zero-length. */
	int prev_zero = 1;
	while (n) {
		/* Track if we are starting search from the end of the string. */
		int matched_at_end = (i.src_e == end);
		if (matched_at_end) {
			/* If the previous match was not zero-length, stop. */
			if (!prev_zero)
				break;
		} else if (i.src_e > end) {
			/* Stop if search cursor went past end. */
			break;
		}
		/* Compute NOTBOL flag dynamically based on current search position. */
		const int eflags_curr = eflags | IS_NOTBOL(*s, JSTR_DIFF(i.src_e, *s), preg->cflags);
		ret = jstr_re_search_len(preg, i.src_e, JSTR_DIFF(end, i.src_e), &rm, eflags_curr);
		if (jstr_likely(ret == JSTR_RE_RET_NOERROR)) {
			const size_t find_len = (size_t)(rm.rm_eo - rm.rm_so);
			/* Copy unmatched prefix up to the start of the current match. */
			const size_t prev_len_total = JSTR_DIFF(i.src_e + rm.rm_so, i.src);
			if (prev_len_total > 0) {
				memmove(i.dst, i.src, prev_len_total);
				i.dst += prev_len_total;
			}
			--n;
			++changed;
			/* Set copy pointer to end of the match. */
			i.src = i.src_e + rm.rm_eo;
			/* To avoid infinite loops on empty/zero-length matches, advance search past 1 char. */
			if (jstr_unlikely(find_len == 0)) {
				if (i.src < end) {
					*i.dst = *i.src;
					++i.dst;
					++i.src;
				}
			}
			/* Set next search pointer. */
			i.src_e = (char *)i.src;
			/* If we matched at end, stop immediately. */
			if (matched_at_end)
				break;
			prev_zero = (find_len == 0);
		} else if (ret == JSTR_RE_RET_NOMATCH) {
			break;
		} else {
			JSTR_RE_RETURN_ERR(ret, preg);
		}
	}
	/* Copy any remaining unmatched tail portion. */
	*sz = JSTR_DIFF(jstr_stpmove_len(i.dst, i.src, JSTR_DIFF(end, i.src)), *s);
	return changed;
}
#	else
;
#	endif
```

- Planned Doxygen:
```c
/** \brief jstr_re_rmn_from_exec. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_re_rmn_exec` (line 539)

- Kind: function

- Definition:
```c
/** Do not pass an anchored pattern (with ^ or $) to rmn/rmall/rplcn/rplcall.
 * Use rm/rplc instead.
 * Return value:
 * number of substrings replaced.
 * On error, -errcode (negative). */
JSTR_FUNC_VOID
jstr_re_off_ty
/* \brief jstr_re_rmn_exec. */
jstr_re_rmn_exec(const jstr_re_ty *R preg, char *R *R s, size_t *R sz, size_t *R cap, int eflags, size_t n) JSTR_NOEXCEPT
#	ifdef JSTR_IMPLEMENTATION
{
	return jstr_re_rmn_from_exec(preg, s, sz, cap, 0, eflags, n);
}
#	else
;
#	endif
```

- Planned Doxygen:
```c
/** \brief jstr_re_rmn_exec. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_re_rmall_exec` (line 556)

- Kind: function

- Definition:
```c
/** Do not pass an anchored pattern (with ^ or $) to rmn/rmall/rplcn/rplcall.
 * Use rm/rplc instead.
 * Return value:
 * number of substrings replaced.
 * On error, -errcode (negative). */
JSTR_FUNC_VOID
jstr_re_off_ty
/* \brief jstr_re_rmall_exec. */
jstr_re_rmall_exec(const jstr_re_ty *R preg, char *R *R s, size_t *R sz, size_t *R cap, int eflags) JSTR_NOEXCEPT
#	ifdef JSTR_IMPLEMENTATION
{
	return jstr_re_rmn_from_exec(preg, s, sz, cap, 0, eflags, (size_t)-1);
}
#	else
;
#	endif
```

- Planned Doxygen:
```c
/** \brief jstr_re_rmall_exec. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_re_rmall_from_exec` (line 573)

- Kind: function

- Definition:
```c
/** Do not pass an anchored pattern (with ^ or $) to rmn/rmall/rplcn/rplcall.
 * Use rm/rplc instead.
 * Return value:
 * number of substrings replaced.
 * On error, -errcode (negative). */
JSTR_FUNC_VOID
jstr_re_off_ty
/* \brief jstr_re_rmall_from_exec. */
jstr_re_rmall_from_exec(const jstr_re_ty *R preg, char *R *R s, size_t *R sz, size_t *R cap, size_t start_idx, int eflags) JSTR_NOEXCEPT
#	ifdef JSTR_IMPLEMENTATION
{
	return jstr_re_rmn_from_exec(preg, s, sz, cap, start_idx, eflags, (size_t)-1);
}
#	else
;
#	endif
```

- Planned Doxygen:
```c
/** \brief jstr_re_rmall_from_exec. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_re_rplc_len_from_exec` (line 590)

- Kind: function

- Definition:
```c
/** Return value:
 * number of substrings replaced.
 * On error, -errcode (negative). */
JSTR_FUNC
jstr_re_off_ty
/* \brief jstr_re_rplc_len_from_exec. */
jstr_re_rplc_len_from_exec(const jstr_re_ty *R preg, char *R *R s, size_t *R sz, size_t *R cap, size_t start_idx, const char *R rplc, size_t rplc_len, int eflags) JSTR_NOEXCEPT
#	ifdef JSTR_IMPLEMENTATION
{
	/* Allow start_idx == 0 when *sz == 0 to handle empty string haystacks. */
	if (jstr_unlikely(start_idx > *sz || (start_idx == *sz && start_idx != 0)))
		return 0;
	regmatch_t rm;
	int ret = jstr_re_search_len(preg, *s + start_idx, *sz - start_idx, &rm, eflags | IS_NOTBOL(*s, start_idx, preg->cflags));
	if (jstr_likely(ret == JSTR_RE_RET_NOERROR)) {
		if (jstr_likely(jstr_rplcat_len(s, sz, cap, start_idx + (size_t)rm.rm_so, rplc, rplc_len, (size_t)(rm.rm_eo - rm.rm_so)) != NULL))
			return 1;
		ret = JSTR_RE_RET_ESPACE;
	} else if (ret == JSTR_RE_RET_NOMATCH) {
		return 0;
	}
	JSTR_RE_RETURN_ERR(ret, preg);
}
#	else
;
#	endif
```

- Planned Doxygen:
```c
/** \brief jstr_re_rplc_len_from_exec. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_re_rplc_len_exec` (line 617)

- Kind: function

- Definition:
```c
/** Return value:
 * number of substrings replaced.
 * On error, -errcode (negative). */
JSTR_FUNC
jstr_re_off_ty
/* \brief jstr_re_rplc_len_exec. */
jstr_re_rplc_len_exec(const jstr_re_ty *R preg, char *R *R s, size_t *R sz, size_t *R cap, const char *R rplc, size_t rplc_len, int eflags) JSTR_NOEXCEPT
#	ifdef JSTR_IMPLEMENTATION
{
	return jstr_re_rplc_len_from_exec(preg, s, sz, cap, 0, rplc, rplc_len, eflags);
}
#	else
;
#	endif
```

- Planned Doxygen:
```c
/** \brief jstr_re_rplc_len_exec. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_internal_re_rplcbackrefstrlen` (line 638)

- Kind: function

- Definition:
```c
/** Return value:
 * length of backref.
 * On error, -errcode (negative). */
JSTR_FUNC
size_t
jstr_internal_re_rplcbackrefstrlen(const regmatch_t *R rm, const unsigned char *rplc, const unsigned char *rplc_e, size_t rplc_len NMATCH_PARAM) JSTR_NOEXCEPT
#	ifdef JSTR_IMPLEMENTATION
{
	int c;
	for (; (rplc = (unsigned char *)memchr(rplc, '\\', JSTR_DIFF(rplc_e, rplc))); rplc += 2) {
		/* Trailing backslash error. */
		if (jstr_unlikely(rplc == rplc_e - 1))
			return (size_t)-1;
		c = *(rplc + 1);
		if (jstr_likely(jstr_isdigit(c))) {
			c -= '0';
			/* Invalid reference (out of nmatch range or group did not
			 * participate): the pair stays a literal 2-byte "\d". */
			if (jstr_unlikely((size_t)c >= nmatch || rm[c].rm_so < 0))
				continue;
			JSTR_ASSERT_DEBUG((size_t)c < nmatch, "Using a backref higher than nmatch.");
			rplc_len += (size_t)(rm[c].rm_eo - rm[c].rm_so - 2);
		}
	}
	return rplc_len;
}
#	else
;
#	endif
```

- Planned Doxygen:
```c
/** \brief jstr_internal_re_rplcbackrefstrlen. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_internal_re_rplcbackreffirst` (line 668)

- Kind: function

- Definition:
```c
/** Return ptr to first backref. */
JSTR_FUNC
char *
jstr_internal_re_rplcbackreffirst(const char *backref, size_t backref_len) JSTR_NOEXCEPT
#	ifdef JSTR_IMPLEMENTATION
{
	if (jstr_unlikely(backref_len < 2))
		return NULL;
	for (const char *backref_e = backref + backref_len - 1; (backref = (const char *)memchr(backref, '\\', JSTR_DIFF(backref_e, backref))) && !jstr_isdigit(*(backref + 1)); backref += 2) {}
	return (char *)backref;
}
#	else
;
#	endif
```

- Planned Doxygen:
```c
/** \brief jstr_internal_re_rplcbackreffirst. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_internal_re_rplcbackreflast` (line 683)

- Kind: function

- Definition:
```c
/** Return ptr to the end of the last backref. */
JSTR_FUNC
char *
	jstr_internal_re_rplcbackreflast(const unsigned char *backref, size_t backref_len) JSTR_NOEXCEPT
#	ifdef JSTR_IMPLEMENTATION
{
	const unsigned char *e = backref + backref_len;
	if (backref_len >= 4) {
		const unsigned char *s0 = backref + 2;
		const unsigned char *p;
		for (;;) {
			if (e <= s0)
				break;
			p = (const unsigned char *)jstr_memrchr(s0, '\\', JSTR_DIFF(e, s0));
			if (p == NULL)
				break;
			/* Only a '\digit' pair fully inside the buffer counts;
			 * never peek at *(p + 1) when p is the last byte. */
			if ((size_t)JSTR_DIFF(e, p) >= 2 && jstr_isdigit(*(p + 1)))
				return (char *)p + 2;
			e = p;
		}
	}
	return NULL;
}
#	else
;
#	endif
```

- Planned Doxygen:
```c
/** \brief jstr_internal_re_rplcbackreflast. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_internal_re_rplcbackrefcpy` (line 712)

- Kind: function

- Definition:
```c
/** Return value:
 * number of substrings replaced.
 * On error, -errcode (negative). */
JSTR_FUNC_VOID
void
jstr_internal_re_rplcbackrefcpy(const regmatch_t *R rm, const unsigned char *mtc_src, unsigned char *R mtc_dst, const unsigned char *R rplc, const unsigned char *rplc_e NMATCH_PARAM) JSTR_NOEXCEPT
#	ifdef JSTR_IMPLEMENTATION
{
	int c;
	const unsigned char *rplc_o = rplc;
	for (;; rplc += 2) {
		rplc_o = rplc;
		rplc = (unsigned char *)memchr(rplc, '\\', JSTR_DIFF(rplc_e, rplc));
		if (jstr_nullchk(rplc))
			break;
		mtc_dst = (unsigned char *)jstr_mempcpy(mtc_dst, rplc_o, JSTR_DIFF(rplc, rplc_o));
		/* Trailing lone backslash: emit it literally. */
		if (jstr_unlikely(rplc == rplc_e - 1)) {
			*mtc_dst++ = '\\';
			rplc_o = rplc_e;
			break;
		}
		c = *(rplc + 1);
		if (jstr_likely(jstr_isdigit(c))) {
			c -= '0';
			/* Invalid reference (out of nmatch range or group did not
			 * participate): emit the pair literally. Must match the
			 * length accounting in rplcbackrefstrlen above. */
			if (jstr_unlikely((size_t)c >= nmatch || rm[c].rm_so < 0)) {
				*mtc_dst++ = '\\';
				*mtc_dst++ = (unsigned char)c + '0';
				rplc_o = rplc;
				continue;
			}
			mtc_dst = (unsigned char *)jstr_mempmove(mtc_dst, mtc_src + rm[c].rm_so, (size_t)(rm[c].rm_eo - rm[c].rm_so));
		} else {
			*mtc_dst = '\\';
			*(mtc_dst + 1) = c;
			mtc_dst += 2;
		}
	}
	memcpy(mtc_dst, rplc_o, JSTR_DIFF(rplc_e, rplc_o));
}
#	else
;
#	endif
```

- Planned Doxygen:
```c
/** \brief jstr_internal_re_rplcbackrefcpy. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_internal_re_rplcn_backref_len_from_exec` (line 759)

- Kind: function

- Definition:
```c
/** Avoid doing O(n) replacements as does rplcn, since doing O(2 * n) regex
 * matching, which is used to find the new size of the string, is likely to
 * dominate over O(n^2) replacements. Given the growth factor, the allocation
 * should be amortized. */
JSTR_FUNC
jstr_re_off_ty
/* \brief jstr_internal_re_rplcn_backref_len_from_exec. */
jstr_internal_re_rplcn_backref_len_from_exec(const jstr_re_ty *R preg, char *R *R s, size_t *R sz, size_t *R cap, size_t start_idx, const char *R rplc, size_t rplc_len, int eflags, size_t nmatch, size_t n, int backref) JSTR_NOEXCEPT
#	ifdef JSTR_IMPLEMENTATION
{
	if (jstr_unlikely(n == 0))
		return 0;
	if (jstr_unlikely(rplc_len == 0))
		return jstr_re_rmn_from_exec(preg, s, sz, cap, start_idx, eflags, n);
	/* Allow start_idx == 0 when *sz == 0 to handle empty string haystacks. */
	if (jstr_unlikely(start_idx > *sz || (start_idx == *sz && start_idx != 0)))
		return 0;
	/* If empty string, process at max once. */
	if (jstr_unlikely(*sz == 0))
		n = 1;
	const unsigned char *rplc_backref1;
	const unsigned char *rplc_backref1_e;
	if (backref) {
		rplc_backref1 = (const unsigned char *)jstr_internal_re_rplcbackreffirst(rplc, rplc_len);
		if (jstr_nullchk(rplc_backref1)) {
			backref = 0;
			goto check;
		} else {
			rplc_backref1_e = (const unsigned char *)jstr_internal_re_rplcbackreflast(rplc_backref1, rplc_len - JSTR_DIFF(rplc_backref1, rplc));
			if (rplc_backref1_e == NULL)
				rplc_backref1_e = rplc_backref1 + 2;
		}
	} else {
check:
		if (n == 1 || *sz == 0)
			return jstr_re_rplc_len_from_exec(preg, s, sz, cap, start_idx, rplc, rplc_len, eflags);
	}
	regmatch_t rm[10];
	/* i holds dst (built destination cursor), src (source cursor), and src_e (search cursor). */
	jstr_internal_inplace_ty i;
	size_t new_cap = *sz * 2 + 2;
	if (jstr_chk(jstr_reserve(s, sz, cap, new_cap))) {
		JSTR_RE_RETURN_ERR(JSTR_RE_RET_ESPACE, preg);
	}
	/* Move source string to higher part of buffer so we can build destination safely in lower part. */
	memmove(*s + *sz + 1, *s, *sz);
	i.dst = *s + *sz + 1;
	const char *dst_s = i.dst;
	i.src = *s;
	i.src_e = *s + start_idx;
	const char *end = *s + *sz;
	jstr_re_off_ty changed = 0;
	size_t rplcwbackref_len;
	int ret;
	/* Flag tracking if the previous match was zero-length. */
	int prev_zero = 1;
	while (n) {
		/* Track if we are starting search from the end of the string. */
		int matched_at_end = (i.src_e == end);
		if (matched_at_end) {
			/* If the previous match was not zero-length, stop. */
			if (!prev_zero)
				break;
		} else if (i.src_e > end) {
			/* Stop if search cursor went past end. */
			break;
		}
		/* Compute NOTBOL flag dynamically based on current search position. */
		const int eflags_curr = eflags | IS_NOTBOL(*s, JSTR_DIFF(i.src_e, *s), preg->cflags);
		ret = jstr_re_exec_len(preg, i.src_e, JSTR_DIFF(end, i.src_e), nmatch, rm, eflags_curr);
		if (jstr_likely(ret == JSTR_RE_RET_NOERROR)) {
			const size_t find_len = (size_t)(rm[0].rm_eo - rm[0].rm_so);
			if (backref)
				rplcwbackref_len = jstr_internal_re_rplcbackrefstrlen(rm, rplc_backref1, rplc_backref1_e, rplc_len NMATCH_ARG);
			else
				rplcwbackref_len = rplc_len;
			/* A length error must never flow into the capacity math below. */
			if (jstr_unlikely(rplcwbackref_len == (size_t)-1)) {
				ret = JSTR_RE_RET_ESPACE;
				JSTR_RE_RETURN_ERR(ret, preg);
			}
			/* Check and reserve capacity if needed. */
			new_cap = JSTR_DIFF(i.dst, *s) + JSTR_DIFF(end, i.src) + 2;
			if (rplcwbackref_len > find_len)
				new_cap += rplcwbackref_len - find_len;
			if (jstr_unlikely(*cap < new_cap)) {
				const uintptr_t tmp = (uintptr_t)*s;
				const size_t saved_sz = *sz;
				*sz = JSTR_DIFF(i.dst, *s);
				if (jstr_chk(jstr_reserve(s, sz, cap, new_cap))) {
					ret = JSTR_RE_RET_ESPACE;
					JSTR_RE_RETURN_ERR(ret, preg);
				}
				*sz = saved_sz;
				i.src = *s + JSTR_DIFF(i.src, tmp);
				i.src_e = *s + JSTR_DIFF(i.src_e, tmp);
				i.dst = *s + JSTR_DIFF(i.dst, tmp);
				dst_s = *s + JSTR_DIFF(dst_s, tmp);
				end = *s + JSTR_DIFF(end, tmp);
			}
			/* Copy unmatched prefix up to the start of the current match. */
			const size_t prev_len = JSTR_DIFF(i.src_e + rm[0].rm_so, i.src);
			if (prev_len > 0) {
				memmove(i.dst, i.src, prev_len);
				i.dst += prev_len;
			}
			/* Copy replacement string (handling backreferences). */
			if (backref) {
/* \brief jstr_internal_re_rplcbackrefcpy. */
				jstr_internal_re_rplcbackrefcpy(rm, (unsigned char *)i.src_e, (unsigned char *)i.dst, (unsigned char *)rplc, (unsigned char *)rplc + rplc_len NMATCH_ARG);
				i.dst += rplcwbackref_len;
			} else {
				i.dst = (char *)jstr_mempcpy(i.dst, rplc, rplc_len);
			}
			--n;
			++changed;
			/* Set copy pointer to end of the match. */
			i.src = i.src_e + rm[0].rm_eo;
			/* To avoid infinite loops on empty/zero-length matches, advance search past 1 char. */
			if (jstr_unlikely(find_len == 0)) {
				if (i.src < end) {
					*i.dst = *i.src;
					++i.dst;
					++i.src;
				}
			}
			/* Set next search pointer. */
			i.src_e = (char *)i.src;
			/* If we matched at end, stop immediately. */
			if (matched_at_end)
				break;
			prev_zero = (find_len == 0);
		} else if (ret == JSTR_RE_RET_NOMATCH) {
			break;
		} else {
			JSTR_RE_RETURN_ERR(ret, preg);
		}
	}
	/* Copy any remaining unmatched tail portion. */
	*sz = JSTR_DIFF(jstr_mempmove(i.dst, i.src, JSTR_DIFF(end, i.src)), dst_s);
	/** Move built string back to the start of s. */
	jstr_strmove_len(*s, dst_s, *sz);
	return changed;
}
#	else
;
#	endif
```

- Planned Doxygen:
```c
/** \brief jstr_internal_re_rplcn_backref_len_from_exec. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_re_rplcn_len_from_exec` (line 911)

- Kind: function

- Definition:
```c
/** PREG must be precompiled with jstr_re_comp.
 * Do not pass an anchored pattern (with ^ or $) to rmn/rmall/rplcn/rplcall.
 * Use rm/rplc instead.
 * Return value:
 * number of substrings replaced.
 * On error, -errcode (negative). */
JSTR_FUNC
jstr_re_off_ty
/* \brief jstr_re_rplcn_len_from_exec. */
jstr_re_rplcn_len_from_exec(const jstr_re_ty *R preg, char *R *R s, size_t *R sz, size_t *R cap, size_t start_idx, const char *R rplc, size_t rplc_len, int eflags, size_t n) JSTR_NOEXCEPT
#	ifdef JSTR_IMPLEMENTATION
{
	return jstr_internal_re_rplcn_backref_len_from_exec(preg, s, sz, cap, start_idx, rplc, rplc_len, eflags, 1, n, 0);
}
#	else
;
#	endif
```

- Planned Doxygen:
```c
/** \brief jstr_re_rplcn_len_from_exec. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_re_rplcn_len_exec` (line 929)

- Kind: function

- Definition:
```c
/** PREG must be precompiled with jstr_re_comp.
 * Do not pass an anchored pattern (with ^ or $) to rmn/rmall/rplcn/rplcall.
 * Use rm/rplc instead.
 * Return value:
 * number of substrings replaced.
 * On error, -errcode (negative). */
JSTR_FUNC
jstr_re_off_ty
/* \brief jstr_re_rplcn_len_exec. */
jstr_re_rplcn_len_exec(const jstr_re_ty *R preg, char *R *R s, size_t *R sz, size_t *R cap, const char *R rplc, size_t rplc_len, int eflags, size_t n) JSTR_NOEXCEPT
#	ifdef JSTR_IMPLEMENTATION
{
	return jstr_re_rplcn_len_from_exec(preg, s, sz, cap, 0, rplc, rplc_len, eflags, n);
}
#	else
;
#	endif
```

- Planned Doxygen:
```c
/** \brief jstr_re_rplcn_len_exec. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_re_rplcall_len_from_exec` (line 947)

- Kind: function

- Definition:
```c
/** PREG must be precompiled with jstr_re_comp.
 * Do not pass an anchored pattern (with ^ or $) to rmn/rmall/rplcn/rplcall.
 * Use rm/rplc instead.
 * Return value:
 * number of substrings replaced.
 * On error, -errcode (negative). */
JSTR_FUNC
jstr_re_off_ty
/* \brief jstr_re_rplcall_len_from_exec. */
jstr_re_rplcall_len_from_exec(const jstr_re_ty *R preg, char *R *R s, size_t *R sz, size_t *R cap, size_t start_idx, const char *R rplc, size_t rplc_len, int eflags) JSTR_NOEXCEPT
#	ifdef JSTR_IMPLEMENTATION
{
	return jstr_re_rplcn_len_from_exec(preg, s, sz, cap, start_idx, rplc, rplc_len, eflags, (size_t)-1);
}
#	else
;
#	endif
```

- Planned Doxygen:
```c
/** \brief jstr_re_rplcall_len_from_exec. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_re_rplcall_len_exec` (line 965)

- Kind: function

- Definition:
```c
/** PREG must be precompiled with jstr_re_comp.
 * Do not pass an anchored pattern (with ^ or $) to rmn/rmall/rplcn/rplcall.
 * Use rm/rplc instead.
 * Return value:
 * number of substrings replaced.
 * On error, -errcode (negative). */
JSTR_FUNC
jstr_re_off_ty
/* \brief jstr_re_rplcall_len_exec. */
jstr_re_rplcall_len_exec(const jstr_re_ty *R preg, char *R *R s, size_t *R sz, size_t *R cap, const char *R rplc, size_t rplc_len, int eflags) JSTR_NOEXCEPT
#	ifdef JSTR_IMPLEMENTATION
{
	return jstr_re_rplcn_len_from_exec(preg, s, sz, cap, 0, rplc, rplc_len, eflags, (size_t)-1);
}
#	else
;
#	endif
```

- Planned Doxygen:
```c
/** \brief jstr_re_rplcall_len_exec. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_re_rplcn_backref_len_from_exec` (line 983)

- Kind: function

- Definition:
```c
/** PREG must be precompiled with jstr_re_comp.
 * Do not pass an anchored pattern (with ^ or $) to rmn/rmall/rplcn/rplcall.
 * Use rm/rplc instead.
 * Return value:
 * number of substrings replaced.
 * On error, -errcode (negative). */
JSTR_FUNC
jstr_re_off_ty
/* \brief jstr_re_rplcn_backref_len_from_exec. */
jstr_re_rplcn_backref_len_from_exec(const jstr_re_ty *R preg, char *R *R s, size_t *R sz, size_t *R cap, size_t start_idx, const char *R rplc, size_t rplc_len, int eflags, size_t nmatch, size_t n) JSTR_NOEXCEPT
#	ifdef JSTR_IMPLEMENTATION
{
	return jstr_internal_re_rplcn_backref_len_from_exec(preg, s, sz, cap, start_idx, rplc, rplc_len, eflags, nmatch, n, 1);
}
#	else
;
#	endif
```

- Planned Doxygen:
```c
/** \brief jstr_re_rplcn_backref_len_from_exec. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_re_rplcall_backref_len_exec` (line 1001)

- Kind: function

- Definition:
```c
/** PREG must be precompiled with jstr_re_comp.
 * Do not pass an anchored pattern (with ^ or $) to rmn/rmall/rplcn/rplcall.
 * Use rm/rplc instead.
 * Return value:
 * number of substrings replaced.
 * On error, -errcode (negative). */
JSTR_FUNC
jstr_re_off_ty
/* \brief jstr_re_rplcall_backref_len_exec. */
jstr_re_rplcall_backref_len_exec(const jstr_re_ty *R preg, char *R *R s, size_t *R sz, size_t *R cap, const char *R rplc, size_t rplc_len, int eflags, size_t nmatch) JSTR_NOEXCEPT
#	ifdef JSTR_IMPLEMENTATION
{
	return jstr_re_rplcn_backref_len_from_exec(preg, s, sz, cap, 0, rplc, rplc_len, eflags, nmatch, (size_t)-1);
}
#	else
;
#	endif
```

- Planned Doxygen:
```c
/** \brief jstr_re_rplcall_backref_len_exec. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_re_rplcall_backref_len_from_exec` (line 1019)

- Kind: function

- Definition:
```c
/** PREG must be precompiled with jstr_re_comp.
 * Do not pass an anchored pattern (with ^ or $) to rmn/rmall/rplcn/rplcall.
 * Use rm/rplc instead.
 * Return value:
 * number of substrings replaced.
 * On error, -errcode (negative). */
JSTR_FUNC
jstr_re_off_ty
/* \brief jstr_re_rplcall_backref_len_from_exec. */
jstr_re_rplcall_backref_len_from_exec(const jstr_re_ty *R preg, char *R *R s, size_t *R sz, size_t *R cap, size_t start_idx, const char *R rplc, size_t rplc_len, int eflags, size_t nmatch) JSTR_NOEXCEPT
#	ifdef JSTR_IMPLEMENTATION
{
	return jstr_re_rplcn_backref_len_from_exec(preg, s, sz, cap, start_idx, rplc, rplc_len, eflags, nmatch, (size_t)-1);
}
#	else
;
#	endif
```

- Planned Doxygen:
```c
/** \brief jstr_re_rplcall_backref_len_from_exec. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_re_rplcn_backref_len_exec` (line 1037)

- Kind: function

- Definition:
```c
/** PREG must be precompiled with jstr_re_comp.
 * Do not pass an anchored pattern (with ^ or $) to rmn/rmall/rplcn/rplcall.
 * Use rm/rplc instead.
 * Return value:
 * number of substrings replaced.
 * On error, -errcode (negative). */
JSTR_FUNC
jstr_re_off_ty
/* \brief jstr_re_rplcn_backref_len_exec. */
jstr_re_rplcn_backref_len_exec(const jstr_re_ty *R preg, char *R *R s, size_t *R sz, size_t *R cap, const char *R rplc, size_t rplc_len, int eflags, size_t nmatch, size_t n) JSTR_NOEXCEPT
#	ifdef JSTR_IMPLEMENTATION
{
	return jstr_re_rplcn_backref_len_from_exec(preg, s, sz, cap, 0, rplc, rplc_len, eflags, nmatch, n);
}
#	else
;
#	endif
```

- Planned Doxygen:
```c
/** \brief jstr_re_rplcn_backref_len_exec. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_re_rplc_backref_len_from_exec` (line 1055)

- Kind: function

- Definition:
```c
/** PREG must be precompiled with jstr_re_comp.
 * Do not pass an anchored pattern (with ^ or $) to rmn/rmall/rplcn/rplcall.
 * Use rm/rplc instead.
 * Return value:
 * number of substrings replaced.
 * On error, -errcode (negative). */
JSTR_FUNC
jstr_re_off_ty
/* \brief jstr_re_rplc_backref_len_from_exec. */
jstr_re_rplc_backref_len_from_exec(const jstr_re_ty *R preg, char *R *R s, size_t *R sz, size_t *R cap, size_t start_idx, const char *R rplc, size_t rplc_len, int eflags, size_t nmatch) JSTR_NOEXCEPT
#	ifdef JSTR_IMPLEMENTATION
{
	return jstr_re_rplcn_backref_len_from_exec(preg, s, sz, cap, start_idx, rplc, rplc_len, eflags, nmatch, 1);
}
#	else
;
#	endif
```

- Planned Doxygen:
```c
/** \brief jstr_re_rplc_backref_len_from_exec. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_re_rplc_backref_len_exec` (line 1073)

- Kind: function

- Definition:
```c
/** PREG must be precompiled with jstr_re_comp.
 * Do not pass an anchored pattern (with ^ or $) to rmn/rmall/rplcn/rplcall.
 * Use rm/rplc instead.
 * Return value:
 * number of substrings replaced.
 * On error, -errcode (negative). */
JSTR_FUNC
jstr_re_off_ty
/* \brief jstr_re_rplc_backref_len_exec. */
jstr_re_rplc_backref_len_exec(const jstr_re_ty *R preg, char *R *R s, size_t *R sz, size_t *R cap, const char *R rplc, size_t rplc_len, int eflags, size_t nmatch) JSTR_NOEXCEPT
#	ifdef JSTR_IMPLEMENTATION
{
	return jstr_re_rplcn_backref_len_from_exec(preg, s, sz, cap, 0, rplc, rplc_len, eflags, nmatch, 1);
}
#	else
;
#	endif
```

- Planned Doxygen:
```c
/** \brief jstr_re_rplc_backref_len_exec. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


## include/replace.h


### Macros


#### `JSTR_REPLACE_H` (line 6)

- Kind: macro

- Definition:
```c
#	define JSTR_REPLACE_H 1
```

- Existing comment:
```c
/* \brief Macro JSTR_REPLACE_H. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_REPLACE_H. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_IMPLEMENTATION` (line 23)

- Kind: macro

- Definition:
```c
#define JSTR_IMPLEMENTATION 1
```

- Planned Doxygen:
```c
/** \brief JSTR_IMPLEMENTATION. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `R` (line 26)

- Kind: macro

- Definition:
```c
#	define R JSTR_RESTRICT
```

- Planned Doxygen:
```c
/** \brief R. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_INTERNAL_INPLACE_INIT` (line 37)

- Kind: macro

- Definition:
```c
#	define JSTR_INTERNAL_INPLACE_INIT(str) \
		{                       \
			str,            \
			str,            \
			str             \
		}
```

- Existing comment:
```c
/* \brief Macro JSTR_INTERNAL_INPLACE_INIT. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_INTERNAL_INPLACE_INIT. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_INTERNAL_INPLACE_RMALL` (line 45)

- Kind: macro

- Definition:
```c
#	define JSTR_INTERNAL_INPLACE_RMALL(i, find_len)                         \
		do {                                                     \
			const size_t _n = JSTR_DIFF((i).src_e, (i).src); \
			if (jstr_likely((i).dst != (i).src))             \
				memmove((i).dst, (i).src, _n);           \
			(i).dst += _n;                                   \
			(i).src += _n + find_len;                        \
			(i).src_e += find_len;                           \
		} while (0)
```

- Existing comment:
```c
/* \brief Macro JSTR_INTERNAL_INPLACE_RMALL. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_INTERNAL_INPLACE_RMALL. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_INTERNAL_INPLACE_RPLCALL` (line 56)

- Kind: macro

- Definition:
```c
#	define JSTR_INTERNAL_INPLACE_RPLCALL(i, rplc, rplc_len, find_len)                                \
		do {                                                                              \
			const size_t _n = JSTR_DIFF((i).src_e, (i).src);                          \
			if (jstr_likely(find_len != rplc_len) && jstr_likely((i).dst != (i).src)) \
				memmove((i).dst, (i).src, _n);                                    \
			(i).dst = (char *)jstr_mempcpy((i).dst + _n, rplc, rplc_len);             \
			(i).src += _n + find_len;                                                 \
			(i).src_e += find_len;                                                    \
		} while (0)
```

- Existing comment:
```c
/* \brief Macro JSTR_INTERNAL_INPLACE_RPLCALL. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_INTERNAL_INPLACE_RPLCALL. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


### Types


#### `dst` (line 30)

- Kind: type

- Definition:
```c
typedef struct jstr_internal_inplace_ty {
	char *dst;
```

- Planned Doxygen:
```c
/** \brief dst. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


### Functions


#### `jstr_insert_unsafe` (line 68)

- Kind: function

- Definition:
```c
/* Insert SRC into DST[AT].
 * Return value:
 * ptr to '\0' in S.
 * Assume that S have enough space for SRC. */
JSTR_ATTR_ACCESS((__read_only__, 4, 5))
JSTR_FUNC_VOID
void
jstr_insert_unsafe(char *R s, size_t sz, size_t at, const char *R src, size_t src_len) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	memmove(s + at + src_len, s + at, sz - at + 1);
	memcpy(s + at, src, src_len);
}
#else
;
#endif
```

- Existing comment:
```c
/* TODO: optimize memory allocation for *all* functions. */
```

- Planned Doxygen:
```c
/** TODO: optimize memory allocation for *all* functions. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_insert_len` (line 85)

- Kind: function

- Definition:
```c
/** Insert SRC into DST[AT].
 * Return JSTR_RET_ERR on malloc error.
 * Otherwise, JSTR_RET_SUCC. */
JSTR_FUNC
jstr_ret_ty
/* \brief jstr_insert_len. */
jstr_insert_len(char *R *R s, size_t *R sz, size_t *R cap, size_t at, const char *R src, size_t src_len) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	if (jstr_chk(jstr_reserve(s, sz, cap, *sz + src_len + 1)))
		JSTR_RETURN_ERR(JSTR_RET_ERR);
/* \brief jstr_insert_unsafe. */
	jstr_insert_unsafe(*s, *sz, at, src, src_len);
	*sz += src_len;
	return JSTR_RET_SUCC;
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_insert_len. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_rplcat_len` (line 105)

- Kind: function

- Definition:
```c
/** Replace RPLC in S with FIND.
 * Return value:
 * ptr to RPLC in S + RPLCLEN.
 * NULL on error. */
JSTR_FUNC
char *
jstr_rplcat_len(char *R *R s, size_t *R sz, size_t *R cap, size_t at, const char *R rplc, size_t rplc_len, size_t find_len) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	if (jstr_chk(jstr_reserve(s, sz, cap, *sz + rplc_len - find_len + 1)))
		JSTR_RETURN_ERR_P(NULL);
	if (jstr_likely(rplc_len != find_len))
/* \brief jstr_strmove_len. */
		jstr_strmove_len(*s + at + rplc_len, *s + at + find_len, *sz - (at + find_len));
	*sz += rplc_len - find_len;
	return (char *)jstr_mempcpy(*s + at, rplc, rplc_len);
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_rplcat_len. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_insertafterchr_len` (line 126)

- Kind: function

- Definition:
```c
/** Insert SRC after C in DST.
 * Return JSTR_RET_ERR on malloc error.
 * Otherwise, JSTR_RET_SUCC. */
JSTR_FUNC
jstr_ret_ty
/* \brief jstr_insertafterchr_len. */
jstr_insertafterchr_len(char *R *R s, size_t *R sz, size_t *R cap, int c, const char *R src, size_t src_len) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	const char *p = (char *)memchr(*s, c, *sz);
	if (p != NULL)
		return jstr_insert_len(s, sz, cap, JSTR_DIFF(p, *s) + 1, src, src_len);
	return JSTR_RET_SUCC;
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_insertafterchr_len. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_insertafterallchr_len` (line 144)

- Kind: function

- Definition:
```c
/** Insert SRC after all C in DST.
 * Return JSTR_RET_ERR on malloc error.
 * Otherwise, JSTR_RET_SUCC. */
JSTR_FUNC
jstr_ret_ty
/* \brief jstr_insertafterallchr_len. */
jstr_insertafterallchr_len(char *R *R s, size_t *R sz, size_t *R cap, int c, const char *R src, size_t src_len) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	if (jstr_unlikely(src_len == 0 || *sz == 0))
		return JSTR_RET_SUCC;
	/* Pass 1: count matches so the buffer can be grown exactly once. */
	size_t cnt = 0;
	for (const char *p = *s; (p = (const char *)memchr(p, c, (size_t)JSTR_DIFF(*s + *sz, p))) != NULL; ++cnt, ++p) {}
	if (jstr_unlikely(cnt == 0))
		return JSTR_RET_SUCC;
	const size_t new_sz = *sz + cnt * src_len;
	if (jstr_chk(jstr_reservealways(s, sz, cap, new_sz + 1)))
		JSTR_RETURN_ERR(JSTR_RET_ERR);
	char *R S = *s;
	const size_t old_sz = *sz;
	/* Pass 2: rebuild back-to-front. Reads always happen below writes,
	 * so every byte of the original data is consumed before overwritten. */
	size_t rd = old_sz;
	size_t wr = new_sz;
	while (rd != 0) {
		const char *m = (const char *)jstr_memrchr(S, c, rd);
		if (m == NULL)
			break;
		const size_t pos = (size_t)JSTR_DIFF(m, S);
		const size_t seg = rd - (pos + 1);
		if (seg != 0)
			memmove(S + wr - seg, m + 1, seg);
		wr -= seg;
		memcpy(S + wr - src_len, src, src_len);
		wr -= src_len;
		S[--wr] = *m;
		rd = pos;
	}
	*sz = new_sz;
	S[new_sz] = '\0';
	return JSTR_RET_SUCC;
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_insertafterallchr_len. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_insertafter_len` (line 191)

- Kind: function

- Definition:
```c
/** Insert SRC after end of NE in DST.
 * Return JSTR_RET_ERR on malloc error.
 * Otherwise, JSTR_RET_SUCC. */
JSTR_FUNC
jstr_ret_ty
/* \brief jstr_insertafter_len. */
jstr_insertafter_len(char *R *R s, size_t *R sz, size_t *R cap, const char *R find, size_t find_len, const char *R src, size_t src_len) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	if (find_len == 1)
		return jstr_insertafterchr_len(s, sz, cap, *find, src, src_len);
	if (jstr_unlikely(find_len == 0))
		return JSTR_RET_SUCC;
	const char *p = (char *)jstr_memmem(*s, *sz, find, find_len);
	if (p != NULL)
		return jstr_insert_len(s, sz, cap, JSTR_DIFF(p, *s) + find_len, src, src_len);
	return JSTR_RET_SUCC;
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_insertafter_len. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_insertafterall_len` (line 213)

- Kind: function

- Definition:
```c
/** Insert SRC after all end of NE in DST.
 * Return JSTR_RET_ERR on malloc error.
 * Otherwise, JSTR_RET_SUCC. */
JSTR_FUNC
jstr_ret_ty
/* \brief jstr_insertafterall_len. */
jstr_insertafterall_len(char *R *R s, size_t *R sz, size_t *R cap, const char *R find, size_t find_len, const char *R src, size_t src_len) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	if (find_len == 1)
		return jstr_insertafterallchr_len(s, sz, cap, *find, src, src_len);
	if (jstr_unlikely(find_len == 0))
		return JSTR_RET_SUCC;
	/** Pass 1: count matches so the buffer can be grown exactly once. */
	jstr_twoway_ty t;
/* \brief jstr_memmem_comp. */
	jstr_memmem_comp(&t, find, find_len);
	size_t cnt = 0;
	for (const char *p = *s;
	     (p = (const char *)jstr_memmem_exec(&t, p, (size_t)JSTR_DIFF(*s + *sz, p), find, find_len)) != NULL;
	     ++cnt)
		p += find_len;
	if (jstr_unlikely(cnt == 0))
		return JSTR_RET_SUCC;
	const size_t new_sz = *sz + cnt * src_len;
	if (jstr_chk(jstr_reservealways(s, sz, cap, new_sz + 1)))
		JSTR_RETURN_ERR(JSTR_RET_ERR);
	char *R S = *s;
	const size_t old_sz = *sz;
	/* Record match offsets (one malloc), then rebuild back-to-front:
	 * reads always happen below writes. */
	size_t *const offs = (size_t *)malloc(cnt * sizeof(size_t));
	if (jstr_nullchk(offs))
		JSTR_RETURN_ERR(JSTR_RET_ERR);
	{
		size_t k = 0;
		const char *p = S;
		while ((p = (const char *)jstr_memmem_exec(&t, p, (size_t)JSTR_DIFF(S + old_sz, p), find, find_len)) != NULL) {
			offs[k++] = (size_t)JSTR_DIFF(p, S);
			p += find_len;
		}
	}
	size_t rd = old_sz;
	size_t wr = new_sz;
	for (size_t i = cnt; i-- > 0;) {
		const size_t pos = offs[i];
		const size_t seg = rd - (pos + find_len);
		if (seg != 0)
			memmove(S + wr - seg, S + pos + find_len, seg);
		wr -= seg;
		memcpy(S + wr - src_len, src, src_len);
		wr -= src_len;
		memmove(S + wr - find_len, S + pos, find_len);
		wr -= find_len;
		rd = pos;
	}
	free(offs);
	*sz = new_sz;
	S[new_sz] = '\0';
	return JSTR_RET_SUCC;
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_insertafterall_len. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_rplcspn` (line 278)

- Kind: function

- Definition:
```c
/** Replace first group of REJECT in S with RPLC.
 * Return value:
 * Characters replaced. */
JSTR_FUNC_VOID
size_t
jstr_rplcspn(char *R s, const char *R reject, char rplc) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	if (jstr_likely(*s) && (*(s += strcspn(s, reject)))) {
		const size_t changed = strspn(s, reject);
		memset(s, rplc, changed);
		return changed;
	}
	return 0;
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_rplcspn. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_rplcallspn_from` (line 297)

- Kind: function

- Definition:
```c
/** Replace all REJECT in S with RPLC from START_IDX.
 * Return value:
 * Characters replaced.
 * SZ is only used to save the length of S. */
JSTR_FUNC_VOID
size_t
jstr_rplcallspn_from(char *R s, size_t *R sz, size_t start_idx, const char *R reject, char rplc) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	if (jstr_unlikely(start_idx >= *sz))
		return 0;
	char *p = s + start_idx;
	size_t changed = 0;
	size_t i;
	while (*p && (*(p += strcspn(p, reject)))) {
		i = strspn(p, reject);
		changed += i;
		p = jstr_stpset_len(p, rplc, i);
	}
	*sz = JSTR_DIFF(p, s);
	return changed;
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_rplcallspn_from. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_rplcallspn` (line 323)

- Kind: function

- Definition:
```c
/** Replace all REJECT in S with RPLC.
 * Return value:
 * Characters replaced.
 * SZ is only used to save the length of S. */
JSTR_FUNC_VOID
size_t
jstr_rplcallspn(char *R s, size_t *R sz, const char *R reject, char rplc) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	return jstr_rplcallspn_from(s, sz, 0, reject, rplc);
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_rplcallspn. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_rmspn_from` (line 338)

- Kind: function

- Definition:
```c
/** Remove all REJECT in S with RPLC from START_IDX.
 * Return value:
 * Characters replaced.
 * SZ is only used to save the length of S. */
JSTR_FUNC_VOID
size_t
jstr_rmspn_from(char *R s, size_t *R sz, size_t start_idx, const char *R reject) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	if (jstr_unlikely(start_idx >= *sz))
		return 0;
	char *p = s + start_idx;
	size_t changed = 0;
	if (jstr_likely(*p) && (*(p += strcspn(p, reject)))) {
		changed = strspn(p, reject);
		p = jstr_stpmove_len(p, p + changed, (size_t)JSTR_DIFF(s + *sz, p) - changed);
	}
	*sz = JSTR_DIFF(p, s);
	return changed;
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_rmspn_from. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_rmspn` (line 362)

- Kind: function

- Definition:
```c
/** Remove all REJECT in S with RPLC
 * Return value:
 * Characters replaced.
 * SZ is only used to save the length of S. */
JSTR_FUNC_VOID
size_t
jstr_rmspn(char *R s, size_t *R sz, const char *R reject) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	return jstr_rmspn_from(s, sz, 0, reject);
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_rmspn. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_rmspn_len_from` (line 377)

- Kind: function

- Definition:
```c
/** Remove all REJECT in S with RPLC from START_IDX.
 * Return value:
 * Characters replaced. */
JSTR_FUNC_VOID
size_t
jstr_rmspn_len_from(char *R s, size_t *R sz, size_t start_idx, const char *R reject) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	if (jstr_unlikely(start_idx >= *sz))
		return 0;
	char *p = s + start_idx;
	size_t changed = 0;
	if (jstr_likely(*p) && (*(p += strcspn(p, reject)))) {
		changed = strspn(p, reject);
		p = jstr_stpmove_len(p, p + changed, JSTR_DIFF(s + *sz, p) - changed);
	}
	*sz = JSTR_DIFF(p, s);
	return changed;
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_rmspn_len_from. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_rmspn_len` (line 400)

- Kind: function

- Definition:
```c
/** Remove all REJECT in S with RPLC
 * Return value:
 * Characters replaced. */
JSTR_FUNC_VOID
size_t
jstr_rmspn_len(char *R s, size_t *R sz, const char *R reject) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	return jstr_rmspn_len_from(s, sz, 0, reject);
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_rmspn_len. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_rmallspn_from` (line 414)

- Kind: function

- Definition:
```c
/** Remove all REJECT in S with RPLC from START_IDX.
 * Return value:
 * Characters replaced.
 * SZ is only used to save the length of S. */
JSTR_FUNC_VOID
size_t
jstr_rmallspn_from(char *R s, size_t *R sz, size_t start_idx, const char *R reject) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	if (jstr_unlikely(start_idx >= *sz))
		return 0;
/* \brief jstr_internal_inplace_ty. */
	jstr_internal_inplace_ty i = JSTR_INTERNAL_INPLACE_INIT(s + start_idx);
	if (jstr_unlikely(*i.src_e == '\0') || !(*(i.src_e += strcspn(i.src_e, reject))))
		return 0;
	size_t find_len;
	size_t changed = 0;
	size_t j = JSTR_DIFF(i.src_e, i.src);
	find_len = strspn(i.src_e, reject);
	changed += find_len;
	goto start;
	while (*i.src_e && (*(i.src_e += strcspn(i.src_e, reject)))) {
		find_len = strspn(i.src_e, reject);
		changed += find_len;
		j = JSTR_DIFF(i.src_e, i.src);
		memmove(i.dst, i.src, j);
start:
		i.dst += j;
		i.src += j + find_len;
		i.src_e += find_len;
	}
	*sz = JSTR_DIFF(jstr_stpmove_len(i.dst, i.src, JSTR_DIFF(i.src_e, i.src)), s);
	return changed;
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_rmallspn_from. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_rmallspn` (line 452)

- Kind: function

- Definition:
```c
/** Remove all REJECT in S with RPLC.
 * Return value:
 * Characters replaced.
 * SZ is only used to save the length of S. */
JSTR_FUNC_VOID
size_t
jstr_rmallspn(char *R s, size_t *R sz, const char *R reject) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	return jstr_rmallspn_from(s, sz, 0, reject);
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_rmallspn. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_rmnchr_len_from` (line 467)

- Kind: function

- Definition:
```c
/** Remove N Cs in S from START_IDX.
 * Return value:
 * Number of Cs replaced. */
JSTR_FUNC_VOID
size_t
jstr_rmnchr_len_from(char *R s, size_t *R sz, size_t start_idx, int c, size_t n) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	if (jstr_unlikely(start_idx >= *sz))
		return 0;
	const char *end = s + *sz;
/* \brief jstr_internal_inplace_ty. */
	jstr_internal_inplace_ty i = JSTR_INTERNAL_INPLACE_INIT(s + start_idx);
	if (jstr_unlikely(n == 0) || jstr_unlikely(*i.src_e == '\0') || !(i.src_e = (char *)memchr(i.src_e, c, JSTR_DIFF(end, i.src_e))))
		return 0;
	size_t changed = 0;
	size_t j = JSTR_DIFF(i.src_e, i.src);
	goto start;
	for (; n && (i.src_e = (char *)memchr(i.src_e, c, JSTR_DIFF(end, i.src_e))); --n, ++changed) {
		j = JSTR_DIFF(i.src_e, i.src);
		memmove(i.dst, i.src, j);
start:
		i.dst += j;
		i.src += j + 1;
		++i.src_e;
	}
	*sz = JSTR_DIFF(jstr_stpmove_len(i.dst, i.src, JSTR_DIFF(end, i.src)), s);
	return changed;
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_rmnchr_len_from. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_rmnchr_len` (line 500)

- Kind: function

- Definition:
```c
/** Remove N Cs in S.
 * Return value:
 * Number of Cs replaced. */
JSTR_FUNC_VOID
size_t
jstr_rmnchr_len(char *R s, size_t *R sz, int c, size_t n) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	return jstr_rmnchr_len_from(s, sz, 0, c, n);
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_rmnchr_len. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_rmallchr_len_from` (line 514)

- Kind: function

- Definition:
```c
/* Remove all C in S from START_IDX.
 * Return value:
 * ptr to '\0' in S. */
JSTR_FUNC_VOID
size_t
jstr_rmallchr_len_from(char *R s, size_t *R sz, int c) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	return jstr_rmnchr_len_from(s, sz, 0, c, (size_t)-1);
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_rmallchr_len_from. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_rmallchr_len` (line 528)

- Kind: function

- Definition:
```c
/* Remove all C in S.
 * Return value:
 * ptr to '\0' in S. */
JSTR_FUNC_VOID
size_t
jstr_rmallchr_len(char *R s, size_t *R sz, int c) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	return jstr_rmnchr_len(s, sz, c, (size_t)-1);
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_rmallchr_len. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_rmnchr_from` (line 542)

- Kind: function

- Definition:
```c
/** Remove N C in S from START_IDX.
 * Return value:
 * Cs replaced.
 * SZ is only used to save the length of S. */
JSTR_FUNC_VOID
size_t
jstr_rmnchr_from(char *R s, size_t *R sz, size_t start_idx, int c, size_t n) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	if (jstr_unlikely(start_idx >= *sz))
		return 0;
/* \brief jstr_internal_inplace_ty. */
	jstr_internal_inplace_ty i = JSTR_INTERNAL_INPLACE_INIT(s + start_idx);
	if (jstr_unlikely(n == 0) || jstr_unlikely(*i.src_e == '\0') || !*(i.src_e = jstr_strchrnul((char *)i.src_e, c)))
		return 0;
	size_t changed = 0;
	size_t j = JSTR_DIFF(i.src_e, i.src);
	goto start;
	for (; n && *(i.src_e = jstr_strchrnul((char *)i.src_e, c)); --n, ++changed) {
		j = JSTR_DIFF(i.src_e, i.src);
		memmove(i.dst, i.src, j);
start:
		i.dst += j;
		i.src += j + 1;
		++i.src_e;
	}
	*sz = JSTR_DIFF(jstr_stpmove_len(i.dst, i.src, (size_t)((s + *sz) - i.src)), s);
	return changed;
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_rmnchr_from. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_rmnchr` (line 575)

- Kind: function

- Definition:
```c
/** Remove all C in S.
 * Return value:
 * Cs replaced. */
JSTR_FUNC_VOID
size_t
jstr_rmnchr(char *R s, size_t *R sz, int c, size_t n) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	return jstr_rmnchr_from(s, sz, 0, c, n);
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_rmnchr. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_rmallchr_from` (line 589)

- Kind: function

- Definition:
```c
/** Remove all C in S.
 * Return value:
 * Cs replaced. */
JSTR_FUNC_VOID
size_t
jstr_rmallchr_from(char *R s, size_t *R sz, size_t start_idx, int c) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	return jstr_rmnchr_from(s, sz, start_idx, c, (size_t)-1);
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_rmallchr_from. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_rmallchr` (line 603)

- Kind: function

- Definition:
```c
/** Remove all C in S.
 * Return value:
 * Cs replaced. */
JSTR_FUNC_VOID
size_t
jstr_rmallchr(char *R s, size_t *R sz, int c) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	return jstr_rmallchr_from(s, sz, 0, c);
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_rmallchr. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_rmchr_len_from` (line 617)

- Kind: function

- Definition:
```c
/** Remove first C in S from START_IDX.
 * Return value:
 * Cs replaced. */
JSTR_FUNC_VOID
size_t
jstr_rmchr_len_from(char *R s, size_t *R sz, size_t start_idx, int c) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	return jstr_rmnchr_len_from(s, sz, start_idx, c, 1);
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_rmchr_len_from. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_rmchr_len` (line 631)

- Kind: function

- Definition:
```c
/** Remove first C in S.
 * Return value:
 * Cs replaced. */
JSTR_FUNC_VOID
size_t
jstr_rmchr_len(char *R s, size_t *R sz, int c) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	return jstr_rmnchr_len_from(s, sz, 0, c, 1);
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_rmchr_len. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_rmchr_from` (line 645)

- Kind: function

- Definition:
```c
/** Remove first C in S from START_IDX.
 * Return value:
 * Cs replaced.
 * SZ is only used to save the length of S. */
JSTR_FUNC_VOID
size_t
jstr_rmchr_from(char *R s, size_t *R sz, size_t start_idx, int c) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	return jstr_rmnchr_from(s, sz, start_idx, c, 1);
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_rmchr_from. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_rmchr` (line 660)

- Kind: function

- Definition:
```c
/** Remove first C in S.
 * Return value:
 * Cs replaced.
 * SZ is only used to save the length of S. */
JSTR_FUNC_VOID
size_t
jstr_rmchr(char *R s, size_t *R sz, int c) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	return jstr_rmnchr_from(s, sz, 0, c, 1);
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_rmchr. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_stripspn_from` (line 675)

- Kind: function

- Definition:
```c
/** Remove chars in REJECT in S.
 * Return value:
 * chars replaced.
 * SZ is only used to store the length of S. */
JSTR_FUNC_VOID
size_t
jstr_stripspn_from(char *R s, size_t *R sz, size_t start_idx, const char *R reject) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
/* \brief jstr_internal_inplace_ty. */
	jstr_internal_inplace_ty i = JSTR_INTERNAL_INPLACE_INIT(s + start_idx);
	if (jstr_unlikely(*i.src_e == '\0') || !*(i.src_e += strcspn(i.src_e, reject)))
		return 0;
	size_t changed = 0;
	size_t j = JSTR_DIFF(i.src_e, i.src);
	goto start;
	for (; *(i.src_e += strcspn(i.src_e, reject)); ++changed) {
		j = JSTR_DIFF(i.src_e, i.src);
		memmove(i.dst, i.src, j);
start:
		i.dst += j;
		i.src += j + 1;
		++i.src_e;
	}
	if (changed)
	*sz = JSTR_DIFF(jstr_stpmove_len(i.dst, i.src, (size_t)((s + *sz) - i.src)), s);
	return changed;
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_stripspn_from. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_stripspn` (line 707)

- Kind: function

- Definition:
```c
/** Remove chars in REJECT in S.
 * Return value:
 * chars replaced.
 * SZ is only used to store the length of S. */
JSTR_FUNC_VOID
size_t
jstr_stripspn(char *R s, size_t *R sz, const char *R reject) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	return jstr_stripspn_from(s, sz, 0, reject);
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_stripspn. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_rmat_len_p` (line 722)

- Kind: function

- Definition:
```c
/* Remove first HS in S.
 * Return value:
 * ptr to '\0' in S. */
JSTR_FUNC_RET_NONNULL
char *
jstr_rmat_len_p(char *s, size_t sz, size_t at, size_t find_len) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
/* \brief jstr_strmove_len. */
	jstr_strmove_len(s + at, s + at + find_len, JSTR_DIFF(s + sz, s + at + find_len));
	return s + sz - find_len;
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_rmat_len_p. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_rm_len_from_exec` (line 738)

- Kind: function

- Definition:
```c
/* Remove first HS in S from START_IDX.
 * Return value:
 * ptr to '\0' in S.
 * T must be precompiled with jstr_memmem_comp. */
JSTR_FUNC_VOID
int
jstr_rm_len_from_exec(const jstr_twoway_ty *R t, char *R s, size_t *R sz, size_t start_idx, const char *R find, size_t find_len) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	if (jstr_unlikely(find_len == 0))
		return 0;
	char *p = (char *)jstr_memmem_exec(t, s + start_idx, *sz - start_idx, find, find_len);
	if (p == NULL)
		return 0;
	*sz = JSTR_DIFF(jstr_rmat_len_p(s, *sz, JSTR_DIFF(p, s), find_len), s);
	return 1;
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_rm_len_from_exec. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_rm_len_exec` (line 759)

- Kind: function

- Definition:
```c
/* Remove first HS in S.
 * Return value:
 * ptr to '\0' in S.
 * T must be precompiled with jstr_memmem_comp. */
JSTR_FUNC_VOID
int
jstr_rm_len_exec(const jstr_twoway_ty *R t, char *R s, size_t *R sz, const char *R find, size_t find_len) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	return jstr_rm_len_from_exec(t, s, sz, 0, find, find_len);
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_rm_len_exec. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_rm_len_from` (line 774)

- Kind: function

- Definition:
```c
/* Remove first HS in S from START_IDX.
 * Return value:
 * ptr to '\0' in S. */
JSTR_FUNC_VOID
int
jstr_rm_len_from(char *R s, size_t *R sz, size_t start_idx, const char *R find, size_t find_len) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
/* \brief jstr_twoway_ty. */
	jstr_twoway_ty t;
/* \brief jstr_memmem_comp. */
	jstr_memmem_comp(&t, find, find_len);
	return jstr_rm_len_from_exec(&t, s, sz, start_idx, find, find_len);
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_rm_len_from. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_rm_len` (line 792)

- Kind: function

- Definition:
```c
/* Remove first HS in S.
 * Return value:
 * ptr to '\0' in S. */
JSTR_FUNC_VOID
int
jstr_rm_len(char *R s, size_t *R sz, const char *R find, size_t find_len) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	return jstr_rm_len_from(s, sz, 0, find, find_len);
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_rm_len. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_rplcallchr` (line 806)

- Kind: function

- Definition:
```c
/** Replace all SEARCH in REPLACE. */
JSTR_FUNC_VOID
void
jstr_rplcallchr(char *s, char find, char rplc) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	for (; (s = strchr(s, find)); *s++ = rplc) {}
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_rplcallchr. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_rplcnchr_len` (line 818)

- Kind: function

- Definition:
```c
/** Replace N SEARCH in REPLACE.
 * Return value:
 * number of FINDs replaced. */
JSTR_FUNC_VOID
size_t
jstr_rplcnchr_len(char *s, size_t sz, char find, char rplc, size_t n) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	const char *end = s + sz;
	size_t changed = 0;
	for (; n-- && (s = (char *)memchr(s, find, JSTR_DIFF(end, s))); *s++ = rplc, ++changed) {}
	return changed;
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_rplcnchr_len. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_rplcnchr` (line 835)

- Kind: function

- Definition:
```c
/** Replace N SEARCH in REPLACE.
 * Return value:
 * number of FINDs replaced. */
JSTR_FUNC_VOID
size_t
jstr_rplcnchr(char *s, char find, char rplc, size_t n) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	size_t changed = 0;
	for (; n-- && (s = strchr(s, find)); *s++ = rplc, ++changed) {}
	return changed;
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_rplcnchr. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_rplcallchr_len` (line 851)

- Kind: function

- Definition:
```c
/** Replace all SEARCH in REPLACE. */
JSTR_FUNC_VOID
void
jstr_rplcallchr_len(char *s, size_t sz, char find, char rplc) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	const char *end = s + sz;
	for (; (s = (char *)memchr(s, find, JSTR_DIFF(end, s))); *s++ = rplc) {}
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_rplcallchr_len. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_rmlast_len_from` (line 864)

- Kind: function

- Definition:
```c
/** Replace last SEARCH in S with REPLACE.
 * Return value:
 * number of number of FINDs replaced. */
JSTR_FUNC_VOID
int
jstr_rmlast_len_from(char *R s, size_t *R sz, size_t start_idx, const char *R find, size_t find_len) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	if (jstr_unlikely(start_idx >= *sz))
		return 0;
	const char *p = jstr_strrstr_len(s + start_idx, *sz - start_idx, find, find_len);
	if (p) {
		*sz = JSTR_DIFF(jstr_rmat_len_p(s, *sz, JSTR_DIFF(p, s), find_len), s);
		return 1;
	}
	return 0;
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_rmlast_len_from. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_rmlast_len` (line 885)

- Kind: function

- Definition:
```c
/** Replace last SEARCH in S with REPLACE.
 * Return value:
 * number of number of FINDs replaced. */
JSTR_FUNC_VOID
int
jstr_rmlast_len(char *R s, size_t *R sz, const char *R find, size_t find_len) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	return jstr_rmlast_len_from(s, sz, 0, find, find_len);
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_rmlast_len. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_rplclast_len` (line 899)

- Kind: function

- Definition:
```c
/** Replace last SEARCH in S with REPLACE.
 * Return -1 on malloc error.
 * Otherwise, number of FINDs replaced. */
JSTR_FUNC_VOID
int
jstr_rplclast_len(char *R *R s, size_t *R sz, size_t *R cap, const char *R find, size_t find_len, const char *R rplc, size_t rplc_len) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	const char *p = jstr_strrstr_len(*s, *sz, find, find_len);
	if (p) {
		if (jstr_nullchk(jstr_rplcat_len(s, sz, cap, JSTR_DIFF(p, *s), rplc, rplc_len, find_len)))
			JSTR_RETURN_ERR(-1);
		return 1;
	}
	return 0;
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_rplclast_len. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_rmn_len_from_exec` (line 919)

- Kind: function

- Definition:
```c
/** Replace N SEARCH in S with REPLACE from START_IDX.
 * Return -1 on malloc error.
 * Otherwise, number of FINDs replaced.
 * T must be precompiled with jstr_memmem_comp. */
JSTR_FUNC_VOID
size_t
jstr_rmn_len_from_exec(const jstr_twoway_ty *R t, char *R s, size_t *R sz, size_t start_idx, const char *R find, size_t find_len, size_t n) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	if (jstr_unlikely(start_idx >= *sz))
		return 0;
	if (find_len == 1)
		return jstr_rmnchr_len_from(s, sz, start_idx, *find, n);
	if (jstr_unlikely(find_len == 0))
		return 0;
	const char *end = s + *sz;
/* \brief jstr_internal_inplace_ty. */
	jstr_internal_inplace_ty i = JSTR_INTERNAL_INPLACE_INIT(s + start_idx);
	if (jstr_unlikely(n == 0) || !(i.src_e = (char *)jstr_memmem_exec(t, i.src_e, JSTR_DIFF(end, i.src_e), find, find_len)))
		return 0;
	size_t changed = 0;
	size_t prev_len = JSTR_DIFF(i.src_e, i.src);
	goto start;
	for (; n && (i.src_e = (char *)jstr_memmem_exec(t, i.src_e, JSTR_DIFF(end, i.src_e), find, find_len)); --n, ++changed) {
		/* Length of previous SRC that needs to be copied to DST. */
		prev_len = JSTR_DIFF(i.src_e, i.src);
		/* Copy to DST the previous SRC. */
		memmove(i.dst, i.src, prev_len);
start:
		/* Advance DST after the copy. */
		i.dst += prev_len;
		/* Advance SRC and SRC_E to the next SRC to find. */
		i.src += prev_len + find_len;
		i.src_e += find_len;
	}
	/* Copy to DST the remaining SRC. */
	*sz = JSTR_DIFF(jstr_stpmove_len(i.dst, i.src, JSTR_DIFF(end, i.src)), s);
	return changed;
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_rmn_len_from_exec. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_rmn_len_exec` (line 962)

- Kind: function

- Definition:
```c
/** Replace N SEARCH in S with REPLACE.
 * Return -1 on malloc error.
 * Otherwise, number of FINDs replaced.
 * T must be precompiled with jstr_memmem_comp. */
JSTR_FUNC_VOID
size_t
jstr_rmn_len_exec(const jstr_twoway_ty *R t, char *R s, size_t *R sz, const char *R find, size_t find_len, size_t n) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	return jstr_rmn_len_from_exec(t, s, sz, 0, find, find_len, n);
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_rmn_len_exec. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_rmall_len_exec` (line 977)

- Kind: function

- Definition:
```c
/** Replace all SEARCH in S.
 * Return -1 on malloc error.
 * Otherwise, number of FINDs replaced.
 * T must be precompiled with jstr_memmem_comp. */
JSTR_FUNC_VOID
size_t
jstr_rmall_len_exec(const jstr_twoway_ty *R t, char *R s, size_t *R sz, const char *R find, size_t find_len) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	return jstr_rmn_len_exec(t, s, sz, find, find_len, (size_t)-1);
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_rmall_len_exec. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_rmn_len_from` (line 992)

- Kind: function

- Definition:
```c
/** Replace N SEARCH in S with REPLACE from START_IDX.
 * Return -1 on malloc error.
 * Otherwise, number of FINDs replaced. */
JSTR_FUNC_VOID
size_t
jstr_rmn_len_from(char *R s, size_t *R sz, size_t start_idx, const char *R find, size_t find_len, size_t n) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
/* \brief jstr_twoway_ty. */
	jstr_twoway_ty t;
/* \brief jstr_memmem_comp. */
	jstr_memmem_comp(&t, find, find_len);
	return jstr_rmn_len_from_exec(&t, s, sz, start_idx, find, find_len, n);
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_rmn_len_from. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_rmn_len` (line 1010)

- Kind: function

- Definition:
```c
/** Replace N SEARCH in S with REPLACE.
 * Return -1 on malloc error.
 * Otherwise, number of FINDs replaced. */
JSTR_FUNC_VOID
size_t
jstr_rmn_len(char *R s, size_t *R sz, const char *R find, size_t find_len, size_t n) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	return jstr_rmn_len_from(s, sz, 0, find, find_len, n);
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_rmn_len. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_rmall_len` (line 1024)

- Kind: function

- Definition:
```c
/** Replace all SEARCH in S.
 * Return -1 on malloc error.
 * Otherwise, number of FINDs replaced. */
JSTR_FUNC_VOID
size_t
jstr_rmall_len(char *R s, size_t *R sz, const char *R find, size_t find_len) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	return jstr_rmn_len(s, sz, find, find_len, (size_t)-1);
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_rmall_len. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_rplc_len_from_exec` (line 1038)

- Kind: function

- Definition:
```c
/** Replace first SEARCH in S with REPLACE.
 * Return -1 on malloc error.
 * Otherwise, number of FINDs replaced.
 * T must be precompiled with jstr_memmem_comp. */
JSTR_FUNC
int
jstr_rplc_len_from_exec(const jstr_twoway_ty *R t, char *R *R s, size_t *R sz, size_t *R cap, size_t start_idx, const char *R find, size_t find_len, const char *R rplc, size_t rplc_len) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	if (jstr_unlikely(start_idx >= *sz))
		return 0;
	if (jstr_unlikely(find_len == 0))
		return 0;
	char *p = (char *)jstr_memmem_exec(t, *s + start_idx, *sz - start_idx, find, find_len);
	if (p == NULL)
		return 0;
	if (jstr_nullchk(jstr_rplcat_len(s, sz, cap, JSTR_DIFF(p, *s), rplc, rplc_len, find_len)))
		return -1;
	return 1;
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_rplc_len_from_exec. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_rplc_len_exec` (line 1062)

- Kind: function

- Definition:
```c
/** Replace first SEARCH in S with REPLACE.
 * Return -1 on malloc error.
 * Otherwise, number of FINDs replaced.
 * T must be precompiled with jstr_memmem_comp. */
JSTR_FUNC
int
jstr_rplc_len_exec(const jstr_twoway_ty *R t, char *R *R s, size_t *R sz, size_t *R cap, const char *R find, size_t find_len, const char *R rplc, size_t rplc_len) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	return jstr_rplc_len_from_exec(t, s, sz, cap, 0, find, find_len, rplc, rplc_len);
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_rplc_len_exec. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_rplcn_len_from_exec` (line 1077)

- Kind: function

- Definition:
```c
/** Replace N SEARCH in S with REPLACE from S + START_IDX.
 * Return -1 on malloc error.
 * Otherwise, number of FINDs replaced.
 * T must be precompiled with jstr_memmem_comp.
 * The current implementation is O(n). */
JSTR_FUNC
size_t
jstr_rplcn_len_from_exec(const jstr_twoway_ty *R t, char *R *R s, size_t *R sz, size_t *R cap, size_t start_idx, const char *R find, size_t find_len, const char *R rplc, size_t rplc_len, size_t n) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	if (jstr_unlikely(start_idx >= *sz))
		return 0;
	if (n == 1)
		return (size_t)jstr_rplc_len_from_exec(t, s, sz, cap, start_idx, find, find_len, rplc, rplc_len);
	if (jstr_unlikely(n == 0))
		return 0;
	if (jstr_unlikely(rplc_len == 0))
		return jstr_rmn_len_from_exec(t, *s, sz, start_idx, find, find_len, n);
	if (find_len == 1) {
		if (rplc_len == 1)
			return jstr_rplcnchr_len(*s + start_idx, *sz - start_idx, *find, *rplc, n);
	} else if (jstr_unlikely(find_len == 0)) {
		return 0;
	}
/* \brief jstr_internal_inplace_ty. */
	jstr_internal_inplace_ty i = JSTR_INTERNAL_INPLACE_INIT(*s + start_idx);
	size_t changed = 0;
	const char *end = *s + *sz;
	if (rplc_len <= find_len) {
		/* Do an in-place replacement, with no allocation. */
		if (!(i.src_e = (char *)jstr_memmem_exec(t, i.src_e, JSTR_DIFF(end, i.src_e), find, find_len)))
			return 0;
		size_t prev_len = JSTR_DIFF(i.src_e, i.src);
		goto start;
		for (; n && (i.src_e = (char *)jstr_memmem_exec(t, i.src_e, JSTR_DIFF(end, i.src_e), find, find_len)); --n, ++changed) {
			/* Length of previous SRC that needs to be copied to DST. */
			prev_len = JSTR_DIFF(i.src_e, i.src);
			/* No need to move string when FIND and RPLC have equal lengths. */
			if (find_len != rplc_len)
				/* Copy to DST the previous SRC. */
				memmove(i.dst, i.src, prev_len);
start:
			/* Copy to DST RPLC and advance. */
			i.dst = (char *)jstr_mempcpy(i.dst + prev_len, rplc, rplc_len);
			/* Advance SRC and SRC_E to the next SRC to find. */
			i.src += prev_len + find_len;
			i.src_e += find_len;
		}
		/* Copy to DST the remaining SRC. */
		if (jstr_likely(rplc_len != find_len))
			*sz = JSTR_DIFF(jstr_stpmove_len(i.dst, i.src, JSTR_DIFF(end, i.src)), *s);
	} else {
		/* May need to allocate. */
		char *first = (char *)jstr_memmem_exec(t, i.src_e, JSTR_DIFF(end, i.src_e), find, find_len);
		if (jstr_nullchk(first))
			return 0;
		i.src_e = first;
		const char *last;
		/* Do two passes, first to get the new size, second to do the replacements.
		 * Doing O(2 * n) memmem should be fine, since good memmem implementations
		 * should be O(n + m), whereas the O(n^2) replacements are guaranteed.
		 * First pass, get the new size. */
		do {
			++changed;
			last = i.src_e;
			i.src_e += find_len;
		} while (--n && (i.src_e = (char *)jstr_memmem_exec(t, i.src_e, JSTR_DIFF(end, i.src_e), find, find_len)));
		if (!changed)
			return 0;
		if (changed == 1) {
			if (jstr_nullchk(jstr_rplcat_len(s, sz, cap, JSTR_DIFF(first, *s), rplc, rplc_len, find_len))) {
				JSTR_RETURN_ERR_ZU((size_t)-1);
			}
			return 1;
		}
		/* Currently last points to the last match. We are going to make it point
		 * to the end of the last match. */
		last += find_len;
		const size_t new_size = *sz + changed * (rplc_len - find_len);
		const size_t first_len = *sz - JSTR_DIFF(first, *s);
		const uintptr_t s_old = (uintptr_t)*s;
		/* Try to avoid allocation by pushing back the source string to make room
		 * for the destination string. If need to allocate, realloc will try to
		 * grow in-place. */
		if (jstr_chk(jstr_reserve(s, sz, cap, new_size + first_len + 1))) {
			JSTR_RETURN_ERR_ZU((size_t)-1);
		}
		i.dst = *s + JSTR_DIFF(first, s_old);
		/* DST and SRC exist in the same buffer *s, where DST + SRC + NUL. */
		i.src = *s + new_size;
		/* Move back the source string so we have enough
		 * space for the destination string. */
		memmove((void *)i.src, i.dst, first_len);
		/* Update the ptrs to point to SRC. */
		last = i.src + (last - first);
		end = i.src + (end - first);
		first = (char *)i.src;
		n = changed;
		/* Cache first match. */
		i.src_e = first;
		size_t prev_len;
		/* Second pass, do the replacements. */
		do {
			/* Length of previous SRC that needs to be copied to DST. */
			prev_len = JSTR_DIFF(i.src_e, i.src);
			/* Copy to DST the previous SRC. */
			memmove(i.dst, i.src, prev_len);
			/* Copy to DST RPLC and advance. */
			i.dst = (char *)jstr_mempmove(i.dst + prev_len, rplc, rplc_len);
			/* Advance SRC and SRC_E to the next SRC to find. */
			i.src += prev_len + find_len;
			i.src_e += find_len;
		} while (--n && (i.src_e = (char *)jstr_memmem_exec(t, i.src_e, JSTR_DIFF(last, i.src_e), find, find_len)));
		/* Copy to DST the remaining SRC. */
		*sz = JSTR_DIFF(jstr_stpmove_len(i.dst, i.src, JSTR_DIFF(end, i.src)), *s);
	}
	return changed;
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_rplcn_len_from_exec. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_rplcn_len_exec` (line 1199)

- Kind: function

- Definition:
```c
/** Replace N SEARCH in S with REPLACE.
 * Return -1 on malloc error.
 * Otherwise, number of FINDs replaced.
 * T must be precompiled with jstr_memmem_comp. */
JSTR_FUNC
size_t
jstr_rplcn_len_exec(const jstr_twoway_ty *R t, char *R *R s, size_t *R sz, size_t *R cap, const char *R find, size_t find_len, const char *R rplc, size_t rplc_len, size_t n) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	return jstr_rplcn_len_from_exec(t, s, sz, cap, 0, find, find_len, rplc, rplc_len, n);
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_rplcn_len_exec. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_rplcall_len_from_exec` (line 1214)

- Kind: function

- Definition:
```c
/** Replace all SEARCH in S with REPLACE.
 * Return -1 on malloc error.
 * Otherwise, number of FINDs replaced.
 * T must be precompiled with jstr_memmem_comp. */
JSTR_FUNC
size_t
jstr_rplcall_len_from_exec(const jstr_twoway_ty *R t, char *R *R s, size_t *R sz, size_t *R cap, size_t start_idx, const char *R find, size_t find_len, const char *R rplc, size_t rplc_len) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	return jstr_rplcn_len_from_exec(t, s, sz, cap, start_idx, find, find_len, rplc, rplc_len, (size_t)-1);
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_rplcall_len_from_exec. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_rplcall_len_exec` (line 1229)

- Kind: function

- Definition:
```c
/** Replace N SEARCH in S with REPLACE.
 * Return -1 on malloc error.
 * Otherwise, number of FINDs replaced.
 * T must be precompiled with jstr_memmem_comp. */
JSTR_FUNC
size_t
jstr_rplcall_len_exec(const jstr_twoway_ty *R t, char *R *R s, size_t *R sz, size_t *R cap, const char *R find, size_t find_len, const char *R rplc, size_t rplc_len) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	return jstr_rplcn_len_from_exec(t, s, sz, cap, 0, find, find_len, rplc, rplc_len, (size_t)-1);
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_rplcall_len_exec. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_rplc_len_from` (line 1244)

- Kind: function

- Definition:
```c
/** Replace first SEARCH in S with REPLACE.
 * Return -1 on malloc error.
 * Otherwise, number of FINDs replaced.
 * T must be precompiled with jstr_memmem_comp. */
JSTR_FUNC
int
jstr_rplc_len_from(char *R *R s, size_t *R sz, size_t *R cap, size_t start_idx, const char *R find, size_t find_len, const char *R rplc, size_t rplc_len) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
/* \brief jstr_twoway_ty. */
	jstr_twoway_ty t;
/* \brief jstr_memmem_comp. */
	jstr_memmem_comp(&t, find, find_len);
	return jstr_rplc_len_from_exec(&t, s, sz, cap, start_idx, find, find_len, rplc, rplc_len);
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_rplc_len_from. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_rplc_len` (line 1263)

- Kind: function

- Definition:
```c
/** Replace first SEARCH in S with REPLACE.
 * Return -1 on malloc error.
 * Otherwise, number of FINDs replaced. */
JSTR_FUNC
int
jstr_rplc_len(char *R *R s, size_t *R sz, size_t *R cap, const char *R find, size_t find_len, const char *R rplc, size_t rplc_len) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	return jstr_rplc_len_from(s, sz, cap, 0, find, find_len, rplc, rplc_len);
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_rplc_len. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_rplcn_len_from` (line 1277)

- Kind: function

- Definition:
```c
/** Replace N SEARCH in S with REPLACE from S + START_IDX.
 * Return -1 on malloc error. */
JSTR_FUNC
size_t
jstr_rplcn_len_from(char *R *R s, size_t *R sz, size_t *R cap, size_t start_idx, const char *R find, size_t find_len, const char *R rplc, size_t rplc_len, size_t n) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
/* \brief jstr_twoway_ty. */
	jstr_twoway_ty t;
/* \brief jstr_memmem_comp. */
	jstr_memmem_comp(&t, find, find_len);
	return jstr_rplcn_len_from_exec(&t, s, sz, cap, start_idx, find, find_len, rplc, rplc_len, n);
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_rplcn_len_from. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_rplcn_len` (line 1294)

- Kind: function

- Definition:
```c
/** Replace N SEARCH in S with REPLACE.
 * Return -1 on malloc error.
 * Otherwise, number of FINDs replaced. */
JSTR_FUNC
size_t
jstr_rplcn_len(char *R *R s, size_t *R sz, size_t *R cap, const char *R find, size_t find_len, const char *R rplc, size_t rplc_len, size_t n) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	return jstr_rplcn_len_from(s, sz, cap, 0, find, find_len, rplc, rplc_len, n);
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_rplcn_len. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_rplcall_len_from` (line 1308)

- Kind: function

- Definition:
```c
/** Replace all SEARCH in S with REPLACE.
 * Return -1 on malloc error.
 * Otherwise, number of FINDs replaced. */
JSTR_FUNC
size_t
jstr_rplcall_len_from(char *R *R s, size_t *R sz, size_t *R cap, size_t start_idx, const char *R find, size_t find_len, const char *R rplc, size_t rplc_len) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	return jstr_rplcn_len_from(s, sz, cap, start_idx, find, find_len, rplc, rplc_len, (size_t)-1);
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_rplcall_len_from. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_rplcall_len` (line 1322)

- Kind: function

- Definition:
```c
/** Replace N SEARCH in S with REPLACE.
 * Return -1 on malloc error.
 * Otherwise, number of FINDs replaced. */
JSTR_FUNC
size_t
jstr_rplcall_len(char *R *R s, size_t *R sz, size_t *R cap, const char *R find, size_t find_len, const char *R rplc, size_t rplc_len) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	return jstr_rplcn_len_from(s, sz, cap, 0, find, find_len, rplc, rplc_len, (size_t)-1);
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_rplcall_len. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_rplcchr_len` (line 1336)

- Kind: function

- Definition:
```c
/** Replace first SEARCH in REPLACE.
 * Return value:
 * number of FINDs replaced. */
JSTR_FUNC_VOID
int
jstr_rplcchr_len(char *s, size_t sz, char find, char rplc) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	s = (char *)memchr(s, find, sz);
	if (s != NULL) {
		*s = rplc;
		return 1;
	}
	return 0;
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_rplcchr_len. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_rplcchr` (line 1355)

- Kind: function

- Definition:
```c
/** Replace first SEARCH in REPLACE.
 * Return value:
 * number of FINDs replaced. */
JSTR_FUNC_VOID
int
jstr_rplcchr(char *s, char find, char rplc) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	s = strchr(s, find);
	if (s != NULL) {
		*s = rplc;
		return 1;
	}
	return 0;
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_rplcchr. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_place_len_unsafe` (line 1374)

- Kind: function

- Definition:
```c
/** Place SRC into DST[AT].
 * Assume that S have enough space for SRC.
 * Return value: */
JSTR_FUNC_VOID
void
jstr_place_len_unsafe(char *R s, size_t at, const char *R src, size_t src_len) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	memcpy(s + at, src, src_len);
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_place_len_unsafe. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_place_len` (line 1388)

- Kind: function

- Definition:
```c
/** Place SRC into DST[AT].
 * Return JSTR_RET_ERR on malloc error.
 * Otherwise, JSTR_RET_SUCC. */
JSTR_FUNC
jstr_ret_ty
/* \brief jstr_place_len. */
jstr_place_len(char *R *R s, size_t *R sz, size_t *R cap, size_t at, const char *R src, size_t src_len) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	size_t old_sz = *sz;
	if (at + src_len > *sz) {
		if (jstr_chk(jstr_reservealways(s, sz, cap, at + src_len)))
			JSTR_RETURN_ERR(JSTR_RET_ERR);
		*sz = at + src_len;
		*(*s + *sz) = '\0';
		if (at > old_sz)
			memset(*s + old_sz, 0, at - old_sz);
	}
/* \brief jstr_place_len_unsafe. */
	jstr_place_len_unsafe(*s, at, src, src_len);
	return JSTR_RET_SUCC;
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_place_len. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_placeafterchr_len` (line 1414)

- Kind: function

- Definition:
```c
/** Place SRC after C in DST.
 * Return JSTR_RET_ERR on malloc error.
 * Otherwise, JSTR_RET_SUCC. */
JSTR_FUNC
jstr_ret_ty
/* \brief jstr_placeafterchr_len. */
jstr_placeafterchr_len(char *R *R s, size_t *R sz, size_t *R cap, int c, const char *R src, size_t src_len) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	const char *p = (char *)memchr(*s, c, *sz);
	if (p != NULL)
		return jstr_place_len(s, sz, cap, JSTR_DIFF(p, *s + 1), src, src_len);
	return JSTR_RET_SUCC;
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_placeafterchr_len. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_placeafter_len` (line 1432)

- Kind: function

- Definition:
```c
/** Place SRC after end of NE in DST.
 * Return JSTR_RET_ERR on malloc error.
 * Otherwise, JSTR_RET_SUCC. */
JSTR_FUNC
jstr_ret_ty
/* \brief jstr_placeafter_len. */
jstr_placeafter_len(char *R *R s, size_t *R sz, size_t *R cap, const char *R find, size_t find_len, const char *R src, size_t src_len) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	if (find_len == 1)
		return jstr_placeafterchr_len(s, sz, cap, *find, src, src_len);
	if (jstr_unlikely(find_len == 0))
		return JSTR_RET_SUCC;
	const char *p = (char *)jstr_memmem(*s, *sz, find, find_len);
	if (p != NULL)
		return jstr_place_len(s, sz, cap, JSTR_DIFF(p, *s + find_len), src, src_len);
	return JSTR_RET_SUCC;
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_placeafter_len. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_repeat_len` (line 1454)

- Kind: function

- Definition:
```c
/** Return value:
 * JSTR_RET_ERR on error.
 * JSTR_RET_SUCC otherwise. */
JSTR_FUNC
jstr_ret_ty
/* \brief jstr_repeat_len. */
jstr_repeat_len(char *R *R s, size_t *R sz, size_t *R cap, size_t n) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	if (jstr_unlikely(n <= 1))
		return JSTR_RET_SUCC;
	if (jstr_chk(jstr_reserve(s, sz, cap, *sz * n + 1)))
		JSTR_RETURN_ERR(JSTR_RET_ERR);
	*sz = JSTR_DIFF(jstr_repeat_len_unsafe_p(*s, *sz, n), *s);
	return JSTR_RET_SUCC;
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_repeat_len. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


## include/stdstring.h


### Macros


#### `JSTR_STDSTRING_H` (line 6)

- Kind: macro

- Definition:
```c
#	define JSTR_STDSTRING_H 1
```

- Existing comment:
```c
/* \brief Macro JSTR_STDSTRING_H. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_STDSTRING_H. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_IMPLEMENTATION` (line 23)

- Kind: macro

- Definition:
```c
#define JSTR_IMPLEMENTATION 1
```

- Planned Doxygen:
```c
/** \brief JSTR_IMPLEMENTATION. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `R` (line 26)

- Kind: macro

- Definition:
```c
#	define R JSTR_RESTRICT
```

- Planned Doxygen:
```c
/** \brief R. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_INTERNAL_DEFINE_ATOI` (line 519)

- Kind: macro

- Definition:
```c
#	define JSTR_INTERNAL_DEFINE_ATOI(T, name, func) \
		JSTR_FUNC_PURE                   \
		T jstr_##name(const char *s) JSTR_NOEXCEPT { return func; }
```

- Existing comment:
```c
/* \brief Macro JSTR_INTERNAL_DEFINE_ATOI. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_INTERNAL_DEFINE_ATOI. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_INTERNAL_DEFINE_ATOI` (line 524)

- Kind: macro

- Definition:
```c
#	define JSTR_INTERNAL_DEFINE_ATOI(T, name, func) \
		JSTR_FUNC_PURE                   \
		T jstr_##name(const char *s) JSTR_NOEXCEPT;
```

- Existing comment:
```c
/* \brief Macro JSTR_INTERNAL_DEFINE_ATOI. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_INTERNAL_DEFINE_ATOI. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


### Types


### Functions


#### `jstr_strncasecmp` (line 30)

- Kind: function

- Definition:
```c
/** Compare S1 with S2 case-insensitively.
 * Return value:
 * 0 if strings match.
 * Otherwise, non-zero. */
JSTR_FUNC_PURE
int
jstr_strncasecmp(const char *s1, const char *s2, size_t n) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
#	if JSTR_HAVE_STRNCASECMP && !JSTR_TEST
	return strncasecmp(s1, s2, n);
#	else
	int ret = 0;
	const unsigned char *p1 = (const unsigned char *)s1;
	const unsigned char *p2 = (const unsigned char *)s2;
	while (n-- && !(ret = jstr_tolower(*p1) - jstr_tolower(*p2++)) && *p1++) {}
	return ret;
#	endif
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_strncasecmp. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_strncasecmpeq` (line 53)

- Kind: function

- Definition:
```c
/** Compare S1 with S2 case-insensitively.
 * Return value:
 * 0 if strings match.
 * Otherwise, non-zero. */
JSTR_FUNC_PURE
int
jstr_strncasecmpeq(const char *s1, const char *s2, size_t n) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
#	if JSTR_HAVE_STRNCASECMP && !JSTR_TEST
	return strncasecmp(s1, s2, n);
#	else
	if (jstr_unlikely(n == 0))
		return 0;
	const unsigned char *p1 = (const unsigned char *)s1;
	const unsigned char *p2 = (const unsigned char *)s2;
	for (; jstr_tolower(*p1) == jstr_tolower(*p2++) && *p1 && n; ++p1, --n) {}
	return *p1 && n;
#	endif
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_strncasecmpeq. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_strcasecmp_len` (line 77)

- Kind: function

- Definition:
```c
/** Compare S1 with S2 case-insensitively.
 * N must be lower than the length of S1 or S2.
 * Return value:
 * 0 if strings match.
 * Otherwise, non-zero. */
JSTR_FUNC_PURE
int
jstr_strcasecmp_len(const char *s1, const char *s2, size_t n) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
#	if JSTR_HAVE_STRNCASECMP && !JSTR_TEST
	return strncasecmp(s1, s2, n);
#	else
	int ret = 0;
	const unsigned char *p1 = (const unsigned char *)s1;
	const unsigned char *p2 = (const unsigned char *)s2;
	while (n-- && !(ret = jstr_tolower(*p1++) - jstr_tolower(*p2++))) {}
	return ret;
#	endif
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_strcasecmp_len. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_memcasecmpeq` (line 101)

- Kind: function

- Definition:
```c
/** Compare S1 with S2 case-insensitively.
 * N must be lower than the length of S1 or S2.
 * Return value:
 * 0 if strings match.
 * Otherwise, non-zero. */
JSTR_FUNC_PURE
int
jstr_memcasecmpeq(const char *s1, const char *s2, size_t n) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	const unsigned char *p1 = (const unsigned char *)s1;
	const unsigned char *p2 = (const unsigned char *)s2;
	for (; n && jstr_tolower(*p1++) == jstr_tolower(*p2++); --n) {}
	return n ? 1 : 0;
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_memcasecmpeq. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_strcasecmpeq_len` (line 120)

- Kind: function

- Definition:
```c
/** Compare S1 with S2 case-insensitively.
 * N must be lower than the length of S1 or S2.
 * Return value:
 * 0 if strings match.
 * Otherwise, non-zero. */
JSTR_FUNC_PURE
int
jstr_strcasecmpeq_len(const char *s1, const char *s2, size_t n) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
#	if JSTR_HAVE_STRNCASECMP && !JSTR_TEST
	return strncasecmp(s1, s2, n);
#	else
	return jstr_memcasecmpeq(s1, s2, n);
#	endif
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_strcasecmpeq_len. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_strcasecmp` (line 140)

- Kind: function

- Definition:
```c
/** Compare S1 with S2 case-insensitively.
 * Return value:
 * 0 if strings match.
 * Otherwise, non-zero. */
JSTR_FUNC_PURE
int
jstr_strcasecmp(const char *s1, const char *s2) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
#	if JSTR_HAVE_STRCASECMP && !JSTR_TEST
	return strcasecmp(s1, s2);
#	else
	const unsigned char *p1 = (const unsigned char *)s1;
	const unsigned char *p2 = (const unsigned char *)s2;
	int ret;
	while (!(ret = jstr_tolower(*p1) - jstr_tolower(*p2++)) && *p1++) {}
	return ret;
#	endif
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_strcasecmp. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_strcasecmpeq_loop` (line 163)

- Kind: function

- Definition:
```c
/* \brief jstr_strcasecmpeq_loop. */
JSTR_FUNC_PURE
int
jstr_strcasecmpeq_loop(const char *s1, const char *s2) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	const unsigned char *p1 = (const unsigned char *)s1;
	const unsigned char *p2 = (const unsigned char *)s2;
	while (jstr_tolower(*p1) == jstr_tolower(*p2++) && *p1++) {}
	return *(p2 - 1);
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_strcasecmpeq_loop. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_strcasecmpeq` (line 178)

- Kind: function

- Definition:
```c
/** Compare S1 with S2 case-insensitively.
 * Return value:
 * 0 if strings match.
 * Otherwise, non-zero. */
JSTR_FUNC_PURE
int
jstr_strcasecmpeq(const char *s1, const char *s2) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
#	if JSTR_HAVE_STRCASECMP && !JSTR_TEST
	return strcasecmp(s1, s2);
#	else
	const unsigned char *p1 = (const unsigned char *)s1;
	const unsigned char *p2 = (const unsigned char *)s2;
	while (jstr_tolower(*p1) == jstr_tolower(*p2++) && *p1++) {}
	return *(p2 - 1);
#	endif
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_strcasecmpeq. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_strcmpeq_loop` (line 200)

- Kind: function

- Definition:
```c
/* \brief jstr_strcmpeq_loop. */
JSTR_FUNC_PURE
int
jstr_strcmpeq_loop(const char *s1, const char *s2) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	while ((*s1 == *s2++) && *s1++) {}
	return *(s2 - 1);
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_strcmpeq_loop. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_memcmpeq_loop` (line 213)

- Kind: function

- Definition:
```c
/* \brief jstr_memcmpeq_loop. */
JSTR_ATTR_ACCESS((__read_only__, 1, 3))
JSTR_ATTR_ACCESS((__read_only__, 2, 3))
JSTR_FUNC_PURE
int
jstr_memcmpeq_loop(const void *s1, const void *s2, size_t n) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	const unsigned char *p1 = (const unsigned char *)s1;
	const unsigned char *p2 = (const unsigned char *)s2;
	for (; n && (*p1++ == *p2++); --n) {}
	return n ? 1 : 0;
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_memcmpeq_loop. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_strcasecmpeq_len_loop` (line 230)

- Kind: function

- Definition:
```c
/* \brief jstr_strcasecmpeq_len_loop. */
JSTR_ATTR_ACCESS((__read_only__, 1, 3))
JSTR_FUNC_PURE
int
jstr_strcasecmpeq_len_loop(const void *s1, const void *s2, size_t n) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	const unsigned char *p1 = (const unsigned char *)s1;
	const unsigned char *p2 = (const unsigned char *)s2;
	for (; n && (jstr_tolower(*p1++) == jstr_tolower(*p2++)); --n) {}
	return n ? 1 : 0;
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_strcasecmpeq_len_loop. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_strnlen` (line 246)

- Kind: function

- Definition:
```c
/* \brief jstr_strnlen. */
JSTR_FUNC_PURE
size_t
jstr_strnlen(const char *s, size_t maxlen) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
#	if JSTR_HAVE_STRNLEN
	return strnlen(s, maxlen);
#	else
	const char *p = (char *)memchr(s, '\0', maxlen);
	return p ? (size_t)(p - s) : maxlen;
#	endif
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_strnlen. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_strnlen_loop` (line 263)

- Kind: function

- Definition:
```c
/* \brief jstr_strnlen_loop. */
JSTR_FUNC_PURE
size_t
jstr_strnlen_loop(const char *s, size_t maxlen) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	size_t n = maxlen;
	for (; n && *s; --n, ++s) {}
	return maxlen - n;
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_strnlen_loop. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_mempset` (line 277)

- Kind: function

- Definition:
```c
/* \brief jstr_mempset. */
JSTR_ATTR_ACCESS((__read_write__, 1, 3))
JSTR_FUNC
static JSTR_ATTR_INLINE
void *
jstr_mempset(void *s, int c, size_t n) JSTR_NOEXCEPT
{
	return (char *)memset(s, c, n) + n;
}
```

- Planned Doxygen:
```c
/** \brief jstr_mempset. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_stpset_len` (line 287)

- Kind: function

- Definition:
```c
/* \brief jstr_stpset_len. */
JSTR_ATTR_ACCESS((__read_write__, 1, 3))
JSTR_FUNC
static JSTR_ATTR_INLINE
char *
jstr_stpset_len(char *s, int c, size_t n) JSTR_NOEXCEPT
{
	return (char *)memset(s, c, n) + n;
}
```

- Planned Doxygen:
```c
/** \brief jstr_stpset_len. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_stpset` (line 297)

- Kind: function

- Definition:
```c
/* \brief jstr_stpset. */
JSTR_ATTR_ACCESS((__read_write__, 1, 2))
JSTR_FUNC_VOID
static JSTR_ATTR_INLINE
char *
jstr_stpset(char *s, int c) JSTR_NOEXCEPT
{
	return jstr_stpset_len(s, c, strlen(s));
}
```

- Planned Doxygen:
```c
/** \brief jstr_stpset. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_bzero` (line 307)

- Kind: function

- Definition:
```c
/* \brief jstr_bzero. */
JSTR_ATTR_ACCESS((__read_write__, 1, 2))
JSTR_FUNC_VOID
static JSTR_ATTR_INLINE
void
jstr_bzero(void *s, size_t n) JSTR_NOEXCEPT
{
	memset(s, 0, n);
}
```

- Planned Doxygen:
```c
/** \brief jstr_bzero. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_strzero` (line 317)

- Kind: function

- Definition:
```c
/* \brief jstr_strzero. */
JSTR_FUNC_VOID
static JSTR_ATTR_INLINE
void
jstr_strzero(char *s) JSTR_NOEXCEPT
{
	memset(s, 0, strlen(s));
}
```

- Planned Doxygen:
```c
/** \brief jstr_strzero. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_stpzero` (line 326)

- Kind: function

- Definition:
```c
/* Return ptr to '\0' in S. */
JSTR_FUNC_VOID
char *
jstr_stpzero(char *s) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	const size_t sz = strlen(s);
	return (char *)memset(s, 0, sz) + sz;
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_stpzero. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_memnchr` (line 339)

- Kind: function

- Definition:
```c
/* \brief jstr_memnchr. */
JSTR_ATTR_ACCESS((__read_only__, 1, 3))
JSTR_FUNC_PURE
static JSTR_ATTR_INLINE
void *
jstr_memnchr(const void *s, int c, size_t sz, size_t n) JSTR_NOEXCEPT
{
	return (void *)memchr(s, c, JSTR_MIN(n, sz));
}
```

- Planned Doxygen:
```c
/** \brief jstr_memnchr. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_strnchr_len` (line 349)

- Kind: function

- Definition:
```c
/* \brief jstr_strnchr_len. */
JSTR_FUNC_PURE
static JSTR_ATTR_INLINE
char *
jstr_strnchr_len(const char *s, int c, size_t sz, size_t n) JSTR_NOEXCEPT
{
	return (char *)jstr_memnchr(s, c, sz, n);
}
```

- Planned Doxygen:
```c
/** \brief jstr_strnchr_len. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_mempcpy` (line 358)

- Kind: function

- Definition:
```c
/* Return value:
 * ptr to '\0' in DST. */
JSTR_ATTR_ACCESS((__write_only__, 1, 3))
JSTR_FUNC_RET_NONNULL
void *
jstr_mempcpy(void *R dst, const void *R src, size_t sz) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
#	if JSTR_HAVE_MEMPCPY
	return mempcpy(dst, src, sz);
#	else
	return (char *)memcpy(dst, src, sz) + sz;
#	endif
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_mempcpy. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_mempmove` (line 376)

- Kind: function

- Definition:
```c
/* \brief jstr_mempmove. */
JSTR_ATTR_ACCESS((__write_only__, 1, 3))
JSTR_FUNC
static JSTR_ATTR_INLINE
void *
jstr_mempmove(void *dst, const void *src, size_t n) JSTR_NOEXCEPT
{
	return (char *)memmove(dst, src, n) + n;
}
```

- Planned Doxygen:
```c
/** \brief jstr_mempmove. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_strmove_len` (line 386)

- Kind: function

- Definition:
```c
/* \brief jstr_strmove_len. */
JSTR_ATTR_ACCESS((__write_only__, 1, 3))
JSTR_FUNC_VOID
static JSTR_ATTR_INLINE
void
jstr_strmove_len(char *dst, const char *src, size_t n) JSTR_NOEXCEPT
{
	*(char *)jstr_mempmove(dst, src, n) = '\0';
}
```

- Planned Doxygen:
```c
/** \brief jstr_strmove_len. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_stpmove_len` (line 396)

- Kind: function

- Definition:
```c
/* \brief jstr_stpmove_len. */
JSTR_ATTR_ACCESS((__write_only__, 1, 3))
JSTR_FUNC
char *
jstr_stpmove_len(char *dst, const char *src, size_t n) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
/* \brief jstr_strmove_len. */
	jstr_strmove_len(dst, src, n);
	return (char *)dst + n;
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_stpmove_len. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_stpmove` (line 411)

- Kind: function

- Definition:
```c
/* \brief jstr_stpmove. */
JSTR_FUNC
char *
jstr_stpmove(char *dst, const char *src) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	return jstr_stpmove_len(dst, src, strlen((const char *)src));
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_stpmove. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_strcpy_len` (line 423)

- Kind: function

- Definition:
```c
/* \brief jstr_strcpy_len. */
JSTR_FUNC_VOID
void
jstr_strcpy_len(char *R dst, const char *R src, size_t n) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	*(char *)jstr_mempcpy(dst, src, n) = '\0';
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_strcpy_len. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_stpcpy_len` (line 435)

- Kind: function

- Definition:
```c
/* \brief jstr_stpcpy_len. */
JSTR_ATTR_ACCESS((__write_only__, 1, 3))
JSTR_FUNC_VOID
char *
jstr_stpcpy_len(char *R dst, const char *R src, size_t n) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
/* \brief jstr_strcpy_len. */
	jstr_strcpy_len(dst, src, n);
	return (char *)dst + n;
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_stpcpy_len. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_memccpy` (line 450)

- Kind: function

- Definition:
```c
/** Copy until either N is 0 or C is found */
JSTR_ATTR_ACCESS((__write_only__, 1, 4))
JSTR_FUNC
void *
jstr_memccpy(void *R dst, const void *R src, int c, size_t n) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
#	if JSTR_HAVE_MEMCCPY
	return memccpy(dst, src, c, n);
#	else
	const char *p = (char *)memchr(src, c, n);
	if (p != NULL)
		return jstr_stpcpy_len(dst, src, JSTR_DIFF(p, (const char *)src) + 1);
	memcpy(dst, src, n);
	return NULL;
#	endif /* HAVE_MEMCPY */
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_memccpy. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_memdup` (line 471)

- Kind: function

- Definition:
```c
/* \brief jstr_memdup. */
JSTR_ATTR_MALLOC
JSTR_FUNC
void *
jstr_memdup(const void *R s, size_t n) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	void *p = malloc(n);
	return (jstr_likely(p != NULL)) ? memcpy(p, s, n) : NULL;
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_memdup. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_strdup_len` (line 485)

- Kind: function

- Definition:
```c
/* \brief jstr_strdup_len. */
JSTR_ATTR_MALLOC
JSTR_FUNC
char *
jstr_strdup_len(const char *R s, size_t n) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	char *p = (char *)malloc(n + 1);
	if (jstr_likely(p != NULL)) {
/* \brief jstr_stpcpy_len. */
		jstr_stpcpy_len(p, s, n);
		return p;
	}
	JSTR_RETURN_ERR_P(NULL);
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_strdup_len. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_strdup` (line 504)

- Kind: function

- Definition:
```c
/* \brief jstr_strdup. */
JSTR_ATTR_MALLOC
JSTR_FUNC
char *
jstr_strdup(const char *R s) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	return jstr_strdup_len(s, strlen(s));
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_strdup. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


## include/string.h


### Macros


#### `JSTR_STRING_H` (line 6)

- Kind: macro

- Definition:
```c
#	define JSTR_STRING_H 1
```

- Existing comment:
```c
/* \brief Macro JSTR_STRING_H. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_STRING_H. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_IMPLEMENTATION` (line 23)

- Kind: macro

- Definition:
```c
#define JSTR_IMPLEMENTATION 1
```

- Planned Doxygen:
```c
/** \brief JSTR_IMPLEMENTATION. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_SIMD` (line 28)

- Kind: macro

- Definition:
```c
#		define JSTR_HAVE_SIMD 1
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_SIMD. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `R` (line 33)

- Kind: macro

- Definition:
```c
#	define R JSTR_RESTRICT
```

- Planned Doxygen:
```c
/** \brief R. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_INTERNAL_STRSTR234_MEMMEM` (line 464)

- Kind: macro

- Definition:
```c
#	define JSTR_INTERNAL_STRSTR234_MEMMEM    1
```

- Existing comment:
```c
/* \brief Macro JSTR_INTERNAL_STRSTR234_MEMMEM. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_INTERNAL_STRSTR234_MEMMEM. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_INTERNAL_STRSTR234_FUNC_NAME` (line 466)

- Kind: macro

- Definition:
```c
#	define JSTR_INTERNAL_STRSTR234_FUNC_NAME jstr_internal_memmem
```

- Existing comment:
```c
/* \brief Macro JSTR_INTERNAL_STRSTR234_FUNC_NAME. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_INTERNAL_STRSTR234_FUNC_NAME. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_INTERNAL_STRSTR234_CANON` (line 470)

- Kind: macro

- Definition:
```c
#	define JSTR_INTERNAL_STRSTR234_CANON     jstr_tolower
```

- Existing comment:
```c
/* \brief Macro JSTR_INTERNAL_STRSTR234_CANON. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_INTERNAL_STRSTR234_CANON. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_INTERNAL_STRSTR234_FUNC_NAME` (line 472)

- Kind: macro

- Definition:
```c
#	define JSTR_INTERNAL_STRSTR234_FUNC_NAME jstr_internal_strcasestr
```

- Existing comment:
```c
/* \brief Macro JSTR_INTERNAL_STRSTR234_FUNC_NAME. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_INTERNAL_STRSTR234_FUNC_NAME. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_INTERNAL_STRSTR234_MEMMEM` (line 476)

- Kind: macro

- Definition:
```c
#	define JSTR_INTERNAL_STRSTR234_MEMMEM    1
```

- Existing comment:
```c
/* \brief Macro JSTR_INTERNAL_STRSTR234_MEMMEM. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_INTERNAL_STRSTR234_MEMMEM. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_INTERNAL_STRSTR234_CANON` (line 478)

- Kind: macro

- Definition:
```c
#	define JSTR_INTERNAL_STRSTR234_CANON     jstr_tolower
```

- Existing comment:
```c
/* \brief Macro JSTR_INTERNAL_STRSTR234_CANON. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_INTERNAL_STRSTR234_CANON. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_INTERNAL_STRSTR234_FUNC_NAME` (line 480)

- Kind: macro

- Definition:
```c
#	define JSTR_INTERNAL_STRSTR234_FUNC_NAME jstr_internal_memcasemem
```

- Existing comment:
```c
/* \brief Macro JSTR_INTERNAL_STRSTR234_FUNC_NAME. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_INTERNAL_STRSTR234_FUNC_NAME. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_INTERNAL_MUSL_FUNC_NAME` (line 484)

- Kind: macro

- Definition:
```c
#	define JSTR_INTERNAL_MUSL_FUNC_NAME jstr_internal_memmem_musl
```

- Existing comment:
```c
/* \brief Macro JSTR_INTERNAL_MUSL_FUNC_NAME. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_INTERNAL_MUSL_FUNC_NAME. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_USE_MEMMEM_LIBC` (line 488)

- Kind: macro

- Definition:
```c
#		define JSTR_USE_MEMMEM_LIBC 1
```

- Planned Doxygen:
```c
/** \brief JSTR_USE_MEMMEM_LIBC. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_USE_MEMMEM_LIBC` (line 490)

- Kind: macro

- Definition:
```c
#		define JSTR_USE_MEMMEM_LIBC 0
```

- Planned Doxygen:
```c
/** \brief JSTR_USE_MEMMEM_LIBC. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_TWOWAY_MEMMEM_THRES` (line 530)

- Kind: macro

- Definition:
```c
#		define JSTR_TWOWAY_MEMMEM_THRES sizeof(jstr_vvec_ty)
```

- Planned Doxygen:
```c
/** \brief JSTR_TWOWAY_MEMMEM_THRES. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_TWOWAY_MEMMEM_THRES` (line 532)

- Kind: macro

- Definition:
```c
#		define JSTR_TWOWAY_MEMMEM_THRES 2
```

- Planned Doxygen:
```c
/** \brief JSTR_TWOWAY_MEMMEM_THRES. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_TWOWAY_STRSTR_THRES` (line 535)

- Kind: macro

- Definition:
```c
#	define JSTR_TWOWAY_STRSTR_THRES         JSTR_TWOWAY_MEMMEM_THRES
```

- Existing comment:
```c
/* \brief Macro JSTR_TWOWAY_STRSTR_THRES. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_TWOWAY_STRSTR_THRES. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_TWOWAY_STRCASESTR_LEN_THRES` (line 537)

- Kind: macro

- Definition:
```c
#	define JSTR_TWOWAY_STRCASESTR_LEN_THRES 2
```

- Existing comment:
```c
/* \brief Macro JSTR_TWOWAY_STRCASESTR_LEN_THRES. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_TWOWAY_STRCASESTR_LEN_THRES. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_TWOWAY_STRCASESTR_THRES` (line 539)

- Kind: macro

- Definition:
```c
#	define JSTR_TWOWAY_STRCASESTR_THRES     JSTR_TWOWAY_STRCASESTR_LEN_THRES
```

- Existing comment:
```c
/* \brief Macro JSTR_TWOWAY_STRCASESTR_THRES. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_TWOWAY_STRCASESTR_THRES. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_INTERNAL_STRSTR234_FUNC_NAME` (line 655)

- Kind: macro

- Definition:
```c
#	define JSTR_INTERNAL_STRSTR234_FUNC_NAME jstr_internal_memrmem
```

- Existing comment:
```c
/* \brief Macro JSTR_INTERNAL_STRSTR234_FUNC_NAME. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_INTERNAL_STRSTR234_FUNC_NAME. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_INTERNAL_STRSTR234_MEMRMEM` (line 657)

- Kind: macro

- Definition:
```c
#	define JSTR_INTERNAL_STRSTR234_MEMRMEM   1
```

- Existing comment:
```c
/* \brief Macro JSTR_INTERNAL_STRSTR234_MEMRMEM. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_INTERNAL_STRSTR234_MEMRMEM. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_INTERNAL_MUSL_FUNC_NAME` (line 711)

- Kind: macro

- Definition:
```c
#	define JSTR_INTERNAL_MUSL_FUNC_NAME jstr_internal_strcasestr_len_musl
```

- Existing comment:
```c
/* \brief Macro JSTR_INTERNAL_MUSL_FUNC_NAME. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_INTERNAL_MUSL_FUNC_NAME. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_INTERNAL_MUSL_CANON` (line 713)

- Kind: macro

- Definition:
```c
#	define JSTR_INTERNAL_MUSL_CANON     jstr_tolower
```

- Existing comment:
```c
/* \brief Macro JSTR_INTERNAL_MUSL_CANON. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_INTERNAL_MUSL_CANON. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_INTERNAL_MUSL_CMP_FUNC` (line 715)

- Kind: macro

- Definition:
```c
#	define JSTR_INTERNAL_MUSL_CMP_FUNC  jstr_strcasecmpeq_len
```

- Existing comment:
```c
/* \brief Macro JSTR_INTERNAL_MUSL_CMP_FUNC. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_INTERNAL_MUSL_CMP_FUNC. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_INTERNAL_MUSL_FUNC_NAME` (line 812)

- Kind: macro

- Definition:
```c
#	define JSTR_INTERNAL_MUSL_FUNC_NAME jstr_internal_strcasestr_musl
```

- Existing comment:
```c
/* \brief Macro JSTR_INTERNAL_MUSL_FUNC_NAME. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_INTERNAL_MUSL_FUNC_NAME. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_INTERNAL_MUSL_CANON` (line 814)

- Kind: macro

- Definition:
```c
#	define JSTR_INTERNAL_MUSL_CANON     jstr_tolower
```

- Existing comment:
```c
/* \brief Macro JSTR_INTERNAL_MUSL_CANON. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_INTERNAL_MUSL_CANON. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_INTERNAL_MUSL_CMP_FUNC` (line 816)

- Kind: macro

- Definition:
```c
#	define JSTR_INTERNAL_MUSL_CMP_FUNC  jstr_strcasecmpeq_len
```

- Existing comment:
```c
/* \brief Macro JSTR_INTERNAL_MUSL_CMP_FUNC. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_INTERNAL_MUSL_CMP_FUNC. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_INTERNAL_MUSL_CHECK_EOL` (line 818)

- Kind: macro

- Definition:
```c
#	define JSTR_INTERNAL_MUSL_CHECK_EOL 1
```

- Existing comment:
```c
/* \brief Macro JSTR_INTERNAL_MUSL_CHECK_EOL. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_INTERNAL_MUSL_CHECK_EOL. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_INTERNAL_MUSL_FUNC_NAME` (line 921)

- Kind: macro

- Definition:
```c
#	define JSTR_INTERNAL_MUSL_FUNC_NAME jstr_internal_strstr_musl
```

- Existing comment:
```c
/* \brief Macro JSTR_INTERNAL_MUSL_FUNC_NAME. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_INTERNAL_MUSL_FUNC_NAME. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_INTERNAL_MUSL_CHECK_EOL` (line 923)

- Kind: macro

- Definition:
```c
#	define JSTR_INTERNAL_MUSL_CHECK_EOL 1
```

- Existing comment:
```c
/* \brief Macro JSTR_INTERNAL_MUSL_CHECK_EOL. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_INTERNAL_MUSL_CHECK_EOL. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_USE_COUNTCHR_LEN_C` (line 1217)

- Kind: macro

- Definition:
```c
#		define JSTR_USE_COUNTCHR_LEN_C 1
```

- Planned Doxygen:
```c
/** \brief JSTR_USE_COUNTCHR_LEN_C. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_USE_COUNTCHR_LEN_C` (line 1219)

- Kind: macro

- Definition:
```c
#		define JSTR_USE_COUNTCHR_LEN_C 0
```

- Planned Doxygen:
```c
/** \brief JSTR_USE_COUNTCHR_LEN_C. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


### Types


### Functions


#### `jstr_strchrnul` (line 37)

- Kind: function

- Definition:
```c
/* \brief jstr_strchrnul. */
JSTR_FUNC_PURE
JSTR_ATTR_RETURNS_NONNULL
char *
jstr_strchrnul(const char *s, int c) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
#	if JSTR_HAVE_STRCHRNUL && !JSTR_TEST
	return (char *)strchrnul(s, c);
#	elif JSTR_HAVE_SIMD && !JSTR_HAVENT_STRCHRNUL_SIMD
	return jstr_internal_simd_strchrnul(s, c);
#	else
	char *p = strchr(s, c);
	return p ? p : (char *)s + strlen(s);
#	endif
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_strchrnul. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_memrchr` (line 57)

- Kind: function

- Definition:
```c
/* \brief jstr_memrchr. */
JSTR_ATTR_ACCESS((__read_only__, 1, 3))
JSTR_FUNC_PURE
void *
jstr_memrchr(const void *s, int c, size_t n) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
#	if JSTR_HAVE_MEMRCHR && !JSTR_TEST
	return (void *)memrchr(s, c, n);
#	elif JSTR_HAVE_SIMD && !JSTR_HAVENT_MEMRCHR_SIMD
	return jstr_internal_simd_memrchr(s, c, n);
#	else
	return jstr_internal_memrchr_musl(s, c, n);
#	endif
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_memrchr. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_strcasechrnul` (line 76)

- Kind: function

- Definition:
```c
/** Return value:
 * ptr to first C in S ignoring case.
 * NULL if not found. */
JSTR_FUNC_PURE
char *
jstr_strcasechrnul(const char *s, int c) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	if (!jstr_isalpha(c))
		return jstr_strchrnul(s, c);
#	if JSTR_HAVE_SIMD && !JSTR_HAVENT_STRCASECHRNUL_SIMD
	return jstr_internal_simd_strcasechrnul(s, c);
#	elif JSTR_HAVE_STRCSPN_OPTIMIZED
	c = jstr_tolower(c);
	if (jstr_tolower(*s) != c) {
		const char a[] = { (char)c, (char)jstr_toupper(c), '\0' };
		s += strcspn(s, a);
	}
	return (char *)s;
#	else
	return jstr_internal_strcasechrnul_musl(s, c);
#	endif
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_strcasechrnul. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_strcasechr` (line 103)

- Kind: function

- Definition:
```c
/** Return value:
 * ptr to first C in S ignoring case.
 * NULL if not found. */
JSTR_FUNC_PURE
char *
jstr_strcasechr(const char *s, int c) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	if (!jstr_isalpha(c))
		return (char *)strchr(s, c);
	c = jstr_tolower(c);
#	if JSTR_HAVE_SIMD && !JSTR_HAVENT_STRCASECHRNUL_SIMD
	s = jstr_internal_simd_strcasechrnul(s, c);
#	elif JSTR_HAVE_STRCSPN_OPTIMIZED
	if (jstr_tolower(*s) != c) {
		const char a[] = { (char)c, (char)jstr_toupper(c), '\0' };
		s += strcspn(s, a);
	}
#	else
	s = jstr_internal_strcasechrnul_musl(s, c);
#	endif
	return jstr_tolower(*s) == (char)c ? (char *)s : NULL;
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_strcasechr. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_memcasechr` (line 130)

- Kind: function

- Definition:
```c
/* \brief jstr_memcasechr. */
JSTR_FUNC_PURE
void *
jstr_memcasechr(const void *s, int c, size_t n) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	if (!jstr_isalpha(c))
		return (char *)memchr(s, c, n);
#	if JSTR_HAVE_SIMD && !JSTR_HAVENT_MEMCASECHR_SIMD
	return jstr_internal_simd_memcasechr(s, c, n);
#	else
	/* Never route letters to the vendored musl byteset loop: it measures
	 * 2-3x slower than the SIMD path and ~2x slower than this idiom
	 * (BENCHMARKS.md section 8). Two glibc memchr passes beat it at every
	 * working-set size. Reached only by non-SIMD builds; c is ASCII alpha
	 * here so tolower(c) != toupper(c). */
	const unsigned char lo = (unsigned char)jstr_tolower(c);
	const unsigned char up = (unsigned char)jstr_toupper(c);
	const void *r1 = memchr(s, lo, n);
	const void *r2 = memchr(s, up, n);
	if (r1 == NULL)
		return (void *)r2;
	return r2 == NULL || (const char *)r1 < (const char *)r2 ? (void *)r1 : (void *)r2;
#	endif
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_memcasechr. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_memrchrnul` (line 159)

- Kind: function

- Definition:
```c
/* \brief jstr_memrchrnul. */
JSTR_ATTR_ACCESS((__read_only__, 1, 3))
JSTR_FUNC_PURE
void *
jstr_memrchrnul(const void *s, int c, size_t sz) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	const void *p = jstr_memrchr(s, c, sz);
	return (void *)(p ? p : (char *)s + sz);
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_memrchrnul. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_memchrnul` (line 173)

- Kind: function

- Definition:
```c
/* \brief jstr_memchrnul. */
JSTR_ATTR_ACCESS((__read_only__, 1, 3))
JSTR_FUNC_PURE
static JSTR_ATTR_INLINE
void *
jstr_memchrnul(const void *s, int c, size_t sz) JSTR_NOEXCEPT
{
	const void *p = memchr(s, c, sz);
	return (void *)(p ? p : (char *)s + sz);
}
```

- Planned Doxygen:
```c
/** \brief jstr_memchrnul. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_stpcpy` (line 184)

- Kind: function

- Definition:
```c
/* Return value:
 * ptr to '\0' in DST. */
JSTR_ATTR_NO_SANITIZE_ADDRESS
JSTR_FUNC_RET_NONNULL
char *
jstr_stpcpy(char *R dst, const char *R src) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	/* Dispatch order MUST stay: libc stpcpy -> SIMD -> scalar tail.
	 * Never insert a plain byte-loop (musl-style) fallback here: on long
	 * strings it measures 10.5x slower than libc stpcpy and ~6x slower
	 * than the SIMD path below (BENCHMARKS.md section 1b). */
#	if JSTR_HAVE_STPCPY && !JSTR_TEST
	return stpcpy(dst, src);
#	elif JSTR_HAVE_SIMD
	return jstr_internal_simd_stpcpy(dst, src);
#	else
	return jstr_stpcpy_len(dst, src, strlen(src));
#	endif
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_stpcpy. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_stpcat` (line 208)

- Kind: function

- Definition:
```c
/* Return value:
 * ptr to '\0' in DST. */
JSTR_FUNC_RET_NONNULL
char *
jstr_stpcat(char *R dst, const char *R src) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	dst += strlen(dst);
	return jstr_stpcpy(dst, src);
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_stpcat. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_strnchr` (line 222)

- Kind: function

- Definition:
```c
/** strchr before s + N. */
JSTR_FUNC_PURE
char *
jstr_strnchr(const char *s, int c, size_t n) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	/* Never route to the vendored musl byte loop: glibc strchr + a bounds
	 * check is faster at every size (BENCHMARKS.md section 8). Semantics
	 * preserved: strchr stops at NUL exactly like the musl version, and
	 * the offset check enforces the n limit (also covers n == 0). */
#	if JSTR_HAVE_SIMD && !JSTR_HAVENT_STRNCHR_SIMD
	return jstr_internal_simd_strnchr(s, c, n);
#	else
	const char *p = strchr(s, c);
	return p != NULL && (size_t)JSTR_DIFF(p, s) < n ? (char *)p : NULL;
#	endif
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_strnchr. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_strncasechr` (line 243)

- Kind: function

- Definition:
```c
/** strcasechr before s + N. */
JSTR_FUNC_PURE
char *
jstr_strncasechr(const char *s, int c, size_t n) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	if (!jstr_isalpha(c))
		return jstr_strnchr(s, c, n);
#	if JSTR_HAVE_SIMD && !JSTR_HAVENT_STRNCASECHR_SIMD
	return jstr_internal_simd_strncasechr(s, c, n);
#	else
	return jstr_internal_strncasechr_musl(s, c, n);
#	endif
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_strncasechr. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_basename_len` (line 261)

- Kind: function

- Definition:
```c
/** basename for non nul-terminated strings. */
JSTR_ATTR_ACCESS((__read_only__, 1, 2))
JSTR_FUNC_PURE
char *
jstr_basename_len(const char *fname, size_t sz) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	char *p = (char *)jstr_memrchr(fname, '/', sz);
	return p ? p + 1 : (char *)fname;
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_basename_len. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_basename` (line 275)

- Kind: function

- Definition:
```c
/* \brief jstr_basename. */
JSTR_FUNC_PURE
char *
jstr_basename(const char *fname) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	char *p = (char *)strrchr(fname, '/');
	return p ? p + 1 : (char *)fname;
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_basename. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_strstrnul` (line 288)

- Kind: function

- Definition:
```c
/* \brief jstr_strstrnul. */
JSTR_FUNC_PURE
char *
jstr_strstrnul(const char *hs, const char *ne) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	if (*ne && ne[1]) {
		const char *p = strstr(hs, ne);
		return (char *)(p ? p : hs + strlen(hs));
	} else {
		return jstr_strchrnul(hs, *ne);
	}
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_strstrnul. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_cmpeq` (line 305)

- Kind: function

- Definition:
```c
/* \brief jstr_cmpeq. */
JSTR_FUNC_PURE
static JSTR_ATTR_INLINE
int
jstr_cmpeq(const void *s1, size_t s1_len, const void *s2, size_t s2_len) JSTR_NOEXCEPT
{
	return (s1_len == s2_len) ? memcmp(s1, s2, s1_len) : 1;
}
```

- Planned Doxygen:
```c
/** \brief jstr_cmpeq. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_cmpcaseeq` (line 314)

- Kind: function

- Definition:
```c
/* \brief jstr_cmpcaseeq. */
JSTR_FUNC_PURE
int
jstr_cmpcaseeq(const char *s1, size_t s1_len, const char *s2, size_t s2_len) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	return (s1_len == s2_len) ? jstr_strcasecmpeq(s1, s2) : 1;
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_cmpcaseeq. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_endscase_len` (line 326)

- Kind: function

- Definition:
```c
/** Check if S2 is in end of S1.
 * Return value:
 * 1 if true.
 * 0 if false. */
JSTR_ATTR_ACCESS((__read_only__, 1, 2))
JSTR_ATTR_ACCESS((__read_only__, 3, 4))
JSTR_FUNC_PURE
int
jstr_endscase_len(const char *hs, size_t hs_len, const char *ne, size_t ne_len) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	return jstr_likely(hs_len >= ne_len) ? !jstr_strcasecmpeq_len(hs + hs_len - ne_len, ne, ne_len) : 0;
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_endscase_len. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_endscase` (line 343)

- Kind: function

- Definition:
```c
/** Check if S2 is in end of S1.
 * Return value:
 * 1 if true.
 * 0 if false. */
JSTR_FUNC_PURE
int
jstr_endscase(const char *hs, const char *ne) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	return jstr_endscase_len(hs, strlen(hs), ne, strlen(ne));
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_endscase. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_ends_len` (line 358)

- Kind: function

- Definition:
```c
/** Check if S2 is in end of S1.
 * Return value:
 * 1 if true.
 * 0 if false. */
JSTR_ATTR_ACCESS((__read_only__, 1, 2))
JSTR_ATTR_ACCESS((__read_only__, 3, 4))
JSTR_FUNC_PURE
static JSTR_ATTR_INLINE
int
jstr_ends_len(const char *hs, size_t hs_len, const char *ne, size_t ne_len) JSTR_NOEXCEPT
{
	return jstr_likely(hs_len >= ne_len) ? !memcmp(hs + hs_len - ne_len, ne, ne_len) : 0;
}
```

- Planned Doxygen:
```c
/** \brief jstr_ends_len. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_ends` (line 372)

- Kind: function

- Definition:
```c
/** Check if S2 is in end of S1.
 * Return value:
 * 1 if true.
 * 0 if false. */
JSTR_FUNC_PURE
static JSTR_ATTR_INLINE
int
jstr_ends(const char *hs, const char *ne) JSTR_NOEXCEPT
{
	return jstr_ends_len(hs, strlen(hs), ne, strlen(ne));
}
```

- Planned Doxygen:
```c
/** \brief jstr_ends. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_startscase_len` (line 384)

- Kind: function

- Definition:
```c
/** Check if S1 starts with S2 case-insensitively.
 * Return value:
 * 1 if true.
 * 0 if false. */
JSTR_ATTR_ACCESS((__read_only__, 1, 2))
JSTR_ATTR_ACCESS((__read_only__, 3, 4))
JSTR_FUNC_PURE
int
jstr_startscase_len(const char *hs, size_t hs_len, const char *ne, size_t ne_len) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	return jstr_likely(hs_len >= ne_len) ? !jstr_strcasecmpeq_len(hs, ne, ne_len) : 0;
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_startscase_len. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_startscase` (line 401)

- Kind: function

- Definition:
```c
/** Check if S1 starts with S2 case-insensitively.
 * Return value:
 * 1 if true.
 * 0 if false. */
JSTR_FUNC_PURE
int
jstr_startscase(const char *hs, const char *ne) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	return (jstr_tolower(*hs) == jstr_tolower(*ne)) ? !jstr_strcasecmpeq_len(hs, ne, strlen(ne)) : (*ne == '\0');
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_startscase. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_startscasenul` (line 416)

- Kind: function

- Definition:
```c
/** Check if S1 starts with S2 case-insensitively.
 * Return value:
 * NELEN if true.
 * 0 if false. */
JSTR_FUNC_PURE
size_t
jstr_startscasenul(const char *hs, const char *ne) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	if (jstr_tolower(*hs) == jstr_tolower(*ne)) {
		const size_t ne_len = strlen(ne);
		if (!jstr_strncasecmp(hs, ne, ne_len))
			return ne_len;
	}
	return 0;
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_startscasenul. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_starts_len` (line 436)

- Kind: function

- Definition:
```c
/** Check if S1 starts with S2.
 * Return value:
 * 1 if true.
 * 0 if false. */
JSTR_ATTR_ACCESS((__read_only__, 1, 2))
JSTR_ATTR_ACCESS((__read_only__, 3, 4))
JSTR_FUNC_PURE
static JSTR_ATTR_INLINE
int
jstr_starts_len(const char *hs, size_t hs_len, const char *ne, size_t ne_len) JSTR_NOEXCEPT
{
	return jstr_likely(hs_len >= ne_len) ? !memcmp(hs, ne, ne_len) : 0;
}
```

- Planned Doxygen:
```c
/** \brief jstr_starts_len. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_starts` (line 450)

- Kind: function

- Definition:
```c
/** Check if S1 starts with S2.
 * Return value:
 * 1 if true.
 * 0 if false. */
JSTR_FUNC_PURE
static JSTR_ATTR_INLINE
int
jstr_starts(const char *hs, const char *ne) JSTR_NOEXCEPT
{
	return (*hs == *ne) ? !strncmp(hs, ne, strlen(ne)) : (*ne == '\0');
}
```

- Planned Doxygen:
```c
/** \brief jstr_starts. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_memmem` (line 494)

- Kind: function

- Definition:
```c
/* \brief jstr_memmem. */
JSTR_ATTR_ACCESS((__read_only__, 1, 2))
JSTR_ATTR_ACCESS((__read_only__, 3, 4))
JSTR_FUNC_PURE
void *
jstr_memmem(const void *hs, size_t hs_len, const void *ne, size_t ne_len) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
#	if JSTR_USE_MEMMEM_LIBC
	return memmem(hs, hs_len, ne, ne_len);
#	elif JSTR_HAVE_SIMD && !JSTR_HAVENT_MEMMEM_SIMD
	if (jstr_likely(ne_len <= sizeof(jstr_vvec_ty)))
		return jstr_internal_simd_memmem(hs, hs_len, ne, ne_len);
	return (hs_len >= ne_len) ? jstr_internal_memmem_musl((const unsigned char *)hs, hs_len, (const unsigned char *)ne, ne_len) : NULL;
#	else
	if (jstr_unlikely(hs_len < ne_len))
		return NULL;
	if (ne_len <= 4) {
		if (jstr_unlikely(ne_len == 0))
			return (char *)hs;
		const void *start = hs;
		hs = memchr((const unsigned char *)hs, *(char *)ne, hs_len - ne_len + 1);
		if (jstr_unlikely(hs == NULL) || ne_len == 1)
			return (void *)hs;
		hs_len -= JSTR_DIFF(hs, start);
		return jstr_internal_memmem_lt8((const unsigned char *)hs, hs_len, (const unsigned char *)ne, ne_len);
	}
	return jstr_internal_memmem_musl((const unsigned char *)hs, hs_len, (const unsigned char *)ne, ne_len);
#	endif
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_memmem. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_memmem_comp` (line 541)

- Kind: function

- Definition:
```c
/* \brief jstr_memmem_comp. */
JSTR_FUNC_VOID
void
jstr_memmem_comp(jstr_twoway_ty *t, const void *ne, size_t ne_len) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	if (ne_len > JSTR_TWOWAY_MEMMEM_THRES)
/* \brief jstr_internal_memmem_musl_comp. */
		jstr_internal_memmem_musl_comp((jstr_internal_twoway_ty *)t, (const unsigned char *)ne, ne_len);
	else
/* \brief jstr_twoway_set_len. */
		jstr_twoway_set_len(t, ne_len);
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_memmem_comp. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_memmem_exec` (line 558)

- Kind: function

- Definition:
```c
/* \brief jstr_memmem_exec. */
JSTR_ATTR_ACCESS((__read_only__, 2, 3))
JSTR_FUNC_PURE
void *
jstr_memmem_exec(const jstr_twoway_ty *t, const void *hs, size_t hs_len, const void *ne, size_t ne_len) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	if (ne_len > JSTR_TWOWAY_MEMMEM_THRES)
		return jstr_internal_memmem_musl_exec((const jstr_internal_twoway_ty *)t, (const unsigned char *)hs, hs_len, (const unsigned char *)ne, ne_len);
#	if JSTR_HAVE_SIMD && !JSTR_HAVENT_MEMMEM_SIMD
	return jstr_internal_simd_memmem(hs, hs_len, ne, ne_len);
#	else
	if (ne_len == 2) {
		if (jstr_unlikely(hs_len < 2))
			return NULL;
		return jstr_internal_memmem2((const unsigned char *)hs, hs_len, (const unsigned char *)ne);
	}
	if (ne_len == 1)
		return (void *)memchr(hs, *(const unsigned char *)ne, hs_len);
	/* if (ne_len == 0) */
	return (char *)hs;
#	endif
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_memmem_exec. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_strstr_len` (line 585)

- Kind: function

- Definition:
```c
/* \brief jstr_strstr_len. */
JSTR_ATTR_ACCESS((__read_only__, 1, 2))
JSTR_ATTR_ACCESS((__read_only__, 3, 4))
JSTR_FUNC_PURE
char *
jstr_strstr_len(const char *hs, size_t hs_len, const char *ne, size_t ne_len) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	return (char *)jstr_memmem(hs, hs_len, ne, ne_len);
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_strstr_len. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_strnstr_len` (line 599)

- Kind: function

- Definition:
```c
/* \brief jstr_strnstr_len. */
JSTR_ATTR_ACCESS((__read_only__, 1, 2))
JSTR_ATTR_ACCESS((__read_only__, 3, 4))
JSTR_FUNC_PURE
char *
jstr_strnstr_len(const char *hs, size_t hs_len, const char *ne, size_t ne_len, size_t n) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	return (char *)jstr_memmem(hs, JSTR_MIN(hs_len, n), ne, ne_len);
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_strnstr_len. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_memnmem` (line 613)

- Kind: function

- Definition:
```c
/* \brief jstr_memnmem. */
JSTR_ATTR_ACCESS((__read_only__, 1, 2))
JSTR_ATTR_ACCESS((__read_only__, 3, 4))
JSTR_FUNC_PURE
void *
jstr_memnmem(const void *hs, size_t hs_len, const void *ne, size_t ne_len, size_t n) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	return jstr_memmem(hs, JSTR_MIN(hs_len, n), ne, ne_len);
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_memnmem. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_memmemnul` (line 627)

- Kind: function

- Definition:
```c
/* \brief jstr_memmemnul. */
JSTR_ATTR_ACCESS((__read_only__, 1, 2))
JSTR_ATTR_ACCESS((__read_only__, 3, 4))
JSTR_FUNC_PURE
void *
	jstr_memmemnul(const void *hs, size_t hs_len, const void *ne, size_t ne_len) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	const void *r = jstr_memmem(hs, hs_len, ne, ne_len);
	return (void *)(r ? r : (const char *)hs + hs_len);
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_memmemnul. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_strstrnul_len` (line 642)

- Kind: function

- Definition:
```c
/* \brief jstr_strstrnul_len. */
JSTR_FUNC_PURE
char *
jstr_strstrnul_len(const char *hs, size_t hs_len, const char *ne, size_t ne_len) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	return (char *)jstr_memmemnul(hs, hs_len, ne, ne_len);
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_strstrnul_len. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_memrmem` (line 660)

- Kind: function

- Definition:
```c
/** Find last NE in HS.
 * Return value:
 * ptr to NE.
 * NULL if not found.
 * The current implementation is O(m * n). */
JSTR_ATTR_ACCESS((__read_only__, 1, 2))
JSTR_ATTR_ACCESS((__read_only__, 3, 4))
JSTR_FUNC_PURE
void *
jstr_memrmem(const void *hs, size_t hs_len, const void *ne, size_t ne_len) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	if (jstr_unlikely(ne_len == 0))
		return (char *)hs + hs_len;
	if (jstr_unlikely(hs_len < ne_len))
		return NULL;
	const unsigned char *p = (const unsigned char *)
/* \brief jstr_memrchr. */
	jstr_memrchr((const unsigned char *)hs, *(const unsigned char *)ne, hs_len - ne_len + 1);
	if (p == NULL || ne_len == 1)
		return (void *)p;
	hs_len = JSTR_DIFF((char *)p + ne_len, hs);
	/* Use 8more for ne_len == 8 because it's faster (avoids masking). */
	if (ne_len < 8)
		return jstr_internal_memrmem_lt8((const unsigned char *)hs, hs_len, (const unsigned char *)ne, ne_len);
	return jstr_internal_memrmem_8more((const unsigned char *)hs, hs_len, (const unsigned char *)ne, ne_len);
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_memrmem. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_strrstr_len` (line 691)

- Kind: function

- Definition:
```c
/** Find last NE in HS.
 * Return value:
 * ptr to NE.
 * NULL if not found.
 * The current implementation is O(m * n). */
JSTR_ATTR_ACCESS((__read_only__, 1, 2))
JSTR_ATTR_ACCESS((__read_only__, 3, 4))
JSTR_FUNC_PURE
char *
jstr_strrstr_len(const char *hs, size_t hs_len, const char *ne, size_t ne_len) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	return (char *)jstr_memrmem(hs, hs_len, ne, ne_len);
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_strrstr_len. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_strcasestr_len` (line 719)

- Kind: function

- Definition:
```c
/** Find NE in HS case-insensitively (ASCII).
 * Return value:
 * ptr to NE.
 * NULL if not found. */
JSTR_ATTR_ACCESS((__read_only__, 1, 2))
JSTR_ATTR_ACCESS((__read_only__, 3, 4))
JSTR_FUNC_PURE
char *
jstr_strcasestr_len(const char *hs, size_t hs_len, const char *ne, size_t ne_len) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
#	if !JSTR_TEST
	for (size_t i = 0;; ++i) {
		if (i == ne_len)
			return (char *)jstr_memmem(hs, hs_len, ne, ne_len);
		if (jstr_isalpha(ne[i]))
			break;
	}
#	endif
	if (jstr_unlikely(hs_len < ne_len))
		return NULL;
	if (ne_len <= 8) {
		if (jstr_unlikely(ne_len == 0))
			return (char *)hs;
		const char *start = hs;
		hs = (const char *)jstr_memcasechr(hs, *ne, hs_len - ne_len + 1);
		if (jstr_unlikely(hs == NULL) || ne_len == 1)
			return (char *)hs;
		hs_len -= JSTR_DIFF(hs, start);
		return jstr_internal_memcasemem_lt8((const unsigned char *)hs, hs_len, (const unsigned char *)ne, ne_len);
	}
	return jstr_internal_strcasestr_len_musl((const unsigned char *)hs, hs_len, (const unsigned char *)ne, ne_len);
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_strcasestr_len. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_strcasestr_len_comp` (line 756)

- Kind: function

- Definition:
```c
/* \brief jstr_strcasestr_len_comp. */
JSTR_FUNC_VOID
void
jstr_strcasestr_len_comp(jstr_twoway_ty *t, const char *ne, size_t ne_len) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	if (ne_len > JSTR_TWOWAY_STRCASESTR_LEN_THRES)
/* \brief jstr_internal_strcasestr_len_musl_comp. */
		jstr_internal_strcasestr_len_musl_comp((jstr_internal_twoway_ty *)t, (const unsigned char *)ne, ne_len);
	else
/* \brief jstr_twoway_set_len. */
		jstr_twoway_set_len(t, ne_len);
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_strcasestr_len_comp. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_strcasestr_len_exec` (line 773)

- Kind: function

- Definition:
```c
/* \brief jstr_strcasestr_len_exec. */
JSTR_ATTR_ACCESS((__read_only__, 2, 3))
JSTR_FUNC_PURE
char *
jstr_strcasestr_len_exec(const jstr_twoway_ty *t, const char *hs, size_t hs_len, const char *ne, size_t ne_len) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	if (ne_len > JSTR_TWOWAY_STRCASESTR_LEN_THRES)
		return jstr_internal_strcasestr_len_musl_exec((const jstr_internal_twoway_ty *)t, (const unsigned char *)hs, hs_len, (const unsigned char *)ne, ne_len);
	if (ne_len == 2) {
		if (jstr_unlikely(hs_len < 2))
			return NULL;
		return jstr_internal_memcasemem2((const unsigned char *)hs, hs_len, (const unsigned char *)ne);
	}
	if (ne_len == 1)
		return (char *)jstr_memcasechr(hs, *(const unsigned char *)ne, hs_len);
	/* if (ne_len == 0) */
	return (char *)hs;
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_strcasestr_len_exec. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_strncasestr_len` (line 796)

- Kind: function

- Definition:
```c
/* \brief jstr_strncasestr_len. */
JSTR_ATTR_ACCESS((__read_only__, 1, 2))
JSTR_ATTR_ACCESS((__read_only__, 3, 4))
JSTR_FUNC_PURE
char *
jstr_strncasestr_len(const char *hs, size_t hs_len, const char *ne, size_t ne_len, size_t n) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	return jstr_strcasestr_len(hs, JSTR_MIN(hs_len, n), ne, ne_len);
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_strncasestr_len. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_strcasestr` (line 822)

- Kind: function

- Definition:
```c
/** Find NE in HS case-insensitively.
 * Return value:
 * ptr to NE.
 * NULL if not found. */
JSTR_FUNC_PURE
char *
jstr_strcasestr(const char *hs, const char *ne) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	const unsigned char *np;
#	if !JSTR_TEST
	for (np = (const unsigned char *)ne;; ++np) {
		if (*np == '\0')
			return (char *)strstr(hs, ne);
		if (jstr_isalpha(*np))
			break;
	}
#	else
	if (jstr_unlikely(*ne == '\0'))
		return (char *)hs;
#	endif
#	if JSTR_HAVE_STRCASESTR_OPTIMIZED
	return (char *)strcasestr(hs, ne);
#	else
	hs = jstr_strcasechr(hs, *ne);
	if (jstr_unlikely(hs == NULL) || ne[1] == '\0')
		return (char *)hs;
	unsigned int ne_len;
	for (ne_len = 2; ne_len < 8 + 1 && ne[ne_len]; ne_len++) {}
	if (ne_len <= 8)
		return jstr_internal_strcasestr_lt8((const unsigned char *)hs, (const unsigned char *)ne, ne_len);
	if (jstr_tolower(hs[1]) == jstr_tolower(ne[1])) {
		np = (const unsigned char *)ne + 2;
		const unsigned char *hp = (const unsigned char *)hs + 2;
		for (;;) {
			if (*np == '\0')
				return (char *)hs;
			if (jstr_unlikely(*hp == '\0'))
				return NULL;
			if (jstr_tolower(*hp++) != jstr_tolower(*np++))
				break;
		}
	}
	return jstr_internal_strcasestr_musl((const unsigned char *)hs, (const unsigned char *)ne);
#	endif
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_strcasestr. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_strcasestr_comp` (line 876)

- Kind: function

- Definition:
```c
/* \brief jstr_strcasestr_comp. */
JSTR_FUNC_VOID
void
jstr_strcasestr_comp(jstr_twoway_ty *t, const char *ne) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	if (jstr_unlikely(*ne == '\0'))
/* \brief jstr_twoway_set_len. */
		jstr_twoway_set_len(t, 0);
	else if (*(ne + 1) == '\0')
/* \brief jstr_twoway_set_len. */
		jstr_twoway_set_len(t, 1);
	else if (*(ne + 2) == '\0')
/* \brief jstr_twoway_set_len. */
		jstr_twoway_set_len(t, 2);
	else
/* \brief jstr_internal_strcasestr_musl_comp. */
		jstr_internal_strcasestr_musl_comp((jstr_internal_twoway_ty *)t, (const unsigned char *)ne);
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_strcasestr_comp. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_strcasestr_exec` (line 899)

- Kind: function

- Definition:
```c
/* \brief jstr_strcasestr_exec. */
JSTR_FUNC_PURE
char *
jstr_strcasestr_exec(const jstr_twoway_ty *t, const char *hs, const char *ne) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	const size_t ne_len = jstr_twoway_get_len(t);
	if (ne_len > 2)
		return jstr_internal_strcasestr_musl_exec((const jstr_internal_twoway_ty *)t, (const unsigned char *)hs, (const unsigned char *)ne);
	if (ne_len == 1)
		return (char *)jstr_strcasechr(hs, *ne);
	if (ne_len == 2)
		return jstr_internal_strcasestr2((const unsigned char *)hs, (const unsigned char *)ne);
	/* if (ne_len == 0) */
	return (char *)hs;
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_strcasestr_exec. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_strstr_comp` (line 927)

- Kind: function

- Definition:
```c
/* \brief jstr_strstr_comp. */
JSTR_FUNC_VOID
void
jstr_strstr_comp(jstr_twoway_ty *t, const char *ne) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	if (jstr_unlikely(*ne == '\0'))
/* \brief jstr_twoway_set_len. */
		jstr_twoway_set_len(t, 0);
	else if (*(ne + 1) == '\0')
/* \brief jstr_twoway_set_len. */
		jstr_twoway_set_len(t, 1);
	else if (*(ne + 2) == '\0')
/* \brief jstr_twoway_set_len. */
		jstr_twoway_set_len(t, 2);
	else
/* \brief jstr_internal_strstr_musl_comp. */
		jstr_internal_strstr_musl_comp((jstr_internal_twoway_ty *)t, (const unsigned char *)ne);
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_strstr_comp. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_strstr_exec` (line 950)

- Kind: function

- Definition:
```c
/* \brief jstr_strstr_exec. */
JSTR_FUNC_PURE
char *
jstr_strstr_exec(const jstr_twoway_ty *t, const char *hs, const char *ne) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	if (jstr_twoway_get_len(t) <= JSTR_TWOWAY_STRSTR_THRES)
		return (char *)strstr(hs, ne);
	return jstr_internal_strstr_musl_exec((const jstr_internal_twoway_ty *)t, (const unsigned char *)hs, (const unsigned char *)ne);
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_strstr_exec. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_strrcspn_len` (line 964)

- Kind: function

- Definition:
```c
/** Reverse of STRCSPN.
 * Return the offset from S if found.
 * Otherwise, return S + SZ. */
JSTR_ATTR_ACCESS((__read_only__, 1, 3))
JSTR_FUNC_PURE
size_t
jstr_strrcspn_len(const char *s, const char *reject, size_t sz) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	return jstr_internal_memrcspn_musl(s, reject, sz);
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_strrcspn_len. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_strrcspn` (line 979)

- Kind: function

- Definition:
```c
/** Reverse of STRCSPN. */
JSTR_FUNC_PURE
size_t
jstr_strrcspn(const char *s, const char *reject) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	return jstr_strrcspn_len(s, reject, strlen(s));
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_strrcspn. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_strrspn_len` (line 991)

- Kind: function

- Definition:
```c
/** Reverse of STRSPN.
 * Return the offset from S if found.
 * Otherwise, return S + SZ. */
JSTR_ATTR_ACCESS((__read_only__, 1, 3))
JSTR_FUNC_PURE
size_t
jstr_strrspn_len(const char *s, const char *accept, size_t sz) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	return jstr_internal_memrspn_musl(s, accept, sz);
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_strrspn_len. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_strrspn` (line 1006)

- Kind: function

- Definition:
```c
/** Reverse of STRSPN.
 * Return the offset from S if found.
 * Otherwise, return S + SZ. */
JSTR_FUNC_PURE
size_t
jstr_strrspn(const char *s, const char *accept) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	return jstr_strrspn_len(s, accept, strlen(s));
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_strrspn. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_strrpbrk_len` (line 1020)

- Kind: function

- Definition:
```c
/** Reverse of STRPBRK. */
JSTR_ATTR_ACCESS((__read_only__, 1, 3))
JSTR_FUNC_PURE
char *
jstr_strrpbrk_len(const char *s, const char *accept, size_t sz) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	const size_t len = jstr_strrcspn_len(s, accept, sz);
	return (len != sz) ? (char *)(s + sz - len) : NULL;
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_strrpbrk_len. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_strrpbrk` (line 1034)

- Kind: function

- Definition:
```c
/** Reverse of STRPBRK. */
JSTR_FUNC_PURE
char *
jstr_strrpbrk(const char *s, const char *accept) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	return jstr_strrpbrk_len(s, accept, strlen(s));
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_strrpbrk. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_memspn` (line 1046)

- Kind: function

- Definition:
```c
/* \brief jstr_memspn. */
JSTR_ATTR_ACCESS((__read_only__, 1, 3))
JSTR_FUNC_PURE
size_t
jstr_memspn(const void *s, const char *accept, size_t sz) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	return jstr_internal_memspn_musl((const char *)s, accept, sz);
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_memspn. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_memcspn` (line 1059)

- Kind: function

- Definition:
```c
/* \brief jstr_memcspn. */
JSTR_ATTR_ACCESS((__read_only__, 1, 3))
JSTR_FUNC_PURE
size_t
jstr_memcspn(const void *s, const char *reject, size_t sz) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	return jstr_internal_memcspn_musl((const char *)s, reject, sz);
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_memcspn. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_mempbrk` (line 1072)

- Kind: function

- Definition:
```c
/* \brief jstr_mempbrk. */
JSTR_ATTR_ACCESS((__read_only__, 1, 3))
JSTR_FUNC_PURE
char *
jstr_mempbrk(const void *s, const char *accept, size_t sz) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	const unsigned char *p = (const unsigned char *)s;
	p += jstr_memcspn(p, accept, sz);
	return *p ? (char *)p : NULL;
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_mempbrk. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_strchrnulinv` (line 1087)

- Kind: function

- Definition:
```c
/* Return value:
 * ptr to first non-C in S,
 * ptr to '\0' if C is not found,
 * S if C is '\0'; */
JSTR_FUNC_PURE
char *
jstr_strchrnulinv(const char *s, int c) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	if (jstr_unlikely(c == '\0'))
		return (char *)s;
	while (*s++ == (char)c) {}
	return (char *)s - 1;
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_strchrnulinv. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_strchrinv` (line 1105)

- Kind: function

- Definition:
```c
/** Return value:
 * ptr to first non-C in S.
 * NULL if non-C is not found. */
JSTR_FUNC_PURE
char *
jstr_strchrinv(const char *s, int c) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	s = jstr_strchrnulinv(s, c);
	return *s != (char)c ? (char *)s : NULL;
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_strchrinv. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_memchrnulinv` (line 1120)

- Kind: function

- Definition:
```c
/** Return value:
 * ptr to first non-C in S.
 * S + N if C is not found. */
JSTR_ATTR_ACCESS((__read_only__, 1, 3))
JSTR_FUNC_PURE
void *
jstr_memchrnulinv(const void *s, int c, size_t n) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	const unsigned char *p = (const unsigned char *)s;
	for (; n-- && *p == (unsigned char)c; ++p) {}
	return (void *)p;
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_memchrnulinv. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_memchrinv` (line 1137)

- Kind: function

- Definition:
```c
/** Return value:
 * ptr to first non-C in S.
 * NULL if C is not found. */
JSTR_ATTR_ACCESS((__read_only__, 1, 3))
JSTR_FUNC_PURE
void *
jstr_memchrinv(const void *s, int c, size_t n) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	const void *end = (const unsigned char *)s + n;
	s = jstr_memchrnulinv(s, c, n);
	return (s != end) ? (void *)s : NULL;
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_memchrinv. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_memrchrinv` (line 1154)

- Kind: function

- Definition:
```c
/** Return value:
 * ptr to first non-C in S from S + N - 1
 * NULL if C is not found. */
JSTR_ATTR_ACCESS((__read_only__, 1, 3))
JSTR_FUNC_PURE
void *
jstr_memrchrinv(const void *s, int c, size_t n) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	const unsigned char *p = (const unsigned char *)s + n - 1;
	for (; n && *p != (unsigned char)c; --n, --p) {}
	return n ? (char *)p : NULL;
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_memrchrinv. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_strrchrinv` (line 1171)

- Kind: function

- Definition:
```c
/** Return value:
 * ptr to first non-C in S from S + strlen(S) - 1
 * NULL if C is not found. */
JSTR_FUNC_PURE
void *
jstr_strrchrinv(const char *s, int c) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	return jstr_memrchrinv(s, c, strlen(s));
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_strrchrinv. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_countchr` (line 1185)

- Kind: function

- Definition:
```c
/* Count occurences of C in S.
 * Return value:
 * Occurences of C in S. */
#	if JSTR_HAVE_SIMD && !JSTR_HAVENT_COUNTCHR_SIMD
JSTR_ATTR_NO_SANITIZE_ADDRESS
#	endif
/* \brief jstr_countchr. */
JSTR_FUNC_PURE
size_t
jstr_countchr(const char *s, int c) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	s = strchr(s, c);
	if (jstr_nullchk(s))
		return 0;
#	if JSTR_HAVE_SIMD && !JSTR_HAVENT_COUNTCHR_SIMD
	return jstr_internal_simd_countchr(s, c);
#	else
	size_t cnt = 0;
	if (jstr_likely(c != '\0'))
		for (; (s = strchr(s, c)); ++s, ++cnt) {}
	return cnt;
#	endif
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_countchr. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_countchr_len` (line 1222)

- Kind: function

- Definition:
```c
/* Count occurences of C in S.
 * Return value:
 * Occurences of C in S. */
#	if !JSTR_USE_COUNTCHR_LEN_C
JSTR_ATTR_NO_SANITIZE_ADDRESS
#	endif
/* \brief jstr_countchr_len. */
JSTR_ATTR_ACCESS((__read_only__, 1, 3))
JSTR_FUNC_PURE
size_t
jstr_countchr_len(const char *s, int c, size_t sz) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	const char *s_e = s + sz;
	s = (const char *)memchr(s, c, sz);
	if (jstr_nullchk(s))
		return 0;
	sz = JSTR_DIFF(s_e, s);
#	if JSTR_USE_COUNTCHR_LEN_C
	size_t cnt = 0;
	for (; sz--; cnt += *s++ == (char)c) {}
	return cnt;
#	else
	return jstr_internal_simd_countchr_len(s, c, sz);
#	endif
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_countchr_len. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_count_len_exec` (line 1252)

- Kind: function

- Definition:
```c
/** Count occurences of NE in HS.
 * Return value:
 * occurences of NE in HS.
 * T must be precompiled with jstr_memmem_exec. */
JSTR_FUNC_PURE
JSTR_ATTR_ACCESS((__read_only__, 2, 3))
JSTR_ATTR_ACCESS((__read_only__, 4, 5))
size_t
jstr_count_len_exec(const jstr_twoway_ty *t, const char *s, size_t sz, const char *find, size_t find_len) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	if (find_len == 1)
		return jstr_countchr_len(s, *find, sz);
	if (jstr_unlikely(find_len == 0))
		return 0;
	size_t cnt = 0;
	for (const char *end = s + sz; (s = (const char *)jstr_memmem_exec(t, s, JSTR_DIFF(end, s), find, find_len)); ++cnt, s += find_len) {}
	return cnt;
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_count_len_exec. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_count_len` (line 1275)

- Kind: function

- Definition:
```c
/** Count occurences of NE in HS.
 * Return value:
 * occurences of NE in HS. */
JSTR_FUNC_PURE
JSTR_ATTR_ACCESS((__read_only__, 1, 2))
JSTR_ATTR_ACCESS((__read_only__, 3, 4))
size_t
jstr_count_len(const char *s, size_t sz, const char *find, size_t find_len) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
/* \brief jstr_twoway_ty. */
	jstr_twoway_ty t;
/* \brief jstr_memmem_comp. */
	jstr_memmem_comp(&t, find, find_len);
	return jstr_count_len_exec(&t, s, sz, find, find_len);
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_count_len. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_count` (line 1295)

- Kind: function

- Definition:
```c
/** Count occurences of NE in HS.
 * Return value:
 * occurences of NE in HS. */
JSTR_FUNC_PURE
size_t
jstr_count(const char *s, const char *find) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	if (jstr_unlikely(find[0] == '\0'))
		return 0;
	if (jstr_unlikely(find[1] == '\0'))
		return jstr_countchr(s, *find);
	if (jstr_unlikely(*s == '\0'))
		return 0;
/* \brief jstr_twoway_ty. */
	jstr_twoway_ty t;
/* \brief jstr_strstr_comp. */
	jstr_strstr_comp(&t, find);
	size_t cnt = 0;
	size_t find_len = jstr_twoway_get_len(&t);
	for (; (s = jstr_strstr_exec(&t, s, find)); ++cnt, s += find_len) {}
	return cnt;
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_count. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_linestart` (line 1322)

- Kind: function

- Definition:
```c
/** Return value:
 * ptr to start of line.
 * BEGIN if no newline was found. */
JSTR_FUNC_PURE
char *
jstr_linestart(const char *start, const char *end) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	end = (char *)jstr_memrchr(start, '\n', JSTR_DIFF(end, start));
	return (char *)(end ? end + 1 : start);
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_linestart. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_linenext_len` (line 1337)

- Kind: function

- Definition:
```c
/** Return value:
 * ptr to next start of line.
 * NULL if no newline was found. */
JSTR_FUNC_PURE
char *
jstr_linenext_len(const char *start, const char *end) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	start = (char *)memchr(start, '\n', JSTR_DIFF(end, start));
	return (start && *(start + 1)) ? (char *)start + 1 : NULL;
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_linenext_len. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_linenext` (line 1352)

- Kind: function

- Definition:
```c
/** Return value:
 * ptr to next start of line.
 * NULL if no newline was found. */
JSTR_FUNC_PURE
char *
jstr_linenext(const char *s) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	s = strchr(s, '\n');
	return (s && *(s + 1)) ? (char *)s + 1 : NULL;
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_linenext. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_linenextnul_len` (line 1367)

- Kind: function

- Definition:
```c
/* Return value:
 * ptr to next line or '\0'. */
JSTR_FUNC_PURE
char *
jstr_linenextnul_len(const char *start, const char *end) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	start = jstr_linenext_len(start, end);
	return (char *)(start ? start : end);
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_linenextnul_len. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_linenextnul` (line 1381)

- Kind: function

- Definition:
```c
/* Return value:
 * ptr to next line or '\0'. */
JSTR_FUNC_PURE
char *
jstr_linenextnul(const char *s) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	s = jstr_strchrnul(s, '\n');
	return (char *)((*s && *(s + 1)) ? s + 1 : s);
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_linenextnul. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_linenumber` (line 1395)

- Kind: function

- Definition:
```c
/** Return the number of newlines + 1. */
JSTR_FUNC_PURE
size_t
jstr_linenumber(const char *start, const char *end) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	return jstr_countchr_len(start, '\n', JSTR_DIFF(end, start)) + 1;
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_linenumber. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_revcpy_len` (line 1407)

- Kind: function

- Definition:
```c
/* \brief jstr_revcpy_len. */
JSTR_FUNC_VOID
void
jstr_revcpy_len(char *R dst, const char *R src, size_t src_len) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	src += src_len - 1;
	for (; src_len--; *dst++ = *src--) {}
	*dst = '\0';
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_revcpy_len. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_revcpy_p` (line 1421)

- Kind: function

- Definition:
```c
/** DST must not overlap with SRC. */
JSTR_FUNC
char *
jstr_revcpy_p(char *R dst, const char *R src) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	const size_t len = strlen(src);
/* \brief jstr_revcpy_len. */
	jstr_revcpy_len(dst, src, len);
	return dst + len;
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_revcpy_p. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_rev_len` (line 1436)

- Kind: function

- Definition:
```c
/** Reverse S. */
JSTR_FUNC_VOID
void
jstr_rev_len(char *s, size_t sz) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	char *e = s + sz - 1;
	int c;
	for (; s < e;) {
		c = *s;
		*s++ = *e;
		*e-- = c;
	}
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_rev_len. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_rev_p` (line 1454)

- Kind: function

- Definition:
```c
/* Reverse S.
 * Return value:
 * ptr to '\0' in S. */
JSTR_FUNC_RET_NONNULL
char *
jstr_rev_p(char *s) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	const size_t len = strlen(s);
/* \brief jstr_rev_len. */
	jstr_rev_len(s, len);
	return s + len;
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_rev_p. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_trimend_len_p` (line 1471)

- Kind: function

- Definition:
```c
/* Trim leading and trailing jstr_isspace chars in S.
 * Return value:
 * ptr to '\0' in S; */
JSTR_FUNC_RET_NONNULL
char *
jstr_trimend_len_p(char *s, size_t sz) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	if (jstr_unlikely(sz == 0))
		return s;
	unsigned char *p = (unsigned char *)s + sz;
	for (; sz-- && jstr_isspace(*(p - 1)); --p) {}
	*p = '\0';
	return (char *)p;
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_trimend_len_p. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_trimend_p` (line 1490)

- Kind: function

- Definition:
```c
/* Trim leading and trailing jstr_isspace chars in S.
 * Return value:
 * ptr to '\0' in S; */
JSTR_FUNC_RET_NONNULL
char *
jstr_trimend_p(char *s) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	return jstr_trimend_len_p(s, strlen(s));
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_trimend_p. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_trimstart_len_p` (line 1504)

- Kind: function

- Definition:
```c
/* Trim leading and trailing jstr_isspace chars in S.
 * Return value:
 * ptr to '\0' in S; */
JSTR_FUNC_RET_NONNULL
char *
jstr_trimstart_len_p(char *s, size_t sz) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	if (jstr_unlikely(sz == 0))
		return s;
	const unsigned char *p = (const unsigned char *)s;
	for (; sz && jstr_isspace(*p); ++p, --sz) {}
	if (p != (unsigned char *)s)
		return jstr_stpmove_len(s, (const char *)p, sz);
	return (char *)p + sz;
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_trimstart_len_p. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_trimstart_p` (line 1524)

- Kind: function

- Definition:
```c
/* Trim leading jstr_isspace chars in S.
 * Return value:
 * ptr to '\0' in S; */
JSTR_FUNC_RET_NONNULL
char *
jstr_trimstart_p(char *s) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	if (jstr_unlikely(*s == '\0'))
		return s;
	const unsigned char *p = (const unsigned char *)s;
	for (; jstr_isspace(*p); ++p) {}
	const size_t p_len = strlen((char *)p);
	if (p != (unsigned char *)s)
		return jstr_stpmove_len(s, (const char *)p, p_len);
	return (char *)p + p_len;
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_trimstart_p. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_trimstart` (line 1545)

- Kind: function

- Definition:
```c
/** Trim leading jstr_isspace chars in S. */
JSTR_FUNC_VOID
void
jstr_trimstart(char *s) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	if (jstr_unlikely(*s == '\0'))
		return;
	const size_t k = strspn(s, " \t\n\v\f\r");
	if (k != 0)
/* \brief jstr_strmove_len. */
		jstr_strmove_len(s, s + k, strlen(s + k));
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_trimstart. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_trim_len_p` (line 1562)

- Kind: function

- Definition:
```c
/* Trim leading and trailing jstr_isspace chars in S.
 * Return value:
 * ptr to '\0' in S; */
JSTR_FUNC_RET_NONNULL
char *
jstr_trim_len_p(char *s, size_t sz) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	const char *end = jstr_trimend_len_p(s, sz);
	return jstr_trimstart_len_p(s, JSTR_DIFF(end, s));
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_trim_len_p. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_trim_p` (line 1577)

- Kind: function

- Definition:
```c
/* Trim leading and trailing jstr_isspace chars in S.
 * Return value:
 * ptr to '\0' in S; */
JSTR_FUNC_RET_NONNULL
char *
jstr_trim_p(char *s) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	return jstr_trim_len_p(s, strlen(s));
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_trim_p. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_strtok_ne_len` (line 1591)

- Kind: function

- Definition:
```c
/** Non-destructive strtok.
 * END must be NUL terminated.
 * Instead of nul-termination, use the save_ptr to know the length of the
 * string. */
JSTR_FUNC
char *
jstr_strtok_ne_len(const char **R const save_ptr, const char *R const end, const char *R ne, size_t ne_len) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	const char *s = *save_ptr;
	if (jstr_unlikely(*s == '\0'))
		return NULL;
	*save_ptr = jstr_strstrnul_len(s, JSTR_DIFF(end, s), ne, ne_len);
	if (jstr_likely(**save_ptr != '\0'))
		*save_ptr += ne_len;
	return (char *)s;
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_strtok_ne_len. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_strtok_ne` (line 1612)

- Kind: function

- Definition:
```c
/** Non-destructive strtok.
 * Instead of nul-termination, use the save_ptr to know the length of the
 * string. */
JSTR_FUNC
char *
jstr_strtok_ne(const char **R const save_ptr, const char *R ne) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	const char *s = *save_ptr;
	if (jstr_unlikely(*s == '\0'))
		return NULL;
	*save_ptr = jstr_strstrnul(s, ne);
	if (jstr_likely(**save_ptr != '\0'))
		*save_ptr += strlen(ne);
	return (char *)s;
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_strtok_ne. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_strtok` (line 1632)

- Kind: function

- Definition:
```c
/** Non-destructive strtok.
 * Instead of nul-termination, use the save_ptr to know the length of the
 * string. */
JSTR_FUNC
char *
jstr_strtok(const char **R save_ptr, const char *R delim) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	const char *s = *save_ptr;
	if (jstr_unlikely(*s == '\0'))
		return NULL;
	s += strspn(s, delim);
	if (jstr_unlikely(*s == '\0')) {
		*save_ptr = s;
		return NULL;
	}
	*save_ptr = s + strcspn(s, delim);
	return (char *)s;
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_strtok. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_repeat_len_unsafe_p` (line 1655)

- Kind: function

- Definition:
```c
/* Return ptr to '\0' in DST. */
JSTR_FUNC
char *
jstr_repeat_len_unsafe_p(char *s, size_t sz, size_t n) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	if (jstr_unlikely(n < 2))
		return s + sz;
	size_t total = sz * n;
	char *R start = s;
	s += sz;
	if (jstr_likely(sz > 1)) {
		while (s < start + total) {
			size_t rem = (size_t)(start + total - s);
			size_t to_copy = sz;
			if (to_copy > rem)
				to_copy = rem;
			memcpy(s, start, to_copy);
			s += to_copy;
		}
	} else {
		memset(s - sz, *start, n);
		s += total - sz;
	}
	*s = '\0';
	return s;
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_repeat_len_unsafe_p. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_repeatcpy_len_p` (line 1686)

- Kind: function

- Definition:
```c
/* Return ptr to '\0' in DST. */
JSTR_FUNC
char *
jstr_repeatcpy_len_p(char *R dst, const char *R src, size_t src_len, size_t n) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	if (jstr_likely(src_len > 1))
		while (n--)
			dst = (char *)jstr_mempcpy(dst, src, src_len);
	else if (src_len == 1)
		dst = (char *)memset(dst, *src, n) + n;
	*dst = '\0';
	return dst;
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_repeatcpy_len_p. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_thousep_len_p` (line 1704)

- Kind: function

- Definition:
```c
/* Add thousand separator to NPTR.
 * Return value:
 * ptr to '\0' in NPTR.
 * For example: 1234 becomes 1,234. */
JSTR_FUNC_RET_NONNULL
char *
jstr_thousep_len_p(char *nptr, size_t sz, char separator) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	char *end = nptr + sz;
	if (jstr_unlikely(sz == 0))
		return nptr;
	if (*nptr == '-') {
		++nptr;
		--sz;
	}
	if (sz < 4)
		return end;
	size_t dif = (sz - 1) / 3;
	end += dif;
	const char *start = nptr;
	nptr += (sz - 1);
	int n;
	for (n = 0; nptr >= start;) {
		*(nptr + dif) = *nptr;
		--nptr;
		if (++n == 3) {
			*(nptr + dif) = (char)separator;
			if (jstr_unlikely(--dif == 0))
				break;
			n = 0;
		}
	}
	*end = '\0';
	return (char *)end;
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_thousep_len_p. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_thousep_p` (line 1744)

- Kind: function

- Definition:
```c
/* Add thousand separator to NPTR.
 * Return value:
 * ptr to '\0' in NPTR.
 * For example: 1234 becomes 1,234. */
JSTR_FUNC_RET_NONNULL
char *
jstr_thousep_p(char *nptr, char separator) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	return jstr_thousep_len_p(nptr, strlen(nptr), separator);
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_thousep_p. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_thousepcpy_len_p` (line 1759)

- Kind: function

- Definition:
```c
/* Copy SRC to DST, adding thousand separator.
 * Return value:
 * ptr to '\0' in DST. */
JSTR_ATTR_ACCESS((__read_only__, 2, 3))
JSTR_FUNC_RET_NONNULL
char *
jstr_thousepcpy_len_p(char *R dst, const char *R src, size_t src_len, char separator) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	if (jstr_unlikely(src_len == 0)) {
		*dst = '\0';
		return dst;
	}
	if (*src == '-') {
		*dst++ = '-';
		++src;
		--src_len;
	}
	if (src_len < 4) {
		while (src_len--)
			*dst++ = *src++;
		*dst = '\0';
		return dst;
	}
	int i = src_len % 3;
	size_t src_left = src_len - (size_t)i;
	int j = i;
	for (; j--; *dst++ = *src++) {}
	if (i) {
		*dst++ = separator;
		i = 0;
	}
	for (; src_left--; ++i) {
		if (i == 3) {
			*dst = separator;
			*(dst + 1) = *src++;
			dst += 2;
			i = 0;
		} else {
			*dst++ = *src++;
		}
	}
	*dst = '\0';
	return dst;
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_thousepcpy_len_p. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_thousepcpy_p` (line 1808)

- Kind: function

- Definition:
```c
/* Copy SRC to DST, adding thousand separator.
 * Return value:
 * ptr to '\0' in DST. */
JSTR_FUNC_RET_NONNULL
char *
jstr_thousepcpy_p(char *R dst, const char *R src, char separator) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	return jstr_thousepcpy_len_p(dst, src, strlen(src), separator);
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_thousepcpy_p. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_unescapecpy_p` (line 1822)

- Kind: function

- Definition:
```c
/* Unescape \b, \f, \n, \r, \t, \v, \\, \", \ooo (octal).
 * Otherwise, remove unescaped backslashes.
 * For example: "\q\x" -> "qx".
 * Trailing backslashes are ignored.
 * Returns pointer to first NUL even escaped NUL. */
JSTR_FUNC
char *
jstr_unescapecpy_p(char *dst, const char *src) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
	unsigned char *d = (unsigned char *)dst;
	const unsigned char *s = (const unsigned char *)src;
	for (;; ++d) {
		if (jstr_likely(*s != '\\')) {
			if (jstr_unlikely(*s == '\0'))
				break;
			*d = *s++;
		} else {
			switch (s[1]) {
			case '\0':
				goto out;
				break;
				/* clang-format off */
			case '0': case '1': case '2': case '3': case '4': case '5': case '6': case '7':
				/* clang-format on */
				{
					*d = '\0';
					++s;
					for (int o = 3; o-- && *s <= '7' && *s >= '0'; ++s)
						*d = (*d << 3) + (*s - '0');
					/* escaped NUL */
					if (*d == '\0')
						goto out;
					goto CONT;
					break;
				}
			case 'b': *d = '\b'; break;
			case 'f': *d = '\f'; break;
			case 'n': *d = '\n'; break;
			case 'r': *d = '\r'; break;
			case 't': *d = '\t'; break;
			case 'v': *d = '\v'; break;
			default: *d = *(s + 1); break;
			}
			s += 2;
		}
CONT:;
	}
out:
	*d = '\0';
	return (char *)d;
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_unescapecpy_p. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_unescape_p` (line 1878)

- Kind: function

- Definition:
```c
/* Unescape \b, \f, \n, \r, \t, \v, \\, \", \ooo (octal).
 * Otherwise, remove unescaped backslashes.
 * For example: "\q\x" -> "qx".
 * Trailing backslashes are ignored.
 * Returns pointer to first NUL even escaped NUL. */
JSTR_FUNC
char *
jstr_unescape_p(char *s) JSTR_NOEXCEPT
#ifdef JSTR_IMPLEMENTATION
{
#	if JSTR_HAVE_STRCHRNUL
	s = strchrnul(s, '\\');
#	else
	for (; *s && *s != '\\'; ++s) {}
#	endif
	if (*s == '\0')
	    return s;
	return jstr_unescapecpy_p(s, s);
}
#else
;
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_unescape_p. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


## include/struct.h


### Macros


#### `JSTR_STRUCT_H` (line 6)

- Kind: macro

- Definition:
```c
#	define JSTR_STRUCT_H 1
```

- Existing comment:
```c
/* \brief Macro JSTR_STRUCT_H. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_STRUCT_H. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_IMPLEMENTATION` (line 17)

- Kind: macro

- Definition:
```c
#		define JSTR_IMPLEMENTATION 1
```

- Planned Doxygen:
```c
/** \brief JSTR_IMPLEMENTATION. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_struct` (line 23)

- Kind: macro

- Definition:
```c
#	define jstr_struct(j)  &(j)->data, &(j)->size, &(j)->capacity
```

- Existing comment:
```c
/* \brief Expose the (data, size, capacity) members of a jstr_ty. */
```

- Planned Doxygen:
```c
/** \brief Expose the (data, size, capacity) members of a jstr_ty. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_literal` (line 25)

- Kind: macro

- Definition:
```c
#	define jstr_literal(s) (s), (sizeof(s) - 1)
```

- Existing comment:
```c
/* \brief Build a (pointer, length) pair from a string literal at compile time. */
```

- Planned Doxygen:
```c
/** \brief Build a (pointer, length) pair from a string literal at compile time. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_literal_init` (line 27)

- Kind: macro

- Definition:
```c
#	define jstr_literal_init(s)    \
		{                       \
			jstr_literal(s) \
		}
```

- Existing comment:
```c
/* \brief Initializer for jstr_literal_ty from a string literal. */
```

- Planned Doxygen:
```c
/** \brief Initializer for jstr_literal_ty from a string literal. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


### Types


#### `data` (line 34)

- Kind: type

- Definition:
```c
typedef struct jstr_ty {
	char *data;
```

- Existing comment:
```c
/* \brief Core mutable string buffer (data, size, capacity). */
```

- Planned Doxygen:
```c
/** \brief Core mutable string buffer (data, size, capacity). */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `data` (line 41)

- Kind: type

- Definition:
```c
typedef struct jstr_literal_ty {
	const char *data;
```

- Existing comment:
```c
/* \brief Immutable (pointer, length) pair for a string literal. */
```

- Planned Doxygen:
```c
/** \brief Immutable (pointer, length) pair for a string literal. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `ptr` (line 47)

- Kind: type

- Definition:
```c
typedef struct jstr_cat_arg_ty {
	const char *ptr;
```

- Existing comment:
```c
/* \brief Argument descriptor for jstr_cat (ptr + size). */
```

- Planned Doxygen:
```c
/** \brief Argument descriptor for jstr_cat (ptr + size). */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `unknown` (line 53)

- Kind: type

- Definition:
```c
typedef struct jstr_twoway_ty {
	size_t _buf[4096 / sizeof(size_t)];
```

- Existing comment:
```c
/* \brief Opaque buffer for twoway substring search state. */
```

- Planned Doxygen:
```c
/** \brief Opaque buffer for twoway substring search state. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


### Functions


## include/internal/simd.h


### Macros


#### `JSTR_INTERNAL_SIMD_H` (line 5)

- Kind: macro

- Definition:
```c
#define JSTR_INTERNAL_SIMD_H
```

- Planned Doxygen:
```c
/** \brief JSTR_INTERNAL_SIMD_H. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `R` (line 14)

- Kind: macro

- Definition:
```c
#define R JSTR_RESTRICT
```

- Planned Doxygen:
```c
/** \brief R. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `LOAD` (line 25)

- Kind: macro

- Definition:
```c
#	define LOAD(x)           _mm512_load_si512(x)
```

- Planned Doxygen:
```c
/** \brief LOAD. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `LOADU` (line 26)

- Kind: macro

- Definition:
```c
#	define LOADU(x)          _mm512_loadu_si512(x)
```

- Planned Doxygen:
```c
/** \brief LOADU. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `STORE` (line 27)

- Kind: macro

- Definition:
```c
#	define STORE(dst, src)   _mm512_store_si512(dst, src)
```

- Planned Doxygen:
```c
/** \brief STORE. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `STOREU` (line 28)

- Kind: macro

- Definition:
```c
#	define STOREU(dst, src)  _mm512_storeu_si512(dst, src)
```

- Planned Doxygen:
```c
/** \brief STOREU. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `CMPEQ8_MASK` (line 29)

- Kind: macro

- Definition:
```c
#	define CMPEQ8_MASK(x, y) _mm512_cmpeq_epi8_mask(x, y) /* AVX512BW */
```

- Planned Doxygen:
```c
/** \brief CMPEQ8_MASK. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `SETZERO` (line 30)

- Kind: macro

- Definition:
```c
#	define SETZERO(x)        _mm512_setzero_si512(x)
```

- Existing comment:
```c
/* Select AVX512, AVX2, or SSE2. */

#if JSTR_ARCH_X86_64
#	include <x86intrin.h>
#endif
#ifdef __AVX512BW__
#	include <immintrin.h>
typedef __m512i jstr_vvec_ty;
typedef uint64_t jstr_vmask_ty;
#	define LOAD(x)           _mm512_load_si512(x)
#	define LOADU(x)          _mm512_loadu_si512(x)
#	define STORE(dst, src)   _mm512_store_si512(dst, src)
#	define STOREU(dst, src)  _mm512_storeu_si512(dst, src)
#	define CMPEQ8_MASK(x, y) _mm512_cmpeq_epi8_mask(x, y) /* AVX512BW */
```

- Planned Doxygen:
```c
/** Select AVX512, AVX2, or SSE2. */

#if JSTR_ARCH_X86_64
#	include <x86intrin.h>
#endif
#ifdef __AVX512BW__
#	include <immintrin.h>
typedef __m512i jstr_vvec_ty;
typedef uint64_t jstr_vmask_ty;
#	define LOAD(x)           _mm512_load_si512(x)
#	define LOADU(x)          _mm512_loadu_si512(x)
#	define STORE(dst, src)   _mm512_store_si512(dst, src)
#	define STOREU(dst, src)  _mm512_storeu_si512(dst, src)
#	define CMPEQ8_MASK(x, y) _mm512_cmpeq_epi8_mask(x, y) /* AVX512BW */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `SETONE8` (line 31)

- Kind: macro

- Definition:
```c
#	define SETONE8(x)        _mm512_set1_epi8(x)
```

- Planned Doxygen:
```c
/** \brief SETONE8. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `AND` (line 32)

- Kind: macro

- Definition:
```c
#	define AND(x, y)         _mm512_and_si512(x, y)
```

- Planned Doxygen:
```c
/** \brief AND. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `ADD8` (line 33)

- Kind: macro

- Definition:
```c
#	define ADD8(x, y)        _mm512_add_epi8(x, y) /* AVX512BW */
```

- Planned Doxygen:
```c
/** \brief ADD8. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `SUB8` (line 34)

- Kind: macro

- Definition:
```c
#	define SUB8(x, y)        _mm512_sub_epi8(x, y) /* AVX512BW */
```

- Existing comment:
```c
/* Select AVX512, AVX2, or SSE2. */

#if JSTR_ARCH_X86_64
#	include <x86intrin.h>
#endif
#ifdef __AVX512BW__
#	include <immintrin.h>
typedef __m512i jstr_vvec_ty;
typedef uint64_t jstr_vmask_ty;
#	define LOAD(x)           _mm512_load_si512(x)
#	define LOADU(x)          _mm512_loadu_si512(x)
#	define STORE(dst, src)   _mm512_store_si512(dst, src)
#	define STOREU(dst, src)  _mm512_storeu_si512(dst, src)
#	define CMPEQ8_MASK(x, y) _mm512_cmpeq_epi8_mask(x, y) /* AVX512BW */
#	define SETZERO(x)        _mm512_setzero_si512(x)
#	define SETONE8(x)        _mm512_set1_epi8(x)
#	define AND(x, y)         _mm512_and_si512(x, y)
#	define ADD8(x, y)        _mm512_add_epi8(x, y) /* AVX512BW */
```

- Planned Doxygen:
```c
/** Select AVX512, AVX2, or SSE2. */

#if JSTR_ARCH_X86_64
#	include <x86intrin.h>
#endif
#ifdef __AVX512BW__
#	include <immintrin.h>
typedef __m512i jstr_vvec_ty;
typedef uint64_t jstr_vmask_ty;
#	define LOAD(x)           _mm512_load_si512(x)
#	define LOADU(x)          _mm512_loadu_si512(x)
#	define STORE(dst, src)   _mm512_store_si512(dst, src)
#	define STOREU(dst, src)  _mm512_storeu_si512(dst, src)
#	define CMPEQ8_MASK(x, y) _mm512_cmpeq_epi8_mask(x, y) /* AVX512BW */
#	define SETZERO(x)        _mm512_setzero_si512(x)
#	define SETONE8(x)        _mm512_set1_epi8(x)
#	define AND(x, y)         _mm512_and_si512(x, y)
#	define ADD8(x, y)        _mm512_add_epi8(x, y) /* AVX512BW */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `BLSR` (line 36)

- Kind: macro

- Definition:
```c
#		define BLSR(x)  _blsr_u64(x)
```

- Planned Doxygen:
```c
/** \brief BLSR. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `TZCNT` (line 37)

- Kind: macro

- Definition:
```c
#		define TZCNT(x) _tzcnt_u64(x)
```

- Planned Doxygen:
```c
/** \brief TZCNT. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `LZCNT` (line 40)

- Kind: macro

- Definition:
```c
#		define LZCNT(x) _lzcnt_u64(x)
```

- Planned Doxygen:
```c
/** \brief LZCNT. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `POPCNT` (line 43)

- Kind: macro

- Definition:
```c
#		define POPCNT(x) _mm_popcnt_u64(x)
```

- Planned Doxygen:
```c
/** \brief POPCNT. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `LOAD` (line 49)

- Kind: macro

- Definition:
```c
#	define LOAD(x)           _mm256_load_si256(x)
```

- Planned Doxygen:
```c
/** \brief LOAD. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `LOADU` (line 50)

- Kind: macro

- Definition:
```c
#	define LOADU(x)          _mm256_loadu_si256(x)
```

- Planned Doxygen:
```c
/** \brief LOADU. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `STORE` (line 51)

- Kind: macro

- Definition:
```c
#	define STORE(dst, src)   _mm256_store_si256(dst, src)
```

- Planned Doxygen:
```c
/** \brief STORE. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `STOREU` (line 52)

- Kind: macro

- Definition:
```c
#	define STOREU(dst, src)  _mm256_storeu_si256(dst, src)
```

- Planned Doxygen:
```c
/** \brief STOREU. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `CMPEQ8_MASK` (line 53)

- Kind: macro

- Definition:
```c
#	define CMPEQ8_MASK(x, y) _mm256_movemask_epi8(_mm256_cmpeq_epi8(x, y))
```

- Planned Doxygen:
```c
/** \brief CMPEQ8_MASK. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `SETZERO` (line 54)

- Kind: macro

- Definition:
```c
#	define SETZERO(x)        _mm256_setzero_si256(x)
```

- Planned Doxygen:
```c
/** \brief SETZERO. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `SETONE8` (line 55)

- Kind: macro

- Definition:
```c
#	define SETONE8(x)        _mm256_set1_epi8(x)
```

- Planned Doxygen:
```c
/** \brief SETONE8. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `AND` (line 56)

- Kind: macro

- Definition:
```c
#	define AND(x, y)         _mm256_and_si256(x, y)
```

- Planned Doxygen:
```c
/** \brief AND. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `ADD8` (line 57)

- Kind: macro

- Definition:
```c
#	define ADD8(x, y)        _mm256_add_epi8(x, y)
```

- Planned Doxygen:
```c
/** \brief ADD8. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `SUB8` (line 58)

- Kind: macro

- Definition:
```c
#	define SUB8(x, y)        _mm256_sub_epi8(x, y)
```

- Planned Doxygen:
```c
/** \brief SUB8. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `CMPGT8` (line 59)

- Kind: macro

- Definition:
```c
#	define CMPGT8(x, y)      _mm256_cmpgt_epi8(x, y)
```

- Planned Doxygen:
```c
/** \brief CMPGT8. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `CMPLT8` (line 60)

- Kind: macro

- Definition:
```c
#	define CMPLT8(x, y)      CMPGT8(y, x)
```

- Planned Doxygen:
```c
/** \brief CMPLT8. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `BLSR` (line 62)

- Kind: macro

- Definition:
```c
#		define BLSR(x)  _blsr_u32(x)
```

- Planned Doxygen:
```c
/** \brief BLSR. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `TZCNT` (line 63)

- Kind: macro

- Definition:
```c
#		define TZCNT(x) _tzcnt_u32(x)
```

- Planned Doxygen:
```c
/** \brief TZCNT. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `LZCNT` (line 66)

- Kind: macro

- Definition:
```c
#		define LZCNT(x) _lzcnt_u32(x)
```

- Planned Doxygen:
```c
/** \brief LZCNT. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `POPCNT` (line 69)

- Kind: macro

- Definition:
```c
#		define POPCNT(x) _mm_popcnt_u32(x)
```

- Planned Doxygen:
```c
/** \brief POPCNT. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `LOAD` (line 75)

- Kind: macro

- Definition:
```c
#	define LOAD(x)           _mm_load_si128(x)
```

- Planned Doxygen:
```c
/** \brief LOAD. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `LOADU` (line 76)

- Kind: macro

- Definition:
```c
#	define LOADU(x)          _mm_loadu_si128(x)
```

- Planned Doxygen:
```c
/** \brief LOADU. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `STORE` (line 77)

- Kind: macro

- Definition:
```c
#	define STORE(dst, src)   _mm_store_si128(dst, src)
```

- Planned Doxygen:
```c
/** \brief STORE. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `STOREU` (line 78)

- Kind: macro

- Definition:
```c
#	define STOREU(dst, src)  _mm_storeu_si128(dst, src)
```

- Planned Doxygen:
```c
/** \brief STOREU. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `CMPEQ8_MASK` (line 79)

- Kind: macro

- Definition:
```c
#	define CMPEQ8_MASK(x, y) _mm_movemask_epi8(_mm_cmpeq_epi8(x, y))
```

- Planned Doxygen:
```c
/** \brief CMPEQ8_MASK. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `SETZERO` (line 80)

- Kind: macro

- Definition:
```c
#	define SETZERO(x)        _mm_setzero_si128(x)
```

- Planned Doxygen:
```c
/** \brief SETZERO. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `SETONE8` (line 81)

- Kind: macro

- Definition:
```c
#	define SETONE8(x)        _mm_set1_epi8(x)
```

- Planned Doxygen:
```c
/** \brief SETONE8. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `AND` (line 82)

- Kind: macro

- Definition:
```c
#	define AND(x, y)         _mm_and_si128(x, y)
```

- Planned Doxygen:
```c
/** \brief AND. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `ADD8` (line 83)

- Kind: macro

- Definition:
```c
#	define ADD8(x, y)        _mm_add_epi8(x, y)
```

- Planned Doxygen:
```c
/** \brief ADD8. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `SUB8` (line 84)

- Kind: macro

- Definition:
```c
#	define SUB8(x, y)        _mm_sub_epi8(x, y)
```

- Planned Doxygen:
```c
/** \brief SUB8. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `CMPGT8` (line 85)

- Kind: macro

- Definition:
```c
#	define CMPGT8(x, y)      _mm_cmpgt_epi8(x, y)
```

- Planned Doxygen:
```c
/** \brief CMPGT8. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `CMPLT8` (line 86)

- Kind: macro

- Definition:
```c
#	define CMPLT8(x, y)      _mm_cmplt_epi8(x, y)
```

- Planned Doxygen:
```c
/** \brief CMPLT8. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `TZCNT` (line 88)

- Kind: macro

- Definition:
```c
#		define TZCNT(x) _tzcnt_u16(x)
```

- Planned Doxygen:
```c
/** \brief TZCNT. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `LZCNT` (line 92)

- Kind: macro

- Definition:
```c
#			define LZCNT(x) __lzcnt16(x)
```

- Planned Doxygen:
```c
/** \brief LZCNT. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `POPCNT` (line 96)

- Kind: macro

- Definition:
```c
#		define POPCNT(x) _mm_popcnt_u32(x)
```

- Planned Doxygen:
```c
/** \brief POPCNT. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `VEC` (line 99)

- Kind: macro

- Definition:
```c
#define VEC       jstr_vvec_ty
```

- Planned Doxygen:
```c
/** \brief VEC. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `VEC_SIZE` (line 100)

- Kind: macro

- Definition:
```c
#define VEC_SIZE  sizeof(VEC)
```

- Planned Doxygen:
```c
/** \brief VEC_SIZE. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `MASK` (line 101)

- Kind: macro

- Definition:
```c
#define MASK      jstr_vmask_ty
```

- Planned Doxygen:
```c
/** \brief MASK. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `MASK_SIZE` (line 102)

- Kind: macro

- Definition:
```c
#define MASK_SIZE sizeof(MASK)
```

- Planned Doxygen:
```c
/** \brief MASK_SIZE. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `ONES` (line 103)

- Kind: macro

- Definition:
```c
#define ONES      ((MASK) - 1)
```

- Planned Doxygen:
```c
/** \brief ONES. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `LZCNT` (line 106)

- Kind: macro

- Definition:
```c
#		define LZCNT(x) (MASK)((x) ? ((MASK)MASK_SIZE * CHAR_BIT - 1) - _bit_scan_reverse(x) : (MASK)MASK_SIZE * CHAR_BIT)
```

- Planned Doxygen:
```c
/** \brief LZCNT. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `TZCNT` (line 109)

- Kind: macro

- Definition:
```c
#		define TZCNT(x) (MASK)((x) ? _bit_scan_forward(x) : (MASK)MASK_SIZE * CHAR_BIT)
```

- Planned Doxygen:
```c
/** \brief TZCNT. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `BLSR` (line 113)

- Kind: macro

- Definition:
```c
#	define BLSR(x) ((x) & ((x) - 1))
```

- Planned Doxygen:
```c
/** \brief BLSR. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVENT_STRNCASECHR_SIMD` (line 150)

- Kind: macro

- Definition:
```c
#	define JSTR_HAVENT_STRNCASECHR_SIMD   1
```

- Existing comment:
```c
/* \brief Macro JSTR_HAVENT_STRNCASECHR_SIMD. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_HAVENT_STRNCASECHR_SIMD. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVENT_MEMCASECHR_SIMD` (line 152)

- Kind: macro

- Definition:
```c
#	define JSTR_HAVENT_MEMCASECHR_SIMD    1
```

- Existing comment:
```c
/* \brief Macro JSTR_HAVENT_MEMCASECHR_SIMD. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_HAVENT_MEMCASECHR_SIMD. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVENT_STRCHRNUL_SIMD` (line 154)

- Kind: macro

- Definition:
```c
#	define JSTR_HAVENT_STRCHRNUL_SIMD     1
```

- Existing comment:
```c
/* \brief Macro JSTR_HAVENT_STRCHRNUL_SIMD. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_HAVENT_STRCHRNUL_SIMD. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVENT_STRNCHR_SIMD` (line 156)

- Kind: macro

- Definition:
```c
#	define JSTR_HAVENT_STRNCHR_SIMD       1
```

- Existing comment:
```c
/* \brief Macro JSTR_HAVENT_STRNCHR_SIMD. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_HAVENT_STRNCHR_SIMD. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVENT_STRCASECHR_SIMD` (line 158)

- Kind: macro

- Definition:
```c
#	define JSTR_HAVENT_STRCASECHR_SIMD    1
```

- Existing comment:
```c
/* \brief Macro JSTR_HAVENT_STRCASECHR_SIMD. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_HAVENT_STRCASECHR_SIMD. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVENT_STRCASECHRNUL_SIMD` (line 160)

- Kind: macro

- Definition:
```c
#	define JSTR_HAVENT_STRCASECHRNUL_SIMD 1
```

- Existing comment:
```c
/* \brief Macro JSTR_HAVENT_STRCASECHRNUL_SIMD. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_HAVENT_STRCASECHRNUL_SIMD. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVENT_STRCHRUL_SIMD` (line 162)

- Kind: macro

- Definition:
```c
#	define JSTR_HAVENT_STRCHRUL_SIMD      1
```

- Existing comment:
```c
/* \brief Macro JSTR_HAVENT_STRCHRUL_SIMD. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_HAVENT_STRCHRUL_SIMD. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVENT_MEMRCHR_SIMD` (line 375)

- Kind: macro

- Definition:
```c
#	define JSTR_HAVENT_MEMRCHR_SIMD 1
```

- Existing comment:
```c
/* \brief Macro JSTR_HAVENT_MEMRCHR_SIMD. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_HAVENT_MEMRCHR_SIMD. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVENT_COUNTCHR_SIMD` (line 420)

- Kind: macro

- Definition:
```c
#	define JSTR_HAVENT_COUNTCHR_SIMD     1
```

- Existing comment:
```c
/* \brief Macro JSTR_HAVENT_COUNTCHR_SIMD. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_HAVENT_COUNTCHR_SIMD. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVENT_COUNTCHR_LEN_SIMD` (line 422)

- Kind: macro

- Definition:
```c
#	define JSTR_HAVENT_COUNTCHR_LEN_SIMD 1
```

- Existing comment:
```c
/* \brief Macro JSTR_HAVENT_COUNTCHR_LEN_SIMD. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_HAVENT_COUNTCHR_LEN_SIMD. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVENT_MEMMEM_SIMD` (line 600)

- Kind: macro

- Definition:
```c
#	define JSTR_HAVENT_MEMMEM_SIMD 1
```

- Existing comment:
```c
/* \brief Macro JSTR_HAVENT_MEMMEM_SIMD. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_HAVENT_MEMMEM_SIMD. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `FIND_MATCH` (line 604)

- Kind: macro

- Definition:
```c
#	define FIND_MATCH()                                                            \
		do {                                                                    \
			if (JSTR_PTR_NOT_CROSSING_PAGE(p, VEC_SIZE, JSTR_PAGE_SIZE)) {  \
				hv = LOADU((const VEC *)p);                             \
				cmpm = (MASK)CMPEQ8_MASK(hv, nv) << matchsh;            \
				if (cmpm == matchm)                                     \
					return (ret_ty)p;                               \
			} else {                                                        \
				if (!memcmp((const char *)p, (const char *)ne, ne_len)) \
					return (ret_ty)p;                               \
			}                                                               \
		} while (0)
```

- Planned Doxygen:
```c
/** \brief FIND_MATCH. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


### Types


#### `jstr_vvec_ty` (line 23)

- Kind: type

- Definition:
```c
typedef __m512i jstr_vvec_ty;
```

- Planned Doxygen:
```c
/** \brief jstr_vvec_ty. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_vmask_ty` (line 24)

- Kind: type

- Definition:
```c
typedef uint64_t jstr_vmask_ty;
```

- Planned Doxygen:
```c
/** \brief jstr_vmask_ty. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_vvec_ty` (line 47)

- Kind: type

- Definition:
```c
typedef __m256i jstr_vvec_ty;
```

- Planned Doxygen:
```c
/** \brief jstr_vvec_ty. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_vmask_ty` (line 48)

- Kind: type

- Definition:
```c
typedef uint32_t jstr_vmask_ty;
```

- Planned Doxygen:
```c
/** \brief jstr_vmask_ty. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_vvec_ty` (line 73)

- Kind: type

- Definition:
```c
typedef __m128i jstr_vvec_ty;
```

- Planned Doxygen:
```c
/** \brief jstr_vvec_ty. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_vmask_ty` (line 74)

- Kind: type

- Definition:
```c
typedef uint16_t jstr_vmask_ty;
```

- Planned Doxygen:
```c
/** \brief jstr_vmask_ty. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `ret_ty` (line 628)

- Kind: type

- Definition:
```c
	typedef void *ret_ty;
```

- Planned Doxygen:
```c
/** \brief ret_ty. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


### Functions


#### `jstr_internal_simd_stpcpy` (line 116)

- Kind: function

- Definition:
```c
/* \brief jstr_internal_simd_stpcpy. */
JSTR_ATTR_NO_SANITIZE_ADDRESS
JSTR_FUNC
static char *
jstr_internal_simd_stpcpy(char *R dst, const char *R src)
JSTR_NOEXCEPT
{
	/* Fallback for platforms without libc stpcpy. Keep this single-pass
	 * vector form: a plain byte loop (musl-style) measures 10.5x slower
	 * than libc stpcpy and ~6x slower than this function on long strings
	 * (BENCHMARKS.md section 1b). */
	unsigned int i = JSTR_DIFF(JSTR_PTR_ALIGN_UP(src, VEC_SIZE), src);
	while (i--)
		if ((*dst++ = *src++) == '\0')
			return dst - 1;
	VEC sv;
	const VEC zv = SETZERO();
	if (JSTR_PTR_IS_ALIGNED(dst, VEC_SIZE))
		/* Aligned store to DST. */
		for (; !CMPEQ8_MASK(sv = LOAD((const VEC *)src), zv);
		     src += VEC_SIZE, dst += VEC_SIZE)
			STORE((VEC *)dst, sv);
	else
		/* Unaligned store to DST. */
		for (; !CMPEQ8_MASK(sv = LOAD((const VEC *)src), zv);
		     src += VEC_SIZE, dst += VEC_SIZE)
			STOREU((VEC *)dst, sv);
	while ((*dst++ = *src++)) {}
	return dst - 1;
}
```

- Planned Doxygen:
```c
/** \brief jstr_internal_simd_stpcpy. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_internal_simd_strncasechr` (line 166)

- Kind: function

- Definition:
```c
/* \brief jstr_internal_simd_strncasechr. */
JSTR_FUNC_PURE
JSTR_ATTR_NO_SANITIZE_ADDRESS
static char *
jstr_internal_simd_strncasechr(const char *s, int c, size_t n)
JSTR_NOEXCEPT
{
	if (jstr_unlikely(n == 0))
		return NULL;
	const char *end = s + n;
	MASK cm0, cm1, m, zm, i;
	VEC sv;
	const VEC cv0 = SETONE8((char)jstr_tolower(c));
	const VEC cv1 = SETONE8((char)jstr_toupper(c));
	const VEC zv = SETZERO();
	const unsigned int off = JSTR_DIFF(s, JSTR_PTR_ALIGN_DOWN(s, VEC_SIZE));
	s -= off;
	sv = LOAD((const VEC *)s);
	cm0 = (MASK)CMPEQ8_MASK(sv, cv0);
	cm1 = (MASK)CMPEQ8_MASK(sv, cv1);
	zm = (MASK)CMPEQ8_MASK(sv, zv);
	m = (cm0 | cm1 | zm) >> off;
	if (m) {
		i = off + TZCNT(m);
		goto ret_early;
	}
	do {
		s += VEC_SIZE;
		sv = LOAD((const VEC *)s);
		cm0 = (MASK)CMPEQ8_MASK(sv, cv0);
		cm1 = (MASK)CMPEQ8_MASK(sv, cv1);
		zm = (MASK)CMPEQ8_MASK(sv, zv);
		m = cm0 | cm1 | zm;
	} while (!(m | (s >= end)));
	if (s >= end)
		return NULL;
	i = TZCNT(m);
ret_early:
	return s + i < end ? (char *)s + i : NULL;
}
```

- Planned Doxygen:
```c
/** \brief jstr_internal_simd_strncasechr. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_internal_simd_strnchr` (line 207)

- Kind: function

- Definition:
```c
/* \brief jstr_internal_simd_strnchr. */
JSTR_FUNC_PURE
JSTR_ATTR_NO_SANITIZE_ADDRESS
static char *
jstr_internal_simd_strnchr(const char *s, int c, size_t n)
JSTR_NOEXCEPT
{
	if (jstr_unlikely(n == 0))
		return NULL;
	const char *end = s + n;
	MASK cm, m, zm, i;
	VEC sv;
	const VEC cv = SETONE8((char)c);
	const VEC zv = SETZERO();
	const unsigned int off = JSTR_DIFF(s, JSTR_PTR_ALIGN_DOWN(s, VEC_SIZE));
	s -= off;
	sv = LOAD((const VEC *)s);
	cm = (MASK)CMPEQ8_MASK(sv, cv);
	zm = (MASK)CMPEQ8_MASK(sv, zv);
	m = (cm | zm) >> off;
	if (m) {
		i = off + TZCNT(m);
		goto ret_early;
	}
	do {
		s += VEC_SIZE;
		sv = LOAD((const VEC *)s);
		cm = (MASK)CMPEQ8_MASK(sv, cv);
		zm = (MASK)CMPEQ8_MASK(sv, zv);
		m = cm | zm;
	} while (!(m | (s >= end)));
	if (s >= end)
		return NULL;
	i = TZCNT(m);
ret_early:
	return s + i < end ? (char *)s + i : NULL;
}
```

- Planned Doxygen:
```c
/** \brief jstr_internal_simd_strnchr. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_internal_simd_strchrnul` (line 245)

- Kind: function

- Definition:
```c
/* \brief jstr_internal_simd_strchrnul. */
JSTR_FUNC_PURE
JSTR_ATTR_NO_SANITIZE_ADDRESS
static char *
jstr_internal_simd_strchrnul(const char *s, int c)
JSTR_NOEXCEPT
{
	MASK cm, m, zm;
	VEC sv;
	const VEC cv = SETONE8((char)c);
	const VEC zv = SETZERO();
	const unsigned int off = JSTR_DIFF(s, JSTR_PTR_ALIGN_DOWN(s, VEC_SIZE));
	s -= off;
	sv = LOAD((const VEC *)s);
	cm = (MASK)CMPEQ8_MASK(sv, cv);
	zm = (MASK)CMPEQ8_MASK(sv, zv);
	m = (cm | zm) >> off;
	if (m)
		return (char *)s + off + TZCNT(m);
	do {
		s += VEC_SIZE;
		sv = LOAD((const VEC *)s);
		cm = (MASK)CMPEQ8_MASK(sv, cv);
		zm = (MASK)CMPEQ8_MASK(sv, zv);
		m = cm | zm;
	} while (!m);
	return (char *)s + TZCNT(m);
}
```

- Planned Doxygen:
```c
/** \brief jstr_internal_simd_strchrnul. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_internal_simd_strchr` (line 274)

- Kind: function

- Definition:
```c
/* \brief jstr_internal_simd_strchr. */
JSTR_FUNC_PURE
JSTR_ATTR_NO_SANITIZE_ADDRESS
JSTR_ATTR_INLINE
static char *
jstr_internal_simd_strchr(const char *s, int c)
JSTR_NOEXCEPT
{
	s = jstr_internal_simd_strchrnul(s, c);
	return *s == (char)c ? (char *)s : NULL;
}
```

- Planned Doxygen:
```c
/** \brief jstr_internal_simd_strchr. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_internal_simd_strcasechrnul` (line 286)

- Kind: function

- Definition:
```c
/* \brief jstr_internal_simd_strcasechrnul. */
JSTR_FUNC_PURE
JSTR_ATTR_NO_SANITIZE_ADDRESS
static char *
jstr_internal_simd_strcasechrnul(const char *s, int c)
JSTR_NOEXCEPT
{
	MASK m, cm0, cm1, zm;
	VEC sv;
	const VEC cv0 = SETONE8((char)jstr_tolower(c));
	const VEC cv1 = SETONE8((char)jstr_toupper(c));
	const VEC zv = SETZERO();
	const unsigned int off = JSTR_DIFF(s, JSTR_PTR_ALIGN_DOWN(s, VEC_SIZE));
	s -= off;
	sv = LOAD((const VEC *)s);
	zm = (MASK)CMPEQ8_MASK(sv, zv);
	cm0 = (MASK)CMPEQ8_MASK(sv, cv0);
	cm1 = (MASK)CMPEQ8_MASK(sv, cv1);
	m = (cm0 | cm1 | zm) >> off;
	if (m)
		return (char *)s + off + TZCNT(m);
	do {
		s += VEC_SIZE;
		sv = LOAD((const VEC *)s);
		zm = (MASK)CMPEQ8_MASK(sv, zv);
		cm0 = (MASK)CMPEQ8_MASK(sv, cv0);
		cm1 = (MASK)CMPEQ8_MASK(sv, cv1);
		m = cm0 | cm1 | zm;
	} while (!m);
	return (char *)s + TZCNT(m);
}
```

- Planned Doxygen:
```c
/** \brief jstr_internal_simd_strcasechrnul. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_internal_simd_strcasechr` (line 318)

- Kind: function

- Definition:
```c
/* \brief jstr_internal_simd_strcasechr. */
JSTR_FUNC_PURE
JSTR_ATTR_NO_SANITIZE_ADDRESS
JSTR_ATTR_INLINE
static char *
jstr_internal_simd_strcasechr(const char *s, int c)
JSTR_NOEXCEPT
{
	s = jstr_internal_simd_strcasechrnul(s, c);
	return *s == (char)c ? (char *)s : NULL;
}
```

- Planned Doxygen:
```c
/** \brief jstr_internal_simd_strcasechr. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_internal_simd_memcasechr` (line 330)

- Kind: function

- Definition:
```c
/* \brief jstr_internal_simd_memcasechr. */
JSTR_FUNC_PURE
JSTR_ATTR_NO_SANITIZE_ADDRESS
static void *
jstr_internal_simd_memcasechr(const void *s, int c, size_t n)
JSTR_NOEXCEPT
{
	if (jstr_unlikely(n == 0))
		return NULL;
	const unsigned char *p = (const unsigned char *)s;
	const unsigned char *end = p + n;
	MASK cm0, cm1, m, i;
	VEC sv;
	const VEC cv0 = SETONE8((char)jstr_tolower(c));
	const VEC cv1 = SETONE8((char)jstr_toupper(c));
	const unsigned int off = JSTR_DIFF(p, JSTR_PTR_ALIGN_DOWN(p, VEC_SIZE));
	p -= off;
	sv = LOAD((const VEC *)p);
	cm0 = (MASK)CMPEQ8_MASK(sv, cv0);
	cm1 = (MASK)CMPEQ8_MASK(sv, cv1);
	m = (cm0 | cm1) >> off;
	if (m) {
		i = off + TZCNT(m);
		goto ret_early;
	}
	while ((p += VEC_SIZE) < end) {
		sv = LOAD((const VEC *)p);
		cm0 = (MASK)CMPEQ8_MASK(sv, cv0);
		cm1 = (MASK)CMPEQ8_MASK(sv, cv1);
		m = cm0 | cm1;
		if (m)
			goto ret;
	}
	return NULL;
ret:;
	i = TZCNT(m);
ret_early:
	return p + i < end ? (char *)p + i : NULL;
}
```

- Planned Doxygen:
```c
/** \brief jstr_internal_simd_memcasechr. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_internal_simd_memrchr` (line 379)

- Kind: function

- Definition:
```c
/* \brief jstr_internal_simd_memrchr. */
JSTR_ATTR_ACCESS((__read_only__, 1, 3))
JSTR_FUNC_PURE
JSTR_ATTR_NO_SANITIZE_ADDRESS
static void *
jstr_internal_simd_memrchr(const void *s, int c, size_t n)
JSTR_NOEXCEPT
{
	if (jstr_unlikely(n == 0))
		return NULL;
	const unsigned char *p = (unsigned char *)s + n - VEC_SIZE;
	MASK m, i;
	VEC sv;
	const VEC cv = SETONE8((char)c);
	const unsigned int off = JSTR_DIFF(JSTR_PTR_ALIGN_UP(p, VEC_SIZE), p);
	p += off;
	sv = LOAD((const VEC *)p);
	m = (MASK)CMPEQ8_MASK(sv, cv) << off;
	if (m) {
		i = (VEC_SIZE - 1) - LZCNT(m);
		return p - off + i >= (unsigned char *)s ? (char *)p - off + i
		                                         : NULL;
	}
	p -= VEC_SIZE;
	for (; p + VEC_SIZE >= (unsigned char *)s; p -= VEC_SIZE) {
		sv = LOAD((const VEC *)p);
		m = (MASK)CMPEQ8_MASK(sv, cv);
		if (m)
			goto ret;
	}
	return NULL;
ret:;
	i = (VEC_SIZE - 1) - LZCNT(m);
	return p + i >= (unsigned char *)s ? (char *)p + i : NULL;
}
```

- Planned Doxygen:
```c
/** \brief jstr_internal_simd_memrchr. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_internal_simd_countchr` (line 426)

- Kind: function

- Definition:
```c
/* \brief jstr_internal_simd_countchr. */
JSTR_FUNC_PURE
JSTR_ATTR_NO_SANITIZE_ADDRESS
static size_t
jstr_internal_simd_countchr(const char *s, int c)
JSTR_NOEXCEPT
{
	const unsigned char *p = (const unsigned char *)s;
	size_t cnt = 0;
	unsigned int i = JSTR_DIFF(JSTR_PTR_ALIGN_UP(p, VEC_SIZE), p);
	for (; i--; cnt += *p++ == (unsigned char)c)
		if (jstr_unlikely(*p == '\0'))
			return cnt;
	const VEC cv = SETONE8((char)c);
	const VEC zv = SETZERO();
	VEC sv;
	MASK m, zm;
	unsigned int cnt0;
	for (;; p += VEC_SIZE, cnt += cnt0) {
		sv = LOAD((const VEC *)p);
		m = (MASK)CMPEQ8_MASK(sv, cv);
		zm = (MASK)CMPEQ8_MASK(sv, zv);
		cnt0 = m ? (unsigned int)POPCNT(m) : 0;
		if (zm)
			break;
	}
	for (; *p; cnt += *p++ == (unsigned char)c) {}
	return cnt;
}
```

- Planned Doxygen:
```c
/** \brief jstr_internal_simd_countchr. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_internal_simd_countchr_len` (line 456)

- Kind: function

- Definition:
```c
/* \brief jstr_internal_simd_countchr_len. */
JSTR_ATTR_ACCESS((__read_only__, 1, 3))
JSTR_FUNC_PURE
JSTR_ATTR_NO_SANITIZE_ADDRESS
static size_t
jstr_internal_simd_countchr_len(const void *s, int c, size_t n)
JSTR_NOEXCEPT
{
	const unsigned char *p = (const unsigned char *)s;
	size_t cnt = 0;
	unsigned int i = JSTR_DIFF(JSTR_PTR_ALIGN_UP(p, VEC_SIZE), p);
	for (; i--; --n, cnt += *p++ == (unsigned char)c)
		if (jstr_unlikely(n == 0))
			return cnt;
	const VEC cv = SETONE8((char)c);
	VEC sv;
	MASK m;
	for (; n >= VEC_SIZE; n -= VEC_SIZE, p += VEC_SIZE) {
		sv = LOAD((const VEC *)p);
		m = (MASK)CMPEQ8_MASK(sv, cv);
		cnt += (MASK)POPCNT(m);
	}
	for (; n--; cnt += *p++ == (unsigned char)c) {}
	return cnt;
}
```

- Planned Doxygen:
```c
/** \brief jstr_internal_simd_countchr_len. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_internal_simd_tolowerstr_len` (line 500)

- Kind: function

- Definition:
```c
/* \brief jstr_internal_simd_tolowerstr_len. */
JSTR_FUNC_VOID
static void
jstr_internal_simd_tolowerstr_len(char *s, size_t n)
JSTR_NOEXCEPT
{
	int off = (int)JSTR_DIFF(JSTR_PTR_ALIGN_UP(s, VEC_SIZE), s);
	for (; off--; ++s) {
		if (n-- == 0)
			return;
		*s = (char)jstr_tolower(*s);
	}
	for (VEC sv; n >= VEC_SIZE; n -= VEC_SIZE, s += VEC_SIZE) {
		sv = LOAD((VEC *)s);
		STORE((VEC *)s, jstr_internal_simd_tolower_vec(sv));
	}
	for (; n--; ++s)
		*s = (char)jstr_tolower(*s);
}
```

- Planned Doxygen:
```c
/** \brief jstr_internal_simd_tolowerstr_len. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_internal_simd_tolowerstr_p` (line 520)

- Kind: function

- Definition:
```c
/* \brief jstr_internal_simd_tolowerstr_p. */
JSTR_FUNC_VOID
static char *
jstr_internal_simd_tolowerstr_p(char *s)
JSTR_NOEXCEPT
{
	int off = (int)JSTR_DIFF(JSTR_PTR_ALIGN_UP(s, VEC_SIZE), s);
	for (; off--; ++s)
		if ((*s = (char)jstr_tolower(*s)) == '\0')
			return s;
	const VEC zv = SETZERO();
	for (VEC sv; !CMPEQ8_MASK(sv = LOAD((VEC *)s), zv); s += VEC_SIZE)
		STORE((VEC *)s, jstr_internal_simd_tolower_vec(sv));
	for (; (*s = (char)jstr_tolower(*s)); ++s) {}
	return s;
}
```

- Planned Doxygen:
```c
/** \brief jstr_internal_simd_tolowerstr_p. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_internal_simd_toupperstr_len` (line 559)

- Kind: function

- Definition:
```c
/* \brief jstr_internal_simd_toupperstr_len. */
JSTR_FUNC_VOID
static void
jstr_internal_simd_toupperstr_len(char *s, size_t n)
JSTR_NOEXCEPT
{
	int off = (int)JSTR_DIFF(JSTR_PTR_ALIGN_UP(s, VEC_SIZE), s);
	for (; off--; ++s) {
		if (n-- == 0)
			return;
		*s = (char)jstr_toupper(*s);
	}
	for (VEC sv; n >= VEC_SIZE; n -= VEC_SIZE, s += VEC_SIZE) {
		sv = LOAD((VEC *)s);
		STORE((VEC *)s, jstr_internal_simd_toupper_vec(sv));
	}
	for (; n--; ++s)
		*s = (char)jstr_toupper(*s);
}
```

- Planned Doxygen:
```c
/** \brief jstr_internal_simd_toupperstr_len. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_internal_simd_toupperstr_p` (line 579)

- Kind: function

- Definition:
```c
/* \brief jstr_internal_simd_toupperstr_p. */
JSTR_FUNC_VOID
static char *
jstr_internal_simd_toupperstr_p(char *s)
JSTR_NOEXCEPT
{
	int off = (int)JSTR_DIFF(JSTR_PTR_ALIGN_UP(s, VEC_SIZE), s);
	for (; off--; ++s)
		if ((*s = (char)jstr_toupper(*s)) == '\0')
			return s;
	const VEC zv = SETZERO();
	for (VEC sv; !CMPEQ8_MASK(sv = LOAD((VEC *)s), zv); s += VEC_SIZE)
		STORE((VEC *)s, jstr_internal_simd_toupper_vec(sv));
	for (; (*s = (char)jstr_toupper(*s)); ++s) {}
	return s;
}
```

- Planned Doxygen:
```c
/** \brief jstr_internal_simd_toupperstr_p. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_internal_simd_memmem` (line 617)

- Kind: function

- Definition:
```c
/** ne_len must be <= VEC_SIZE.
 * Worst case: O(n).
 * Best case: O(n / VEC_SIZE). */
JSTR_ATTR_NO_SANITIZE_ADDRESS
JSTR_ATTR_ACCESS((__read_only__, 1, 2))
JSTR_ATTR_ACCESS((__read_only__, 3, 4))
JSTR_FUNC_PURE
static void *
jstr_internal_simd_memmem(const void *hs, size_t hs_len, const void *ne, size_t ne_len)
JSTR_NOEXCEPT
{
	typedef void *ret_ty;
	if (ne_len == 1)
		return (ret_ty)memchr(hs, *(unsigned char *)ne, hs_len);
	if (jstr_unlikely(ne_len == 0))
		return (ret_ty)hs;
	if (jstr_unlikely(hs_len < ne_len))
		return NULL;
	/* Skip to the first occurrence of NE's first byte before entering the
	 * vector loop. The pair mask below can only fire at or after that
	 * position, and libc memchr is a wider scan than our 16-byte loop.
	 * When the first byte is at offset 0 this costs one call. */
	{
		const unsigned char *const hs0 = (const unsigned char *)hs;
		const unsigned char *f = (const unsigned char *)memchr(hs0, *(const unsigned char *)ne, hs_len - ne_len + 1);
		if (f == NULL)
			return NULL;
		hs_len -= (size_t)JSTR_DIFF(f, hs0);
		hs = f;
	}
	VEC hv0, hv1;
	MASK i, hm0, hm1, m;
	VEC hv, nv;
	MASK cmpm;
	const unsigned char *h = (const unsigned char *)hs;
	const unsigned char *end = h + hs_len - ne_len;
	/* Find a unique character pair in NE. For example, "ab" in
	 * "aaaaaaaaaaaaaaaabbbbcccc". */
	const unsigned char *p = (const unsigned char *)ne + 1;
	size_t n = ne_len - 2;
	for (const int c = *(unsigned char *)ne; n-- && *p == c; ++p) {}
	/* N must be the "ab", not the "bb". */
	n = JSTR_DIFF(p, ne) - 1;
	h += n;
	const unsigned int matchsh = ne_len < VEC_SIZE ? VEC_SIZE - ne_len : 0;
	const MASK matchm = ONES << matchsh;
	const VEC nv0 = SETONE8(*((char *)ne + n));
	const VEC nv1 = SETONE8(*((char *)ne + n + 1));
	if (JSTR_PTR_NOT_CROSSING_PAGE(ne, VEC_SIZE, JSTR_PAGE_SIZE) || ne_len == VEC_SIZE)
		nv = LOADU((const VEC *)ne);
	else
		memcpy(&nv, ne, ne_len);
	const unsigned int off_s = JSTR_DIFF(h, JSTR_PTR_ALIGN_DOWN(h, VEC_SIZE));
	unsigned int off_e = (JSTR_DIFF(end, (h - n)) < VEC_SIZE) ? VEC_SIZE - (unsigned int)(end - (h - n)) - 1 : 0;
	h -= off_s;
	hv0 = LOAD((const VEC *)h);
	hm0 = (MASK)CMPEQ8_MASK(hv0, nv0);
	hm1 = (MASK)CMPEQ8_MASK(hv0, nv1) >> 1;
	/* Clear matched bits that are out of bounds. */
	m = ((hm0 & hm1) >> off_s) & (ONES >> off_e);
	while (m) {
		i = TZCNT(m);
		m = BLSR(m);
		p = h + off_s + i - n;
		FIND_MATCH();
	}
	h += VEC_SIZE - 1;
	for (; h - n + VEC_SIZE <= end; h += VEC_SIZE) {
		hv0 = LOADU((const VEC *)h);
		hv1 = LOAD((const VEC *)(h + 1));
		hm0 = (MASK)CMPEQ8_MASK(hv0, nv0);
		hm1 = (MASK)CMPEQ8_MASK(hv1, nv1);
		m = hm0 & hm1;
		while (m) {
match:
			i = TZCNT(m);
			m = BLSR(m);
			p = h + i - n;
			FIND_MATCH();
		}
	}
	if (h - n <= end) {
		off_e = VEC_SIZE - (unsigned int)(end - (h - n)) - 1;
		hv0 = LOADU((const VEC *)h);
		hv1 = LOAD((const VEC *)(h + 1));
		hm0 = (MASK)CMPEQ8_MASK(hv0, nv0);
		hm1 = (MASK)CMPEQ8_MASK(hv1, nv1);
		m = hm0 & hm1 & (ONES >> off_e);
		if (m)
			goto match;
	}
	return NULL;
}
#endif
```

- Planned Doxygen:
```c
/** \brief jstr_internal_simd_memmem. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


## include/internal/musl/ctype.h


### Macros


#### `JSTR_INTERNAL_MUSL_CTYPE_H` (line 30)

- Kind: macro

- Definition:
```c
#	define JSTR_INTERNAL_MUSL_CTYPE_H 1
```

- Existing comment:
```c
/* \brief Macro JSTR_INTERNAL_MUSL_CTYPE_H. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_INTERNAL_MUSL_CTYPE_H. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `ISALPHA` (line 36)

- Kind: macro

- Definition:
```c
#	define ISALPHA(c)  (((unsigned)c | 32) - 'a' < 26)
```

- Planned Doxygen:
```c
/** \brief ISALPHA. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `ISDIGIT` (line 37)

- Kind: macro

- Definition:
```c
#	define ISDIGIT(c)  ((unsigned)c - '0' < 10)
```

- Planned Doxygen:
```c
/** \brief ISDIGIT. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `ISGRAPH` (line 38)

- Kind: macro

- Definition:
```c
#	define ISGRAPH(c)  ((unsigned)c - 0x21 < 0x5e)
```

- Planned Doxygen:
```c
/** \brief ISGRAPH. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `ISASCII` (line 39)

- Kind: macro

- Definition:
```c
#	define ISASCII(c)  (!(c & ~0x7f))
```

- Planned Doxygen:
```c
/** \brief ISASCII. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `ISBLANK` (line 40)

- Kind: macro

- Definition:
```c
#	define ISBLANK(c)  ((c == ' ') | (c == '\t'))
```

- Planned Doxygen:
```c
/** \brief ISBLANK. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `ISCNTRL` (line 41)

- Kind: macro

- Definition:
```c
#	define ISCNTRL(c)  ((unsigned)c < 0x20 || c == 0x7f)
```

- Planned Doxygen:
```c
/** \brief ISCNTRL. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `ISLOWER` (line 42)

- Kind: macro

- Definition:
```c
#	define ISLOWER(c)  ((unsigned)c - 'a' < 26)
```

- Planned Doxygen:
```c
/** \brief ISLOWER. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `ISUPPER` (line 43)

- Kind: macro

- Definition:
```c
#	define ISUPPER(c)  ((unsigned)c - 'A' < 26)
```

- Planned Doxygen:
```c
/** \brief ISUPPER. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `ISPRINT` (line 44)

- Kind: macro

- Definition:
```c
#	define ISPRINT(c)  ((unsigned)c - 0x20 < 0x5f)
```

- Planned Doxygen:
```c
/** \brief ISPRINT. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `ISALNUM` (line 45)

- Kind: macro

- Definition:
```c
#	define ISALNUM(c)  (ISALPHA(c) | ISDIGIT(c))
```

- Planned Doxygen:
```c
/** \brief ISALNUM. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `ISPUNCT` (line 46)

- Kind: macro

- Definition:
```c
#	define ISPUNCT(c)  (ISGRAPH(c) ^ ISALNUM(c))
```

- Planned Doxygen:
```c
/** \brief ISPUNCT. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `ISSPACE` (line 47)

- Kind: macro

- Definition:
```c
#	define ISSPACE(c)  ((c == ' ') | ((unsigned)c - '\t' < 5))
```

- Planned Doxygen:
```c
/** \brief ISSPACE. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `TOLOWER` (line 48)

- Kind: macro

- Definition:
```c
#	define TOLOWER(c)  (c | (ISUPPER(c) ? 32 : 0))
```

- Planned Doxygen:
```c
/** \brief TOLOWER. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `TOUPPER` (line 49)

- Kind: macro

- Definition:
```c
#	define TOUPPER(c)  (c & (ISLOWER(c) ? 0x5f : (int)-1))
```

- Planned Doxygen:
```c
/** \brief TOUPPER. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `ISXDIGIT` (line 50)

- Kind: macro

- Definition:
```c
#	define ISXDIGIT(c) (ISDIGIT(c) | (((unsigned)c | 32) - 'a' < 6))
```

- Planned Doxygen:
```c
/** \brief ISXDIGIT. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


### Types


### Functions


## include/internal/musl/stdstring.h


### Macros


#### `JSTR_INTERNAL_MUSL_H` (line 25)

- Kind: macro

- Definition:
```c
#define JSTR_INTERNAL_MUSL_H
```

- Planned Doxygen:
```c
/** \brief JSTR_INTERNAL_MUSL_H. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_HAVE_SIMD` (line 31)

- Kind: macro

- Definition:
```c
#		define JSTR_HAVE_SIMD 1
```

- Planned Doxygen:
```c
/** \brief JSTR_HAVE_SIMD. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `SS` (line 43)

- Kind: macro

- Definition:
```c
#define SS         (sizeof(size_t))
```

- Planned Doxygen:
```c
/** \brief SS. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `ALIGN` (line 44)

- Kind: macro

- Definition:
```c
#define ALIGN      (sizeof(size_t) - 1)
```

- Planned Doxygen:
```c
/** \brief ALIGN. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `ONES` (line 45)

- Kind: macro

- Definition:
```c
#define ONES       ((size_t)-1 / UCHAR_MAX)
```

- Planned Doxygen:
```c
/** \brief ONES. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `HIGHS` (line 46)

- Kind: macro

- Definition:
```c
#define HIGHS      (ONES * (UCHAR_MAX / 2 + 1))
```

- Planned Doxygen:
```c
/** \brief HIGHS. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `HASZERO` (line 47)

- Kind: macro

- Definition:
```c
#define HASZERO(x) (((x) - ONES) & ~(x) & HIGHS)
```

- Planned Doxygen:
```c
/** \brief HASZERO. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `BITOP` (line 190)

- Kind: macro

- Definition:
```c
#define BITOP(a, b, op) \
	((a)[(size_t)(b) / (8 * sizeof *(a))] op(size_t) 1 << ((size_t)(b) % (8 * sizeof *(a))))
```

- Planned Doxygen:
```c
/** \brief BITOP. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


### Types


#### `word` (line 69)

- Kind: type

- Definition:
```c
		typedef size_t JSTR_ATTR_MAY_ALIAS word;
```

- Planned Doxygen:
```c
/** \brief word. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `word` (line 92)

- Kind: type

- Definition:
```c
	typedef size_t JSTR_ATTR_MAY_ALIAS word;
```

- Planned Doxygen:
```c
/** \brief word. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `word` (line 117)

- Kind: type

- Definition:
```c
		typedef size_t JSTR_ATTR_MAY_ALIAS word;
```

- Planned Doxygen:
```c
/** \brief word. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `word` (line 150)

- Kind: type

- Definition:
```c
		typedef size_t JSTR_ATTR_MAY_ALIAS word;
```

- Planned Doxygen:
```c
/** \brief word. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `word` (line 178)

- Kind: type

- Definition:
```c
		typedef size_t JSTR_ATTR_MAY_ALIAS word;
```

- Planned Doxygen:
```c
/** \brief word. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


### Functions


#### `jstr_internal_memrchr_musl` (line 51)

- Kind: function

- Definition:
```c
/* \brief jstr_internal_memrchr_musl. */
JSTR_ATTR_NO_SANITIZE_ADDRESS
JSTR_ATTR_ACCESS((__read_only__, 1, 3))
JSTR_FUNC_PURE
static void *
jstr_internal_memrchr_musl(const void *s, int c, size_t n)
JSTR_NOEXCEPT
{
	const unsigned char *p = (const unsigned char *)s + n - 1;
	c = (unsigned char)c;
#if JSTR_HAVE_ATTR_MAY_ALIAS
	for (; (uintptr_t)(p + 1) & ALIGN; n--, p--) {
		if (jstr_unlikely(n == 0))
			return NULL;
		if (*p == c)
			return (char *)p;
	}
	if (n >= SS && *p != c) {
		typedef size_t JSTR_ATTR_MAY_ALIAS word;
		const word *ws = (const word *)(p - SS + 1);
		const size_t k = ONES * (unsigned char)c;
		for (word w = *ws; n >= SS && !HASZERO(w ^ k); w = *--ws, n -= SS) {}
		p = (unsigned char *)ws + SS - 1;
	}
#endif
	for (; n--; p--)
		if (*p == c)
			return (char *)p;
	return NULL;
}
```

- Planned Doxygen:
```c
/** \brief jstr_internal_memrchr_musl. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_internal_strcasechrnul_musl` (line 82)

- Kind: function

- Definition:
```c
/* \brief jstr_internal_strcasechrnul_musl. */
JSTR_ATTR_NO_SANITIZE_ADDRESS
JSTR_FUNC_PURE
static char *
jstr_internal_strcasechrnul_musl(const char *s, int c)
JSTR_NOEXCEPT
{
	const unsigned char *p = (const unsigned char *)s;
	c = jstr_tolower(c);
#if JSTR_HAVE_ATTR_MAY_ALIAS
	typedef size_t JSTR_ATTR_MAY_ALIAS word;
	for (; (uintptr_t)p % ALIGN; p++)
		if (jstr_unlikely(*p == '\0') || jstr_tolower(*p) == c)
			return (char *)p;
	const size_t k = ONES * (unsigned char)c;
	const size_t l = ONES * (unsigned char)jstr_toupper(c);
	const word *ws = (word *)p;
	for (word w = *ws; !HASZERO(w) && !HASZERO(w ^ k) && !HASZERO(w ^ l); w = *++ws) {}
	p = (unsigned char *)ws;
#endif
	for (; *p && jstr_tolower(*p) != c; p++) {}
	return (char *)p;
}
```

- Planned Doxygen:
```c
/** \brief jstr_internal_strcasechrnul_musl. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_internal_memcasechr_musl` (line 106)

- Kind: function

- Definition:
```c
/* \brief jstr_internal_memcasechr_musl. */
JSTR_ATTR_NO_SANITIZE_ADDRESS
JSTR_FUNC_PURE
static void *
jstr_internal_memcasechr_musl(const void *s, int c, size_t n)
JSTR_NOEXCEPT
{
	const unsigned char *p = (const unsigned char *)s;
	c = jstr_tolower(c);
#if JSTR_HAVE_ATTR_MAY_ALIAS
	if (n >= sizeof(size_t) && jstr_tolower(*p) != c) {
		typedef size_t JSTR_ATTR_MAY_ALIAS word;
		for (; (uintptr_t)p % ALIGN; n--, ++p) {
			if (jstr_unlikely(n == 0))
				return NULL;
			if (jstr_tolower(*p) == c)
				return (char *)p;
		}
		const size_t k = ONES * (unsigned char)c;
		const size_t l = ONES * (unsigned char)jstr_toupper(c);
		const word *ws = (word *)p;
		for (word w = *ws; n >= sizeof(size_t) && !HASZERO(w ^ k) && !HASZERO(w ^ l); n -= sizeof(size_t), w = *++ws) {}
		p = (unsigned char *)ws;
	}
#endif
	for (; n && jstr_tolower(*p) != c; n--, ++p) {}
	return n ? (void *)p : NULL;
}
```

- Planned Doxygen:
```c
/** \brief jstr_internal_memcasechr_musl. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_internal_strnchr_musl` (line 135)

- Kind: function

- Definition:
```c
/* \brief jstr_internal_strnchr_musl. */
JSTR_ATTR_NO_SANITIZE_ADDRESS
JSTR_FUNC_PURE
static char *
jstr_internal_strnchr_musl(const char *s, int c, size_t n)
JSTR_NOEXCEPT
{
#if JSTR_HAVE_ATTR_MAY_ALIAS
	for (; (uintptr_t)s & ALIGN; n--, s++) {
		if (jstr_unlikely(*s == '\0') || jstr_unlikely(n == 0))
			return NULL;
		if (*s == (char)c)
			return (char *)s;
	}
	if (n >= SS && *s != (char)c) {
		typedef size_t JSTR_ATTR_MAY_ALIAS word;
		const size_t k = ONES * (unsigned char)c;
		const word *ws = (const word *)s;
		for (word w = *ws; n >= SS && !HASZERO(w) && !HASZERO(w ^ k); w = *++ws, n -= SS) {}
		s = (const char *)ws;
	}
#endif
	for (; n && *s && *s != (char)c; s++, n--) {}
	return n ? (char *)s : NULL;
}
```

- Planned Doxygen:
```c
/** \brief jstr_internal_strnchr_musl. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_internal_strncasechr_musl` (line 161)

- Kind: function

- Definition:
```c
/* \brief jstr_internal_strncasechr_musl. */
JSTR_ATTR_NO_SANITIZE_ADDRESS
JSTR_FUNC_PURE
static char *
jstr_internal_strncasechr_musl(const char *s, int c, size_t n)
JSTR_NOEXCEPT
{
	const unsigned char *p = (const unsigned char *)s;
	c = jstr_tolower(c);
#if JSTR_HAVE_ATTR_MAY_ALIAS
	for (; (uintptr_t)p & ALIGN; n--, p++) {
		if (jstr_unlikely(*p == '\0') || jstr_unlikely(n == 0))
			return NULL;
		if (jstr_tolower(*p) == c)
			return (char *)p;
	}
	if (n >= SS && jstr_tolower(*p) != c) {
		typedef size_t JSTR_ATTR_MAY_ALIAS word;
		const size_t k = ONES * (unsigned char)c;
		const size_t l = ONES * (unsigned char)jstr_toupper(c);
		const word *ws = (const word *)p;
		for (word w = *ws; n >= SS && !HASZERO(w) && !HASZERO(w ^ k) && !HASZERO(w ^ l); w = *++ws, n -= SS) {}
		p = (const unsigned char *)ws;
	}
#endif
	for (; n && *p && jstr_tolower(*p) != c; p++, n--) {}
	return n ? (char *)p : NULL;
}
```

- Planned Doxygen:
```c
/** \brief jstr_internal_strncasechr_musl. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_internal_memspn_musl` (line 193)

- Kind: function

- Definition:
```c
/* \brief jstr_internal_memspn_musl. */
JSTR_FUNC_PURE
static size_t
jstr_internal_memspn_musl(const void *s, const char *c, size_t n)
JSTR_NOEXCEPT
{
	const unsigned char *p = (const unsigned char *)s;
	const unsigned char *a = p;
	if (!c[0])
		return 0;
	if (!c[1]) {
		for (; *p == *c; p++) {}
		return (size_t)(p - a);
	}
	size_t byteset[32 / sizeof(size_t)];
	memset(byteset, 0, sizeof byteset);
	for (; *c && BITOP(byteset, *(unsigned char *)c, |=); c++) {}
	for (; n-- && BITOP(byteset, *(unsigned char *)p, &); p++) {}
	return (size_t)(p - a);
}
```

- Planned Doxygen:
```c
/** \brief jstr_internal_memspn_musl. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_internal_memcspn_musl` (line 214)

- Kind: function

- Definition:
```c
/* \brief jstr_internal_memcspn_musl. */
JSTR_FUNC_PURE
static size_t
jstr_internal_memcspn_musl(const void *s, const char *c, size_t n)
JSTR_NOEXCEPT
{
	const unsigned char *p = (const unsigned char *)s;
	const unsigned char *a = p;
	if (!c[0] || !c[1]) {
		p = (const unsigned char *)memchr(p, *c, n);
		return (p ? (size_t)(p - a) : n);
	}
	size_t byteset[32 / sizeof(size_t)];
	memset(byteset, 0, sizeof byteset);
	for (; *c && BITOP(byteset, *(unsigned char *)c, |=); c++) {}
	for (; n-- && !BITOP(byteset, *(unsigned char *)p, &); p++) {}
	return (size_t)(p - a);
}
```

- Planned Doxygen:
```c
/** \brief jstr_internal_memcspn_musl. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_internal_memrspn_musl` (line 233)

- Kind: function

- Definition:
```c
/* \brief jstr_internal_memrspn_musl. */
JSTR_FUNC_PURE
static size_t
jstr_internal_memrspn_musl(const void *s, const char *c, size_t n)
JSTR_NOEXCEPT
{
	const unsigned char *p = (const unsigned char *)s;
	if (!c[0])
		return 0;
	p += (n - 1);
	if (!c[1]) {
		for (; n && *p == *c; n--, p--) {}
		return n;
	}
	size_t byteset[32 / sizeof(size_t)];
	memset(byteset, 0, sizeof byteset);
	for (; *c && BITOP(byteset, *(unsigned char *)c, |=); c++) {}
	for (; n && BITOP(byteset, *(unsigned char *)p, &); n--, p--) {}
	return n;
}
```

- Planned Doxygen:
```c
/** \brief jstr_internal_memrspn_musl. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `jstr_internal_memrcspn_musl` (line 254)

- Kind: function

- Definition:
```c
/* \brief jstr_internal_memrcspn_musl. */
JSTR_FUNC_PURE
static size_t
jstr_internal_memrcspn_musl(const void *s, const char *c, size_t n)
JSTR_NOEXCEPT
{
	const unsigned char *p = (const unsigned char *)s;
	if (!c[0])
		return n;
	if (!c[1]) {
#if JSTR_HAVE_MEMRCHR
		p = (const unsigned char *)memrchr(p, *c, n);
#elif JSTR_HAVE_SIMD
		p = (const unsigned char *)jstr_internal_simd_memrchr(p, *c, n);
#else
		p = (const unsigned char *)jstr_internal_memrchr_musl(p, *c, n);
#endif
		return p ? (size_t)(p - (const unsigned char *)s + 1) : 0;
	}
	p += (n - 1);
	size_t byteset[32 / sizeof(size_t)];
	memset(byteset, 0, sizeof byteset);
	for (; *c && BITOP(byteset, *(unsigned char *)c, |=); c++) {}
	for (; n && !BITOP(byteset, *(unsigned char *)p, &); n--, p--) {}
	return n;
}
```

- Planned Doxygen:
```c
/** \brief jstr_internal_memrcspn_musl. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


## include/internal/musl/strstr-lt8.h


### Macros


#### `JSTR_INTERNAL_STRSTR234_FUNC_NAME` (line 26)

- Kind: macro

- Definition:
```c
#	define JSTR_INTERNAL_STRSTR234_FUNC_NAME jstr_internal_strstr
```

- Existing comment:
```c
/* \brief Macro JSTR_INTERNAL_STRSTR234_FUNC_NAME. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_INTERNAL_STRSTR234_FUNC_NAME. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_INTERNAL_STRSTR234_CANON` (line 30)

- Kind: macro

- Definition:
```c
#	define JSTR_INTERNAL_STRSTR234_CANON(x) (x)
```

- Existing comment:
```c
/* \brief Macro JSTR_INTERNAL_STRSTR234_CANON. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_INTERNAL_STRSTR234_CANON. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `L` (line 32)

- Kind: macro

- Definition:
```c
#define L (unsigned)JSTR_INTERNAL_STRSTR234_CANON
```

- Planned Doxygen:
```c
/** \brief L. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `N_PARAM` (line 34)

- Kind: macro

- Definition:
```c
#	define N_PARAM , size_t l
```

- Planned Doxygen:
```c
/** \brief N_PARAM. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `N` (line 35)

- Kind: macro

- Definition:
```c
#	define N       l-- &&
```

- Planned Doxygen:
```c
/** \brief N. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `N_EXIT` (line 36)

- Kind: macro

- Definition:
```c
#	define N_EXIT                       \
		if (jstr_unlikely(l-- == 0)) \
		return NULL
```

- Planned Doxygen:
```c
/** \brief N_EXIT. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `N_PARAM` (line 40)

- Kind: macro

- Definition:
```c
#	define N_PARAM
```

- Planned Doxygen:
```c
/** \brief N_PARAM. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `N` (line 41)

- Kind: macro

- Definition:
```c
#	define N
```

- Planned Doxygen:
```c
/** \brief N. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `N_EXIT` (line 42)

- Kind: macro

- Definition:
```c
#	define N_EXIT
```

- Planned Doxygen:
```c
/** \brief N_EXIT. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


### Types


#### `U64` (line 99)

- Kind: type

- Definition:
```c
	typedef uint64_t U64;
```

- Planned Doxygen:
```c
/** \brief U64. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


### Functions


#### `jstr_unlikely` (line 117)

- Kind: function

- Definition:
```c
JSTR_ATTR_ACCESS((__read_only__, 2, 3))
JSTR_FUNC_PURE
static char *
JSTR_CONCAT(JSTR_INTERNAL_STRSTR234_FUNC_NAME, _lt8)(const unsigned char *hs, const unsigned char *ne, unsigned int ne_len)
JSTR_NOEXCEPT
{
	uint64_t hw = 0, nw = 0;
	const uint64_t mask = (uint64_t)-1 >> ((sizeof(uint64_t) - ne_len) << 3);
	for (; *ne; hw = (uint64_t)hw << 8 | L(*hs++), nw = (uint64_t)nw << 8 | L(*ne++)) {
		N_EXIT;
		if (jstr_unlikely(*hs == '\0'))
			return NULL;
	}
	for (hw &= mask, nw &= mask; N hw != nw && *hs; hw = (uint64_t)(hw << 8 | L(*hs++)) & mask) {}
	return hw == nw ? (char *)(hs - ne_len) : NULL;
}
```

- Existing comment:
```c
/* \brief Macro JSTR_INTERNAL_STRSTR234_CANON. */
#	define JSTR_INTERNAL_STRSTR234_CANON(x) (x)
#endif
#define L (unsigned)JSTR_INTERNAL_STRSTR234_CANON
#ifdef JSTR_INTERNAL_STRSTR234_STRNSTR
#	define N_PARAM , size_t l
#	define N       l-- &&
#	define N_EXIT                       \
		if (jstr_unlikely(l-- == 0)) \
		return NULL
#else
#	define N_PARAM
#	define N
#	define N_EXIT
#endif

#include "../../macros.h"

#ifdef JSTR_INTERNAL_STRSTR234_MEMMEM

JSTR_FUNC_PURE
static char *
JSTR_CONCAT(JSTR_INTERNAL_STRSTR234_FUNC_NAME, _lt8)(const unsigned char *hs, size_t hs_len, const unsigned char *ne, unsigned int ne_len)
JSTR_NOEXCEPT
{
	uint64_t hw = 0, nw = 0;
	const uint64_t mask = (uint64_t)-1 >> ((sizeof(uint64_t) - ne_len) << 3);
	for (unsigned int n = ne_len; n--; hw = (uint64_t)hw << 8 | L(*hs++), nw = (uint64_t)nw << 8 | L(*ne++))
		N_EXIT;
	for (hs_len -= ne_len, hw &= mask, nw &= mask; N hw != nw && hs_len--; hw = (uint64_t)(hw << 8 | L(*hs++)) & mask) {}
	return hw == nw ? (char *)(hs - ne_len) : NULL;
}

JSTR_FUNC_PURE
static char *
JSTR_CONCAT(JSTR_INTERNAL_STRSTR234_FUNC_NAME, 2)(const unsigned char *h, size_t k, const unsigned char *n)
JSTR_NOEXCEPT
{
	const uint16_t nw = L(n[0]) << 8 | L(n[1]);
	uint16_t hw = L(h[0]) << 8 | L(h[1]);
	for (h += 2, k -= 2; N k-- && hw != nw; hw = hw << 8 | L(*h++))
		if (hw == nw)
			return (char *)h - 2;
	return hw == nw ? (char *)h - 2 : 0;
}

#elif JSTR_INTERNAL_STRSTR234_MEMRMEM

JSTR_ATTR_ACCESS((__read_only__, 1, 2))
JSTR_ATTR_ACCESS((__read_only__, 3, 4))
JSTR_FUNC_PURE
static char *
JSTR_CONCAT(JSTR_INTERNAL_STRSTR234_FUNC_NAME, _lt8)(const unsigned char *hs, size_t hs_len, const unsigned char *ne, unsigned int ne_len)
JSTR_NOEXCEPT
{
	uint64_t hw = 0, nw = 0;
	const uint64_t mask = (uint64_t)-1 >> ((sizeof(uint64_t) - ne_len) << 3);
	hs += hs_len - 1;
	ne += ne_len - 1;
	for (unsigned int n = ne_len; n--; hw = (uint64_t)hw << 8 | L(*hs--), nw = (uint64_t)nw << 8 | L(*ne--))
		N_EXIT;
	for (hs_len -= ne_len, hw &= mask, nw &= mask; N hw != nw && hs_len--; hw = (uint64_t)(hw << 8 | L(*hs--)) & mask) {}
	return hw == nw ? (char *)(hs + 1) : NULL;
}

JSTR_FUNC_PURE
static void *
JSTR_CONCAT(JSTR_INTERNAL_STRSTR234_FUNC_NAME, _8more)(const unsigned char *hs, unsigned int hs_len, const unsigned char *ne, size_t ne_len)
JSTR_NOEXCEPT
{
	typedef uint64_t U64;
	hs += hs_len - ne_len;
	const U64 nw = (U64)L(ne[7]) << 56 | (U64)L(ne[6]) << 48
	               | (U64)L(ne[5]) << 40 | (U64)L(ne[4]) << 32
	               | (U64)L(ne[3]) << 24 | (U64)L(ne[2]) << 16
	               | (U64)L(ne[1]) << 8 | (U64)L(ne[0]);
	U64 hw = (U64)L(hs[7]) << 56 | (U64)L(hs[6]) << 48 | (U64)L(hs[5]) << 40
	         | (U64)L(hs[4]) << 32 | (U64)L(hs[3]) << 24
	         | (U64)L(hs[2]) << 16 | (U64)L(hs[1]) << 8 | (U64)L(hs[0]);
	for (hs_len -= ne_len; hs_len--; hw = hw << 8 | L(*--hs))
		if (hw == nw && !memcmp(hs + 8, ne + 8, ne_len - 8))
			return (void *)hs;
	return (hw == nw && !memcmp(hs + 8, ne + 8, ne_len - 8)) ? (void *)hs
	                                                         : NULL;
}

#else /* STRSTR */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_INTERNAL_STRSTR234_CANON. */
#	define JSTR_INTERNAL_STRSTR234_CANON(x) (x)
#endif
#define L (unsigned)JSTR_INTERNAL_STRSTR234_CANON
#ifdef JSTR_INTERNAL_STRSTR234_STRNSTR
#	define N_PARAM , size_t l
#	define N       l-- &&
#	define N_EXIT                       \
		if (jstr_unlikely(l-- == 0)) \
		return NULL
#else
#	define N_PARAM
#	define N
#	define N_EXIT
#endif

#include "../../macros.h"

#ifdef JSTR_INTERNAL_STRSTR234_MEMMEM

JSTR_FUNC_PURE
static char *
JSTR_CONCAT(JSTR_INTERNAL_STRSTR234_FUNC_NAME, _lt8)(const unsigned char *hs, size_t hs_len, const unsigned char *ne, unsigned int ne_len)
JSTR_NOEXCEPT
{
	uint64_t hw = 0, nw = 0;
	const uint64_t mask = (uint64_t)-1 >> ((sizeof(uint64_t) - ne_len) << 3);
	for (unsigned int n = ne_len; n--; hw = (uint64_t)hw << 8 | L(*hs++), nw = (uint64_t)nw << 8 | L(*ne++))
		N_EXIT;
	for (hs_len -= ne_len, hw &= mask, nw &= mask; N hw != nw && hs_len--; hw = (uint64_t)(hw << 8 | L(*hs++)) & mask) {}
	return hw == nw ? (char *)(hs - ne_len) : NULL;
}

JSTR_FUNC_PURE
static char *
JSTR_CONCAT(JSTR_INTERNAL_STRSTR234_FUNC_NAME, 2)(const unsigned char *h, size_t k, const unsigned char *n)
JSTR_NOEXCEPT
{
	const uint16_t nw = L(n[0]) << 8 | L(n[1]);
	uint16_t hw = L(h[0]) << 8 | L(h[1]);
	for (h += 2, k -= 2; N k-- && hw != nw; hw = hw << 8 | L(*h++))
		if (hw == nw)
			return (char *)h - 2;
	return hw == nw ? (char *)h - 2 : 0;
}

#elif JSTR_INTERNAL_STRSTR234_MEMRMEM

JSTR_ATTR_ACCESS((__read_only__, 1, 2))
JSTR_ATTR_ACCESS((__read_only__, 3, 4))
JSTR_FUNC_PURE
static char *
JSTR_CONCAT(JSTR_INTERNAL_STRSTR234_FUNC_NAME, _lt8)(const unsigned char *hs, size_t hs_len, const unsigned char *ne, unsigned int ne_len)
JSTR_NOEXCEPT
{
	uint64_t hw = 0, nw = 0;
	const uint64_t mask = (uint64_t)-1 >> ((sizeof(uint64_t) - ne_len) << 3);
	hs += hs_len - 1;
	ne += ne_len - 1;
	for (unsigned int n = ne_len; n--; hw = (uint64_t)hw << 8 | L(*hs--), nw = (uint64_t)nw << 8 | L(*ne--))
		N_EXIT;
	for (hs_len -= ne_len, hw &= mask, nw &= mask; N hw != nw && hs_len--; hw = (uint64_t)(hw << 8 | L(*hs--)) & mask) {}
	return hw == nw ? (char *)(hs + 1) : NULL;
}

JSTR_FUNC_PURE
static void *
JSTR_CONCAT(JSTR_INTERNAL_STRSTR234_FUNC_NAME, _8more)(const unsigned char *hs, unsigned int hs_len, const unsigned char *ne, size_t ne_len)
JSTR_NOEXCEPT
{
	typedef uint64_t U64;
	hs += hs_len - ne_len;
	const U64 nw = (U64)L(ne[7]) << 56 | (U64)L(ne[6]) << 48
	               | (U64)L(ne[5]) << 40 | (U64)L(ne[4]) << 32
	               | (U64)L(ne[3]) << 24 | (U64)L(ne[2]) << 16
	               | (U64)L(ne[1]) << 8 | (U64)L(ne[0]);
	U64 hw = (U64)L(hs[7]) << 56 | (U64)L(hs[6]) << 48 | (U64)L(hs[5]) << 40
	         | (U64)L(hs[4]) << 32 | (U64)L(hs[3]) << 24
	         | (U64)L(hs[2]) << 16 | (U64)L(hs[1]) << 8 | (U64)L(hs[0]);
	for (hs_len -= ne_len; hs_len--; hw = hw << 8 | L(*--hs))
		if (hw == nw && !memcmp(hs + 8, ne + 8, ne_len - 8))
			return (void *)hs;
	return (hw == nw && !memcmp(hs + 8, ne + 8, ne_len - 8)) ? (void *)hs
	                                                         : NULL;
}

#else /* STRSTR */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


## include/internal/musl/twoway.h


### Macros


#### `JSTR_INTERNAL_MUSL_TWOWAY_STRUCT` (line 28)

- Kind: macro

- Definition:
```c
#	define JSTR_INTERNAL_MUSL_TWOWAY_STRUCT
```

- Existing comment:
```c
/* \brief Macro JSTR_INTERNAL_MUSL_TWOWAY_STRUCT. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_INTERNAL_MUSL_TWOWAY_STRUCT. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `CANON` (line 49)

- Kind: macro

- Definition:
```c
#	define CANON JSTR_INTERNAL_MUSL_CANON
```

- Planned Doxygen:
```c
/** \brief CANON. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `CANON` (line 51)

- Kind: macro

- Definition:
```c
#	define CANON(c) (c)
```

- Planned Doxygen:
```c
/** \brief CANON. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_INTERNAL_MUSL_CMP_FUNC` (line 55)

- Kind: macro

- Definition:
```c
#	define JSTR_INTERNAL_MUSL_CMP_FUNC memcmp
```

- Existing comment:
```c
/* \brief Macro JSTR_INTERNAL_MUSL_CMP_FUNC. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_INTERNAL_MUSL_CMP_FUNC. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `JSTR_INTERNAL_MUSL_FUNC_NAME` (line 59)

- Kind: macro

- Definition:
```c
#	define JSTR_INTERNAL_MUSL_FUNC_NAME jstr_internal_memmem_musl
```

- Existing comment:
```c
/* \brief Macro JSTR_INTERNAL_MUSL_FUNC_NAME. */
```

- Planned Doxygen:
```c
/** \brief Macro JSTR_INTERNAL_MUSL_FUNC_NAME. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `BITOP` (line 62)

- Kind: macro

- Definition:
```c
#define BITOP(a, b, op) ((a)[(size_t)(b) / (8 * sizeof *(a))] op(size_t) 1 << ((size_t)(b) % (8 * sizeof *(a))))
```

- Planned Doxygen:
```c
/** \brief BITOP. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


### Types


#### `needle_len` (line 30)

- Kind: type

- Definition:
```c
typedef struct jstr_internal_twoway_ty {
	size_t needle_len;
```

- Planned Doxygen:
```c
/** \brief needle_len. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


#### `struct _t` (line 33)

- Kind: struct

- Definition:
```c
		struct _t {
			size_t _shift[256];
			size_t _byteset[32 / sizeof(size_t)];
			size_t _suffix;
			size_t _global_period;
			size_t _memory0;
		} _t;
```

- Planned Doxygen:
```c
/** \brief struct _t. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.


### Functions


#### `jstr_strnlen` (line 143)

- Kind: function

- Definition:
```c
JSTR_FUNC_PURE
JSTR_ATTR_INLINE
static char *
JSTR_CONCAT(JSTR_INTERNAL_MUSL_FUNC_NAME, _exec)(const jstr_internal_twoway_ty *t, const unsigned char *hs
#ifndef JSTR_INTERNAL_MUSL_CHECK_EOL
                                         ,
                                         const size_t hs_len
#endif
                                         ,
                                         const unsigned char *ne
#ifndef JSTR_INTERNAL_MUSL_CHECK_EOL
                                         ,
                                         const size_t needle_len
#endif
                                         )
JSTR_NOEXCEPT
{
	JSTR_ASSERT_DEBUG(t->needle_len != (size_t)-1, "Trying to call jstr_*exec before compiling with jstr_*comp.");
	int c;
	size_t k;
	size_t memory = 0;
	/* Initialize end-of-haystack pointer. */
#ifdef JSTR_INTERNAL_MUSL_CHECK_EOL
	const unsigned char *end = hs + jstr_strnlen((const char *)hs, t->needle_len | 512);
#else
	const unsigned char *end = hs + hs_len;
	(void)needle_len;
#endif
	/* Search loop */
	for (;;) {
#ifdef JSTR_INTERNAL_MUSL_CHECK_EOL
		/* Update incremental end-of-haystack pointer. */
		if (jstr_unlikely(JSTR_DIFF(end, hs) < t->needle_len)) {
			/* Fast estimate for MAX(t->needle_len, 2048). */
			end += jstr_strnlen((const char *)end, t->needle_len | 2048);
			if (jstr_unlikely(JSTR_DIFF(end, hs) < t->needle_len))
				break;
		}
#else
		/* If remainder of haystack is shorter than needle, done. */
		if (jstr_unlikely(JSTR_DIFF(end, hs) < t->needle_len))
			break;
#endif
		/* Check last byte first; advance by shift on mismatch. */
		c = CANON(hs[t->needle_len - 1]);
		if (BITOP(t->u._t._byteset, c, &)) {
			k = t->needle_len - t->u._t._shift[c];
			if (k) {
				if (k < memory)
					k = memory;
				hs += k;
				memory = 0;
				continue;
			}
		} else {
			hs += t->needle_len;
			memory = 0;
			continue;
		}
		/* Compare right half. */
		for (k = JSTR_MAX(t->u._t._suffix + 1, memory); k < t->needle_len && CANON(ne[k]) == CANON(hs[k]); ++k) {}
		if (k < t->needle_len) {
			hs += k - t->u._t._suffix;
			memory = 0;
			continue;
		}
		/* Compare left half. */
		for (k = t->u._t._suffix + 1; k > memory && CANON(ne[k - 1]) == CANON(hs[k - 1]); --k) {}
		if (k <= memory)
			return (char *)hs;
		hs += t->u._t._global_period;
		memory = t->u._t._memory0;
	}
	return NULL;
}
```

- Planned Doxygen:
```c
/** \brief jstr_strnlen. */
```

- Analysis notes: Derived from existing code/comments; refine parameters, return values, and edge cases before include edits.
