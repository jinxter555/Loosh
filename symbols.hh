#pragma once
#include "node.hh"


using namespace  std;
namespace Loosh 
{



// symbols table
//class Symbols : public Meta {
class Symbols : public Meta {
  static std::hash<std::string> hasher;
public:
  using LookupStatus = pair<bool, Lookup_t>;
  Symbols() ;  

  static unique_ptr<Symbols> create();

  Lookup_t add_or_lookup(const string&name);
  LookupStatus lookup(const string&name);
  LookupStatus lookup(const Atom_t atom);
  Lookup_t add(const string&name);
  string _to_str() const override;
  bool is_symbols() const;
  UnsignedInteger _size() const override;

  UnsignedInteger str_to_atom(const string& input);
  string atom_to_str(UnsignedInteger v);

};

}