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


namespace Loosh 
{


Node::OpStatus Lisp::eval(Process& process, Node& code) {
  MYLOGGER(trace_function, clean_function_name(), clean_function_name(), SLOG_FUNC_INFO)


  switch(code.m_type) {
  case Node::Type::Token: {
    //cout << "eval token " <<  code._to_str() << "\n";
    auto value = code.value();
    //cout << clean_function_name() + ": value : " << *value <<  ", mtype:" << Node::_to_str(value->m_type) + "\n\n";
    auto ret_status = eval(process, *value);
    if(!ret_status.first) {
      cerr << "eval token error:" << code._to_str() << "\n";
      return ret_status;
    }
    return  ret_status;}
  case Node::Type::Vector: {
    auto &cc_vec = code._get_vector_ref();
    return eval(process, cc_vec, 0);
  }
  case Node::Type::Identifier: {
    auto identifier = code.value()->_to_str();
    //cout << clean_function_name() + " : " << " identifier: " << identifier << "\n";
    auto scope = process.current_scope();
    auto value_status_ref = scope->lookup(identifier);
    if(value_status_ref.first) {

      //cout << " value: " << value_status_ref.second._to_str() << "\n";
      return {true, value_status_ref.second.clone()};

    } else {
      auto msg = clean_function_name() + ": identifier: " + identifier + " not found!";
      cerr  << msg << "\n";
      return {false, Node::create_error(Node::Error::Type::SymbolNotFound, msg)};
    }
    //    if(!scope->is_scope()) { cerr << "scope is not scope\n"; }
    //if(scope)  { cout << "socpe: Identifier: " <<  identifier << ": " << scope->lookup(identifier) << "\n"; }

    break;
  }
  case Node::Type::Raw: {
    cout << "eval raw!\n";
    return {true, Node::create(code._to_str())};
  }
  default: {
    //cout << clean_function_name() + "default: " << code <<  "mtype: " << Node::_to_str(code.m_type) + "\n";
  }}
  
  return {true, code.clone()};
}

Node::OpStatus Lisp::eval(Process& process, Node::Vector& cc_vec, UnsignedInteger start){
  MYLOGGER(trace_function, clean_function_name(), clean_function_name(), SLOG_FUNC_INFO)
  if(cc_vec.size() == 0) return {true, Node::create()};

  ////auto &node_head = cc_vec[start]->get_node();
  auto op_node_status = eval(process, *cc_vec[start]);
  auto &node_head  = *op_node_status.second;


  switch (node_head.m_type) {
  case Node::Type::Op: {
    //cout << "eval(): type is op : " <<  Lisp::_to_str( node_head._get_op()) << "!\n";
    return Lisp::eval_lisp_op(process, cc_vec, start+1, node_head._get_op());
  }

  case Node::Type::Identifier:  // function call (identifier 1 2 3)
  case Node::Type::Identifier_g:
  case Node::Type::Identifier_m: {
    auto identifier = cc_vec[start]->value()->_to_str();
    return eval_identifier_head(process, cc_vec, start+1, identifier);


  }
  
  default:{
    cout << clean_function_name() +": " << " node_head: " << node_head._to_str() << "\n";
    return Lisp::eval_each_element(process, cc_vec, start);
  }}

}

Node::OpStatus Lisp::eval_identifier_head(Process& process, Node::Vector& cc_vec, UnsignedInteger start, string identifier) {
  MYLOGGER(trace_function, clean_function_name(), clean_function_name(), SLOG_FUNC_INFO)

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
  MYLOGGER(trace_function, clean_function_name(), clean_function_name(), SLOG_FUNC_INFO)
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
  case Op::setq: {
    //cout << "setq: cc_vec: " <<  Node::_to_str( cc_vec) << "\n";
    return setq(process, cc_vec, start );
    
    /*
    auto scope= process.current_scope();
    
    if(!scope) {
      cerr  << clean_function_name() + ":scope status: " << scope->_to_str()<< "\n";
      return {false, Node::create()};
    }
    auto identifier = cc_vec[start]->value()->_to_str();
    //cout << "setq identifier: " << identifier << "\n";
    auto value = eval(process, *cc_vec[start+1]);
    if(!value.first) {
      cerr  << clean_function_name() + ": setq " + identifier + " value! " << scope->_to_str()<< "\n";
      return {false, Node::create()};
    }
    //scope->add(cc_vec[start]->_to_str(), move(cc_vec[start+1]) );
    //scope->add(cc_vec[start]->_to_str(), move(value.second));
    scope->add(identifier, move(value.second));
    //cout << "scope after setq: scope---:\n" <<  scope->_to_str() << "\n---\n\n";

    return {true, Node::create()};
*/

  }
  case Op::push_back: {
    return push_back(process, cc_vec, start );
    /*
    auto scope= process.current_scope();
    
    if(!scope) {
      cerr  << clean_function_name() + ":scope status: " << scope->_to_str()<< "\n";
      return {false, Node::create()};
    }
    auto identifier = cc_vec[start]->value()->_to_str();
    auto value = eval(process, *cc_vec[start+1]);
    if(!value.first) {
      cerr  << clean_function_name() + ": setq " + identifier + " value! " << scope->_to_str()<< "\n";
      return {false, Node::create()};
    }
    auto identifer_status_ref = scope->lookup(identifier);
    if(!identifer_status_ref.first) {
      auto msg = clean_function_name() + ": identifier: " + identifier + " not found!";
      cerr << msg << "\n";
      return {false, Node::create(Node::Type::Null)};
    }
    identifer_status_ref.second.push_back(move(value.second));
    return {true, Node::create(Atom::ok, Node::Type::Atom)};
    */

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


Node::OpStatus Lisp::eval_each_element(Process& process, Node::Vector& cc_vec, UnsignedInteger start){
  MYLOGGER(trace_function, clean_function_name(), clean_function_name(), SLOG_FUNC_INFO)

  Vector result_vec;
  UnsignedInteger s=cc_vec.size();

  for(UnsignedInteger i=start; i< s; i++) {
    auto result_status  = eval(process, *cc_vec[i]);
    if(!result_status.first) {
//      cerr << clean_function_name() +  ": eval error  " << result_status << "\n";
      return {false, Node::create()};
    }
 //   cout << clean_function_name() + ": result_status " << result_status <<"\n";
    result_vec.push_back(move(result_status.second));
  }
  cout << clean_function_name() + ": " + Node::_to_str( result_vec) <<"\n";

  return {true, Node::create(move(result_vec))};
}


}