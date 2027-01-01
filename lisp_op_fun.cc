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

Node::OpStatus Lisp::setq(Process& process, Node::Vector& cc_vec, UnsignedInteger start) {
  MYLOGGER(trace_function, clean_function_name(), clean_function_name(), SLOG_FUNC_EVAL)
    //cout << "setq: cc_vec: " <<  Node::_to_str( cc_vec) << "\n";
    
    auto scope= process.current_scope();
    
    if(!scope) {
      cerr  << clean_function_name() + ":scope status: " << scope->_to_str()<< "\n";
      return {false, Node::create()};
    }
    auto identifier = cc_vec[start]->value()->_to_str();
    //cout << "setq identifier: " << identifier << "\n";
    //auto value = eval(process, *cc_vec[start+1]);
    auto value = eval_no_eval_rptr(process, *cc_vec[start+1]);
    if(!value.first) {
      cerr  << clean_function_name() + ": setq " + identifier + " value! " << scope->_to_str()<< "\n";
      return {false, Node::create()};
    }
    //scope->add(cc_vec[start]->_to_str(), move(cc_vec[start+1]) );
    //scope->add(cc_vec[start]->_to_str(), move(value.second));

    //scope->add(identifier, move(value.second));
    // add check if an object before register
    switch(value.second->m_type) {
    case Node::Type::Vector:
    case Node::Type::DeQue:
    case Node::Type::List:
    case Node::Type::Meta: {
      scope->add(identifier, process.object_register(move(value.second)));
      break;
    }
    default: { scope->add(identifier, move(value.second));
    }}


    //cout << "scope after setq: scope---:\n" <<  scope->_to_str() << "\n---\n\n";

    return {true, Node::create(Atom::ok, Node::Type::Atom)};


}


Node::OpStatus Lisp::push_back(Process& process, Node::Vector& cc_vec, UnsignedInteger start) {
  MYLOGGER(trace_function, clean_function_name(), clean_function_name(), SLOG_FUNC_EVAL)

  auto scope= process.current_scope();
  
  if(!scope) {
    cerr  << clean_function_name() + ":scope status: " << scope->_to_str()<< "\n";
    return {false, Node::create()};
  }
  auto value = eval(process, *cc_vec[start+1]);
  if(!value.first) {
    cerr  << clean_function_name() + ": " + " value eval! " << scope->_to_str()<< "\n";
    return {false, Node::create()};
  }


  auto identifier = cc_vec[start]->value()->_to_str();
  auto identifer_status_ref = scope->lookup(cc_vec[start].get());

  if(!identifer_status_ref.first) {
    auto msg = clean_function_name() + ": identifier: " + identifier + " not found!";
    cerr << msg << "\n";
    return {false, Node::create(Node::Type::Null)};
  }

  identifer_status_ref.second.push_back(move(value.second));
  return {true, Node::create(Atom::ok, Node::Type::Atom)};

}


Node::OpStatus Lisp::pop_back(Process& process, Node::Vector& cc_vec, UnsignedInteger start) {
  MYLOGGER(trace_function, clean_function_name(), clean_function_name(), SLOG_FUNC_EVAL)

  auto scope= process.current_scope();
  
  if(!scope) {
    cerr  << clean_function_name() + ":scope status: " << scope->_to_str()<< "\n";
    return {false, Node::create()};
  }
  

  auto identifier = cc_vec[start]->value()->_to_str();
  auto identifer_status_ref = scope->lookup(cc_vec[start].get());
  if(!identifer_status_ref.first) {
    auto msg = clean_function_name() + ": identifier: " + identifier + " not found!";
    cerr << msg << "\n";
    return {false, Node::create(Node::Type::Null)};
  }

  auto value = identifer_status_ref.second.pop_back();
  if(!value.first) {
    cerr  << clean_function_name() + ": " + " value eval! " << scope->_to_str()<< "\n";
    return {true, Node::create(Atom::error, Node::Type::Atom)};
  }
  return value;
}


