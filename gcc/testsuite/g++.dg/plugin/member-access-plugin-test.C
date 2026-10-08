// Test the plugin event PLUGIN_MEMBER_ACCESS: one event for each member
// that a class member access with "." or "->" designates, also through a
// splice, in a macro and at the instantiation of a template, and no event
// for a member that a member function names with no object.
// { dg-do compile }
// { dg-options "-std=c++26 -freflection" }

struct tracked_holder
{
  int tracked_field = 0;
  static int tracked_static;
  int tracked_method () const { return tracked_field; }
  template <class T> T tracked_template () const { return T (); }
};

int tracked_holder::tracked_static = 1;

int
use (tracked_holder holder, tracked_holder *pointer)
{
  int sum = holder.tracked_field; // { dg-warning "access to data member 'tracked_field' of 'tracked_holder'" }
  sum += pointer->tracked_field; // { dg-warning "access to data member 'tracked_field' of 'tracked_holder'" }
  sum += holder.tracked_static; // { dg-warning "access to static data member 'tracked_static' of 'tracked_holder'" }
  sum += holder.tracked_method (); // { dg-warning "access to member function 'tracked_method' of 'tracked_holder'" }
  sum += pointer->template tracked_template<int> (); // { dg-warning "access to member template 'tracked_template' of 'tracked_holder'" }
  sum += holder.[: ^^tracked_holder::tracked_field :]; // { dg-warning "access to data member 'tracked_field' of 'tracked_holder' through a splice" }
  return sum;
}

#define TRACKED_FIELD(object) (object).tracked_field
int expanded = TRACKED_FIELD (tracked_holder {}); // { dg-warning "access to data member 'tracked_field' of 'tracked_holder'" }

template <class T>
int
pattern (T object)
{
  return object.tracked_field; // { dg-warning "access to data member 'tracked_field' of 'tracked_holder'" }
}

int instantiated = pattern (tracked_holder {});
