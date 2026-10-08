/* A plugin that gives a warning for each explicit instantiation directive
   that PLUGIN_EXPLICIT_INSTANTIATION reports, at the place where the source
   spells the directive or expands the macro that spells it.  */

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
plugin_explicit_instantiation (void *event_data, void *)
{
  plugin_explicit_instantiation_data *data
    = (plugin_explicit_instantiation_data *) event_data;
  location_t loc = linemap_resolve_location (line_table, data->location,
					      LRK_MACRO_EXPANSION_POINT,
					      NULL);
  const char *form = (data->extern_p
		      ? "explicit instantiation declaration"
		      : "explicit instantiation definition");
  tree entity = data->entity;
  if (TYPE_P (entity))
    warning_at (loc, 0, "%s of class %qT", form, entity);
  else if (TREE_CODE (entity) == FUNCTION_DECL)
    warning_at (loc, 0, "%s of function %qD", form, entity);
  else
    warning_at (loc, 0, "%s of variable %qD", form, entity);
}

int
plugin_init (struct plugin_name_args *plugin_info,
	     struct plugin_gcc_version *)
{
  register_callback (plugin_info->base_name, PLUGIN_EXPLICIT_INSTANTIATION,
		     plugin_explicit_instantiation, NULL);
  return 0;
}
