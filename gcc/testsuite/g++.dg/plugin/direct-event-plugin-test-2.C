// Test the direct events PLUGIN_NAME_USE and PLUGIN_MEMBER_ACCESS after one
// of two plugins removes its callbacks: GCC calls the other callback only.
// { dg-do compile }
// { dg-options "-fplugin-arg-direct_event_plugin-unregister=first" }

namespace tracked_ns
{
  struct tracked_type { int tracked_member = 0; };
  constexpr int tracked_value = 1;
}

int
use (tracked_ns::tracked_type object) // { dg-warning "second: use of 'tracked_ns'" }
// { dg-warning "second: use of 'tracked_type'" "" { target *-*-* } .-1 }
{
  return object.tracked_member // { dg-warning "second: access to 'tracked_member'" }
	 + tracked_ns::tracked_value; // { dg-warning "second: use of 'tracked_ns'" }
  // { dg-warning "second: use of 'tracked_value'" "" { target *-*-* } .-1 }
}
