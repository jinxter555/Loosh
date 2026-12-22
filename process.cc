#include "atom.hh"
#include "process.hh"
#include "frame.hh"

#include "trace_guard.hh"
#define SLOG_DEBUG_TRACE_FUNC
#include "scope_logger.hh"

using namespace std;

namespace Loosh 
{

//------------------------------------------------------------------------ 

Process::Process() : Environment() {
  m_cc_class->set_value_type(Atom::process, Node::Type::Atom);

}

// pid comes from ProcessBranch 
unique_ptr<Process> Process::create(UnsignedInteger new_pid, UnsignedInteger ppid, Symbols* symbols) {
  MYLOGGER(trace_function, clean_function_name(), clean_function_name(), SLOG_FUNC_PROCESS);
  auto proc = make_unique<Process>();
  proc->atom_add(Loosh::Atom::pid, Node::create(new_pid));
  proc->atom_add(Loosh::Atom::ppid, Node::create(ppid));

  auto frame_vec= Node::create(Node::Type::Vector);
  auto frame = Frame::create(nullptr, symbols);
  frame_vec->push_back(move(frame));



  proc->frame_vec = frame_vec.get();

  proc->atom_add(Loosh::Atom::frame_vec, move(frame_vec));


  //proc->set_parent(Meta::_get_parent()); // _get_parent node
  //cout << clean_function_name() << ": *proc:  " << proc->_to_str() << "\n\n";

  return proc;
}


Node::UnsignedInteger Process::_get_pid() {
  MYLOGGER(trace_function, clean_function_name(), clean_function_name(), SLOG_FUNC_PROCESS);
  auto pid_status = atom_get(Loosh::Atom::pid);
  if(!pid_status.first) { }
  return pid_status.second._get_unsigned_integer();


}

void Process::set_pid(Node::UnsignedInteger pid) {
  MYLOGGER(trace_function, clean_function_name(), clean_function_name(), SLOG_FUNC_PROCESS);
  atom_set(Loosh::Atom::pid, Node::create(pid));
}
void Process::set_ppid(Node::UnsignedInteger ppid) {
  MYLOGGER(trace_function, clean_function_name(), clean_function_name(), SLOG_FUNC_PROCESS);
  atom_set(Loosh::Atom::ppid, Node::create(ppid));
}

Frame *Process::push_frame() {
  MYLOGGER(trace_function, clean_function_name(), clean_function_name(), SLOG_FUNC_PROCESS);
  AUTO_TRACE();

  auto frame = make_unique<Frame>();
  auto ptr = frame.get();
  frame_vec->push_back(move(frame));
  return ptr;
}
void Process::pop_frame() {
  MYLOGGER(trace_function, clean_function_name(), clean_function_name(), SLOG_FUNC_PROCESS);
  AUTO_TRACE();

  frame_vec->pop_back();
}

Frame* Process::current_frame() {
  MYLOGGER(trace_function, clean_function_name(), clean_function_name(), SLOG_FUNC_PROCESS)
  //return  dynamic_cast<Frame*>(&frame_vec->back().second);
  auto ptr = dynamic_cast<Frame*>(&frame_vec->back().second);
  if(ptr==nullptr) {
    cerr << clean_function_name() + ": is nullptr!\n";
  }

  return  ptr;
}

//Node::OpStatusRef Process::current_scope() {
Scope* Process::current_scope() {
  MYLOGGER(trace_function, clean_function_name(), clean_function_name(), SLOG_FUNC_PROCESS)
  //auto current_frame = frame_vec->back();
  //if(!current_frame.first)  { cerr <<  clean_function_name () + ": current scope error \n"; }
  auto frame = current_frame();

  return frame->current_scope();
  //return current_frame.second.back();
  //return dynamic_cast<Scope*>( &frame->back().second);
  /*
  auto ptr = dynamic_cast<Scope*>( &frame->back().second);
  if(ptr==nullptr) {
    cerr << clean_function_name() + ": is nullptr!\n";
  }
  return ptr;
*/

}

Node::OpStatusRef Process::lookup(const string&name) {

 }
Node::OpStatusRef Process::lookup(ptr_R sym) {}

 void  Process::add(const string&name, ptr_U value) { }
//Node::OpStatus Process::atom_add(UnsignedInteger key, unique_ptr<Node> ) {}


}

//------------------------------------------------------------------------ 