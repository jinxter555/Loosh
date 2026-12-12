#include "tree.hh"
#include "node.hh"
#include "process_branch.hh"
using namespace std;
namespace Loosh 
{
//------------------------------------------------------------------------
Tree::Tree() { 
  symbols = Symbols::create();
  root = ProcessBranch::create_kernel(symbols.get());
}
Process* Tree::get_root() { return root.get(); }
Process* Tree::get_kernel() { return root.get(); }


/*
Tree::Tree(unique_ptr<Scope> r) 
: root(move(r)) { 
  if(!root || root->m_type == Node::Type::Null) {
    root = Scope::create();
  }


}
  */

}