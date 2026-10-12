// Test the plugin event PLUGIN_FOLDED_INITIALIZER: one event for each
// initializer that the front end replaces with its folded value, at each of
// the four places, also at the instantiation of a template, and no event for
// an initializer that stays.
// { dg-do compile }
// { dg-options "-std=c++20" }

struct tracked_token
{
  constexpr tracked_token () noexcept = default;
  constexpr tracked_token (tracked_token &&) noexcept {}
};

struct tracked_holder { tracked_token held; };

struct tracked_owner
{
  constexpr explicit tracked_owner (tracked_token &&token) noexcept
    : held (static_cast<tracked_token &&> (token)) {}
  tracked_token held;
};

constexpr tracked_token
tracked_pass (tracked_token &&token) noexcept
{
  return static_cast<tracked_token &&> (token);
}

int runtime_value ();

int
use ()
{
  tracked_token token;
  tracked_token back = tracked_pass (static_cast<tracked_token &&> (token)); // { dg-warning "folded initializer of variable 'back': target_expr to constructor" }
  tracked_holder holder { static_cast<tracked_token &&> (back) }; // { dg-warning "folded element: target_expr to constructor" }
  tracked_owner owner (static_cast<tracked_token &&> (holder.held)); // { dg-warning "folded constructor call for 'owner': call_expr to constructor" }
  tracked_token both[1] { static_cast<tracked_token &&> (owner.held) }; // { dg-warning "folded array element: expr_stmt to constructor" }
  int kept = runtime_value ();
  return kept;
}

template <class T>
void
pattern ()
{
  T value;
  T moved = tracked_pass (static_cast<T &&> (value)); // { dg-warning "folded initializer of variable 'moved': target_expr to constructor" }
}

template void pattern<tracked_token> ();
