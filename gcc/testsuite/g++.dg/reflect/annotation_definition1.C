// { dg-do compile { target c++26 } }
// { dg-additional-options "-freflection -fannotations-on-definition-only" }
// With -fannotations-on-definition-only, an annotation on a declaration of a
// class or enumeration that is not its definition is an error, before and
// after the definition.

struct A { int v; };

struct [[=A{1}]] C1;			// { dg-error "annotation on a declaration of 'C1' that is not its definition" }
struct [[=A{2}]] C1;			// { dg-error "annotation on a declaration of 'C1' that is not its definition" }
struct C1 {};
struct [[=A{3}]] C1;			// { dg-error "annotation on a declaration of 'C1' that is not its definition" }

class [[=A{1}]] K1;			// { dg-error "annotation on a declaration of 'K1' that is not its definition" }
class K1 {};

union [[=A{1}]] U1;			// { dg-error "annotation on a declaration of 'U1' that is not its definition" }
union U1 { int i; };

template <typename T>
struct [[=A{1}]] T1;			// { dg-error "annotation on a declaration of 'T1<T>' that is not its definition" }
template <typename T>
struct T1 {};
template <typename T>
struct [[=A{2}]] T1;			// { dg-error "annotation on a declaration of 'T1<T>' that is not its definition" }

template <typename T>
struct S1 {};
template <>
struct [[=A{1}]] S1<int>;		// { dg-error "annotation on a declaration of 'S1<int>' that is not its definition" }
template <>
struct S1<int> {};
template <>
struct [[=A{2}]] S1<int>;		// { dg-error "annotation on a declaration of 'S1<int>' that is not its definition" }
template <>
struct [[=A{3}]] S1<char>;		// { dg-error "annotation on a declaration of 'S1<char>' that is not its definition" }

template <typename T>
struct [[=A{1}]] S1<T *>;		// { dg-error "annotation on a declaration of 'S1<T\\*>' that is not its definition" }
template <typename T>
struct S1<T *> {};
template <typename T>
struct [[=A{2}]] S1<T *>;		// { dg-error "annotation on a declaration of 'S1<T\\*>' that is not its definition" }

template struct [[=A{1}]] S1<long>;	// { dg-error "annotation on an explicit instantiation of 'S1<long int>'" }
extern template struct [[=A{1}]] S1<short>; // { dg-error "annotation on an explicit instantiation of 'S1<short int>'" }

enum class [[=A{1}]] E1 : int;		// { dg-error "annotation on a declaration of 'E1' that is not its definition" }
enum class E1 : int { a };
enum class [[=A{2}]] E1 : int;		// { dg-error "annotation on a declaration of 'E1' that is not its definition" }
enum [[=A{1}]] E2 : int;		// { dg-error "annotation on a declaration of 'E2' that is not its definition" }
enum E2 : int { b };

struct F
{
  friend struct [[=A{1}]] P1;		// { dg-error "annotation on a declaration of 'P1' that is not its definition" }
  template <typename T>
  friend struct [[=A{1}]] P2;		// { dg-error "annotation on a declaration of 'P2<T>' that is not its definition" }
  struct [[=A{1}]] N1;			// { dg-error "annotation on a declaration of 'F::N1' that is not its definition" }
  template <typename T>
  struct [[=A{1}]] N2;			// { dg-error "annotation on a declaration of 'F::N2<T>' that is not its definition" }
};
struct P1 {};
struct F::N1 {};
template <typename T>
struct F::N2 {};

struct [[=A{1}]] P3 *p3;		// { dg-error "annotation on a declaration of 'P3' that is not its definition" }
void g (struct [[=A{1}]] P4 *);		// { dg-error "annotation on a declaration of 'P4' that is not its definition" }
typedef struct [[=A{1}]] P5 P5_t;	// { dg-error "annotation on a declaration of 'P5' that is not its definition" }
template <typename T>
struct H {};
H<struct [[=A{1}]] P6> *h;		// { dg-error "annotation on a declaration of 'P6' that is not its definition" }

[[=A{1}]] struct P7;			// { dg-error "annotation on a declaration of 'P7' that is not its definition" }
struct P8 [[=A{1}]];			// { dg-error "annotation on a declaration of 'P8' that is not its definition" }

void
local ()
{
  struct [[=A{1}]] L;			// { dg-error "annotation on a declaration of 'local\\(\\)::L' that is not its definition" }
  struct L {};
}
