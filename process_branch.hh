#ifndef __PROCESS_H__
#define __PROCESS_H__
#pragma once

/*
#include <variant>                                                                    
#include <memory>                                                                     
#include <string>                                                                     
#include <vector>                                                                     
#include <list>
#include <deque>
#include <unordered_map>                                                                        
#include <functional>

#include "defs.hh"
*/
#include "environment.hh"

using namespace std;

namespace Loosh 
{

  class Frame;
  class Scope;

class Process : public Environment {
  friend class ProcessBranch;
  Node* frame_vec;
private:
  void set_pid(UnsignedInteger pid);
  void set_ppid(UnsignedInteger ppid);

public:
  Process();
  static unique_ptr<Process> create(UnsignedInteger new_pid, UnsignedInteger ppid);

  UnsignedInteger _get_pid() ;
  Node::OpStatus get_pid() ;

  Frame* push_frame();
  Frame* current_frame();
  void  pop_frame();

  Scope *push_scope();
  Scope* current_scope();

  void  pop_scope();

  OpStatus lookup(const string&name) override ;
  void  add(const string&name, ptr_U value) override ;
  //OpStatus atom_add(UnsignedInteger key, unique_ptr<Node> ) override;


};

// process under root->process->[0..max_pid_count]
class ProcessBranch {
  Meta* m_root;
  Meta* m_process; // this branch from root. root->process->[0..max]
  Node::UnsignedInteger pid_current = 0 ;
public:
  class Index { public: enum { Pid, PPid, Frame, count}; };

  ProcessBranch(Meta*r);

  Process* create_kernel() ;
  Process* create_process(Process&current_process) ;
  //static unique_ptr<Node> create_process(Node&process_branch) ;
  static Node::OpStatusRef frame_current(Node&process)  ;

  Node::UnsignedInteger _get_next_pid() ;


};




}

#endif