Node::OpStatus Lisp::push_front(Process& process, Node::Vector& cc_vec, UnsignedInteger start) {
  MYLOGGER(trace_function, clean_function_name(), clean_function_name(), SLOG_FUNC_EVAL)

  auto scope= process.current_scope();
  
  if(!scope) {
    cerr  << clean_function_name() + ":scope status: " << scope->_to_str()<< "\n";
    return {false, Node::create()};
  }
  auto value = eval(process, *cc_vec[start+1]);
  if(!value.first) {
    cerr  << clean_function_name() + ": " + " value eval! " << scope->_to_str()<< "\n";
    return {false, Node::create()};
  }



  auto identifier = cc_vec[start]->value()->_to_str();
  //auto identifer_status_ref = scope->lookup(cc_vec[start]->value());
  auto identifer_status_ref = scope->lookup(cc_vec[start].get());


  if(!identifer_status_ref.first) {
    auto msg = clean_function_name() + ": identifier: " + identifier + " not found!";
    cerr << msg << "\n";
    return {false, Node::create(Node::Type::Null)};
  }

  identifer_status_ref.second.push_front(move(value.second));
  return {true, Node::create(Atom::ok, Node::Type::Atom)};

}



Node::OpStatus Lisp::pop_front(Process& process, Node::Vector& cc_vec, UnsignedInteger start) {
  MYLOGGER(trace_function, clean_function_name(), clean_function_name(), SLOG_FUNC_EVAL)

  auto scope= process.current_scope();
  
  if(!scope) {
    cerr  << clean_function_name() + ":scope status: " << scope->_to_str()<< "\n";
    return {false, Node::create()};
  }
  

  auto identifier = cc_vec[start]->value()->_to_str();
  auto identifer_status_ref = scope->lookup(identifier);

  if(!identifer_status_ref.first) {
    auto msg = clean_function_name() + ": identifier: " + identifier + " not found!";
    cerr << msg << "\n";
    return {false, Node::create(Node::Type::Null)};
  }
  if(identifer_status_ref.second._size() == 0) {
    auto msg = clean_function_name() + ": identifier: " + identifier + " empty!";
    cerr << msg << "\n";
    return {false, Node::create(Node::Type::Null)};
  }

  auto value = identifer_status_ref.second.pop_front();
  if(!value.first) {
    cerr  << clean_function_name() + ": " + " value eval! " << scope->_to_str()<< "\n";
    return {true, Node::create(Atom::error, Node::Type::Atom)};
  }
  return value;
}


Node::OpStatus Lisp::index(Process& process, Node::Vector& cc_vec, UnsignedInteger start) {
  MYLOGGER(trace_function, clean_function_name(), clean_function_name(), SLOG_FUNC_EVAL)

  auto scope= process.current_scope();
  
  if(!scope) {
    cerr  << clean_function_name() + ":scope status: " << scope->_to_str()<< "\n";
    return {false, Node::create()};
  }
  auto idx_status = eval(process, *cc_vec[start+1]);
  if(!idx_status.first) {
    cerr  << clean_function_name() + ": " + " value eval! " << scope->_to_str()<< "\n";
    return {false, Node::create()};
  }
  //auto idx = idx_status.second->_get_unsigned_integer();
  Node::Integer idx;
  try { idx = idx_status.second->_get_integer();
  } catch(...) {
    auto msg = clean_function_name() + ": Index Integer Error!";
    cerr << msg << "\n";
    return {false, Node::create(Node::Type::Null)};
  }


  /*
  auto identifier = cc_vec[start]->value()->_to_str();
  auto seq_status_ref = scope->lookup(cc_vec[start].get());
  if(!seq_status_ref.first) {
    auto msg = clean_function_name() + ": identifier: " + identifier + " not found!";
    cerr << msg << "\n";
    return {false, Node::create(Node::Type::Null)};
  }
  */
  auto seq_status = eval(process, *cc_vec[start]);
  auto &seq = seq_status.second;
  if(idx >= seq->_size() || idx < 0) {
    auto msg = clean_function_name() + ": index out of bound: " + to_string(idx) + "!";
    cerr << msg << "\n";
    return {false, Node::create(Node::Type::Null)};

  }

  if(!seq_status.first)  return seq_status; 

  return {true, (*seq_status.second)[idx].second.clone()};



}

