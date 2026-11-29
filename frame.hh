#pragma once
#include "defs.hh"
#include "environment.hh"
#include "scope.hh"


using namespace  std;
namespace Loosh 
{
class Frame : public Environment {
public :
  //enum Index {Immute, Arg, Var, count};

  Frame();
  static unique_ptr<Frame> create(ptr_R parent_node=nullptr) ;
  unique_ptr<Frame> create_child() ;



  //Node::OpStatus push_scope();
  ptr_R push_scope();
  void pop_scope();
  UnsignedInteger scope_size() const;
  //Scope* scope_current();
  OpStatusRef current_scope();
  OpStatusRef front_scope();

  OpStatus lookup(const string&name) override ;
  void  add(const string&name, ptr_U value) override ;
};

}