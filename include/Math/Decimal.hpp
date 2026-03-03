#pragma once

#include <ostream>
#include <stdexcept>
#include <string>

namespace Zef::Math {

// Fixed-precision decimal with 15 digits after the decimal point.
// Uses __int128 internally; safe for values up to ~10^8 in magnitude for
// multiplication/division. Sufficient for all crypto price and volume values.
class Decimal {
public:
  static constexpr int Precision = 15;

  Decimal() = default;
  Decimal(int value);
  Decimal(long long value);
  explicit Decimal(const std::string &str);
  explicit Decimal(const char *str);

  Decimal operator+(const Decimal &rhs) const;
  Decimal operator-(const Decimal &rhs) const;
  Decimal operator*(const Decimal &rhs) const;
  Decimal operator/(const Decimal &rhs) const;

  Decimal &operator+=(const Decimal &rhs);
  Decimal &operator-=(const Decimal &rhs);
  Decimal &operator*=(const Decimal &rhs);
  Decimal &operator/=(const Decimal &rhs);

  Decimal operator-() const;

  bool operator==(const Decimal &rhs) const;
  bool operator!=(const Decimal &rhs) const;
  bool operator<(const Decimal &rhs) const;
  bool operator<=(const Decimal &rhs) const;
  bool operator>(const Decimal &rhs) const;
  bool operator>=(const Decimal &rhs) const;

  std::string ToString() const;
  double ToDouble() const;
  long long ToLongLong() const;

  friend std::ostream &operator<<(std::ostream &os, const Decimal &d);

private:
  // Stored as: actual_value * 10^Precision
  static constexpr long long kScaleFactor = 1'000'000'000'000'000LL; // 10^15
  __int128 m_value{0};

  explicit Decimal(__int128 raw);
  static __int128 parseString(const std::string &str);
  static std::string int128ToString(__int128 value);
};

} // namespace Zef::Math
