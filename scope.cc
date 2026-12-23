#include "defs.hh"
#include "atom.hh"
#include "scope.hh"

#include "trace_guard.hh"
#define SLOG_DEBUG_TRACE_FUNC
#include "scope_logger.hh"




using namespace  std;
namespace Loosh 
{

Scope::Scope(ptr_R parent_node, Symbols* symbols) : Environment(), m_symbols(symbols) {
  MYLOGGER(trace_function, clean_function_name(), clean_function_name(), SLOG_FUNC_PROCESS)
  auto arg = Node::create(Node::Type::Set);
  auto immute = Node::create(Node::Type::Set);
  auto table = Node::create(Node::Type::Set);

  m_cc_class->set_value_type(Atom::scope, Node::Type::Atom);

  m_arg = arg.get();
  m_immute = immute.get();
  m_table = table.get();


  atom_add(Atom::arg, move(arg));
  atom_add(Atom::immute, move(immute));
  atom_add(Atom::table, move(table));

  //cout << clean_function_name() + ": symbols.size() " << symbols->m_vector_array->_size() << "\n";
  //m_vector_array->resize(symbols->m_vector_array->_size());

  cout << clean_function_name() + ": symbols.size() " << symbols->_size() << "\n";
  m_vector_array->resize(symbols->_size());
  /*
  if(symbols->_size() > LOOSH_SYMBOLS_RESERVE_COUNT) {
    m_vector_array->resize(symbols->_size());
  }else {
    m_vector_array->resize(LOOSH_SYMBOLS_RESERVE_COUNT);
  }
*/

  m_symbols = symbols;
  //m_vector_array[0] = Node::create(symbols);
  m_vector_array->set(0, Node::create(symbols));
  //m_vector_array->push_back( Node::create(symbols));
  set_parent(parent_node);

}


unique_ptr<Scope> Scope::create(ptr_R parent_node, Symbols *symbols)  {
  MYLOGGER(trace_function, clean_function_name(), clean_function_name(), SLOG_FUNC_PROCESS)
  return make_unique<Scope>(parent_node, symbols);
  //auto ptr = make_unique<Scope>(parent_node, symbols);
  //ptr->set_parent(parent_node, symbols);
  //return ptr;
}

unique_ptr<Scope> Scope::create_child()  {
  MYLOGGER(trace_function, clean_function_name(), clean_function_name(), SLOG_FUNC_PROCESS)
  return create(this, m_symbols);
}

Node::OpStatus Scope::table_add(const string&name, Node::ptr_U value)  {
  MYLOGGER(trace_function, clean_function_name(), clean_function_name(), SLOG_FUNC_PROCESS)
  AUTO_TRACE();

  return table_add(Atom::str_to_atom(name), move(value));
}
Node::OpStatus Scope::table_add(UnsignedInteger atom_name, Node::ptr_U value) {
  MYLOGGER(trace_function, clean_function_name(), clean_function_name(), SLOG_FUNC_PROCESS)
  AUTO_TRACE();

  m_table->set(atom_name, move(value));
  return {true, Node::create()};
}

//------------------------------------------------------------------------ 
void Scope::add(const string& name, Node::ptr_U value) {
  MYLOGGER(trace_function, clean_function_name(), clean_function_name(), SLOG_FUNC_PROCESS)

  auto symbol_index = m_symbols->add_or_lookup(name);
  auto scope_size  = m_vector_array->_size();

  //if(symbol_index > m_vector_array->_size()) {
  if(symbol_index >= scope_size){
    m_vector_array->resize(scope_size + 1);
    m_vector_array->set(symbol_index, move(value));
  } else {
    m_vector_array->set(symbol_index, move(value));
  }
}

Node::OpStatusRef Scope::lookup(ptr_R sym) {
  //MYLOGGER(trace_function, clean_function_name(), clean_function_name(), SLOG_FUNC_PROCESS)
  MYLOGGER(trace_function, clean_function_name(), clean_function_name(), SLOG_FUNC_EVAL);
  MYLOGGER_MSG(trace_function, "Sym:" + sym->_to_str() +  ", type:" + Node::_to_str(sym->m_type), SLOG_FUNC_EVAL);


  switch(sym->m_type) {
  case Node::Type::Token: {
    auto identifier = sym->value()->_to_str();
    return lookup(identifier);
  }

  case Node::Type::Lookup:
  case Node::Type::Lookup_m:
  case Node::Type::Lookup_g: {
    auto symbol_index = get<UnsignedInteger>(sym->m_value);
    auto vptr = (*m_vector_array)[symbol_index];
    return vptr;

  }


  case Node::Type::Identifier:
  case Node::Type::Identifier_g:
  case Node::Type::Identifier_m: {
    auto identifier = sym->value()->_to_str();
    return lookup(identifier);

  }
  default: {}}

}

Node::OpStatusRef Scope::lookup(const string&name) {
  MYLOGGER(trace_function, clean_function_name(), clean_function_name(), SLOG_FUNC_PROCESS)
  
  /*
  if(!m_symbols->is_symbols()) {
    cerr << clean_function_name() + ": m_symbols is not m_symbols\n";
  }
  cout << clean_function_name() + ": m_symbols: " << m_symbols->_to_str() << "\n";
  */
  auto symbol_index_status = m_symbols->lookup(name);

  if(symbol_index_status.first) {
    auto vptr = (*m_vector_array)[symbol_index_status.second];
   // cout << clean_function_name() + ": vptr: " + vptr.second._to_str() + "\n";
    return vptr;
    //return {true, Node::create(&vptr.second)}; //return {true, vptr.second.clone()};
  }
  return  {false, node_null};

}

//------------------------------------------------------------------------ 

Symbols* Scope::get_symbols() {
  MYLOGGER(trace_function, clean_function_name(), clean_function_name(), SLOG_FUNC_PROCESS)

  auto symbols_status_ref = (*m_vector_array)[0];
  if(!symbols_status_ref.first) {
    throw runtime_error("scope symbols");
  }
  //auto symbols = dynamic_cast<Symbols*>(symbols_status_ref.second._get_ptr_r());
  //return symbols;
  return dynamic_cast<Symbols*>(symbols_status_ref.second._get_ptr_r());

}

bool Scope::is_scope() const {
  MYLOGGER(trace_function, clean_function_name(), clean_function_name(), SLOG_FUNC_PROCESS)
  if(cc_class_get() == Atom::scope) {
    //cout << "is scope true\n";
    return true;
  } else {
    //cout << "is scope false\n";
    return false;

  }
}

//Node::OpStatus Scope::atom_add(UnsignedInteger key, unique_ptr<Node> ) {}

}
