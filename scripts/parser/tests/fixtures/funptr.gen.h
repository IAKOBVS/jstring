JSTR_FUNC_VOID
void
jstr_cbconst(void (*const cb)(char *x, size_t n), char *s, size_t *sz)
{
	cb(s, sz);
}

JSTR_FUNC_VOID
void
jstr_cbptr(void (**cb)(char *x, size_t n), char *s, size_t *sz)
{
	(*cb)(s, sz);
}
