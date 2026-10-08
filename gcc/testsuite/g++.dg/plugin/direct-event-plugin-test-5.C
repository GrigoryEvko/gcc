// Test the direct events PLUGIN_NAME_USE and PLUGIN_MEMBER_ACCESS after the
// only plugin that reads them removes its callbacks: GCC calls no callback.
// { dg-do compile }
// { dg-options "-fplugin-arg-direct_event_plugin-only-first -fplugin-arg-direct_event_plugin-unregister=first" }

namespace tracked_ns
{
  struct tracked_type { int tracked_member = 0; };
  constexpr int tracked_value = 1;
}

int
use (tracked_ns::tracked_type object) // { dg-bogus "use of" }
{
  return object.tracked_member // { dg-bogus "access to" }
	 + tracked_ns::tracked_value; // { dg-bogus "use of" }
}
