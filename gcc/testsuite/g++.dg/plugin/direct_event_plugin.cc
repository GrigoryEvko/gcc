/* A plugin that registers the callbacks of two plugins, "first" and
   "second", for each direct event, PLUGIN_NAME_USE and PLUGIN_MEMBER_ACCESS.
   Each callback gives a warning that names its plugin for each name and
   member that starts with "tracked_".  The argument "only-first" registers
   the callbacks of "first" only.  The argument "unregister" names a plugin
   whose callbacks the plugin removes again, or "all".  So a test can see the
   event through the function of GCC that calls more than one callback,
   through the slot of one callback, and with no callback.  */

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

static const char first_plugin[] = "first";
static const char second_plugin[] = "second";

/* Return the name of DECL if it starts with "tracked_", or NULL.  */

static const char *
tracked_name (tree decl)
{
  if (BASELINK_P (decl))
    decl = BASELINK_FUNCTIONS (decl);
  if (TREE_CODE (decl) == OVERLOAD)
    decl = OVL_FIRST (decl);
  if (!DECL_P (decl) || DECL_NAME (decl) == NULL_TREE)
    return NULL;
  const char *name = IDENTIFIER_POINTER (DECL_NAME (decl));
  return strncmp (name, "tracked_", 8) == 0 ? name : NULL;
}

static void
name_use (tree decl, location_t location, void *user_data)
{
  if (const char *name = tracked_name (decl))
    warning_at (location, 0, "%s: use of %qs", (const char *) user_data,
		name);
}

static void
member_access (tree member, tree, location_t location, bool, void *user_data)
{
  if (const char *name = tracked_name (member))
    warning_at (location, 0, "%s: access to %qs", (const char *) user_data,
		name);
}

/* Register the callbacks of the plugin PLUGIN for each direct event.  */

static void
register_plugin (const char *plugin)
{
  register_callback (plugin, PLUGIN_NAME_USE,
		     (plugin_callback_func) (void (*) (void)) name_use,
		     (void *) plugin);
  register_callback (plugin, PLUGIN_MEMBER_ACCESS,
		     (plugin_callback_func) (void (*) (void)) member_access,
		     (void *) plugin);
}

/* Remove the callbacks of the plugin PLUGIN for each direct event.  */

static void
unregister_plugin (const char *plugin)
{
  if (unregister_callback (plugin, PLUGIN_NAME_USE) != PLUGEVT_SUCCESS
      || unregister_callback (plugin, PLUGIN_MEMBER_ACCESS) != PLUGEVT_SUCCESS)
    error ("cannot remove the callbacks of the plugin %qs", plugin);
}

int
plugin_init (struct plugin_name_args *plugin_info,
	     struct plugin_gcc_version *)
{
  bool only_first_p = false;
  for (int i = 0; i < plugin_info->argc; i++)
    if (strcmp (plugin_info->argv[i].key, "only-first") == 0)
      only_first_p = true;
  register_plugin (first_plugin);
  if (!only_first_p)
    register_plugin (second_plugin);
  for (int i = 0; i < plugin_info->argc; i++)
    {
      const plugin_argument &argument = plugin_info->argv[i];
      if (strcmp (argument.key, "unregister") != 0 || argument.value == NULL)
	continue;
      if (strcmp (argument.value, "all") == 0)
	{
	  unregister_plugin (second_plugin);
	  unregister_plugin (first_plugin);
	}
      else
	unregister_plugin (argument.value);
    }
  return 0;
}
