// Test the direct events PLUGIN_NAME_USE and PLUGIN_MEMBER_ACCESS with the
// callbacks of two plugins: GCC calls each callback for each event.
// { dg-do compile }

namespace tracked_ns
{
  struct tracked_type { int tracked_member = 0; };
  constexpr int tracked_value = 1;
}

int
use (tracked_ns::tracked_type object) // { dg-warning "first: use of 'tracked_ns'" }
// { dg-warning "second: use of 'tracked_ns'" "" { target *-*-* } .-1 }
// { dg-warning "first: use of 'tracked_type'" "" { target *-*-* } .-2 }
// { dg-warning "second: use of 'tracked_type'" "" { target *-*-* } .-3 }
{
  return object.tracked_member // { dg-warning "first: access to 'tracked_member'" }
  // { dg-warning "second: access to 'tracked_member'" "" { target *-*-* } .-1 }
	 + tracked_ns::tracked_value; // { dg-warning "first: use of 'tracked_ns'" }
  // { dg-warning "second: use of 'tracked_ns'" "" { target *-*-* } .-1 }
  // { dg-warning "first: use of 'tracked_value'" "" { target *-*-* } .-2 }
  // { dg-warning "second: use of 'tracked_value'" "" { target *-*-* } .-3 }
}
