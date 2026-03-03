#include "System.hpp"
#include <cstdlib>

namespace Zef {
  const char *getenv_or(const char *name, const char *fallback) {
    const char *val = std::getenv(name);
    return (val && val[0]) ? val : fallback;
  }
}