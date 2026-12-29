#pragma once
#include "node.hh"

namespace Loosh 
{
class Atom {
protected:

  static std::hash<string> hasher;
public: 
  static const Node::UnsignedInteger nil, fun, server, client, connect, accept, run, ok, error, read, write, read_text, write_text, 
      read_binary, write_binary, is_open, got_text, echo, initialize, finalize,
      match, extract, replace, full, part,
      icase, nosubs, optimize, collate, ecmas, basic, extended, awk, grep, egrep,
      scope, frame, process, process_branch, kernel, registry, 
      object, object_registry,
      frame_vec,  scope_vec,
      lang, lisp, atom, op, noop,
      pid, ppid, parent, name,
      line, col, value, type,
      single, multi, file,
      arg, immute, var, retv, table, lookup, symbols

  ;
  static const Node::UnsignedInteger   class_, function_, ops;
  





static unique_ptr<Meta> atoms_uptr;
static Meta* atoms;

static  Node::UnsignedInteger str_to_atom(const string& input);
static  string unqiue_name(const string& input);
static  string atom_to_str(Node::UnsignedInteger v);
static  string atom_to_str_imap(Node::UnsignedInteger v);




};



}
