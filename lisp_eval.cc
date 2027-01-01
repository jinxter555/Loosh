#include "lisp.hh"
#include "node.hh"
#include "defs.hh"
#include "lisp_reader.hh"
#include "tree.hh"
#include <iostream>
#include "atom.hh"

#define SLOG_DEBUG_TRACE_FUNC
#include "scope_logger.hh"
#include "scope.hh"


using namespace std;
namespace Loosh 
{


Node::OpStatus Lisp::eval(Process& process, Node& code) {
  MYLOGGER(trace_function, clean_function_name(), clean_function_name(), SLOG_FUNC_EVAL)
  MYLOGGER_MSG(trace_function, "code: " + code._to_str() + ", m_type: " + Node::_to_str(code.m_type), SLOG_FUNC_EVAL)

  // std::cout << "calling: " << clean_function_name() << "\n";

  switch(code.m_type) {
  case Node::Type::Token: {
    //cout << "eval token " <<  code._to_str() << "\n";
    auto value = code.value();
    //cout << clean_function_name() + ": value : " << *value <<  ", mtype:" << Node::_to_str(value->m_type) + "\n\n";
    auto ret_status = eval(process, *value);
    if(!ret_status.first) { 
      auto msg = clean_function_name() + ": eval token error: " + code._to_str();
      MYLOGGER_MSG(trace_function, msg, SLOG_FUNC_EVAL)
      cerr << msg << "\n";
    }
    return  ret_status;
  }
  case Node::Type::Vector: {
    auto &cc_vec = code._get_vector_ref();
    MYLOGGER_MSG(trace_function, "cc_vec: " + Node::_to_str(cc_vec), SLOG_FUNC_EVAL)
    return eval(process, cc_vec, 0);
  }
  case Node::Type::Identifier: {
    auto identifier = code.value()->_to_str();
    //cout << clean_function_name() + " :identifier: " << identifier << "\n";
    auto scope = process.current_scope();
    auto value_status_ref = scope->lookup(identifier);
    if(value_status_ref.first) {
      auto &node_value = value_status_ref.second.get_node();
      //cout << " node_value: " << node_value << "\n";
      //cout << " value: " << value_status_ref.second._to_str() << "\n";
      return eval(process, node_value);

    } else {
      auto msg = "Identifier: " + identifier + " not found!";
      MYLOGGER_MSG(trace_function, msg, SLOG_FUNC_EVAL)
      cerr  << clean_function_name() + " : " +  msg << "\n";
      //return {false, Node::create_error(Node::Error::Type::SymbolNotFound, msg)};
      return {false, Node::create()};
    }
  }
  case Node::Type::Raw: {
    cout << "eval raw!\n";
    return eval(process, code.get_node());
    //return {true, Node::create(code._to_str())};
  }
  case Node::Type::Meta: {
    //cout << clean_function_name() +": meta:"  << code._to_str() << "\n";
    Meta &m  = dynamic_cast<Meta&>(code); //auto v = m.m_vector_array->clone();
    //return {true, code.clone()};
    return eval_meta_single(process, m);
  }
  default: {
    //cout << clean_function_name() + "default: " << code <<  ", mtype: " << Node::_to_str(code.m_type) + "\n";
  }}
  
  return {true, code.clone()};
}

Node::OpStatus Lisp::eval_no_eval_rptr(Process& process, Node& code) {
  MYLOGGER(trace_function, clean_function_name(), clean_function_name(), SLOG_FUNC_EVAL)
  MYLOGGER_MSG(trace_function, "code: " + code._to_str() + ", m_type: " + Node::_to_str(code.m_type), SLOG_FUNC_EVAL)
  switch(code.m_type) {
  case Node::Type::Token: {
    //cout << "eval token " <<  code._to_str() << "\n";
    auto value = code.value();
    //cout << clean_function_name() + ": value : " << *value <<  ", mtype:" << Node::_to_str(value->m_type) + "\n\n";
    auto ret_status = eval_no_eval_rptr(process, *value);
    if(!ret_status.first) {
      cerr << "eval token error:" << code._to_str() << "\n";
    }
    return ret_status;
  }
  case Node::Type::Identifier: {
    auto identifier = code.value()->_to_str();
    cout << clean_function_name() + " :identifier: " << identifier << "\n";
    auto scope = process.current_scope();
    auto value_status_ref = scope->lookup(identifier);
    if(value_status_ref.first) {

      auto &node_value = value_status_ref.second;
      if(node_value.m_type==Node::Type::Raw) {
        //cout << "1 value: " << node_value.get_node()._to_str() << "\n";
        return {true, Node::create(node_value._get_ptr_r())};
      }
      cout << " 2 value: " << value_status_ref.second._to_str() << "\n";
      return {true, value_status_ref.second.clone()};

    } else {
      auto msg = clean_function_name() + ": identifier: " + identifier + " not found!";
      cerr  << msg << "\n";
      return {false, Node::create_error(Node::Error::Type::SymbolNotFound, msg)};
    }
  }
  default:
    return eval(process, code);
  }
}


Node::OpStatus Lisp::eval(Process& process, Node::Vector& cc_vec, UnsignedInteger start){
  MYLOGGER(trace_function, clean_function_name(), clean_function_name(), SLOG_FUNC_EVAL)
   MYLOGGER_MSG(trace_function, "cc_vec: " + Node::_to_str(cc_vec), SLOG_FUNC_EVAL)
   MYLOGGER_MSG(trace_function, "start: " + to_string(start), SLOG_FUNC_EVAL)

  // std::cout << "calling: " << clean_function_name() << "\n";

  if(cc_vec.size() == 0) return {true, Node::create()};

  ////auto &node_head = cc_vec[start]->get_node();
  auto op_node_status = eval_no_eval_rptr(process, *cc_vec[start]);
  
  if(!op_node_status.first) return op_node_status;

  //auto &node_head  = *op_node_status.second;
  auto &node_head  = op_node_status.second->get_node();


  switch (node_head.m_type) {
  case Node::Type::Op: {
    //cout << "eval(): type is op : " <<  Lisp::_to_str( node_head._get_op()) << "!\n";
    return Lisp::eval_lisp_op(process, cc_vec, start+1, node_head._get_op());
  }

  // this might need to be deleted
  /*
  case Node::Type::Identifier:  // function call (identifier 1 2 3)
  case Node::Type::Identifier_g:
  case Node::Type::Identifier_m: {
    cout <<  clean_function_name() + ":Node::Type::Vector:Identifier :head:" 
      << node_head<< "\ncc_vec:" <<   Node::_to_str(cc_vec) << "\n";
    auto identifier = cc_vec[start]->value()->_to_str();
    return eval_identifier_head(process, cc_vec, start+1, identifier);
  }
  */
  case Node::Type::Meta: {
    cout << clean_function_name() +  ":eval meta: \n";
    cout << "node_head: " << node_head << "\n";
    cout << "cc_vec: " << Node::_to_str(cc_vec)<< "\n";
    //return eval_meta_head(process, dynamic_cast<Meta&>(node_head), cc_vec);

    return {true, Node::create()};

  }

  case Node::Type::Vector: { 

    return eval_each_element(process, cc_vec, start);

    /*
    //cout <<  clean_function_name() + "Type::Vector:" << Node::_to_str(cc_vec) << "\n";
    //cout <<  ":node_head:" << node_head._to_str() << "\n";

    auto rest_vec_status = eval_each_element(process, cc_vec, start);
    if(!rest_vec_status.first) {
      auto msg = clean_function_name() + ": eval_each_element(...): returned error!\n";
      //return {false, Node::create(Node::Type::Null)};
      return {false, Node::create_error(Node::Error::Type::Unknown,  msg)};
    }
    MYLOGGER_MSG(trace_function, "rest_vec: " + rest_vec_status.second->_to_str(), SLOG_FUNC_EVAL)
    return rest_vec_status;
    */


  }

  
  default:{
    return eval_each_element(process, cc_vec, start);
    /*
    //cout << clean_function_name() +": default: " << " node_head: " << node_head._to_str() << "\n";

    auto rest_vec_status = eval_each_element(process, cc_vec, start );
    if(!rest_vec_status.first) {
      auto msg = clean_function_name() + ": eval_each_element(...): returned error!\n";
      return {false, Node::create(Node::Type::Null)};
    }
    return rest_vec_status;
    */
  }}

}

Node::OpStatus Lisp::eval_identifier_head(Process& process, Node::Vector& cc_vec, UnsignedInteger start, string identifier) {
  MYLOGGER(trace_function, clean_function_name(), clean_function_name(), SLOG_FUNC_EVAL)
   MYLOGGER_MSG(trace_function, "cc_vec: " + Node::_to_str(cc_vec), SLOG_FUNC_EVAL)
   MYLOGGER_MSG(trace_function, "start: " + to_string(start), SLOG_FUNC_EVAL)

  // std::cout << "calling: " << clean_function_name() << "\n";

  auto scope = process.current_scope();
  auto value_status_ref = scope->lookup(identifier);

  if(!value_status_ref.first) {
    auto msg = clean_function_name() + ": identifier: " + identifier + " not found!";
    cerr << msg << "\n";
    return {false, Node::create(Node::Type::Null)};
  }

  cout << clean_function_name()+ ":  value: " << value_status_ref.second._to_str() << "\n";
  return {true, value_status_ref.second.clone()};

}

Node::OpStatus Lisp::eval_lisp_op(Process& process, Node::Vector& cc_vec, UnsignedInteger start, Node::Op op){
  MYLOGGER(trace_function, clean_function_name(), clean_function_name(), SLOG_FUNC_EVAL)
   MYLOGGER_MSG(trace_function, "cc_vec: " + Node::_to_str(cc_vec), SLOG_FUNC_EVAL)
   MYLOGGER_MSG(trace_function, "start: " + to_string(start), SLOG_FUNC_EVAL)

  // std::cout << "calling: " << clean_function_name() << "\n";

  if(cc_vec.size() == 0) return {true, Node::create()};

  //switch(op_node_status.second->_get_op()) {

  switch(op) {
  case Op::kernel:  
  case Op::root: { 
    cout <<"op::root!\n";
    return {true, Node::create(m_root)}; 
  }

  case Op::add: {
    //cout << "op status add: " <<  op_node_status << "\n";
    auto result_status = add(process, cc_vec, start) ;
    cout << "add result status : " <<  result_status << "\n";
    return result_status;
  }
  case Op::sub: {
    //cout << "op status sub: " <<  op_node_status << "\n";
    //return {true, Node::create(true)};
    break;
  }
  case Op::mul: {
    //cout << "op status mul: " <<  op_node_status << "\n";
    auto result_status = mul(process, cc_vec, start) ;

    //cout << "mul result status : " <<  result_status << "\n";
    return result_status;
  }
  case Op::setq: { return setq(process, cc_vec, start ); }
  case Op::push_back: { return push_back(process, cc_vec, start ); }
  case Op::pop_back: { return pop_back(process, cc_vec, start ); }
  case Op::push_front: { return push_front(process, cc_vec, start ); }
  case Op::pop_front: { return pop_front(process, cc_vec, start ); }
  case Op::vector: { return eval_each_element(process, cc_vec, start); }
  case Op::eval: { return eval_eval(process, cc_vec, start); }
  case Op::index: { return index(process, cc_vec, start); }
  case Op::first: { return first(process, cc_vec, start); }
  case Op::last: { return last(process, cc_vec, start); }
  case Op::rest: { return rest(process, cc_vec, start); }
  case Op::set_element: { return set_element(process, cc_vec, start); }
  case Op::defmacro: { return defmacro(process, cc_vec, start); }
  case Op::macro: { return call_macro(process, cc_vec, start); }
  case Op::symbols: { 
    auto scope = process.current_scope();
    if(scope==nullptr) {
      cout << "scope is null\n";
      return {false, Node::create()};
    }
    auto symbols = scope->get_symbols();
    if(symbols==nullptr) {
      cout << "symbols ptr is null\n";
      return {false, Node::create()};
    }
    cout << "symbols:  " <<  scope->get_symbols()->_to_str() << "\n";
    return {true, Node::create(true)};
  }


  case Op::print: {
    auto result_status = eval_each_element(process, cc_vec, start) ;
    if(!result_status.first) return {true, Node::create(Atom::ok, Node::Type::Atom)};

    cout << "print: " << result_status << "\n";
    for(const auto &v : result_status.second->_get_vector_ref() ) {
      v->print(); //cout << v->get_node()._to_str() ;
    }

    return {true, Node::create(Atom::ok, Node::Type::Atom)};
  }
  default:{
    cout << "unknown lisp op: " <<  Lisp::_to_str(op) << "\n";

  }}


  return {true, Node::create(true)};
}

Node::OpStatus Lisp::eval_eval(Process& process, Node::Vector& cc_vec, UnsignedInteger start){
  MYLOGGER(trace_function, clean_function_name(), clean_function_name(), SLOG_FUNC_EVAL)
  MYLOGGER_MSG(trace_function, "cc_vec: " + Node::_to_str(cc_vec), SLOG_FUNC_EVAL)
  MYLOGGER_MSG(trace_function, "start: " + to_string(start), SLOG_FUNC_EVAL)


  auto rest_vec_status = eval_each_element(process, cc_vec, start);

  if(!rest_vec_status.first) {
    auto msg = clean_function_name() + ": eval_each_element(...): returned error!\n";
    return {false, Node::create(Node::Type::Null)};
  }
  //cout << clean_function_name() +  ": rest_vec_status " << rest_vec_status << "\n";

  return eval(process, rest_vec_status.second->_get_vector_ref(), 0); 


}

Node::OpStatus Lisp::eval_each_element(Process& process, Node::Vector& cc_vec, UnsignedInteger start, UnsignedInteger prepend_count){
  MYLOGGER(trace_function, clean_function_name(), clean_function_name(), SLOG_FUNC_EVAL)
  MYLOGGER_MSG(trace_function, "cc_vec: " + Node::_to_str(cc_vec), SLOG_FUNC_EVAL)
  MYLOGGER_MSG(trace_function, "start: " + to_string(start), SLOG_FUNC_EVAL)

  // std::cout << "calling: " << clean_function_name() << "\n";

  Vector result_vec; result_vec.resize(prepend_count);
  UnsignedInteger s=cc_vec.size();
  if(start>s) return {true, Node::create(move(result_vec))};

  for(UnsignedInteger i=start; i< s; i++) {
    auto result_status  = eval(process, *cc_vec[i]);
    if(!result_status.first) {
//      cerr << clean_function_name() +  ": eval error  " << result_status << "\n";
      return {false, Node::create()};
    }
 //   cout << clean_function_name() + ": result_status " << result_status <<"\n";
    result_vec.push_back(move(result_status.second));
  }
  //cout << clean_function_name() + ": " + Node::_to_str( result_vec) <<"\n";

  return {true, Node::create(move(result_vec))};
}

Node::OpStatus Lisp::eval_meta_single(Process& process, Meta& obj) {
  MYLOGGER(trace_function, clean_function_name(), clean_function_name(), SLOG_FUNC_EVAL)
  auto meta_class_type = obj.m_cc_class->_get_type();
  switch(meta_class_type) {
  case Node::Type::Op: {
    //cout << clean_function_name() + ": meta: " + obj._to_str() << "\n";
    auto op  = obj.m_cc_class->_get_op();
    auto &cc_vec_code  = obj.m_vector_array->_get_vector_ref();
    return eval_lisp_op(process, cc_vec_code, 1, op);
  }
  case Node::Type::Atom: {}
  default:{}
  }
  return {true, obj.clone()};
}

Node::OpStatus Lisp::eval_meta_head(Process& process, Meta& obj, Node::Vector& cc_vec_code) {
  MYLOGGER(trace_function, clean_function_name(), clean_function_name(), SLOG_FUNC_EVAL)
  auto meta_class_type = obj.m_cc_class->_get_type();
  switch(meta_class_type) {
  case Node::Type::Op: {
    cout << clean_function_name() + ": meta: " + obj._to_str() << "\n"
    << Node::_to_str(cc_vec_code) << "\n";

    //auto op  = obj.m_cc_class->_get_op();
    //auto &cc_vec_code  = obj.m_vector_array->_get_vector_ref();
    //return eval_lisp_op(process, cc_vec_code, 1, op);
    return {true, Node::create()};
  }
  case Node::Type::Atom: {}
  default:{}
  }
  return {true, obj.clone()};



}

}