// set_element var index_num value

Node::OpStatus Lisp::set_element(Process& process, Node::Vector& cc_vec, UnsignedInteger start) {
  MYLOGGER(trace_function, clean_function_name(), clean_function_name(), SLOG_FUNC_EVAL)

  auto scope= process.current_scope();
  
  if(!scope) {
    cerr  << clean_function_name() + ":scope status: " << scope->_to_str()<< "\n";
    return {false, Node::create()};
  }


  auto idx_status = eval(process, *cc_vec[start+1]);
  if(!idx_status.first) {
    cerr  << clean_function_name() + ": " + " value eval! " << scope->_to_str()<< "\n";
    return {false, Node::create()};
  }
  //auto idx = idx_status.second->_get_unsigned_integer();
  Node::UnsignedInteger idx;
  try { idx = idx_status.second->_get_integer();
  } catch(...) {
    auto msg = clean_function_name() + ": Index Integer Error!";
    cerr << msg << "\n";
    return {false, Node::create(Node::Type::Null)};
  }


  auto identifier = cc_vec[start]->value()->_to_str(); 
  //auto seq_status = eval(process, *cc_vec[start]); // return a status of ptr_R
  auto seq_status = eval_no_eval_rptr(process, *cc_vec[start]); // return a status of ptr_R

  auto &seq = seq_status.second->get_node();
  if(!seq_status.first)  return seq_status; 
  if(idx >= seq._size() || idx < 0) {
    auto msg = clean_function_name() + ": index out of bound: " + to_string(idx) + "!";
    cerr << msg << "\n";
    return {false, Node::create(Node::Type::Null)};

  }


  auto value = eval(process, *cc_vec[start+2]);
  cout << clean_function_name() + ":value_status: " << value << "\n";
  if(!value.first) {
    cerr  << clean_function_name() + ": " + " value eval! " << scope->_to_str()<< "\n";
    return {false, Node::create()};
  }

  //seq[idx].second = move(value.second);
  //seq[idx].second.set(  move(value.second));
  //seq[idx].second.set(  process.object_register(move(value.second)));
  //seq.set( idx, process.object_register(move(value.second)));
  cout << clean_function_name() + "1 :seq: " << seq._to_str() << "\n";
  seq.set( idx, move(value.second));
  cout << clean_function_name() + "2 :seq: " << seq._to_str() << "\n";
  return {true, Node::create(Atom::ok, Node::Type::Atom)};

}

Node::OpStatus Lisp::first(Process& process, Node::Vector& cc_vec, UnsignedInteger start) {
  MYLOGGER(trace_function, clean_function_name(), clean_function_name(), SLOG_FUNC_EVAL)

  auto scope= process.current_scope();
  
  if(!scope) {
    cerr  << clean_function_name() + ":scope status: " << scope->_to_str()<< "\n";
    return {false, Node::create()};
  }

  // add value() if it's lookup_t before string
  auto identifier = cc_vec[start]->value()->_to_str();
  auto seq_status_ref = scope->lookup(cc_vec[start].get());
  if(!seq_status_ref.first) {
    auto msg = clean_function_name() + ": identifier: " + identifier + " not found!";
    cerr << msg << "\n";
    return {false, Node::create(Node::Type::Null)};
  }
  auto &seq = seq_status_ref.second;
  return {true, seq[0l].second.clone()};
}

