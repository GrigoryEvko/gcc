// Test the direct events PLUGIN_NAME_USE and PLUGIN_MEMBER_ACCESS after the
// plugin that registered last removes its callbacks: GCC calls the callback
// of the other plugin, with its user data.
// { dg-do compile }
// { dg-options "-fplugin-arg-direct_event_plugin-unregister=second" }

namespace tracked_ns
{
  struct tracked_type { int tracked_member = 0; };
  constexpr int tracked_value = 1;
}

int
use (tracked_ns::tracked_type object) // { dg-warning "first: use of 'tracked_ns'" }
// { dg-warning "first: use of 'tracked_type'" "" { target *-*-* } .-1 }
{
  return object.tracked_member // { dg-warning "first: access to 'tracked_member'" }
	 + tracked_ns::tracked_value; // { dg-warning "first: use of 'tracked_ns'" }
  // { dg-warning "first: use of 'tracked_value'" "" { target *-*-* } .-1 }
}
