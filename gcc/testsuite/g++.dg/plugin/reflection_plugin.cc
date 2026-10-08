/* A plugin that gives a warning for each entity whose name starts with
   "tracked_" that PLUGIN_REFLECTION reports, with the kind of the event.  */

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
plugin_reflection (void *event_data, void *)
{
  plugin_reflection_data *data = (plugin_reflection_data *) event_data;
  tree entity = data->entity;
  if (BASELINK_P (entity))
    entity = BASELINK_FUNCTIONS (entity);
  if (TREE_CODE (entity) == OVERLOAD)
    entity = OVL_FIRST (entity);
  const char *kind = "declaration";
  if (TYPE_P (entity))
    {
      kind = "type";
      entity = TYPE_NAME (entity);
    }
  else if (TREE_CODE (entity) == NAMESPACE_DECL)
    kind = "namespace";
  else if (TREE_CODE (entity) == FUNCTION_DECL)
    kind = "function";
  else if (VAR_P (entity))
    kind = "variable";
  else if (TREE_CODE (entity) == FIELD_DECL)
    kind = "data member";
  if (entity == NULL_TREE || !DECL_P (entity) || DECL_NAME (entity) == NULL_TREE
      || strncmp (IDENTIFIER_POINTER (DECL_NAME (entity)), "tracked_", 8) != 0)
    return;
  location_t loc = linemap_resolve_location (line_table, data->location,
					      LRK_MACRO_EXPANSION_POINT,
					      NULL);
  warning_at (loc, 0, "%s of %s %qs",
	      data->kind == PLUGIN_REFLECT_OPERATOR ? "reflection" : "splice",
	      kind, IDENTIFIER_POINTER (DECL_NAME (entity)));
}

int
plugin_init (struct plugin_name_args *plugin_info,
	     struct plugin_gcc_version *)
{
  register_callback (plugin_info->base_name, PLUGIN_REFLECTION,
		     plugin_reflection, NULL);
  return 0;
}
