/* { dg-do compile } */
/* { dg-options "-fdiagnostics-format=sarif-file" } */

/* Verify the C++ context of diagnostics in SARIF output with no text sink.
   The text output prints an instantiation context one time for each change
   of the instantiation.  With no text sink, the SARIF sink gets the same
   context lines.  */

template<typename T> struct pair_holder
{
  T first;
  T second;
  void reset ()
  {
    first = nullptr;
    second = nullptr;
  }
};

void test_instantiation ()
{
  pair_holder<int> h;
  h.reset ();
}

/* We expect a failing compile due to the errors, but the use of
   -fdiagnostics-format=sarif-file means there should be no output to stderr.
   DejaGnu injects this message; ignore it:
   { dg-prune-output "exit status is 1" } */

/* { dg-final { verify-sarif-file } }
   { dg-final { run-sarif-pytest context-lines-2.C "context-lines-2.py" } } */
