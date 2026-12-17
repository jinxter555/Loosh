#include "lisp.hh"
#include "node.hh"
#include "defs.hh"
#include "lisp_reader.hh"
#include "tree.hh"
#include <iostream>
#include "atom.hh"

#define SLOG_DEBUG_TRACE_FUNC
#include "scope_logger.hh"
#include "scope.hh"


namespace Loosh 
{


Lisp::Lisp(Tree*t, LispReader&r)
  : Lang(t->get_root()), reader(r) {

  auto lisp = m_root->Meta::create();
  m_lisp = lisp.get();

  //auto ops = lisp->create(Node::Type::Map);
  auto ops = Node::create(Node::Type::Map);
  m_ops = ops.get();

  m_lisp->atom_add(Atom::ops, move(ops));
  m_lang->atom_add(Atom::lisp, move(lisp));

  set_op_str() ;
}

};