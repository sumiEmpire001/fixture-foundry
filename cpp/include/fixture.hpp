#pragma once
#include <cstdint>
#include <stdexcept>
#include <string>
#include <vector>
namespace fixture {
struct Record { std::uint32_t id; std::string name; unsigned score; bool active; };
class Generator {
  std::uint32_t state_;
  std::uint32_t next() { state_ = state_ * 1664525u + 1013904223u; return state_; }
public:
  explicit Generator(std::uint32_t seed) : state_(seed) {}
  std::vector<Record> generate(unsigned count) {
    if (count == 0 || count > 10000) throw std::invalid_argument("count must be 1..10000");
    std::vector<Record> rows; rows.reserve(count);
    for (unsigned i=0;i<count;++i) {
      const std::uint32_t n=next();
      rows.push_back(Record{i+1, std::string("Synthetic-")+std::to_string(i+1), (n>>8)%101u, (next()&1u)!=0});
    }
    return rows;
  }
};
}
