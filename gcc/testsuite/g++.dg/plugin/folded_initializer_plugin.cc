/* A plugin that gives a warning for each initializer that
   PLUGIN_FOLDED_INITIALIZER reports, with the kind of the fold, the object
   and the tree codes before and after the fold.  */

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
plugin_folded_initializer (void *event_data, void *)
{
  plugin_folded_initializer_data *data
    = (plugin_folded_initializer_data *) event_data;
  location_t loc = linemap_resolve_location (line_table, data->location,
					      LRK_MACRO_EXPANSION_POINT,
					      NULL);
  const char *before = get_tree_code_name (TREE_CODE (data->original));
  const char *after = get_tree_code_name (TREE_CODE (data->folded));
  switch (data->kind)
    {
    case PLUGIN_FOLDED_VARIABLE:
      warning_at (loc, 0, "folded initializer of variable %qD: %s to %s",
		  data->object, before, after);
      break;
    case PLUGIN_FOLDED_CONSTRUCTOR_CALL:
      warning_at (loc, 0, "folded constructor call for %qE: %s to %s",
		  data->object, before, after);
      break;
    case PLUGIN_FOLDED_ELEMENT:
      warning_at (loc, 0, "folded element: %s to %s", before, after);
      break;
    case PLUGIN_FOLDED_ARRAY_ELEMENT:
      warning_at (loc, 0, "folded array element: %s to %s", before, after);
      break;
    }
}

int
plugin_init (struct plugin_name_args *plugin_info,
	     struct plugin_gcc_version *)
{
  register_callback (plugin_info->base_name, PLUGIN_FOLDED_INITIALIZER,
		     plugin_folded_initializer, NULL);
  return 0;
}