Node::OpStatus Lisp::last(Process& process, Node::Vector& cc_vec, UnsignedInteger start) {
  MYLOGGER(trace_function, clean_function_name(), clean_function_name(), SLOG_FUNC_EVAL)

  auto scope= process.current_scope();
  
  if(!scope) {
    cerr  << clean_function_name() + ":scope status: " << scope->_to_str()<< "\n";
    return {false, Node::create()};
  }

  // add value() if it's lookup_t before string
  auto identifier = cc_vec[start]->value()->_to_str();
  auto seq_status_ref = scope->lookup(cc_vec[start].get());
  if(!seq_status_ref.first) {
    auto msg = clean_function_name() + ": identifier: " + identifier + " not found!";
    cerr << msg << "\n";
    return {false, Node::create(Node::Type::Null)};
  }
  auto &seq = seq_status_ref.second;
  return {true, seq.back().second.clone()};
}


Node::OpStatus Lisp::rest(Process& process, Node::Vector& cc_vec, UnsignedInteger start) {
  MYLOGGER(trace_function, clean_function_name(), clean_function_name(), SLOG_FUNC_EVAL)
  auto scope= process.current_scope();
  
  if(!scope) {
    cerr  << clean_function_name() + ":scope status: " << scope->_to_str()<< "\n";
    return {false, Node::create()};
  }

  
  /*
  // add value() if it's lookup_t before string
  auto identifier = cc_vec[start]->value()->_to_str();
  auto seq_status_ref = scope->lookup(cc_vec[start].get());
  if(!seq_status_ref.first) {
    auto msg = clean_function_name() + ": identifier: " + identifier + " not found!";
    cerr << msg << "\n";
    return {false, Node::create(Node::Type::Null)};
  }
  auto &seq = seq_status_ref.second;
*/
  auto seq_status = eval(process, *cc_vec[start]);
  if(!seq_status.first) {
    auto msg = clean_function_name() + ": sequence eval  error!";
    cerr << msg << "\n";
    return {false, Node::create(Node::Type::Null)};
  }
  auto &seq  = seq_status.second->get_node();



  Vector result_cc_vec; UnsignedInteger cc_vec_size=cc_vec.size();
  result_cc_vec.reserve(cc_vec_size - 1);


  for(UnsignedInteger i=start; i<=cc_vec_size; i++ ) {
    auto &ele = seq[i].second;
    result_cc_vec.push_back(ele.clone());
  }
  
  return {true, Node::create(move(result_cc_vec))};
}



Node::OpStatus Lisp::defmacro(Process& process, Node::Vector& cc_vec, UnsignedInteger start) {
  MYLOGGER(trace_function, clean_function_name(), clean_function_name(), SLOG_FUNC_EVAL)

  cout << clean_function_name() << "\n";

  auto scope= process.current_scope();
  if(!scope) {
    cerr  << clean_function_name() + ":scope status: " << scope->_to_str()<< "\n";
    return {false, Node::create()};
  }

  auto identifier = cc_vec[start]->value()->_to_str();

  auto code_block = make_unique<Meta>();
  code_block->m_cc_class->set_value_type(Node::Op::macro, Node::Type::Op);


  code_block->m_vector_array->reserve(3);
  code_block->m_vector_array->push_back(Node::create(identifier));
  
  auto arg = cc_vec[start+1]->clone(); // arg //cout << "arg: " << arg->_to_str() << "\n";
  auto code  = cc_vec[start+2]->clone(); //cout << "code: " << code->_to_str() << "\n";

  code_block->m_vector_array->push_back(move(arg)); // arg
  code_block->m_vector_array->push_back(move(code)); 

  scope->add(identifier, move(code_block));

  cout << "\n";

  return {true, Node::create(Atom::ok, Node::Type::Atom)};




  //scope->add(identifier, move(value.second));

}

Node::OpStatus Lisp::call_macro(Process& process, Node::Vector& cc_vec_code, int start) {
  MYLOGGER(trace_function, clean_function_name(), clean_function_name(), SLOG_FUNC_EVAL)
  cout << clean_function_name() +  ": call macro: " + Node::_to_str(cc_vec_code) +  "\n";
  return {true, Node::create(5555555l)};

}


}