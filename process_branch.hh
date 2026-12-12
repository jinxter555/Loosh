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
#include "symbols.hh"
#include "process.hh"

using namespace std;

namespace Loosh 
{

  class Frame;
  class Scope;
  class Process;


// process under root->process->[0..max_pid_count]
class ProcessBranch {
  Meta* m_root;
  Meta* m_process_branch; // this branch from root. root->process->[0..max]
  Node::UnsignedInteger pid_current = 1 ;
public:
  class Index { public: enum { Pid, PPid, Frame, count}; };

  ProcessBranch(Meta*r);

  static unique_ptr<Process> create_kernel(Symbols *) ;
  Process* create_process(Process&current_process, Symbols *) ;
  //static unique_ptr<Node> create_process(Node&process_branch) ;
  static Node::OpStatusRef frame_current(Node&process)  ;

  Node::UnsignedInteger _get_next_pid() ;


};




}

#endif