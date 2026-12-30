#include "node.hh"
#include "defs.hh"
#include "symbols.hh"

//#include "trace_guard.hh"
#define SLOG_DEBUG_TRACE_FUNC
#include "scope_logger.hh"

#include "node_tmpl_cc.hh"
#include "atom.hh"


using namespace std;
namespace Loosh {

std::hash<string> Symbols::hasher;

Symbols::Symbols() : Meta() {
  MYLOGGER(trace_function, clean_function_name(), clean_function_name(), SLOG_NODE_OP);
  m_cc_class->set_value_type(Atom::symbols, Node::Type::Atom);
  cout << clean_function_name() + " static cast symbols.m_type(): " << static_cast<int>(m_type) << "\n";
  add(LOOSH_SYMBOLS);
}

Node::Lookup_t Symbols::add(const string&name) {
  MYLOGGER(trace_function, clean_function_name(), clean_function_name(), SLOG_NODE_OP);
  AUTO_TRACE();

  cout << clean_function_name() + " static cast symbols.m_type(): " << static_cast<int>(m_type) << "\n";

  UnsignedInteger symbol_index = m_vector_array->_size();
  m_vector_array->push_back(Node::create(name));
  m_string_map->add(name, Node::create(symbol_index));
  m_atom_map->add(str_to_atom(name), Node::create(symbol_index));
  return symbol_index;

}

string Symbols::_to_str() const {
  MYLOGGER(trace_function, clean_function_name(), clean_function_name(), SLOG_NODE_OP);
  AUTO_TRACE();
  //return "Symbols:{" + Meta::_to_str() + " }";
  auto s = m_vector_array->_size();
  string result ="";
  for(UnsignedInteger i =1; i  < s; i++) {
    auto ele_status_ref = (*m_vector_array)[i];
    result += ele_status_ref.second._to_str() + " ";
  }
  return result;
}

Symbols::LookupStatus Symbols::lookup(const string&name) {
  MYLOGGER(trace_function, clean_function_name(), clean_function_name(), SLOG_NODE_OP);
  AUTO_TRACE();

  //cout << clean_function_name() + " Meta::symbols.to_str(): " << Meta::_to_str() << "\n";
  //cout << clean_function_name() + " symbols.m_type(): " << Node::_to_str(m_type) << "\n";
  //cout << clean_function_name() + " static cast symbols.m_type(): " << static_cast<int>(m_type) << "\n";
  //cout << clean_function_name() + " symbols._to_str(): " << Symbols::_to_str() << "\n";
  //cout << clean_function_name() + " m str map: " << m_string_map->_to_str() << "\n";
  if(m_string_map->_has_key(name)) {
    auto idx = (*m_string_map)[name].second._get_unsigned_integer();
    return {true, idx};
  } else {
    return {false, 0};
  }

}

Node::Lookup_t Symbols::add_or_lookup(const string&name) {
  MYLOGGER(trace_function, clean_function_name(), clean_function_name(), SLOG_NODE_OP);
  AUTO_TRACE();

  //cout << clean_function_name()+ " : " +  _to_str() << "\n";
  //cout << " symbols::_size() " <<  _size() << "\n";
  if(m_string_map->_has_key(name)) {
    auto symbol_index = (*m_string_map)[name].second._get_unsigned_integer();
    return symbol_index;
  } else {
    UnsignedInteger symbol_index = m_vector_array->_size();
    m_string_map->add(name, Node::create(symbol_index));
    m_atom_map->add(str_to_atom(name), Node::create(symbol_index));
    m_vector_array->push_back(Node::create(name));
    return symbol_index;
  }

}

unique_ptr<Symbols> Symbols::create() { return make_unique<Symbols>(); }

bool Symbols::is_symbols() const {
  MYLOGGER(trace_function, clean_function_name(), clean_function_name(), SLOG_FUNC_PROCESS)
  if(cc_class_get() == Atom::symbols) {
    cout << "is symbols true\n";
    return true;
  } else {
    cout << "is symbols false\n";
    return false;

  }
}

Node::UnsignedInteger Symbols::_size() const { return m_vector_array->_size();}

Node::UnsignedInteger Symbols::str_to_atom(const string& str_value) {
  UnsignedInteger hashed_value = hasher(str_value);
  //m_atoms->atom_add(hashed_value,  Node::create(str_value));
  return hashed_value;
}



}
