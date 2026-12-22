#pragma once
#include "symbols.hh"
#include "environment.hh"
#include "defs.hh"



using namespace  std;
namespace Loosh 
{
class Scope : public Environment {
private:
public :
  Node *m_table, *m_immute, *m_arg, *m_retv ;
  Symbols* m_symbols;
  enum Index {Immute, Arg, Var, RetV, count};

  //Scope();                        // kernel scope
  Scope(ptr_R parent_node,  Symbols*);
  static unique_ptr<Scope> create(ptr_R parent_node, Symbols *) ;
  unique_ptr<Scope> create_child() ;

  Node::OpStatus table_add(const string&name, Node::ptr_U) ;
  Node::OpStatus table_add(UnsignedInteger atom_name, Node::ptr_U) ;
  /*
  Node::OpStatus immute_add(const string&name, Node::ptr_U) ;
  Node::OpStatus arg_add(const string&name, Node::ptr_U) ;

  Node::OpStatus immute_add(UnsignedInteger atom_name, Node::ptr_U) ;
  Node::OpStatus arg_add(UnsignedInteger atom_name, Node::ptr_U) ;
  */

  // set to allow vars
  void  add(const string&name, ptr_U value) override; // to allow mutable
  Node::OpStatusRef lookup(const string&name) override; 
  OpStatusRef lookup(ptr_R) override;
//  OpStatus atom_add(UnsignedInteger key, unique_ptr<Node> ) override;

  Symbols* get_symbols();
  bool is_scope() const;

/*
  OpStatus add_or_lookup(const string&name) override;
  OpStatus lookup(const string&name) override;
  Lookup_t add(const string&name) override;
  Lookup_t set(const string&name) override; 
*/


};

}