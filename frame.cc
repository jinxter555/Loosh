#include <iostream>

#include "frame.hh"
#include "scope.hh"
#include "atom.hh"

#include "trace_guard.hh"
#define SLOG_DEBUG_TRACE_FUNC
#include "scope_logger.hh"


using namespace  std;
namespace Loosh 
{

Frame::Frame() : Environment() {
  m_cc_class->set_value_type(Atom::frame, Node::Type::Atom);
}

unique_ptr<Frame> Frame::create(ptr_R parent_node, Symbols *symbols) {
  MYLOGGER(trace_function, clean_function_name(), clean_function_name(), SLOG_FUNC_PROCESS)
  AUTO_TRACE();
  auto frame = make_unique<Frame>();
  frame->set_parent(parent_node);
  frame->push_scope(symbols);
  return frame;
}

unique_ptr<Frame> Frame::create_child(Symbols*symbols) { return create(this, symbols); }

Node::ptr_R Frame::push_scope(Symbols *symbols) {
  MYLOGGER(trace_function, clean_function_name(), clean_function_name(), SLOG_FUNC_PROCESS)
  AUTO_TRACE();
  //auto scope = make_unique<Scope>();
  auto current_scope_ptr  = current_scope();
  auto scope = make_unique<Scope>(current_scope_ptr, symbols);
  auto ptr = scope.get();
  //array_push_back(move(scope));
  m_vector_array->push_back(move(scope));
  return ptr;
}
void Frame::pop_scope() {
  MYLOGGER(trace_function, clean_function_name(), clean_function_name(), SLOG_FUNC_PROCESS)
  AUTO_TRACE();
  if(! _size())  {
    string msg = "pop_scope  frame error!";
    cerr << clean_function_name() <<  ":" + msg << "\n";
    spdlog::error(msg);
    throw std::system_error();
  }
  array_pop_back();
}


Scope* Frame::current_scope() { 
  MYLOGGER(trace_function, clean_function_name(), clean_function_name(), SLOG_FUNC_PROCESS)
  AUTO_TRACE();

  if(m_vector_array->_size() == 0 ) return nullptr;

  auto  scope_ref = m_vector_array->back();
  auto ptr = dynamic_cast<Scope*>( &scope_ref.second);
  if(ptr==nullptr) {
    cerr << clean_function_name() + ": is nullptr!\n";
  }
  return ptr;

 // return array_back(); 
}
Scope* Frame::front_scope() { 
  if(m_vector_array->_size() == 0 ) return nullptr;
  auto  scope_ref = m_vector_array->front();
  auto ptr = dynamic_cast<Scope*>( &scope_ref.second);
  if(ptr==nullptr) {
    cerr << clean_function_name() + ": is nullptr!\n";
  }
  return ptr;
  //return array_front(); 
}
Node::OpStatusRef Frame::lookup(ptr_R sym) {}

Node::OpStatusRef Frame::lookup(const string&name) {

}

void  Frame::add(const string&name, ptr_U value) {

}

//Node::OpStatus Frame::atom_add(UnsignedInteger key, unique_ptr<Node> ) {}
}