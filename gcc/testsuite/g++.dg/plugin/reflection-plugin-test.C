// Test the plugin event PLUGIN_REFLECTION: one event for each
// reflect-expression, and one for each splice-specifier that the front end
// resolves, at parse time or at the instantiation of a template.
// { dg-do compile }
// { dg-options "-std=c++26 -freflection" }

namespace tracked_ns
{
  int tracked_var = 1;
  struct tracked_type { int tracked_field = 0; };
  int tracked_fn ();
}

constexpr auto reflected_ns = ^^tracked_ns; // { dg-warning "reflection of namespace 'tracked_ns'" }
constexpr auto reflected_type = ^^tracked_ns::tracked_type; // { dg-warning "reflection of type 'tracked_type'" }
constexpr auto reflected_fn = ^^tracked_ns::tracked_fn; // { dg-warning "reflection of function 'tracked_fn'" }
int spliced = [: ^^tracked_ns::tracked_var :]; // { dg-warning "reflection of variable 'tracked_var'" }
// { dg-warning "splice of variable 'tracked_var'" "" { target *-*-* } .-1 }
typename [: ^^tracked_ns::tracked_type :] object {}; // { dg-warning "reflection of type 'tracked_type'" }
// { dg-warning "splice of type 'tracked_type'" "" { target *-*-* } .-1 }
int member = object.[: ^^tracked_ns::tracked_type::tracked_field :]; // { dg-warning "reflection of data member 'tracked_field'" }
// { dg-warning "splice of data member 'tracked_field'" "" { target *-*-* } .-1 }

template <auto R>
int
pattern ()
{
  return [: R :]; // { dg-warning "splice of variable 'tracked_var'" }
}

int instantiated = pattern<^^tracked_ns::tracked_var> (); // { dg-warning "reflection of variable 'tracked_var'" }
