#include "node.hh"
#include "node_tmpl_cc.hh"
#include "atom.hh"

#include <cxxabi.h>


#include "trace_guard.hh"
#define SLOG_DEBUG_TRACE_FUNC
#include "scope_logger.hh"


//#include "node_tmpl_cc.hh"

using namespace std;
namespace Loosh 
{



Node node_null(Node::Type::Null);

  

Node::Node() : m_type(Type::Null) {
  m_value = {};
}

Node::Node(ptr_U ptr) : m_value(move(ptr)), m_type(Type::Unique) {};
Node::Node(ptr_R ptr) : m_value(ptr), m_type(Type::Raw) {};

Loosh::Node::Node(Value val) 
: m_value(move(val)) 
, m_type(value_variant_type())
{}

Loosh::Node::Node(Value v, Type t) 
: m_value(move(v))
, m_type(t) {}

//Node::Node(Map v, Type t)  { }

Node::Node(Type t) : m_type(t) {
  MYLOGGER(trace_function, clean_function_name(), clean_function_name(), SLOG_NODE_OP);

  switch(t) {
  case Type::Null: m_value= {}; break;
  case Type::Bool: m_value=true; break;
  case Type::Size: m_value=0; break;
  case Type::Integer: m_value=0; break;
  case Type::UnsignedInteger: m_value=0; break;
  case Type::Float: m_value=0.0; break;
  case Type::Identifier_g:
  case Type::Identifier_m:
  case Type::Identifier: m_value=""; break;

  case Type::String: m_value=""; break;
  //case Type::Error: m_value = {} ; break;
  case Type::Error: m_value = Error{Error::Type::Unknown, "Unknown Init"} ; break;
  case Type::Map: { 
    Map nm={};
    m_value = move(nm);
    break;}

  case Type::Meta: break;
  //case Type::SimpleObject: { m_value = move(create_simple_vec()); break; }
  case Type::Symbols: break;

  case Type::Token:   { 
    Vector cc_vec(static_cast<int>(Token::Index::count));
    m_value = move(cc_vec);
    break;
  }
  case Type::IMap: { 
    IMap nm={};
    m_value = move(nm);
    break;}

  case Type::List: { 
    List l={};
    m_value = move(l);
    break;}
  case Type::Vector: { 
    Vector l={};
    m_value = move(l);
    break;}
  case Type::DeQue: { 
    DeQue l={};
    m_value = move(l);
    break;}
  case Type::Lock: { 
    m_value = make_unique<shared_mutex>();
    break;}
  case Type::AtomicInteger: { 
    m_value = make_unique<atomic<Integer>>(0);
    break;}
  case Type::Atom: {
    m_value = Loosh::Atom::nil;
    break;
  }
  case Type::Lookup_g:  // global symbol
  case Type::Lookup_m:  // module symbol
  case Type::Lookup: {
    m_value = 0ll;
    break;
  }
  case Type::Set: { 
    m_value = Set();
    break;}

  default: {
    m_value = monostate{};
    m_type = Type::Null;
  }}
}


//------------------------------------------------------------------------ lock
/*
Node::Lock::Lock() { m_mtx = make_unique<shared_mutex>(); m_node = nullptr; }
Node::Lock::Lock(unique_ptr<Node> node) {
  m_mtx = make_unique<shared_mutex>(); 
  count_lock_path= make_unique<atomic<int>>(0); 
  m_node = move(node); 
}
Node::Lock::Lock(unique_ptr<Node> n, unique_ptr<shared_mutex> m) {
  m_node = move(n);
  m_mtx = move(m);
}
*/

//------------------------------------------------------------------------ set
void Node::set_value_type(Value v, Type t) { m_value = move(v); m_type = t; }


//------------------------------------------------------------------------ create
unique_ptr<Node> Node::create_error(Error::Type t, const string& msg) {
  return make_unique<Node>(Value(Error{t, msg}));
}
unique_ptr<Node> Node::create() { return make_unique<Node>(); }
unique_ptr<Node> Node::create(Value v) { return make_unique<Node>(move(v)); }
unique_ptr<Node> Node::create(Value v, Type t) { return make_unique<Node>(move(v), t); }
unique_ptr<Node> Node::create(Type t) { return make_unique<Node>(t); }
unique_ptr<Node> Node::create_lock(ptr_U arg_node) {
  auto node = make_unique<Node>(Type::Lock);
  node->m_value = move(arg_node);
  return node;
}



//------------------------------------------------------------------------

Node::Type Node::value_variant_type() {
  return visit([](auto&& inner_arg) -> Type {
    using T = decay_t<decltype(inner_arg)>;
    if constexpr (is_same_v<T, monostate>) return Type::Null;
    else if constexpr (is_same_v<T, bool>) return Type::Bool;
    else if constexpr (is_same_v<T, Error>) return Type::Error;
    else if constexpr (is_same_v<T, Integer>) return Type::Integer;
    else if constexpr (is_same_v<T, UnsignedInteger>) return Type::UnsignedInteger;
    else if constexpr (is_same_v<T, Float>) return Type::Float;
    else if constexpr (is_same_v<T, string>) return Type::String;
    else if constexpr (is_same_v<T, List>) return Type::List;
    else if constexpr (is_same_v<T, Vector>) return Type::Vector;
    else if constexpr (is_same_v<T, DeQue>) return Type::DeQue;
    else if constexpr (is_same_v<T, Map>) return Type::Map;
    else if constexpr (is_same_v<T, IMap>) return Type::IMap;
    else if constexpr (is_same_v<T, Set>) return Type::Set;
    else if constexpr (is_same_v<T, ptr_R>) return Type::Raw;
    else if constexpr (is_same_v<T, ptr_U>) return Type::Unique;
    else if constexpr (is_same_v<T, Fun>) return Type::Fun;
    else if constexpr (is_same_v<T, Lock>) return Type::Lock;
    else if constexpr (is_same_v<T, Op>) return Type::Op;
    else return Type::Null;
  }, m_value);
}

//------------------------------------------------------------------------
Node::Type Node::_get_type() const { return m_type; }
Node::Type Node::_get_value_type() const { 
  switch(m_type) {
  case Node::Type::Unique: {
    auto& ptr = get<ptr_U>(m_value);
    return ptr->_get_value_type();}
  case Node::Type::Raw:  {
    auto& ptr = get<ptr_R>(m_value);
    return ptr->_get_value_type();}
  default:  {}}

  return m_type;
}
Node Node::get_type() const { 
  MYLOGGER(trace_function, clean_function_name(), clean_function_name(), SLOG_NODE_OP);
  //AUTO_TRACE();
  cout << "Node::get_type()\n";
  return m_type; 
}

Node::ptr_R Node::value() { 
  MYLOGGER(trace_function, clean_function_name(), clean_function_name(), SLOG_NODE_OP);
  MYLOGGER_MSG(trace_function, "value: " + _to_str() + ", " + _to_str(m_type),  SLOG_NODE_OP)
  return this; 
}


//------------------------------------------------------------------------ _get
//------------------------------ _get_map_ref()
Node::Map& Node::_get_map_ref() { 
  MYLOGGER(trace_function, clean_function_name(), clean_function_name(), SLOG_NODE_OP);
  AUTO_TRACE();

  switch(m_type) {
  case Type::Raw: {
    auto rptr = get<ptr_R>(m_value);
    return rptr->_get_map_ref(); }
  case Type::Unique:  {
    auto &uptr = get<ptr_U>(m_value);
    return uptr->_get_map_ref(); }
  case Type::SimpleObject:
  case Type::Map:  {
    return get<Map>(m_value);}
  default: {}}

  auto msg =  "Not a Node::Map, Node::m_type " + _to_str(m_type) + ", Node::m_value " +  _to_str() ;
  spdlog::error(clean_function_name() + ": " +  msg);
  MYLOGGER_MSG(trace_function, "Error: " + msg, SLOG_FUNC_INFO);
  throw std::bad_typeid();
  
}

Node::Map& Node::_get_map_ref(const string& key) { 
  MYLOGGER(trace_function, clean_function_name(), clean_function_name(), SLOG_NODE_OP);
  AUTO_TRACE();
  switch(m_type) {
  case Type::Raw: {
    auto rptr = get<ptr_R>(m_value);
    return rptr->_get_map_ref(key); }
  case Type::Unique:  {
    auto &uptr = get<ptr_U>(m_value);
    return uptr->_get_map_ref(key); }
  case Type::Map:  {
    return get<Map>(m_value);}
  default: {}}

  auto msg =  "Not a Node::Map, Node::m_type " 
    + _to_str(m_type) + ", Node::m_value " +  _to_str() ;

  spdlog::error(clean_function_name() + ": " +  msg);
  MYLOGGER_MSG(trace_function, "Error: " + msg, SLOG_FUNC_INFO);
  throw std::bad_typeid();


}



//------------------------------ _get_imap_ref
Node::IMap& Node::_get_imap_ref() { 
  MYLOGGER(trace_function, clean_function_name(), clean_function_name(), SLOG_NODE_OP);

  switch(m_type) {
  case Type::Raw: {
    auto sptr = get<ptr_R>(m_value);
    return sptr->_get_imap_ref(); }
  case Type::Unique:  {
    auto &sptr = get<ptr_U>(m_value);
    return sptr->_get_imap_ref(); }
  case Type::IMap:  {
    return get<IMap>(m_value);}
  default: {}}

  auto msg = "Not a Node::IMap, Node::m_type " 
      +  _to_str(m_type) + ", Node::m_value " +  _to_str() ;
  spdlog::error(clean_function_name() + ": " +  msg);
  MYLOGGER_MSG(trace_function, "Error: " + msg, SLOG_FUNC_INFO);
  throw std::bad_typeid();
  
}


//------------------------------ _get_vector_ref
Node::Vector& Node::_get_vector_ref() { 
  MYLOGGER(trace_function, clean_function_name(), clean_function_name(), SLOG_NODE_OP);

  switch(m_type) {
  case Type::Raw: {
    auto rptr = get<ptr_R>(m_value);
    cout << "get_vector_ref() " << rptr->_get_str() << "\n";
    return rptr->_get_vector_ref(); }
  case Type::Unique:  {
    auto &sptr = get<ptr_U>(m_value);
    return sptr->_get_vector_ref(); }
  case Type::Token: 
  case Type::Vector:  {
    return get<Vector>(m_value); 
  }
  default: {}}

  auto msg ="Node::_get_vector_ref(): not a Node::Vector: Node::m_type " 
    + _to_str(m_type) + ", Node::m_value " +  _to_str() ;
  spdlog::error(msg);
  MYLOGGER_MSG(trace_function, "Error: " + msg, SLOG_FUNC_INFO);
  throw std::bad_typeid();

}

//------------------------------ _get_deque_ref
Node::DeQue& Node::_get_deque_ref() { 
  MYLOGGER(trace_function, clean_function_name(), clean_function_name(), SLOG_NODE_OP);
  switch(m_type) {
  case Type::Raw: {
    auto rptr = get<ptr_R>(m_value);
    return rptr->_get_deque_ref(); }
  case Type::Unique:  {
    auto &uptr = get<ptr_U>(m_value);
    return uptr->_get_deque_ref(); }
  case Type::DeQue:  {
    return get<DeQue>(m_value); 
  }
  default: {}}

  auto msg = "Not a Node::DeQue: Node::m_type " 
    +  _to_str(m_type) + ", Node::m_value " +  _to_str() ;
  spdlog::error(clean_function_name() + ": " + msg);
  MYLOGGER_MSG(trace_function, "Error: " + msg, SLOG_FUNC_INFO);
  throw std::bad_typeid(); 

}


//



//------------------------------ _get_list_ref
Node::List& Node::_get_list_ref() { 
  MYLOGGER(trace_function, clean_function_name(), clean_function_name(), SLOG_NODE_OP);

  switch(m_type) {
  case Type::Raw: {
    auto rptr = get<ptr_R>(m_value);
    return rptr->_get_list_ref(); }
  case Type::Unique:  {
    auto &uptr = get<ptr_U>(m_value);
    return uptr->_get_list_ref(); }
  case Type::List:  {
    return get<List>(m_value); 
  }
  default: {}}

  auto msg =  "Not a Node::List: Node::m_type " 
      +  _to_str(m_type) + ", Node::m_value " +  _to_str();
  spdlog::error(clean_function_name() + ": " + msg);
  MYLOGGER_MSG(trace_function, "Error: " + msg, SLOG_FUNC_INFO);
  throw std::bad_typeid();
  
}

//------------------------------------------------------------------------
//------------------------------ _get_rptr_ref

//------------------------------ _get_ptr_r
Node::ptr_R Node::_get_ptr_r() {
  MYLOGGER(trace_function, clean_function_name(), clean_function_name(), SLOG_NODE_OP);
  AUTO_TRACE();

  if(m_type == Type::Raw)  {
    auto rptr = get<ptr_R>(m_value);
    if(rptr->m_type == Node::Type::Raw) {
      string msg = "Raw, ptr_R is pointing to another RAW pointer!";
      spdlog::warn(clean_function_name() + ": " + msg);
    }
    return rptr;
  } else {
    return this;
  }


  /*
  switch(m_type) {
  case Type::Raw: {
    auto rptr = get<ptr_R>(m_value);
    if(rptr->m_type == Node::Type::Raw) {
      string msg = "Raw, ptr_R is pointing to another RAW pointer!";
      spdlog::warn(clean_function_name() + ": " + msg);
      MYLOGGER_MSG(trace_function, "Warning: "  + msg, SLOG_NODE_OP)
    }
    return rptr;
  }
  default: {}}
  
  auto msg = "Node::_get_ptr_r() Error! not a Node::ptr_R: Node::m_type " 
  + _to_str(m_type) + ", Node::m_value " +  _to_str() ;

  spdlog::error(clean_function_name() + ": " + msg);
  MYLOGGER_MSG(trace_function, "Error: " + msg, SLOG_NODE_OP)
  throw std::bad_typeid();
  */

}



Node::ptr_U Node::_get_ptr_u() {
  MYLOGGER(trace_function, clean_function_name(), clean_function_name(), SLOG_NODE_OP);
  if(m_type != Type::Unique)  {
    auto msg = "Not a Node::ptr_U, Node::m_type " + _to_str(m_type) + ", Node::m_value " +  _to_str() ;
    cerr << clean_function_name() << ": " << msg << "\n";
    spdlog::error(clean_function_name() + ": " + msg);
    MYLOGGER_MSG(trace_function, "Error: " + msg, SLOG_NODE_OP)
    throw std::bad_typeid();
  }
  return move(get<ptr_U>(m_value));

}

Meta* Node::get_meta() {return nullptr; }


//------------------------------------------------------------------------

void  Node::nil() { m_value = monostate{};  m_type = Node::Type::Null; }
void  Node::operator=(bool v) { m_value = v; m_type = Node::Type::Bool; }
void  Node::operator=(Integer v) { m_value = v; m_type = Node::Type::Integer; }
void  Node::operator=(Float v) { m_value = v; m_type = Node::Type::Float; }
void  Node::operator=(string v) { m_value = v; m_type = Node::Type::String; }
void  Node::operator=(ptr_U v) { m_value = move(v); m_type = Node::Type::Unique; }
void  Node::operator=(Error v) { m_value = move(v); m_type = Node::Type::Error; }

//void  Node::operator = (ValueSimple & v) { m_value = v; }

//------------------------------------------------------------------------
void Node::set(unique_ptr<Node> new_node) {
  MYLOGGER(trace_function, clean_function_name(), clean_function_name(), SLOG_NODE_OP);
  if(!new_node) {
    nil();
  } else {
    this->m_value = move(new_node->m_value);
    this->m_type = new_node->m_type;
  }
}


Node::OpStatus Node::set(const string& key, Value v) { return set(key, create(move(v))); }

// here, it doesn't matter if element exist or not. 
//use add to check if prevent adding additional key element

Node::OpStatus Node::set(const string&key, unique_ptr<Node> child) {
  MYLOGGER(trace_function, clean_function_name(), clean_function_name(), SLOG_NODE_OP);
  if (m_type != Type::Map) {
    return {false, create_error(Error::Type::InvalidOperation, "Cannot set key on a non-Map node.")};
  }        
  Map& map= get<Map>(m_value);
  map[key] = move(child);

  return {true, create(true)};
}

Node::OpStatus Node::set(const UnsignedInteger key, unique_ptr<Node> value) {
  MYLOGGER(trace_function, clean_function_name(), clean_function_name(), SLOG_NODE_OP);

  visit([&](auto&& arg) -> OpStatus {
    //cout << clean_function_name() + ": m_type " << Node::_to_str(m_type) << "\n";
    using T = decay_t<decltype(arg)>;

    if constexpr (is_same_v<T, IMap>) {
      arg[key] = move(value);
      return {true, create(true)};
    } else if constexpr (is_same_v<T, Vector>) {
      if(key < arg.size()) { 
        arg[key] = move(value);
        return {true, create(true)};
      }
      cerr  << "visit vector: " << "key: "  << key << " not in range!\n";
      return {false, create_error(Error::Type::IndexOutOfBounds, clean_function_name() + ": Not in range for Set.")};
    } else if constexpr (is_same_v<T, DeQue>) {
      return {true, create(true)};
    } else {
      return {false, create()};
    }

  }, m_value);
  //cout << clean_function_name() << "::::key: "  << key << ", value: " << value->_to_str() << "\n";
   return {false, create()};


}

//------------------------------------------------------------------------

Node::OpStatus Node::delete_key(const string &key) {
  MYLOGGER(trace_function, clean_function_name(), clean_function_name(), SLOG_NODE_OP);
  if(m_type != Type::Map)
    return {false, create_error(Error::Type::InvalidOperation, "Cannot delete key on a non-Map node.")};

  Map& map = get<Map>(m_value);
  if(map.erase(key)==0)
    return {false, create_error(Error::Type::InvalidOperation,  "Key '" + key + "' not found in map.")};
  return {true, Node::create()};
}

Node::OpStatus Node::delete_key(Integer key) {
  MYLOGGER(trace_function, clean_function_name(), clean_function_name(), SLOG_NODE_OP);
  if(m_type != Type::IMap)
    return {false, create_error(Error::Type::InvalidOperation, "Cannot delete key on a non-Map node.")};

  IMap& map = get<IMap>(m_value);
  if(map.erase(key)==0)
    return {false, create_error(Error::Type::InvalidOperation,  "Key '" + to_string( key) + "' not found in map.")};
  return {true, Node::create()};
}


//------------------------------------------------------------------------ _get

Node& Node::get_node() {
  MYLOGGER(trace_function, clean_function_name(), clean_function_name(), SLOG_NODE_OP);
  AUTO_TRACE();
  switch(m_type) {
  case Node::Type::Unique: {
    auto& ptr = get<ptr_U>(m_value);
    if(ptr ==nullptr ) return node_null; 
    return ptr->get_node();
  }
  case Node::Type::Raw:  {
    auto& ptr = get<ptr_R>(m_value);
    if(ptr ==nullptr ) return node_null; 
    return ptr->get_node();
  }
  /*
  case Node::Type::MetaPtr:  {
    auto& meta_ptr_r = get<ptr_R>(m_value);
    return meta_ptr_r->get_node();
  }*/
  default:  {}
  }
  return *this;
}
//------------------------------ _get
bool Node::_get_bool() const { return get<bool>(m_value); }

Node::Op Node::_get_lisp_op() const { return get<Op>(m_value); }

Node::Integer Node::_get_integer() const { return get<Integer>(m_value); }
Node::Op Node::_get_op() const { return get<Op>(m_value); }
Node::UnsignedInteger Node::_get_unsigned_integer() const { return get<UnsignedInteger>(m_value); }
Node::Atom_t  Node::_get_atom() const { return get<Atom_t>(m_value); }
Node::Lookup_t  Node::_get_lookup() const { return get<Lookup_t>(m_value); }

Node::Float Node::_get_float() const { return get<Float>(m_value); }

string Node::_get_str() const { return _to_str(); }

//------------------------------

Node::OpStatusRef Node::operator[](UnsignedInteger index) {
  MYLOGGER(trace_function, clean_function_name(), clean_function_name(), SLOG_NODE_OP);
  switch(m_type) {
  case Type::Token: 
  case Type::Vector: {
    Vector& cc_vec = get<Vector>(m_value);
    UnsignedInteger cc_vec_size =  static_cast<Integer>(cc_vec.size());
    if(index < 0 || index >= cc_vec_size){
      string msg = "Index " + to_string(index) + " is out of bound for list size " + to_string(cc_vec_size) + ".";
      return {false, Error::ref(Error::Type::IndexOutOfBounds, msg)};
    }
    return {true, *cc_vec[index]};}

  case Type::DeQue: {
    DeQue& cc_dq = get<DeQue>(m_value);
    UnsignedInteger cc_dq_size =  static_cast<Integer>(cc_dq.size());
    if(index < 0 || index >= cc_dq_size){
      string msg = "Index " + to_string(index) + " is out of bound for list size " + to_string(cc_dq_size) + ".";
      return {false, Error::ref(Error::Type::IndexOutOfBounds, msg)};
    }
    return {true, *cc_dq[index]};
    //return {true, cc_dq[index]};
  }

  case Type::List: {
    List& cc_list = get<List>(m_value);
    if(index < 0 || index >= cc_list.size()){
      string msg = "Index " + to_string(index) + " is out of bound for list size " + to_string(cc_list.size()) + ".";
      return {false, Error::ref(Error::Type::IndexOutOfBounds, msg)};
    }
    UnsignedInteger i=0; 
    for(auto &ele : cc_list ){
      if(i==index) return {true, *ele};
      i++;
    }

  }


  case Type::IMap: {
    IMap& imap = get<IMap>(m_value);
    if (auto it = imap.find(index); it != imap.end())  return {true, *imap[index]};

    return {false,
      Error::ref(Error::Type::KeyNotFound,
        //"IMap::Operator[] (key) " + to_string(index) +" not found: " + _to_str(m_type)
        //"IMap::Operator[] (key) " + Loosh::Atom::atom_to_str_imap(index) +" not found: " + _to_str(m_type)
        "IMap::Operator[] (key123) " + Loosh::Atom::atom_to_str(index) +" not found: " + _to_str(m_type)
    )};}

  default: {}
  }

  return {false,
    Error::ref( Error::Type::InvalidOperation,
      "Operator[] (index) can only be used on vector/IMap nodes. Current type: " + _to_str(m_type)
  )};

}


//
// doesn't get nested pointer node reference
//
Node::OpStatusRef Node::operator[](const string& key) {
  MYLOGGER(trace_function, clean_function_name(), clean_function_name(), SLOG_NODE_OP);

  if(m_type != Type::Map){
    return {false, Error::ref(Error::Type::InvalidOperation, 
    "Operator[] (key: " + key +  ") can only be used on Map nodes. Current type: " + _to_str(m_type))};
  }
  const Map& map = get<Map>(m_value);
  auto it=map.find(key);

  if(it==map.end()) {
    string msg = "key '" + key + "' not found in map.";
    return {false, Error::ref(Error::Type::KeyNotFound, msg)};
  }
  return {true, *it->second};
}


//------------------------------ add

Node::OpStatus Node::add(unique_ptr<Node> child) {
  MYLOGGER(trace_function, clean_function_name(), clean_function_name(), SLOG_NODE_OP);
  switch(m_type) {
  case Type::List: {
    List& cc_list = get<List>(m_value);
    cc_list.push_back(move(child)); 
    break; }

  case Type::DeQue: {
    DeQue& cc_dq = get<DeQue>(m_value);
    cc_dq.push_back(move(child));
    break; }
  case Type::Vector: {
    Vector& cc_vec= get<Vector>(m_value);
    cc_vec.push_back(move(child));
    break; }
  default: {
    auto msg =  "Cannot add element to a non-Node::__Sequence__, type: " + _to_str(m_type)  + ", Node::m_value: " +  _to_str();
    spdlog::error(clean_function_name() + ": " + msg);
    cerr << clean_function_name() +":" + msg << "\n";
    MYLOGGER_MSG(trace_function, "Error: " + msg, SLOG_FUNC_INFO);
    throw std::bad_typeid();
  }}

  return {true, Node::create(true)};
}

//------------------------------ add
// only when no existing key is present
Node::OpStatus Node::add(const string&key, unique_ptr<Node> child) {
  MYLOGGER(trace_function, clean_function_name(), clean_function_name(), SLOG_NODE_OP);
  if (m_type != Type::Map) {
    return {false, create_error(Error::Type::InvalidOperation, "Cannot add key-value to a non-Map node.")};
  }        
  Map& map = get<Map>(m_value);

  if(!map.try_emplace(key, move(child)).second) {
    return {false, create_error(Error::Type::KeyAlreadyExists, "Key '" + key + "' already exists in map.")};
  }
  return {true, Node::create(true)};

}
//------------------------------ add
Node::OpStatus Node::add(const UnsignedInteger key, unique_ptr<Node> child) {
  MYLOGGER(trace_function, clean_function_name(), clean_function_name(), SLOG_NODE_OP);

  return visit([&](auto&& arg) -> OpStatus {
    using T = decay_t<decltype(arg)>;
    if constexpr (is_same_v<T, IMap>){
      if(!arg.try_emplace(key, move(child)).second) {
        return {false, create_error(Error::Type::KeyAlreadyExists, 
        "Key '" + Loosh::Atom::atom_to_str_imap( key) + "' already exists in IMap.")};
      }
      return {true, Node::create(true)};
    } else {
      auto msg =  "Not an IMap: type: " + _to_str(m_type) + ", Node::m_value " +  _to_str() ;
      spdlog::error(clean_function_name() + ": " +  msg);
      MYLOGGER_MSG(trace_function, "Error: " + msg, SLOG_FUNC_INFO);
      throw std::bad_typeid();
    }
  }, m_value );

}
//------------------------------ add


void Node::set(const Integer v, Type t) { m_value = v; m_type = t; } // could be regular Integer or Atom
void Node::set(const UnsignedInteger v, Type t) { m_value = v; m_type = t; } // could be regular Integer or Atom
void Node::set(const string&v, Type t) { m_value = v; m_type = t; } // could be reuglar string or identifer

  
//------------------------------ 
 
bool Node::is_nil() { return m_type == Type::Null ? true : false; }





//------------------------------------------------------------------------ has key
Node::OpStatus Node::has_key(const string&key) {
  switch(m_type) {
  case Node::Type::Map: {
    auto &map = get<Map>(m_value);
    if (map.find(key) != map.end())  return {true, Node::create(true)};
    return {true, Node::create(false)};
  }
  /*
  case Node::Type::MetaObject: {
    auto &meta = get<MetaObject>(m_value);
    auto &map = meta[MetaObjectIndex::StringMap]->unwrap_value<Map>();
    if (map.find(key) != map.end())  return {true, Node::create(true)};
    return {true, Node::create(false)};
  }*/
  default: {} }
  return {false, create_error(Error::Type::InvalidOperation, 
      "Can't lookup key '" + key + "' for non map type: type: " + _to_str(m_type)
  )};
}

//------------------------------ 
bool Node::_has_key(const string&key) {
  MYLOGGER(trace_function, clean_function_name(), clean_function_name(), SLOG_NODE_OP);
  switch(m_type) {
  case Node::Type::Map: {
    auto &map = get<Map>(m_value);
    if (map.find(key) != map.end()) return true;
    return false;
  }
  /*
  case Node::Type::MetaObject: {
    auto &meta = get<MetaObject>(m_value);
    auto &map = meta[MetaObjectIndex::StringMap]->unwrap_value<Map>();
    if (map.find(key) != map.end())  return true;
    return false;
  }*/
  default: {} }

  auto msg =  "Not a Node::__Map__, type: " + _to_str(m_type)  + ", Node::m_value: " +  _to_str();
  spdlog::error(clean_function_name() + ": " + msg);
  MYLOGGER_MSG(trace_function, "Error: " + msg, SLOG_FUNC_INFO);
  throw std::bad_typeid();
}

//------------------------------ 



//------------------------------ 

bool Node::_is_in_range(UnsignedInteger index) {
  MYLOGGER(trace_function, clean_function_name(), clean_function_name(), SLOG_NODE_OP);
  AUTO_TRACE();

  switch(m_type) {
  case Type::Vector:
  case Type::DeQue:
  case Type::List: {
    auto s = _size();
    if(s  >=0 && index < s ) return true;
  }
  default: {}
  }
  return false;
}

bool Node::_has_atom(Atom_t key) {
  MYLOGGER(trace_function, clean_function_name(), clean_function_name(), SLOG_NODE_OP);
  AUTO_TRACE();

  switch(m_type) {
  case Type::Vector:
  case Type::DeQue:
  case Type::List: {
    auto s = _size();
    if(s  >=0 && key < s ) return true;
  }
  case Type::IMap:{
    auto &imap = get<IMap>(m_value);
    if (imap.find(key) != imap.end())  return true;
  }


  default:{}}

  auto msg =  "Not a Node::(Sequence) m_type " + _to_str(m_type) + ", Node::m_value " +  _to_str() ;
  spdlog::error(clean_function_name() + ": " +  msg);
  MYLOGGER_MSG(trace_function, "Error: " + msg, SLOG_FUNC_INFO);
  throw std::bad_typeid();
}

//------------------------------------------------------------------------ has key
//Node::OpStatus Node::size() const {}
Node::OpStatus Node::size() const  {
  MYLOGGER(trace_function, clean_function_name(), clean_function_name(), SLOG_NODE_OP);
  AUTO_TRACE();
  return visit([&](auto&& arg) -> OpStatus {
    using T = decay_t<decltype(arg)>;
    if constexpr (is_same_v<T, List> || is_same_v<T, DeQue> || 
      is_same_v<T, Vector> || is_same_v<T, Map> || is_same_v<T, IMap>) {
      Integer s = arg.size();
      return {true, create(s)};
    } else {
      return {false, create(-1)};
    }
  }, m_value);
  return {false, create(-1)};
}

//Node::OpStatus Node::size() const {}
Node::UnsignedInteger Node::_size() const  {
  MYLOGGER(trace_function, clean_function_name(), clean_function_name(), SLOG_NODE_OP);
  AUTO_TRACE();

  return visit([&](auto&& arg) -> Integer {
    using T = decay_t<decltype(arg)>;
    if constexpr (is_same_v<T, List> || is_same_v<T, DeQue> || 
      is_same_v<T, Vector> || is_same_v<T, Map> || is_same_v<T, IMap>) {
      return arg.size();
    } else {
      auto msg =  "Not a Node::(container) m_type " + _to_str(m_type) + ", Node::m_value " +  _to_str() ;
      spdlog::error(clean_function_name() + ": " +  msg);
      MYLOGGER_MSG(trace_function, "Error: " + msg, SLOG_FUNC_INFO);
      throw std::bad_typeid();
    }
  }, m_value);
}


//------------------------------------------------------------------------ locks
Node::OpStatus Node::lock_shared() const {
  if(m_type!=Type::Lock) 
    return {false, Node::create_error(Error::Type::IndexWrongType, "Not a Lock Node")};
  auto &mtx = get<Lock>(m_value);
  mtx->lock_shared();
  return {true, Node::create(true)};
}
Node::OpStatus Node::lock_exclusive() const {
  if(m_type!=Type::Lock) 
    return {false, Node::create_error(Error::Type::IndexWrongType, "Not a Lock Node")};
  auto &mtx = get<Lock>(m_value);
  mtx->lock();
  return {true, Node::create(true)};
}

Node::OpStatus Node::lock_release() const {
  if(m_type!=Type::Lock) 
    return {false, Node::create_error(Error::Type::IndexWrongType, "Not a Lock Node")};
  auto &mtx = get<Lock>(m_value);
  mtx->unlock();
  return {true, Node::create(true)};
}


Node::OpStatus Node::traverse_and_execute(const vector<string>&path, LockMode mode, LockFun &operation, Node* other, const Vector& list) {
  Node* current_node = &get_node();

  auto lock_status = current_node->lock_shared();
  if(!lock_status.first ){
    return lock_status;
  }

  for(size_t i=0, path_size=path.size(); i< path_size; ++i) {
    string key = path[i];
    auto it_status_ref = current_node->get_node(key);

    if(!it_status_ref.first) {
      string msg = clean_function_name() + ": key: " + key + ": not found in current. not a Meta Node?";
      current_node->lock_release();
      return {false, Node::create_error(Error::Type::Lock, msg)};
    }

    Node* next_node = &it_status_ref.second;

    if(i == path_size -1 && mode == LockMode::Write) {
      next_node->lock_exclusive();
    } else {
      next_node->lock_shared();
    }
    current_node->lock_release();
    current_node = next_node;
  }

  auto ret_val_status = operation(current_node, other, list);
  current_node->lock_release();
  return ret_val_status;
}

/*
Node::OpStatus Node::traverse_and_execute(const vector<string>&path, LockMode mode, LockFun &operation, Node* other, const Vector& list) {
  MYLOGGER(trace_function, clean_function_name(), clean_function_name(), SLOG_NODE_OP);
  AUTO_TRACE();

  string key=path[0];
  auto current_node_status_ref = get_node(key);
  
  if(!current_node_status_ref.first) {
    string msg = clean_function_name() + ": key: " + key + ": not found in current. not an object Node?";
    return { false, Node::create_error(Error::Type::Lock, msg)};
  }
      
  Node* current = &current_node_status_ref.second;

  if(!current->lock_shared().first)  {
    string msg = clean_function_name() + ": key: " + key + ": Not a locakble Node?";
    return { false, Node::create_error(Error::Type::Lock, "Not a lockable node!") };
  }

  Node* active_lock_holder = current;

  for(size_t i=1; i<path.size(); i++)  {
    key = path[i];

    auto it_status_ref = current->get_node(key);
    if(!it_status_ref.first) {
      string msg = clean_function_name() + ": key: " + key + ": not found in current. not an object Node?";
      active_lock_holder->lock_release();
      return {false, Node::create_error(Error::Type::Lock, msg)};
    }

    Node* next_node = &it_status_ref.second;
    bool is_last_step = (i == path.size() -1 );

    if(next_node->is_lockable() || is_last_step ) {
      if(is_last_step && mode == LockMode::Write) {
        next_node->lock_exclusive();
      } else {
        next_node->lock_shared();
      }
      active_lock_holder->lock_release();
      active_lock_holder = next_node;
    }
    current = next_node;
  }
  
  auto ret_val_status = operation(current, other, list);
  active_lock_holder->lock_release();
  return ret_val_status;

}

*/

  


//Node::LockMode Node::lock_get_state(const Lock& mtx) {
Node::LockMode Node::lock_get_state( const Lock &mtx ) {
  // 1. Try to get a shared (read) lock
  if (mtx->try_lock_shared()) {
     // We successfully got a shared lock! 
     // Now try to get an exclusive (write) lock while holding the shared lock.
     if (mtx->try_lock()) {
       // We got both! It means the mutex was completely unlocked before we started.
       mtx->unlock();
       mtx->unlock_shared();
       return LockMode::Unlocked;
     } else {
       // We could get a shared lock, but NOT an exclusive lock. 
       // This means other threads are currently holding shared locks.
       mtx->unlock_shared();
       return LockMode::Read;
     }
  } else {
    // We couldn't even get a shared lock.
    // This means another thread holds an Exclusive (write) lock.
    return LockMode::Write;
  }
}







//  return false;


Node::OpStatusRef Node::get_node_lockable(ptr_R& current, const vector<string> &path, int &start) {
  MYLOGGER(trace_function, clean_function_name(), clean_function_name(), SLOG_NODE_OP);
  AUTO_TRACE();

  int s=path.size();
  while(start < s ) {
    const auto key = path[start];
    auto next_node_status_ref = current->get_node(key);
    if(!next_node_status_ref.first) 
      return next_node_status_ref;

    if(next_node_status_ref.second.is_lockable()) {
      return next_node_status_ref;
    }

    current = &next_node_status_ref.second;
    start++;
  }
  return {false, Error::ref(Error::Type::KeyNotFound, 
  "Not found! no lockable node  : ")};

}

bool Node::is_lockable() {
  if(m_type == Type::Lock) return true;
  return false;
}


void Node::print() {
  //auto const &node = get_node(); auto str = node._to_str();
  cout << get_node()._to_str();
}

}
/*
bool Node::traverse_and_execute(const vector<string>&path, LockMode mode, Fun &operation) {
  MYLOGGER(trace_function, clean_function_name(), clean_function_name(), SLOG_NODE_OP);
  AUTO_TRACE();


  auto current_status = get_node(path[0]);
  if(!current_status.first) return false;
  auto current =  &current_status.second;
  current->lock_shared();

  for(size_t i=1; i<path.size(); i++) {
    auto it_status = current->get_node(path[i]);
    if(! it_status.first) {
      current->lock_release();
      return false;
    }
    Node *next_node = &it_status.second;

    if(i == path.size() -1 && mode == LockMode::Write) {
      next_node->lock_exclusive();
    } else {
      next_node->lock_shared();
    }
    current->lock_release();
    current = next_node;
  }
  operation(*current, node_null, {});
  current->lock_release();
  return true;

}
  */