// Test the plugin event PLUGIN_EXPLICIT_INSTANTIATION: one event for each
// explicit instantiation directive, also in a macro, and no event for an
// explicit specialization or an implicit instantiation.
// { dg-do compile }

template <class T> struct Box { T value; };
template <class T> int count (T *) { return 0; }
template <class T> struct Holder
{
  static T shared;
  void touch () {}
};
template <class T> T Holder<T>::shared;

template struct Box<int>; // { dg-warning "explicit instantiation definition of class 'Box<int>'" }
extern template struct Box<long>; // { dg-warning "explicit instantiation declaration of class 'Box<long int>'" }

template int count<int> (int *); // { dg-warning "explicit instantiation definition of function 'int count\\(T\\*\\) \\\[with T = int\\\]'" }
template int count (char *); // { dg-warning "explicit instantiation definition of function 'int count\\(T\\*\\) \\\[with T = char\\\]'" }
extern template int count<long> (long *); // { dg-warning "explicit instantiation declaration of function 'int count\\(T\\*\\) \\\[with T = long int\\\]'" }

template int Holder<int>::shared; // { dg-warning "explicit instantiation definition of variable 'Holder<int>::shared'" }
template void Holder<char>::touch (); // { dg-warning "explicit instantiation definition of function 'void Holder<T>::touch\\(\\) \\\[with T = char\\\]'" }

#define INSTANTIATE_BOX(TYPE) template struct Box<TYPE>;
INSTANTIATE_BOX (short) // { dg-warning "explicit instantiation definition of class 'Box<short int>'" }

template <> struct Box<double> { };
Box<float> implicit_box;
int implicit_count = count<unsigned> (nullptr);
