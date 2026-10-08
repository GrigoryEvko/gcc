/* A plugin that gives a warning for each using form that PLUGIN_USING_FORM
   reports, with its scope, at the place where the source spells the form or
   expands the macro that spells it.  */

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
plugin_using_form (void *event_data, void *)
{
  plugin_using_form_data *data = (plugin_using_form_data *) event_data;
  location_t loc = linemap_resolve_location (line_table, data->location,
					      LRK_MACRO_EXPANSION_POINT,
					      NULL);
  const char *scope = (at_namespace_scope_p () ? "at namespace scope"
		       : at_class_scope_p () ? "in a class" : "in a block");
  switch (data->kind)
    {
    case PLUGIN_USING_DECLARATION:
      warning_at (loc, 0, "using-declaration of %qE: target %s %s",
		  DECL_NAME (data->decl),
		  (data->target != NULL_TREE
		   ? get_tree_code_name (TREE_CODE (data->target))
		   : "dependent name"),
		  scope);
      break;
    case PLUGIN_USING_DIRECTIVE:
      warning_at (loc, 0, "using-directive of namespace %qD %s",
		  data->target, scope);
      break;
    case PLUGIN_NAMESPACE_ALIAS:
      warning_at (loc, 0, "namespace alias %qD of %qD %s", data->decl,
		  data->target, scope);
      break;
    case PLUGIN_ALIAS_DECLARATION:
      warning_at (loc, 0, "alias declaration %qE of %qT %s",
		  DECL_NAME (data->decl), data->target, scope);
      break;
    }
}

int
plugin_init (struct plugin_name_args *plugin_info,
	     struct plugin_gcc_version *)
{
  register_callback (plugin_info->base_name, PLUGIN_USING_FORM,
		     plugin_using_form, NULL);
  return 0;
}
