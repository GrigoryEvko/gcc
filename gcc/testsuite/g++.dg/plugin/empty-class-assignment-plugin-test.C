// Test the plugin event PLUGIN_EMPTY_CLASS_ASSIGNMENT: one event for each
// trivial assignment of an empty class, also in a condition and at the
// instantiation of a template, and no event for a class that is not empty or
// for an assignment operator that the user provides.
// { dg-do compile }

struct tracked_empty {};
struct tracked_full { int value; };
struct tracked_user
{
  tracked_user &operator= (const tracked_user &) { return *this; }
};

tracked_empty make_empty ();

bool
use (tracked_empty first, tracked_full full, tracked_full other,
     tracked_user user, tracked_user user_other)
{
  first = make_empty (); // { dg-warning "assignment to 'first' of the empty class 'tracked_empty'" }
  bool done = ((first = tracked_empty ()), true); // { dg-warning "assignment to 'first' of the empty class 'tracked_empty'" }
  full = other;
  user = user_other;
  return done;
}

template <class T>
void
pattern (T target, T source)
{
  target = source; // { dg-warning "assignment to 'target' of the empty class 'tracked_empty'" }
}

template void pattern<tracked_empty> (tracked_empty, tracked_empty);
