#ifndef __LISP_HH__
#define __LISP_HH__

#pragma once
#include <string>
#include <memory>
#include <unordered_map>
#include "lang.hh"
#include "node.hh"


using namespace  std;
namespace Loosh 
{


class Environment;
class LispReader;
class Interactive;
class Tree;


 static const vector<string> cc_path_module; 


class Lisp : public Lang {
  friend class Node;
  friend class Environment;
  friend class Tree;
  friend class Interactive;

  friend class Interactive;
  //unique_ptr<LispReader> reader;
  LispReader& reader; // this is the language lexer and parser , not input prompt reader

  Interactive *interface; // user interface with command line, repl prompt, 

  Meta* m_lisp; // tree->:lang->:lisp->
  Node* m_ops; // tree->:lang->:lisp->:ops
  Meta* m_process; // process branch

public:
  using Op=Node::Op;
  using List = list<unique_ptr<Node>>;
  using Vector = vector<unique_ptr<Node>>;


//  Lisp(Environment& env);

  Lisp(Tree* t, LispReader& r);
  static string _to_str(Lisp::Op op);
  void set_op_str() ;
  Node::OpStatus str_to_op(const string &input) ; // convert lisp string op keyword string 


  Node::OpStatus eval(Process& process, Node& code);
  Node::OpStatus eval_no_eval_rptr(Process& process, Node& code);

  Node::OpStatus eval(Process& process, Node::Vector& cc_vec_code, UnsignedInteger start);
  Node::OpStatus eval_eval(Process& process, Node::Vector& cc_vec_code, UnsignedInteger start);

  Node::OpStatus eval_lisp_op(Process& process, Node::Vector& cc_vec_code, UnsignedInteger start, Op op);
  Node::OpStatus eval_meta_single(Process& process, Meta& obj);
  Node::OpStatus eval_meta_head(Process& process, Meta& obj, Node::Vector& cc_vec_code);
  Node::OpStatus eval_identifier_head(Process& process, Node::Vector& cc_vec_code, UnsignedInteger start, string identifier);

   // eval individual items and return vec
  Node::OpStatus eval_each_element(Process& process, Node::Vector& cc_vec_code, UnsignedInteger start, UnsignedInteger prepend_count=0);

  // call
  Node::OpStatus call_macro(Process& process, Node::Vector& cc_vec_code, int start);

  //
  Node::OpStatus setq(Process& process, Node::Vector& cc_vec_code, UnsignedInteger start);

  Node::OpStatus push_back(Process& process, Node::Vector& cc_vec_code, UnsignedInteger start);
  Node::OpStatus pop_back(Process& process, Node::Vector& cc_vec_code, UnsignedInteger start);

  Node::OpStatus push_front(Process& process, Node::Vector& cc_vec_code, UnsignedInteger start);
  Node::OpStatus pop_front(Process& process, Node::Vector& cc_vec_code, UnsignedInteger start);

  Node::OpStatus index(Process& process, Node::Vector& cc_vec_code, UnsignedInteger start);
  Node::OpStatus set_element(Process& process, Node::Vector& cc_vec_code, UnsignedInteger start);
  Node::OpStatus first(Process& process, Node::Vector& cc_vec_code, UnsignedInteger start);
  Node::OpStatus last(Process& process, Node::Vector& cc_vec_code, UnsignedInteger start);
  Node::OpStatus rest(Process& process, Node::Vector& cc_vec_code, UnsignedInteger start);

  Node::OpStatus ret_vector(Process& process, Node::Vector& cc_vec_code, UnsignedInteger start);
  Node::OpStatus ret_list(Process& process, Node::Vector& cc_vec_code, UnsignedInteger start);
  Node::OpStatus ret_deque(Process& process, Node::Vector& cc_vec_code, UnsignedInteger start);
  Node::OpStatus defmacro(Process& process, Node::Vector& cc_vec_code, UnsignedInteger start);
  Node::OpStatus defmacro(Scope& scope, unique_ptr< Meta>  code);


  Node::OpStatus add(Process& process, const  Vector& vector, UnsignedInteger start) ;
  Node::OpStatus mul(Process& process, const  Vector& vector, UnsignedInteger start) ;



  //-- utilies to communicate with out side. aka interactive 
  Node::OpStatus run_program(int argc, char *argv[]) override; // create module structure 
  Node::OpStatus build_program() override; // create module structure 
  Node::OpStatus build_file_str(const string& input) override; // create module structure 

  // build lisp lang code structure 
  Node::OpStatus parse_build(Node& tokens) ;


  Node::OpStatus load_source(const string&file) const;
  



    // 
  Node::OpStatus build_parsed_list(Node& node);
  Node::OpStatus build_parsed_vector(Node& node);
  Node::OpStatus build_parsed_deque(Node& node);
  // 
  Node::OpStatus build_parsed_list(List& cc_list);
  Node::OpStatus build_parsed_pipe(List& cc_list);
  Node::OpStatus build_parsed_vector(List& cc_list);
  Node::OpStatus build_parsed_deque(List& cc_list);
  Node::OpStatus build_parsed_map(List& cc_list); // ((k1 v1)(k2 v2)...)
  Node::OpStatus build_parsed_alias(List& cc_list); // ((k1 v1)(k2 v2)...)

  Node::OpStatus build_parsed_fun(List& cc_list); // (fun_name (param_list)(code list))
  Node::OpStatus build_parsed_macro(List& cc_list); // (fun_name (param_list)(code list))
  Node::OpStatus build_parsed_module(List& cc_list); // (fun_name (param_list)(code list))
  Node::OpStatus build_parsed_class(List& cc_list); // (fun_name (param_list)(code list))
  Node::OpStatus build_parsed_root(List& cc_list); // (fun_name (param_list)(code list))

  //
  Node::OpStatus build_parsed_def(List& cc_list);
  Node::OpStatus build_parsed_if(List& cc_list);

  //OpStatus attach_cc_fun(const string&name, const Node::Fun& f);// create module structure 
  //OpStatus attach_cc_fun(const string&name_mod, const string&name_fun, const Node::Fun& f);// create module structure 
  //OpStatus attach_cc_fun(const vector<string>&name, const Node::Fun& f);// 

  Node::OpStatusRef symbol_lookup(Node&process, const string&name ) ; // 
  Node::OpStatusRef symbol_lookup_frame(Node&process, Node&frame, const string&name ) ; // 

  // auto complete
  vector<string> get_local_vars(Node&process);


  
  //template <typename T>

  //OpStatus build_parsed_func(List& list) ;

  Node::OpStatus use_at_parse_build(List& cc_list);
  Node::OpStatus use_at_run(Node&process, const Vector &cc_vec, size_t start=0);





};



}

#endif