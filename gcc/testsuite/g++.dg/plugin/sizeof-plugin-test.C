// Test the plugin event PLUGIN_SIZEOF_OR_ALIGNOF: one event for each sizeof
// and alignof that the parser reads, also in a template, in a macro and in
// the arguments of a call, and no event for the instantiation of a template.
// { dg-do compile }

struct Box { int value; };
using Alias = Box;

unsigned long of_type = sizeof (Box); // { dg-warning "sizeof of type 'Box'" }
unsigned long of_alias = sizeof (Alias); // { dg-warning "sizeof of type 'Alias'" }
unsigned long of_align = alignof (double); // { dg-warning "alignof of type 'double'" }
unsigned long of_gnu_align = __alignof__ (long); // { dg-warning "alignof of type 'long int'" }

Box box;
unsigned long of_expression = sizeof box; // { dg-warning "sizeof of an expression of type 'Box'" }

void *
storage ()
{
  return __builtin_malloc (sizeof (Box)); // { dg-warning "sizeof of type 'Box'" }
}

template <class T>
unsigned long
size_of ()
{
  return sizeof (T); // { dg-warning "sizeof of type 'T'" }
}

template <class T>
unsigned long
size_of_value (T value)
{
  return sizeof value // { dg-warning "sizeof of a type-dependent expression" }
	 + sizeof (value + 1); // { dg-warning "sizeof of a type-dependent expression" }
}

template <class... Types>
unsigned long
count_of ()
{
  return sizeof... (Types); // { dg-warning "sizeof of type" }
}

unsigned long instantiated = size_of<char> () + size_of_value (1) + count_of<int, char> ();

#define SIZE_OF(TYPE) sizeof (TYPE)
unsigned long of_macro = SIZE_OF (short); // { dg-warning "sizeof of type 'short int'" }
