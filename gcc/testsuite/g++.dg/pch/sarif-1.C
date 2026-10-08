/* Verify that the SARIF sink reads the locations of a diagnostic after a
   precompiled header replaces line_table.  The SARIF sink kept the line maps
   of the time before the read, and it crashed on the warning.
   { dg-options "-fdiagnostics-add-output=sarif:file=sarif-1.C.sarif" } */

#include "sarif-1.H"

int
f ()
{
  return pch_value (); // { dg-warning "deprecated" }
}

/* { dg-prune-output "declared here" }
   { dg-final { scan-sarif-file {"text": "declared here"} } } */
