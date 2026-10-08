// Test the plugin event PLUGIN_NAME_USE: one event for each name that the
// parser resolves, also in a constant initializer, a static_assert, a
// template argument, an unevaluated operand and a macro, and no event for a
// member after "." or for the instantiation of a template.
// { dg-do compile }
// { dg-options "-std=c++20" }

namespace tracked_ns
{
  constexpr int tracked_value = 1;
  consteval int tracked_door () { return 2; }
  struct tracked_type { int tracked_member = 0; };
  template <class T> struct tracked_box {};
}

constexpr int folded = tracked_ns::tracked_value; // { dg-warning "use of namespace 'tracked_ns'" }
// { dg-warning "use of variable 'tracked_value'" "" { target *-*-* } .-1 }
static_assert (tracked_ns::tracked_door () == 2); // { dg-warning "use of namespace 'tracked_ns'" }
// { dg-warning "use of function 'tracked_door'" "" { target *-*-* } .-1 }
tracked_ns::tracked_box<tracked_ns::tracked_type> boxed; // { dg-warning "use of namespace 'tracked_ns'" }
// { dg-warning "use of template 'tracked_box'" "" { target *-*-* } .-1 }
// { dg-warning "use of type 'tracked_type'" "" { target *-*-* } .-2 }
unsigned long size = sizeof (tracked_ns::tracked_type); // { dg-warning "use of namespace 'tracked_ns'" }
// { dg-warning "use of type 'tracked_type'" "" { target *-*-* } .-1 }
decltype (tracked_ns::tracked_value) typed = 0; // { dg-warning "use of namespace 'tracked_ns'" }
// { dg-warning "use of variable 'tracked_value'" "" { target *-*-* } .-1 }
bool checked = noexcept (tracked_ns::tracked_door ()); // { dg-warning "use of namespace 'tracked_ns'" }
// { dg-warning "use of function 'tracked_door'" "" { target *-*-* } .-1 }
template <class T>
concept probe = requires { tracked_ns::tracked_door (); }; // { dg-warning "use of namespace 'tracked_ns'" }
// { dg-warning "use of function 'tracked_door'" "" { target *-*-* } .-1 }
int member = tracked_ns::tracked_type {}.tracked_member; // { dg-warning "use of namespace 'tracked_ns'" }
// { dg-warning "use of type 'tracked_type'" "" { target *-*-* } .-1 }
struct derived : tracked_ns::tracked_type {}; // { dg-warning "use of namespace 'tracked_ns'" }
// { dg-warning "use of type 'tracked_type'" "" { target *-*-* } .-1 }

using namespace tracked_ns; // { dg-warning "use of namespace 'tracked_ns'" }
int unqualified = tracked_value; // { dg-warning "use of variable 'tracked_value'" }

#define TRACKED_USE tracked_ns::tracked_value
int expanded = TRACKED_USE; // { dg-warning "use of namespace 'tracked_ns'" }
// { dg-warning "use of variable 'tracked_value'" "" { target *-*-* } .-1 }

template <class T>
int
pattern ()
{
  return tracked_value; // { dg-warning "use of variable 'tracked_value'" }
}

int instantiated = pattern<int> ();
