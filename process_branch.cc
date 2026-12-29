#include "atom.hh"
#include "process_branch.hh"
#include "frame.hh"

#include "trace_guard.hh"
#define SLOG_DEBUG_TRACE_FUNC
#include "scope_logger.hh"

using namespace std;

namespace Loosh 
{


//------------------------------------------------------------------------ 
ProcessBranch::ProcessBranch(Meta*r) :  m_root(r){

  //auto pb = Meta::create(m_root);
  auto pb = m_root->create_child("process branch");
  pb->m_cc_class->set_value_type(Atom::process_branch, Node::Type::Atom);
  m_process_branch = pb.get();
  m_root->atom_add(Atom::process_branch, move(pb));

}

Process* ProcessBranch::create_process(Process& current_process, Symbols *symbols ) {
  MYLOGGER(trace_function, clean_function_name(), clean_function_name(), SLOG_FUNC_PROCESS)

  auto pid = _get_next_pid();
  //auto proc =  current_process.create(pid, current_process._get_pid());
  auto proc =  Process::create(pid, current_process._get_pid(), symbols);
  auto ptr =  proc.get();
  m_process_branch->atom_add(pid,  move(proc));
  return ptr;

}


unique_ptr<Process> ProcessBranch::create_kernel(Symbols *symbols) {
  MYLOGGER(trace_function, clean_function_name(), clean_function_name(), SLOG_FUNC_PROCESS)
  AUTO_TRACE();

  //cout << "create kernel\n";
 /*
  if(m_process_branch->array_size()> 0) {
    auto msg =  "kernel process space has already been created"   ;
    spdlog::error(msg);
    throw std::bad_typeid();
  }
*/

  //auto proc = Process::create(_get_next_pid(), 0,  symbols); // _get_next_pid() starts at 0 and then ++
  auto proc = Process::create(0, 0,  symbols); // _get_next_pid() starts at 0 and then ++
  //auto current_scope = proc->current_scope();

  //proc->push_frame();

  
  //if(!current_scope) { cerr <<  clean_function_name() +  ": error current scope and  is nullptr !\n"; return nullptr; }

  //current_scope.second.set(symbols_index, move(symbols)); //
  //current_scope->set(0ll, move(symbols)); //
  //current_scope->array_push_back(move(symbols)); //
  //current_scope->m_vector_array[0] = move(symbols); //

  //auto ptr = proc.get();

  //m_process_branch->atom_add(Atom::kernel,  move(proc));
  return proc; 
}

Node::OpStatusRef ProcessBranch::frame_current(Node&process)  {
  MYLOGGER(trace_function, clean_function_name(), clean_function_name(), SLOG_FUNC_PROCESS)

  auto frames_status_ref = process[Index::Frame];
  //cout << "frame_current(): frames_status_ref " << frames_status_ref << "\n";

  if(!frames_status_ref.first) {
    cerr << "frames[] doesn't exist!\n";
    return frames_status_ref;
  }
  auto s = frames_status_ref.second.size();

  auto frame_ref_back_status = frames_status_ref.second.back();
  if(!frame_ref_back_status.first) {
    cerr << "frames back() doesn't exist!\n";
  }
  return frame_ref_back_status;
}


Node::UnsignedInteger ProcessBranch::_get_next_pid() {
  MYLOGGER(trace_function, clean_function_name(), clean_function_name(), SLOG_FUNC_PROCESS)
  return pid_current++;
}

//------------------------------------------------------------------------ 
}