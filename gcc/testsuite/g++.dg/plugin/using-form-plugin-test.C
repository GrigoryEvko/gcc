// Test the plugin event PLUGIN_USING_FORM: one event for each
// using-declaration, using-directive, namespace alias and alias declaration,
// at each scope, also in a macro, and one event for each name of a list.
// { dg-do compile }
// { dg-options "-std=c++20" }

namespace tracked_ns
{
  int tracked_fn ();
  int tracked_fn (int);
  struct tracked_base { void member (); };
}

using tracked_ns::tracked_fn; // { dg-warning "using-declaration of 'tracked_fn': target overload at namespace scope" }
using namespace tracked_ns; // { dg-warning "using-directive of namespace 'tracked_ns' at namespace scope" }
namespace tracked_alias = tracked_ns; // { dg-warning "namespace alias 'tracked_alias' of 'tracked_ns' at namespace scope" }
using tracked_type = tracked_ns::tracked_base; // { dg-warning "alias declaration 'tracked_type' of 'tracked_ns::tracked_base' at namespace scope" }
template <class T>
using tracked_pointer = T *; // { dg-warning "alias declaration 'tracked_pointer' of 'T.' at namespace scope" }

struct derived : tracked_ns::tracked_base
{
  using tracked_ns::tracked_base::member; // { dg-warning "using-declaration of 'member': target function_decl in a class" }
  using member_type = int; // { dg-warning "alias declaration 'member_type' of 'int' in a class" }
};

void
block ()
{
  using tracked_ns::tracked_fn; // { dg-warning "using-declaration of 'tracked_fn': target overload in a block" }
  using namespace tracked_ns; // { dg-warning "using-directive of namespace 'tracked_ns' in a block" }
  namespace local_alias = tracked_ns; // { dg-warning "namespace alias 'local_alias' of 'tracked_ns' in a block" }
  using local_type = int; // { dg-warning "alias declaration 'local_type' of 'int' in a block" }
}

#define USE_TRACKED using namespace tracked_ns;
USE_TRACKED // { dg-warning "using-directive of namespace 'tracked_ns' at namespace scope" }

using tracked_ns::tracked_fn, tracked_ns::tracked_base; // { dg-warning "using-declaration of 'tracked_fn': target overload at namespace scope" }
// { dg-warning "using-declaration of 'tracked_base': target type_decl at namespace scope" "" { target *-*-* } .-1 }
