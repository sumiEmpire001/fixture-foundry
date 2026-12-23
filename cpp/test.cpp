#include "fixture.hpp"
#include <cassert>
#include <stdexcept>
int main(){
 fixture::Generator a(42), b(42); auto x=a.generate(25), y=b.generate(25);
 assert(x.size()==25 && y.size()==25);
 for(std::size_t i=0;i<x.size();++i){assert(x[i].id==y[i].id);assert(x[i].score==y[i].score);assert(x[i].active==y[i].active);assert(x[i].score<=100);}
 bool threw=false; try{a.generate(0);}catch(const std::invalid_argument&){threw=true;} assert(threw);
 threw=false; try{a.generate(10001);}catch(const std::invalid_argument&){threw=true;} assert(threw);
}
