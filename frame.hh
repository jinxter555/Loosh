#pragma once
#include "defs.hh"
#include "environment.hh"
#include "scope.hh"
#include "symbols.hh"


using namespace  std;
namespace Loosh 
{
class Frame : public Environment {
public :
  //enum Index {Immute, Arg, Var, count};

  Frame();
  static unique_ptr<Frame> create(ptr_R parent_node, Symbols *symbols) ;
  unique_ptr<Frame> create_child(Symbols*symbols) ;



  //Node::OpStatus push_scope();
  ptr_R push_scope(Symbols *symbols);
  void pop_scope();
  UnsignedInteger scope_size() const;
  //Scope* scope_current();
  Scope* current_scope();
  Scope* front_scope();

  OpStatusRef lookup(const string&name) override ;
  OpStatusRef lookup(ptr_R) override;
  void  add(const string&name, ptr_U value) override ;
//  OpStatus atom_add(UnsignedInteger key, unique_ptr<Node> ) override;
};

}