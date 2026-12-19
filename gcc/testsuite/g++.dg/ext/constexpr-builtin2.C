// Constant evaluation of a string built-in that returns a pointer into its
// first argument must not count an offset in that argument twice.
// { dg-do compile { target c++11 } }

typedef decltype (sizeof (0)) size_t;

constexpr const void *fmemchr (const char *p, int c, size_t n) { return __builtin_memchr (p, c, n); }
constexpr const char *fstrchr (const char *p, int c) { return __builtin_strchr (p, c); }
constexpr const char *fstrrchr (const char *p, int c) { return __builtin_strrchr (p, c); }
constexpr const char *fstrstr (const char *p, const char *q) { return __builtin_strstr (p, q); }
constexpr const char *findex (const char *p, int c) { return __builtin_index (p, c); }
constexpr const char *frindex (const char *p, int c) { return __builtin_rindex (p, c); }
constexpr const char *fstrpbrk (const char *p, const char *q) { return __builtin_strpbrk (p, q); }
constexpr long strchr_offset (const char *p) { return __builtin_strchr (p, ',') - p; }
constexpr long strrchr_offset (const char *p) { return __builtin_strrchr (p, ',') - p; }
constexpr long strstr_offset (const char *p) { return __builtin_strstr (p, ",2") - p; }

constexpr const char a[] = "0,1,2,3";

// A pointer into a constexpr array.
static_assert (fmemchr (a + 2, ',', 5) == a + 3, "");
static_assert (fstrchr (a + 2, ',') == a + 3, "");
static_assert (fstrrchr (a + 2, ',') == a + 5, "");
static_assert (fstrstr (a + 2, ",2") == a + 3, "");
static_assert (findex (a + 2, ',') == a + 3, "");
static_assert (frindex (a + 2, ',') == a + 5, "");
static_assert (fstrpbrk (a + 2, ",") == a + 3, "");
static_assert (fmemchr (&a[2], ',', 5) == a + 3, "");
static_assert (fstrchr (&a[2], ',') == a + 3, "");
static_assert (fstrrchr (&a[2], ',') == a + 5, "");
static_assert (fstrstr (&a[2], ",2") == a + 3, "");
static_assert (strchr_offset (a + 2) == 1, "");
static_assert (strrchr_offset (a + 2) == 3, "");
static_assert (strstr_offset (a + 2) == 1, "");

// The built-ins called directly.
static_assert (__builtin_memchr (a + 2, ',', 5) == a + 3, "");
static_assert (__builtin_strchr (a + 2, ',') == a + 3, "");
static_assert (__builtin_strrchr (a + 2, ',') == a + 5, "");
static_assert (__builtin_strstr (a + 2, ",2") == a + 3, "");

// A match at the offset pointer itself, and no match.
static_assert (fmemchr (a + 2, '1', 5) == a + 2, "");
static_assert (fstrchr (a + 2, '1') == a + 2, "");
static_assert (fstrstr (a + 2, "") == a + 2, "");
static_assert (fmemchr (a + 2, ',', 1) == nullptr, "");
static_assert (fstrchr (a + 2, '0') == nullptr, "");

// No offset: the argument is replaced with the STRING_CST of the array.
static_assert (fmemchr (a, ',', 7) == a + 1, "");
static_assert (fstrchr (a, ',') == a + 1, "");
static_assert (fstrrchr (a, ',') == a + 5, "");
static_assert (fstrstr (a, ",2") == a + 3, "");

// A pointer into a string literal.
static_assert (strchr_offset ("0,1,2,3" + 2) == 1, "");
static_assert (strrchr_offset ("0,1,2,3" + 2) == 3, "");
static_assert (strstr_offset ("0,1,2,3" + 2) == 1, "");
static_assert (fstrchr ("0,1,2,3" + 2, ',')[1] == '2', "");
static_assert (fstrrchr ("0,1,2,3" + 2, ',')[1] == '3', "");
static_assert (fstrstr ("0,1,2,3" + 2, ",2")[1] == '2', "");
static_assert (__builtin_strchr ("0,1,2,3" + 2, ',')[1] == '2', "");
static_assert (__builtin_strchr (&"0,1,2,3"[2], ',')[1] == '2', "");
