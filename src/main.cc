#include "Math/Decimal.hpp"

#include <iostream>

int main() {
  Zef::Math::Decimal a("123.123451234512341");
  Zef::Math::Decimal b("678.000000000000001");
  Zef::Math::Decimal c = a + b;

  std::cout << "a     = " << a.ToString() << std::endl;
  std::cout << "b     = " << b.ToString() << std::endl;
  std::cout << "a + b = " << c.ToString() << std::endl;

  return 0;
}