// { dg-do compile { target c++26 } }
// { dg-additional-options "-freflection" }
// The fields of the captures of a closure are members-of-eligible, so
// nonstatic_data_members_of gives one member for each capture.

#include <meta>

using namespace std::meta;

constexpr access_context uctx = access_context::unchecked ();

consteval std::size_t
count_fields (info closure)
{
  return nonstatic_data_members_of (closure, uctx).size ();
}

consteval info
field_type (info closure, std::size_t index)
{
  return type_of (nonstatic_data_members_of (closure, uctx)[index]);
}

consteval bool
has_call_operator (info closure)
{
  for (info member : members_of (closure, uctx))
    if (is_function (member) && is_operator_function (member))
      return true;
  return false;
}

void
captures ()
{
  int a = 1;
  long b = 2;
  int &r = a;

  auto none = [] { return 0; };
  static_assert (count_fields (^^decltype (none)) == 0);
  static_assert (is_empty_type (^^decltype (none)));

  auto by_copy = [a] { return a; };
  static_assert (count_fields (^^decltype (by_copy)) == 1);
  static_assert (field_type (^^decltype (by_copy), 0) == ^^int);
  static_assert (identifier_of (nonstatic_data_members_of (^^decltype (by_copy), uctx)[0]) == "__a");

  auto by_reference = [&b] { return b; };
  static_assert (field_type (^^decltype (by_reference), 0) == ^^long &);

  auto reference_by_copy = [r] { return r; };
  static_assert (field_type (^^decltype (reference_by_copy), 0) == ^^int);

  auto two = [a, &b] { return a + b; };
  static_assert (count_fields (^^decltype (two)) == 2);

  auto init = [c = 3.0] { return c; };
  static_assert (field_type (^^decltype (init), 0) == ^^double);

  auto implicit = [=] { return a + b; };
  static_assert (count_fields (^^decltype (implicit)) == 2);

  /* The call operator stays a member of the closure.  */
  static_assert (has_call_operator (^^decltype (by_copy)));

  /* Only an unchecked access context shows the fields: a query with the
     access of this scope does not show them, and no checked access context
     reaches a field.  */
  static_assert (nonstatic_data_members_of (^^decltype (two),
					    access_context::current ()).size ()
		 == 0);
  static_assert (!is_accessible (nonstatic_data_members_of (^^decltype (two),
							    uctx)[0],
				 access_context::current ()));
  static_assert (!is_accessible (nonstatic_data_members_of (^^decltype (two),
							    uctx)[1],
				 access_context::unprivileged ()));
}

struct S
{
  int v = 0;
  auto pointer () { return [this] { return v; }; }
  auto copy () { return [*this] { return v; }; }
};

static_assert (count_fields (^^decltype (S {}.pointer ())) == 1);
static_assert (field_type (^^decltype (S {}.pointer ()), 0) == ^^S *);
static_assert (identifier_of (nonstatic_data_members_of (^^decltype (S {}.pointer ()), uctx)[0])
	       == "__this");
static_assert (field_type (^^decltype (S {}.copy ()), 0) == ^^S);

template <typename... T>
auto
pack (T... values)
{
  return [values...] { return sizeof... (values); };
}

static_assert (count_fields (^^decltype (pack (1, 2L, 3.0))) == 3);
static_assert (field_type (^^decltype (pack (1, 2L, 3.0)), 1) == ^^long);

/* A closure keeps the error of has_inaccessible_nonstatic_data_members.  */
consteval bool
refuses_closure ()
{
  auto closure = [] {};
  try
    {
      (void) has_inaccessible_nonstatic_data_members (^^decltype (closure),
						      access_context::current ());
    }
  catch (std::meta::exception &)
    {
      return true;
    }
  return false;
}

static_assert (refuses_closure ());
