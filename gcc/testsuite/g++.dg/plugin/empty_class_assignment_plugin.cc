/* A plugin that gives a warning for each trivial assignment of an empty
   class that PLUGIN_EMPTY_CLASS_ASSIGNMENT reports, with the target of the
   assignment.  */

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
plugin_empty_class_assignment (void *event_data, void *)
{
  plugin_empty_class_assignment_data *data
    = (plugin_empty_class_assignment_data *) event_data;
  location_t loc = linemap_resolve_location (line_table, data->location,
					      LRK_MACRO_EXPANSION_POINT,
					      NULL);
  warning_at (loc, 0, "assignment to %qE of the empty class %qT", data->target,
	      DECL_CONTEXT (data->fn));
}

int
plugin_init (struct plugin_name_args *plugin_info,
	     struct plugin_gcc_version *)
{
  register_callback (plugin_info->base_name, PLUGIN_EMPTY_CLASS_ASSIGNMENT,
		     plugin_empty_class_assignment, NULL);
  return 0;
}
