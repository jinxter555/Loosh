#include "node.hh"
#include "lisp.hh"

#define SLOG_DEBUG_TRACE_FUNC
#include "scope_logger.hh"

namespace Loosh 
{
//------------------------------------------------------------------------ Lisp Expr Keywords
void Lisp::set_op_str() {
  //auto m_ops = make_unique<Node>(Node::Type::Map);

  //{ done=0, Lparen, Rparen, closurable_begin, closurable_end
  m_ops->set("done", Op::done);
  m_ops->set("Lparen", Op::Lparen);
  m_ops->set("Rparen", Op::Rparen);
  m_ops->set("closurable_begin", Op::closurable_begin);
  m_ops->set("closurable_end", Op::closurable_end);

  m_ops->set("kernel", Op::kernel);
  m_ops->set("system", Op::system);
  m_ops->set("process", Op::process);
  m_ops->set("interpreter", Op::interpreter);
  m_ops->set("namespace", Op::namespace_);
  m_ops->set("nil",   Op::nil);
  m_ops->set("root",   Op::root);
  m_ops->set("atom",   Op::atom);
  m_ops->set("symbol",   Op::symbol);
  m_ops->set("symbols",   Op::symbols);
  m_ops->set("new",   Op::new_);
  m_ops->set("delete",   Op::delete_);
  m_ops->set("class",   Op::class_);
  m_ops->set("private",   Op::private_);
  m_ops->set("new", Op::new_);
  m_ops->set("clone", Op::clone);
  m_ops->set("use", Op::use);
  m_ops->set("error",Op::error);
  m_ops->set("noop", Op::noop);
  m_ops->set("identifier", Op::identifier);
  m_ops->set("scalar", Op::scalar);
  m_ops->set("literal", Op::literal);
  m_ops->set("quote", Op::quote);
  m_ops->set("unquote", Op::unquote);
  m_ops->set("list", Op::list);
  m_ops->set("vector", Op::vector);
  m_ops->set("deque", Op::deque);
  m_ops->set("hash", Op::hash);
  m_ops->set("ihash", Op::ihash);
  m_ops->set("cc_list", Op::cc_list);
  m_ops->set("cc_deque", Op::cc_deque);
  m_ops->set("cc_vector", Op::cc_vector);
  m_ops->set("var", Op::var);
  m_ops->set("setq", Op::setq);
  m_ops->set("setq_index", Op::setq_index);
  m_ops->set("set_element", Op::set_element);
  m_ops->set("set_element_index", Op::set_element_index);
  m_ops->set("assign", Op::assign);
  m_ops->set("car", Op::car);
  m_ops->set("cdr", Op::cdr);
  m_ops->set("map", Op::map);
  m_ops->set("index", Op::index);
  m_ops->set("head", Op::head);
  m_ops->set("body", Op::body);
  m_ops->set("tail", Op::tail);

  m_ops->set("push_front", Op::push_front);
  m_ops->set("push_back", Op::push_back);

  m_ops->set("pop_front", Op::pop_front);
  m_ops->set("pop_back", Op::pop_back);

  m_ops->set("first", Op::first);
  m_ops->set("last", Op::last);
  m_ops->set("rest", Op::rest);



  m_ops->set("add", Op::add);
  m_ops->set("sub", Op::sub); 
  m_ops->set("mul", Op::mul);
  m_ops->set("div", Op::div);
  m_ops->set("mod", Op::mod); 
  m_ops->set("def", Op::def); 
  m_ops->set("call", Op::call);
  m_ops->set("funcall", Op::funcall);
  m_ops->set("curry", Op::curry);
  m_ops->set("pipe", Op::pipe);
  m_ops->set("spawn", Op::spawn);
  m_ops->set("spin", Op::spin);
  m_ops->set("sleep", Op::sleep);
  m_ops->set("eval", Op::eval);
  m_ops->set("call_extern", Op::call_extern);
  m_ops->set("send", Op::send);
  m_ops->set("ret", Op::ret);
  m_ops->set("cond", Op::cond);
  m_ops->set("loop", Op::loop);
  m_ops->set("while", Op::while_);
  m_ops->set("return", Op::return_);
  m_ops->set("exit", Op::exit_);
  m_ops->set("continue", Op::continue_);
  m_ops->set("break", Op::break_);
  m_ops->set("repeat", Op::repeat);
  m_ops->set("for", Op::for_);
  m_ops->set("do", Op::do_);
  m_ops->set("faz", Op::faz);
  m_ops->set("print",Op::print);
  m_ops->set("printr",Op::printr);
  m_ops->set("module",Op::module_);
  m_ops->set("defun", Op::defun);
  m_ops->set("defmacro", Op::defmacro);
  m_ops->set("macro", Op::macro);
  m_ops->set("alias", Op::alias);
  m_ops->set("lambda", Op::lambda);
  m_ops->set("read", Op::read);
  m_ops->set("readline", Op::readline);
  m_ops->set("load", Op::load);
  m_ops->set("require", Op::require);
  m_ops->set("import", Op::import);
  m_ops->set("size", Op::size);
  m_ops->set("typeof", Op::typeof_);
  m_ops->set("is_atom", Op::is_atom);
  m_ops->set("is_integer", Op::is_integer);
  m_ops->set("is_float", Op::is_float);
  m_ops->set("is_string", Op::is_string);
  m_ops->set("is_list", Op::is_list);
  m_ops->set("is_cc_list", Op::is_cc_list);
  m_ops->set("is_deque", Op::is_deque);
  m_ops->set("is_vector", Op::is_vector);
  m_ops->set("is_hash", Op::is_hash);
  m_ops->set("is_ihash", Op::is_ihash);

  m_ops->set("+", Op::add);
  m_ops->set("-", Op::sub);
  m_ops->set("*", Op::mul);
  m_ops->set("/", Op::div);
  m_ops->set("%", Op::mod);

  m_ops->set("<", Op::lt);
  m_ops->set(">", Op::gt);
  m_ops->set("<=", Op::lteq);
  m_ops->set(">=", Op::gteq);
  m_ops->set("==", Op::eq);
  m_ops->set("!=", Op::neq);
  m_ops->set("=", Op::assign);
  m_ops->set("if", Op::if_);
  m_ops->set("iif", Op::iif);
  m_ops->set("case", Op::case_);
  m_ops->set("match", Op::match);
  m_ops->set("not", Op::not_);
  m_ops->set("and", Op::and_);
  m_ops->set("or", Op::or_);
  m_ops->set("||", Op::or_);
  m_ops->set("&&", Op::and_);

}

Node::OpStatus Lisp::str_to_op(const string &input) {
  MYLOGGER(trace_function, "LispExpr::keyword_to_op()", __func__, SLOG_FUNC_INFO);
  MYLOGGER_MSG(trace_function, string("lookup input: ") + input, SLOG_FUNC_INFO+30);

  if(m_ops == nullptr || m_ops->m_type != Node::Type::Map) {
    cerr << "lisp keyworld m_ops type != map\n";
    throw std::bad_typeid();
    //return {false, Node::create(Lisp::Op::error)};
  }

  if(!m_ops->_has_key(input)) {
    return {false,  Node::create(Lisp::Op::identifier)};
  }

  auto status = (*m_ops)[input];
  if(!status.first) {
    MYLOGGER_MSG(trace_function, "Lisp keyword: " + input + " not found , return as identifer", SLOG_FUNC_INFO+30);
    return {false,  Node::create(Lisp::Op::identifier)};
  }
  auto op = get<Lisp::Op>(status.second.m_value);
  return {true, Node::create(op)};
}

string Lisp::_to_str(Lisp::Op op) {
  switch (op) {
    case Lisp::Op::done: return "done";
    case Lisp::Op::Lparen: return "Lparen";
    case Lisp::Op::Rparen: return "Rparen";
    case Lisp::Op::closurable_begin: return "closurable_begin";
    case Lisp::Op::closurable_end: return "closurable_end";
    case Lisp::Op::root: return "root";
    case Lisp::Op::atom: return "atom";
    case Lisp::Op::symbol: return "symbol";
    case Lisp::Op::symbols: return "symbols";
    case Lisp::Op::nil: return "nil";
    case Lisp::Op::kernel: return "kernel";
    case Lisp::Op::system: return "system";
    case Lisp::Op::process: return "process";
    case Lisp::Op::branch: return "branch";
    case Lisp::Op::namespace_: return "namespace";
    case Lisp::Op::interpreter: return "interpreter";
    case Lisp::Op::class_: return "class";
    case Lisp::Op::private_: return "private";
    case Lisp::Op::new_: return "new";
    case Lisp::Op::delete_: return "delete";
    case Lisp::Op::clone: return "clone";
    case Lisp::Op::use: return "use";
    case Lisp::Op::error: return "error";
    case Lisp::Op::noop: return "noop";
    case Lisp::Op::identifier: return "identifier";
    case Lisp::Op::scalar: return "scalar";
    case Lisp::Op::literal: return "literal";
    case Lisp::Op::quote: return "quote";
    case Lisp::Op::unquote: return "unquote";
    case Lisp::Op::list: return "list";
    case Lisp::Op::deque: return "deque";
    case Lisp::Op::vector: return "vector";
    case Lisp::Op::hash: return "hash";
    case Lisp::Op::ihash: return "ihash";
    case Lisp::Op::object: return "object";
    case Lisp::Op::integer_: return "integer";
    case Lisp::Op::unsigned_integer: return "unsigned_integer";
    case Lisp::Op::float_: return "float";
    case Lisp::Op::number: return "number";
    case Lisp::Op::string_: return "string";

    case Lisp::Op::car: return "car";
    case Lisp::Op::cdr: return "cdr";
    case Lisp::Op::map: return "map";
    case Lisp::Op::index: return "index";
    case Lisp::Op::head: return "head";
    case Lisp::Op::body: return "body";
    case Lisp::Op::tail: return "tail";

    case Lisp::Op::push_front: return "push_front";
    case Lisp::Op::push_back: return "push_back";
    case Lisp::Op::pop_front: return "pop_front";
    case Lisp::Op::pop_back: return "pop_back";
    case Lisp::Op::first: return "first";
    case Lisp::Op::rest: return "rest";
    case Lisp::Op::last: return "last";


    case Lisp::Op::add: return "add";
    case Lisp::Op::sub: return "sub";
    case Lisp::Op::mul: return "mul";
    case Lisp::Op::div: return "div";
    case Lisp::Op::mod: return "mod";

    case Lisp::Op::eq: return "eq";
    case Lisp::Op::neq: return "neq";
    case Lisp::Op::lt: return "lt";
    case Lisp::Op::gt: return "gt";
    case Lisp::Op::gteq: return "gteq";
    case Lisp::Op::lteq: return "lteq";
    case Lisp::Op::and_: return "and";
    case Lisp::Op::or_: return "or";
    case Lisp::Op::not_: return "not";

    case Lisp::Op::var: return "var";
    case Lisp::Op::setq: return "setq";
    case Lisp::Op::setq_index: return "setq_index";
    case Lisp::Op::set_element: return "set_element";
    case Lisp::Op::set_element_index: return "set_element_index";
    case Lisp::Op::assign: return "assign";
    case Lisp::Op::def: return "def";
    case Lisp::Op::call: return "call";
    case Lisp::Op::funcall: return "funcall";
    case Lisp::Op::curry: return "curry";
    case Lisp::Op::pipe: return "pipe";
    case Lisp::Op::spawn: return "spawn";
    case Lisp::Op::spin: return "spin";
    case Lisp::Op::sleep: return "sleep";
    case Lisp::Op::eval: return "eval";

    case Lisp::Op::call_extern: return "call_extern";
    case Lisp::Op::send: return "send";
    case Lisp::Op::ret: return "ret";
    case Lisp::Op::loop: return "loop";
    case Lisp::Op::while_: return "while";
    case Lisp::Op::return_: return "return";
    case Lisp::Op::exit_: return "exit_";
    case Lisp::Op::break_: return "break";
    case Lisp::Op::continue_: return "continue";

    case Lisp::Op::repeat: return "repeat";
    case Lisp::Op::for_: return "for";
    case Lisp::Op::do_: return "do";
    case Lisp::Op::faz: return "faz";
    case Lisp::Op::if_: return "if";
    case Lisp::Op::iif: return "iif";
    case Lisp::Op::cond: return "cond";
    case Lisp::Op::case_: return "case";
    case Lisp::Op::match: return "match";
    case Lisp::Op::when: return "when";
    case Lisp::Op::print: return "print";
    case Lisp::Op::printr: return "printr";
    case Lisp::Op::module_: return "module";
    case Lisp::Op::defun: return "defun";
    case Lisp::Op::defmacro: return "defmacro";
    case Lisp::Op::macro: return "macro";
    case Lisp::Op::alias: return "alias";
    case Lisp::Op::lambda: return "lambda";
    case Lisp::Op::read: return "read";
    case Lisp::Op::readline: return "readline";
    case Lisp::Op::load: return "load";
    case Lisp::Op::require: return "require";
    case Lisp::Op::import: return "import";
    case Lisp::Op::typeof_: return "typeof";
    case Lisp::Op::size: return "size";
    case Lisp::Op::is_atom: return "is_atom";
    case Lisp::Op::is_integer: return "is_integer";
    case Lisp::Op::is_float: return "is_float";
    case Lisp::Op::is_string: return "is_string";
    case Lisp::Op::is_list: return "is_list";
    case Lisp::Op::is_deque: return "is_deque";
    case Lisp::Op::is_vector: return "is_vector";
    case Lisp::Op::is_cc_list: return "is_cc_list";
    case Lisp::Op::is_hash: return "is_hash";
    case Lisp::Op::is_ihash: return "is_ihash";
    default: {}
  }
  return "Unknown LispOp";
}


}