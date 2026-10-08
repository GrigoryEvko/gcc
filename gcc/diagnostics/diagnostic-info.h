/* Various declarations for language-independent diagnostics subroutines.
   Copyright (C) 2000-2026 Free Software Foundation, Inc.

This file is part of GCC.

GCC is free software; you can redistribute it and/or modify it under
the terms of the GNU General Public License as published by the Free
Software Foundation; either version 3, or (at your option) any later
version.

GCC is distributed in the hope that it will be useful, but WITHOUT ANY
WARRANTY; without even the implied warranty of MERCHANTABILITY or
FITNESS FOR A PARTICULAR PURPOSE.  See the GNU General Public License
for more details.

You should have received a copy of the GNU General Public License
along with GCC; see the file COPYING3.  If not see
<http://www.gnu.org/licenses/>.  */

#ifndef GCC_DIAGNOSTICS_DIAGNOSTIC_INFO_H
#define GCC_DIAGNOSTICS_DIAGNOSTIC_INFO_H

namespace diagnostics {

class metadata;

/* One line of the context of a diagnostic, for example a step of a template
   instantiation or of a macro expansion.  A text sink prints these lines
   itself, through its starter and its finalizer.  For each other sink, the
   client gives them through context::set_context_lines_callback.  */

struct context_line
{
  /* The location of the line.  */
  location_t m_location;

  /* The file, the line and the column that a text sink prints for the
     line.  The column is -1 when the text sink prints no column.  */
  expanded_location m_text_location;

  /* The formatted text of the line, with no location and no trailing
     newline.  Owned by the context_lines that holds the line.  */
  char *m_text;

  /* A static string that tells what gives the line, such as
     "instantiation", "constexpr", "constraint", "function" or "macro".  */
  const char *m_kind;

  /* True when a text sink prints the line after the diagnostic, and false
     when it prints the line before the diagnostic.  */
  bool m_after;
};

/* The context lines of one diagnostic, in the sequence of the text output.  */

class context_lines
{
public:
  context_lines () {}
  ~context_lines ()
  {
    for (auto &line : m_lines)
      free (line.m_text);
  }
  context_lines (const context_lines &) = delete;
  context_lines &operator= (const context_lines &) = delete;

  /* Add a line at LOCATION with a copy of TEXT.  A text sink prints the
     line at TEXT_LOCATION.  */
  void add (location_t location, const expanded_location &text_location,
	    const char *text, const char *kind, bool after)
  {
    context_line line;
    line.m_location = location;
    line.m_text_location = text_location;
    line.m_text = xstrdup (text);
    line.m_kind = kind;
    line.m_after = after;
    m_lines.safe_push (line);
  }

  auto_vec<context_line> m_lines;
};

/* A diagnostic is described by the MESSAGE to send, the FILE and LINE of
   its context and its KIND (ice, error, warning, note, ...)  See complete
   list in diagnostics/kinds.def.  */

struct diagnostic_info
{
  diagnostic_info ()
  : m_message (),
    m_richloc (),
    m_metadata (),
    m_x_data (),
    m_kind (),
    m_option_id (),
    m_iinfo (),
    m_context_lines ()
  { }

  /* Text to be formatted.  */
  text_info m_message;

  /* The location at which the diagnostic is to be reported.  */
  rich_location *m_richloc;

  /* An optional bundle of metadata associated with the diagnostic
     (or NULL).  */
  const metadata *m_metadata;

  /* Auxiliary data for client.  */
  void *m_x_data;
  /* The kind of diagnostic it is about.  */
  kind m_kind;
  /* Which OPT_* directly controls this diagnostic.  */
  option_id m_option_id;

  /* Inlining context containing locations for each call site along
     the inlining stack.  */
  struct inlining_info
  {
    /* Locations along the inlining stack.  */
    auto_vec<location_t, 8> m_ilocs;
    /* The abstract origin of the location.  */
    void *m_ao;
    /* Set if every M_ILOCS element is in a system header.  */
    bool m_allsyslocs;
  } m_iinfo;

  /* The context lines of the diagnostic for the sinks that are not text
     sinks, or null.  Set only while the context reports the diagnostic.  */
  const context_lines *m_context_lines;
};

} // namespace diagnostics

#endif /* ! GCC_DIAGNOSTICS_DIAGNOSTIC_INFO_H */
