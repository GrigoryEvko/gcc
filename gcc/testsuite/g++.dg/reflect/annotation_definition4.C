// { dg-do compile { target c++26 } }
// { dg-additional-options "-freflection -fannotations-on-definition-only -fpermissive" }
// The diagnostic of -fannotations-on-definition-only is an error and not a
// warning: a diagnostic pragma does not turn it off, and -fpermissive does
// not make it a warning.  A note names the rule.

#pragma GCC diagnostic ignored "-Wattributes"

struct A { int v; };

struct [[=A{1}]] C1;	// { dg-error "annotation on a declaration of 'C1' that is not its definition" }
// { dg-message "'-fannotations-on-definition-only' accepts an annotation of a class or enumeration only on its definition" "" { target *-*-* } .-1 }
struct C1 {};

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wpedantic"
enum class [[=A{1}]] E1 : int;	// { dg-error "annotation on a declaration of 'E1' that is not its definition" }
// { dg-message "'-fannotations-on-definition-only' accepts an annotation of a class or enumeration only on its definition" "" { target *-*-* } .-1 }
#pragma GCC diagnostic pop
enum class E1 : int { a };
