/* Byte-accurate CBMC model of the AVX2/bit primitives used by
 * include/internal/simd.h, shadowing the system <immintrin.h> via -I.
 *
 * Why: CBMC 6.11 has no body for the x86 builtins GCC's headers expand to
 * (__builtin_ia32_pmovmskb256, __builtin_ia32_tzcnt_u32, ...), which it
 * reports as hard failures. The helper source is still the real, unmodified
 * simd.h; only the instruction primitives are modeled here, exactly at the
 * byte level (cmpeq sets 0xFF lanes, movemask takes bit 7 of each lane,
 * add/sub wrap per byte, cmpgt is signed).
 *
 * The aligned load/store models assert the ISA alignment precondition, so a
 * helper that failed to align its address would be caught.
 */
#ifndef JSTR_PROOF_MODEL_IMMINTRIN_H
#define JSTR_PROOF_MODEL_IMMINTRIN_H

#include "../cprover_stubs.h"
#include <stdint.h>

typedef struct {
	unsigned char b[32];
} __m256i;

static inline __m256i
_mm256_load_si256(const __m256i *p)
{
	__CPROVER_assert(((uintptr_t)p & 31u) == 0, "aligned 32-byte load address");
	return *p;
}

static inline __m256i
_mm256_loadu_si256(const __m256i *p)
{
	return *p;
}

static inline void
_mm256_store_si256(__m256i *p, __m256i v)
{
	__CPROVER_assert(((uintptr_t)p & 31u) == 0, "aligned 32-byte store address");
	*p = v;
}

static inline void
_mm256_storeu_si256(__m256i *p, __m256i v)
{
	*p = v;
}

static inline __m256i
_mm256_setzero_si256(void)
{
	__m256i r;
	for (int i = 0; i < 32; ++i)
		r.b[i] = 0;
	return r;
}

static inline __m256i
_mm256_set1_epi8(char c)
{
	__m256i r;
	for (int i = 0; i < 32; ++i)
		r.b[i] = (unsigned char)c;
	return r;
}

static inline __m256i
_mm256_cmpeq_epi8(__m256i a, __m256i b)
{
	__m256i r;
	for (int i = 0; i < 32; ++i)
		r.b[i] = a.b[i] == b.b[i] ? 0xFF : 0x00;
	return r;
}

static inline __m256i
_mm256_cmpgt_epi8(__m256i a, __m256i b)
{
	__m256i r;
	for (int i = 0; i < 32; ++i)
		r.b[i] = (signed char)a.b[i] > (signed char)b.b[i] ? 0xFF : 0x00;
	return r;
}

static inline __m256i
_mm256_and_si256(__m256i a, __m256i b)
{
	__m256i r;
	for (int i = 0; i < 32; ++i)
		r.b[i] = a.b[i] & b.b[i];
	return r;
}

static inline __m256i
_mm256_add_epi8(__m256i a, __m256i b)
{
	__m256i r;
	for (int i = 0; i < 32; ++i)
		r.b[i] = (unsigned char)(a.b[i] + b.b[i]);
	return r;
}

static inline __m256i
_mm256_sub_epi8(__m256i a, __m256i b)
{
	__m256i r;
	for (int i = 0; i < 32; ++i)
		r.b[i] = (unsigned char)(a.b[i] - b.b[i]);
	return r;
}

static inline int
_mm256_movemask_epi8(__m256i a)
{
	unsigned int m = 0;
	for (int i = 0; i < 32; ++i)
		m |= (unsigned int)(a.b[i] >> 7) << i;
	return (int)m;
}

static inline uint32_t
_tzcnt_u32(uint32_t x)
{
	uint32_t r = 0;
	if (!x)
		return 32;
	while (!(x & 1u)) {
		x >>= 1;
		++r;
	}
	return r;
}

static inline uint32_t
_lzcnt_u32(uint32_t x)
{
	uint32_t r = 0;
	if (!x)
		return 32;
	while (!(x & 0x80000000u)) {
		x <<= 1;
		++r;
	}
	return r;
}

static inline uint32_t
_blsr_u32(uint32_t x)
{
	return x & (x - 1u);
}

static inline uint32_t
_mm_popcnt_u32(uint32_t x)
{
	uint32_t r = 0;
	while (x) {
		r += x & 1u;
		x >>= 1;
	}
	return r;
}

#endif /* JSTR_PROOF_MODEL_IMMINTRIN_H */
