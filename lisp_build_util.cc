#include "node.hh"
#include "lisp.hh"
#include "lisp_reader.hh"
#include "my_helpers.hh"
#include "interactive.hh"
#include "atom.hh"

#define SLOG_DEBUG_TRACE_FUNC
#include "scope_logger.hh"

using namespace  std;
namespace Loosh 
{

//------------------------------------------------------------------------
Node::OpStatus Lisp::build_file_str(const string& input) { 
  MYLOGGER(trace_function, "LispExpr::build_program(const string&input)", __func__, SLOG_FUNC_INFO);
  MYLOGGER_MSG(trace_function, string("input: ") + input, SLOG_FUNC_INFO+30);

  //auto token_list = reader.tokenize( reader.tokenize_preprocess( input)); // list<Token> raw text tokens

  Node::OpStatus op_status;


}


Node::OpStatus Lisp::run_program(int argc, char *argv[]) {
  MYLOGGER(trace_function, clean_function_name(), clean_function_name(), SLOG_FUNC_INFO)

  //auto kernel =  process_branch.create_kernel();
  auto kernel =  Lang::get_kernel();

  interface->load_history();
  
  /*
  if (argc > 1 && argv[1][0] != '-') {
  // 1. argv[1] is the script file (whether run as `./script.lisp` via #! or `mylisp script.lisp`)
  std::string script_file = argv[1];

  // 2. argv[2 ... argc-1] belong to the SCRIPT (expose to Lisp as *args* / Lisp getopt)
  std::vector<std::string> script_args(argv + 2, argv + argc);

  run_script(script_file, script_args);
} else {
  // 3. argv[1] starts with '-' (or argc == 1): run C++ getopt for INTERPRETER options
  // (e.g., `mylisp -d`, `mylisp -e "(+ 1 2)"`, or `mylisp -d script.lisp --script-flag`)
  run_interpreter_getopt(argc, argv);
}

  */
  if (argc > 1 && argv[1][0] != '-') {
  // 1. argv[1] is the script file (whether run as `./script.lisp` via #! or `mylisp script.lisp`)
    std::string script_file = argv[1];
    auto source_status  = load_source(script_file);
    if(!source_status.first) {
      return source_status;
    }
    //cout << "loaded: " << (*source_status.second)[Atom::single] << "\n";
    auto input_str= (*source_status.second)[Atom::single].second._to_str();
    auto tokens  = reader.tokenize_lisp(input_str);
    //cout << "tokens: " << Node::_to_str( tokens) << "\n";
    auto code = reader.parse_lisp(tokens);
    //cout << "code: " << code->_to_str() << "\n\n";
    cout << "script evaled: " << eval(*kernel, *code).second->_to_str() << "\n";
  }
  

  while(true) {
    auto input_str = interface->read(kernel);
    if(input_str=="exit") break;
    auto tokens  = reader.tokenize_lisp(input_str);
    //cout << "token size before parse: " << tokens.size() << "\n";
    auto tree = reader.parse_lisp(tokens);
    if(tree==nullptr) {
      cout << "tree is nullptr error\n";
      continue;
    }
    //cout << "token size after parse: " << tokens.size() << "\n";
    cout << "tree: " <<  tree->_to_str() << "\n\n";
    cout << "evaled: " << eval(*kernel, *tree).second->_to_str() << "\n";



    //cout << input_str <<endl;
  }
  
  cout << "run program!\n";
  return {true, Node::create()};
}
Node::OpStatus Lisp::build_program() {
  MYLOGGER(trace_function, clean_function_name(), clean_function_name(), SLOG_FUNC_INFO)
  return {true, Node::create()};
}


Node::OpStatus Lisp::load_source(const std::string &filename) const{
  MYLOGGER(trace_function , "Interactive::load(string cfn)" , __func__, SLOG_FUNC_INFO);
  MYLOGGER_MSG(trace_function, string("filename: ") + filename, SLOG_FUNC_INFO);

  std::ifstream infile(filename);
  if(! infile.is_open()) {
    return {false, Node::create_error(Node::Error::Type::System, "Can't open file: " + filename)};
  }

  string line, source_str; 
  Node::List source; Node::IMap imap;

  while(getline(infile, line) ) {
    source_str = source_str + line + "\n" ;
    source.push_back(Node::create(line));
  }
  infile.close();

  imap[Atom::file] =  Node::create(filename);
  imap[Atom::single] = Node::create(move(source_str));
  imap[Atom::multi] = Node::create(move(source));

  return {true, Node::create(move(imap))};
}




}