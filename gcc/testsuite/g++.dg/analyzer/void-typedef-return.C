// A function whose return type is a typedef of void, or a dependent type that
// is void, has no return value.  The analyzer must not read its RESULT_DECL as
// an uninitialized value when it pops the frame.
// { dg-do compile { target c++11 } }

typedef void nothing;

template <typename T> struct type_of { typedef T type; };

struct slot { int value; };

nothing bump (slot &s)
{
  s.value += 1;
} // { dg-bogus "use of uninitialized value" }

nothing bump_with_return (slot &s)
{
  s.value += 1;
  return;
} // { dg-bogus "use of uninitialized value" }

template <typename Body>
typename type_of<void>::type door (slot &s, Body body)
{
  return body (s);
} // { dg-bogus "use of uninitialized value" }

void add_one (slot &s) { s.value += 1; }

int main ()
{
  slot s = { 0 };
  bump (s);
  bump_with_return (s);
  door (s, add_one);
  return s.value;
}
