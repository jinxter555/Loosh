#pragma once
#include "node.hh"

using namespace  std;
namespace Loosh 
{

class Environment : public  Meta{
  friend class Lisp;
private:
public:
  Environment();
  enum class Type { Parent, Scope, Frame, Process, Program };


  virtual OpStatusRef lookup(const string&name) = 0 ;
  virtual OpStatusRef lookup(ptr_R sym)  =0;
  virtual void  add(const string&name, ptr_U value) =0;
//  virtual OpStatus atom_add(UnsignedInteger key, unique_ptr<Node> ) = 0;
/*

  virtual Lookup_t set(Lookup_t idx, ptr_U value );
  virtual OpStatus lookup(Lookup_t idx);
*/

};

}