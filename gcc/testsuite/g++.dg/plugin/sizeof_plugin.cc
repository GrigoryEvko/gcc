/* A plugin that gives a warning for each sizeof and alignof expression that
   PLUGIN_SIZEOF_OR_ALIGNOF reports, at the place where the source spells the
   expression or expands the macro that spells it.  */

#include "gcc-plugin.h"
#include <stdlib.h>
#include "config.h"
#include "system.h"
#include "coretypes.h"
#include "tree.h"
#include "intl.h"
#include "cp/cp-tree.h"
#include "diagnostic.h"

int plugin_is_GPL_compatible;

static void
plugin_sizeof_or_alignof (void *event_data, void *)
{
  plugin_sizeof_or_alignof_data *data
    = (plugin_sizeof_or_alignof_data *) event_data;
  location_t loc = linemap_resolve_location (line_table, data->location,
					      LRK_MACRO_EXPANSION_POINT,
					      NULL);
  const char *name = data->code == SIZEOF_EXPR ? "sizeof" : "alignof";
  tree operand = data->operand;
  if (TYPE_P (operand))
    warning_at (loc, 0, "%s of type %qT", name, operand);
  else if (type_dependent_expression_p (operand))
    warning_at (loc, 0, "%s of a type-dependent expression", name);
  else
    warning_at (loc, 0, "%s of an expression of type %qT", name,
		TREE_TYPE (operand));
}

int
plugin_init (struct plugin_name_args *plugin_info,
	     struct plugin_gcc_version *)
{
  register_callback (plugin_info->base_name, PLUGIN_SIZEOF_OR_ALIGNOF,
		     plugin_sizeof_or_alignof, NULL);
  return 0;
}
