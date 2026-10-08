/* A plugin that gives a warning for each member whose name starts with
   "tracked_" that PLUGIN_MEMBER_ACCESS reports, at the place where the
   source spells the access or expands the macro that spells it.  */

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
plugin_member_access (tree member, tree object_type, location_t location,
		      bool splice_p, void *)
{
  const char *kind = "member";
  if (BASELINK_P (member))
    {
      kind = "member function";
      member = BASELINK_FUNCTIONS (member);
    }
  if (TREE_CODE (member) == TEMPLATE_ID_EXPR)
    {
      kind = "member template";
      member = TREE_OPERAND (member, 0);
    }
  if (TREE_CODE (member) == OVERLOAD)
    member = OVL_FIRST (member);
  if (TREE_CODE (member) == FIELD_DECL)
    kind = "data member";
  else if (VAR_P (member))
    kind = "static data member";
  if (!DECL_P (member) || DECL_NAME (member) == NULL_TREE
      || strncmp (IDENTIFIER_POINTER (DECL_NAME (member)), "tracked_", 8) != 0)
    return;
  location_t loc = linemap_resolve_location (line_table, location,
					      LRK_MACRO_EXPANSION_POINT,
					      NULL);
  warning_at (loc, 0, "access to %s %qs of %qT%s", kind,
	      IDENTIFIER_POINTER (DECL_NAME (member)), object_type,
	      splice_p ? " through a splice" : "");
}

int
plugin_init (struct plugin_name_args *plugin_info,
	     struct plugin_gcc_version *)
{
  register_callback (plugin_info->base_name, PLUGIN_MEMBER_ACCESS,
		     (plugin_callback_func) (void (*) (void))
		       plugin_member_access,
		     NULL);
  return 0;
}
