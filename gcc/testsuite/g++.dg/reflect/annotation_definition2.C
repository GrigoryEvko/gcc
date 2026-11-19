// { dg-do compile { target c++26 } }
// { dg-additional-options "-freflection -fannotations-on-definition-only" }
// With -fannotations-on-definition-only, an annotation on the definition of a
// class or enumeration counts.  The option does not change an annotation on a
// function, a variable, a data member, a parameter, a namespace or a type
// alias, nor an attribute that is not an annotation.

#include <meta>

struct A { int v; };

consteval std::size_t
count (std::meta::info r)
{
  return std::meta::annotations_of (r).size ();
}

struct C1;
struct [[=A{1}]] C1 {};
static_assert (count (^^C1) == 1);

struct [[=A{1}, =A{2}]] C2 {} c2;
static_assert (count (^^C2) == 2);

typedef struct [[=A{1}]] C3 {} C3_t;
static_assert (count (^^C3) == 1);

class [[=A{1}]] K1 {};
static_assert (count (^^K1) == 1);

union U1;
union [[=A{1}]] U1 { int i; };
static_assert (count (^^U1) == 1);

template <typename T>
struct T1;
template <typename T>
struct [[=A{1}]] T1 {};
static_assert (count (^^T1<int>) == 1);

template <typename T>
struct S1 {};
template <>
struct S1<int>;
template <>
struct [[=A{1}]] S1<int> {};
static_assert (count (^^S1<int>) == 1);
template <typename T>
struct S1<T *>;
template <typename T>
struct [[=A{1}]] S1<T *> {};
static_assert (count (^^S1<int *>) == 1);
static_assert (count (^^S1<long>) == 0);
template struct S1<char>;
extern template struct S1<short>;

enum class E1 : int;
enum class [[=A{1}]] E1 : int { a };
static_assert (count (^^E1) == 1);
enum [[=A{1}]] E2 { b };
static_assert (count (^^E2) == 1);
enum E3 : int;
enum [[=A{1}]] E3 : int { c };
static_assert (count (^^E3) == 1);

struct O
{
  struct I;
  template <typename T>
  struct J;
  struct [[=A{1}]] K {};
};
struct [[=A{1}]] O::I {};
template <typename T>
struct [[=A{1}]] O::J {};
static_assert (count (^^O::I) == 1);
static_assert (count (^^O::J<int>) == 1);
static_assert (count (^^O::K) == 1);

/* An attribute that is not an annotation keeps its effect on a declaration
   that is not the definition.  */
struct [[deprecated]] D1;
struct D1 {};
D1 *d1;					// { dg-warning "'D1' is deprecated" }
enum class [[deprecated]] D2 : int;
enum class D2 : int { d };
D2 *d2;					// { dg-warning "'D2' is deprecated" }

/* The definition of an enumeration after an opaque declaration carries
   its annotations, in their order, and so does each variant of the type
   that a use before the definition made.  */
enum class E4 : int;
void use_e4 (const E4 &);
enum class [[=A{4}, =A{5}]] E4 : int { e };
static_assert (count (^^E4) == 2);
static_assert ([: std::meta::constant_of (std::meta::annotations_of (^^E4)[0]) :].v == 4);
static_assert ([: std::meta::constant_of (std::meta::annotations_of (^^E4)[1]) :].v == 5);
static_assert (count (^^const E4) == 2);

/* Functions, variables, data members, parameters, namespaces and type
   aliases keep each annotation of each declaration.  */
[[=A{1}]] void f1 ();
void f1 () {}
static_assert (count (^^f1) == 1);

[[=A{1}]] extern int v1;
int v1;
static_assert (count (^^v1) == 1);

struct M
{
  [[=A{1}]] void m ();
  [[=A{1}]] static int s;
  [[=A{1}]] int d;
};
void M::m () {}
int M::s;
static_assert (count (^^M::m) == 1);
static_assert (count (^^M::s) == 1);
static_assert (count (^^M::d) == 1);

void p1 ([[=A{1}]] int);
void p1 (int) {}
static_assert (count (std::meta::parameters_of (^^p1)[0]) == 1);

namespace N1 {}
namespace [[=A{1}]] N1 {}
static_assert (count (^^N1) == 1);

using Al = C1;
using Al [[=A{1}]] = C1;
static_assert (count (^^Al) == 1);

void
local ()
{
  struct L;
  struct [[=A{1}]] L {};
  static_assert (count (^^L) == 1);
}
