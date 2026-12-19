// Constant evaluation of __builtin_memchr must not count an offset in its
// first argument twice.  In C++26 the cast from void * is a constant
// expression, so the result can be used.  The front end also tries to fold a
// call with constant arguments outside a manifest constant evaluation, where
// __builtin_is_constant_evaluated is false, so the library search functions
// reach __builtin_memchr in a fold at -O2.
// { dg-do run { target c++26 } }
// { dg-options "-O2" }

#include <algorithm>
#include <string_view>

typedef decltype (sizeof (0)) size_t;

constexpr long
memchr_offset (const char *p, size_t n)
{
  const void *q = __builtin_memchr (p, ',', n);
  return q ? static_cast<const char *> (q) - p : -1;
}

constexpr const char a[] = "0,1,2,3";

static_assert (memchr_offset ("0,1,2,3" + 2, 5) == 1);
static_assert (memchr_offset (a + 2, 5) == 1);
static_assert (memchr_offset (&a[2], 5) == 1);
static_assert (memchr_offset (a, 7) == 1);
static_assert (static_cast<const char *> (__builtin_memchr ("0,1,2,3" + 2, ',', 5))[1] == '2');
static_assert (static_cast<const char *> (__builtin_memchr (a + 2, ',', 5)) == a + 3);
static_assert (std::string_view ("0,1,2,3").find (',', 2) == 3);
static_assert (std::string_view ("0,1,2,3").substr (2).find (',') == 1);

// Outside a manifest constant evaluation this takes the __builtin_memchr
// branch.
constexpr const char *
find_comma (const char *p, size_t n)
{
  if (__builtin_is_constant_evaluated ())
    {
      for (; n; ++p, --n)
	if (*p == ',')
	  return p;
      return nullptr;
    }
  return static_cast<const char *> (__builtin_memchr (p, ',', n));
}

constexpr long
find_comma_offset (const char *p)
{
  const char *q = find_comma (p, 5);
  return q ? q - p : -1;
}

constexpr size_t
view_find (std::string_view s, size_t pos)
{
  return s.find (',', pos);
}

constexpr size_t
std_find (const char *p)
{
  return std::find (p, p + 5, ',') - p;
}

int
main ()
{
  if (find_comma_offset ("0,1,2,3" + 2) != 1)
    __builtin_abort ();
  if (view_find ("0,1,2,3", 2) != 3)
    __builtin_abort ();
  if (view_find (std::string_view ("0,1,2,3").substr (2), 0) != 1)
    __builtin_abort ();
  if (std::string_view ("0,1,2,3").find (',', 2) != 3)
    __builtin_abort ();
  if (std_find ("0,1,2,3" + 2) != 1)
    __builtin_abort ();
}
