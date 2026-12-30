#pragma once

#include "environment.hh"
#include "symbols.hh"

using namespace std;

namespace Loosh 
{

  class Frame;
  class Scope;


class Process : public Environment {
  friend class ProcessBranch;
  Node* frame_vec;
  Node* object_registry;
private:
  void set_pid(UnsignedInteger pid);
  void set_ppid(UnsignedInteger ppid);

public:
  Process();
  static unique_ptr<Process> create(UnsignedInteger new_pid, UnsignedInteger ppid, Symbols* symbols);

  UnsignedInteger _get_pid() ;
  Node::OpStatus get_pid() ;

  Frame* push_frame();
  Frame* current_frame();
  Frame* front_frame();
  void  pop_frame();

  Scope *push_scope();
  Scope* current_scope();

  void  pop_scope();

  OpStatusRef lookup(const string&name) override ;
  OpStatusRef lookup(ptr_R) override;
  void  add(const string&name, ptr_U value) override ;

  ptr_U object_register(ptr_U );
  //OpStatus atom_add(UnsignedInteger key, unique_ptr<Node> ) override;


};

}