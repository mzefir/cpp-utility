#include "Math/Decimal.hpp"

#include <cctype>
#include <stdexcept>

namespace Zef::Math {

// ── Private helpers ──────────────────────────────────────────────────────────

std::string Decimal::int128ToString(__int128 value) {
  if (value == 0)
    return "0";
  bool neg = value < 0;
  if (neg)
    value = -value;
  std::string result;
  while (value > 0) {
    result = static_cast<char>('0' + static_cast<int>(value % 10)) + result;
    value /= 10;
  }
  return neg ? "-" + result : result;
}

__int128 Decimal::parseString(const std::string &str) {
  if (str.empty())
    throw std::invalid_argument("Decimal: empty string");

  bool negative = false;
  size_t pos = 0;
  if (str[0] == '-') { negative = true; pos = 1; }
  else if (str[0] == '+') { pos = 1; }

  size_t dot = str.find('.', pos);
  std::string intPart = str.substr(pos, dot == std::string::npos ? std::string::npos : dot - pos);
  std::string fracPart = dot == std::string::npos ? "" : str.substr(dot + 1);

  // Truncate or pad fractional part to exactly Precision digits
  if (fracPart.size() > static_cast<size_t>(Precision))
    fracPart.resize(Precision);
  while (fracPart.size() < static_cast<size_t>(Precision))
    fracPart += '0';

  for (char c : intPart)
    if (!std::isdigit(static_cast<unsigned char>(c)))
      throw std::invalid_argument("Decimal: invalid character '" + std::string(1, c) + "'");
  for (char c : fracPart)
    if (!std::isdigit(static_cast<unsigned char>(c)))
      throw std::invalid_argument("Decimal: invalid character '" + std::string(1, c) + "'");

  __int128 result = 0;
  for (char c : intPart)
    result = result * 10 + (c - '0');
  result *= kScaleFactor;

  __int128 frac = 0;
  for (char c : fracPart)
    frac = frac * 10 + (c - '0');
  result += frac;

  return negative ? -result : result;
}

// ── Constructors ─────────────────────────────────────────────────────────────

Decimal::Decimal(__int128 raw) : m_value(raw) {}

Decimal::Decimal(int value) : m_value(static_cast<__int128>(value) * kScaleFactor) {}

Decimal::Decimal(long long value) : m_value(static_cast<__int128>(value) * kScaleFactor) {}

Decimal::Decimal(const std::string &str) : m_value(parseString(str)) {}

Decimal::Decimal(const char *str) : m_value(parseString(std::string(str))) {}

// ── Arithmetic ───────────────────────────────────────────────────────────────

Decimal Decimal::operator+(const Decimal &rhs) const { return Decimal(m_value + rhs.m_value); }
Decimal Decimal::operator-(const Decimal &rhs) const { return Decimal(m_value - rhs.m_value); }

Decimal Decimal::operator*(const Decimal &rhs) const {
  // Decompose to avoid __int128 overflow for practical value ranges:
  // a = a_q * SCALE + a_r,  b = b_q * SCALE + b_r
  // a * b = (a_q * b_q) * SCALE + a_q * b_r + a_r * b_q + (a_r * b_r) / SCALE
  bool neg = (m_value < 0) != (rhs.m_value < 0);
  __int128 a = m_value < 0 ? -m_value : m_value;
  __int128 b = rhs.m_value < 0 ? -rhs.m_value : rhs.m_value;

  __int128 a_q = a / kScaleFactor, a_r = a % kScaleFactor;
  __int128 b_q = b / kScaleFactor, b_r = b % kScaleFactor;

  __int128 result = a_q * b_q * kScaleFactor + a_q * b_r + a_r * b_q + a_r * b_r / kScaleFactor;
  return Decimal(neg ? -result : result);
}

Decimal Decimal::operator/(const Decimal &rhs) const {
  if (rhs.m_value == 0)
    throw std::domain_error("Decimal: division by zero");
  __int128 result = (m_value * kScaleFactor) / rhs.m_value;
  return Decimal(result);
}

Decimal &Decimal::operator+=(const Decimal &rhs) { m_value += rhs.m_value; return *this; }
Decimal &Decimal::operator-=(const Decimal &rhs) { m_value -= rhs.m_value; return *this; }
Decimal &Decimal::operator*=(const Decimal &rhs) { *this = *this * rhs; return *this; }
Decimal &Decimal::operator/=(const Decimal &rhs) { *this = *this / rhs; return *this; }

Decimal Decimal::operator-() const { return Decimal(-m_value); }

// ── Comparison ───────────────────────────────────────────────────────────────

bool Decimal::operator==(const Decimal &rhs) const { return m_value == rhs.m_value; }
bool Decimal::operator!=(const Decimal &rhs) const { return m_value != rhs.m_value; }
bool Decimal::operator<(const Decimal &rhs) const  { return m_value < rhs.m_value; }
bool Decimal::operator<=(const Decimal &rhs) const { return m_value <= rhs.m_value; }
bool Decimal::operator>(const Decimal &rhs) const  { return m_value > rhs.m_value; }
bool Decimal::operator>=(const Decimal &rhs) const { return m_value >= rhs.m_value; }

// ── Conversion ───────────────────────────────────────────────────────────────

std::string Decimal::ToString() const {
  if (m_value == 0)
    return "0";

  bool negative = m_value < 0;
  __int128 abs_val = negative ? -m_value : m_value;

  __int128 int_part = abs_val / kScaleFactor;
  __int128 frac_part = abs_val % kScaleFactor;

  std::string frac_str = int128ToString(frac_part);
  while (static_cast<int>(frac_str.size()) < Precision)
    frac_str = "0" + frac_str;
  // Strip trailing zeros
  while (!frac_str.empty() && frac_str.back() == '0')
    frac_str.pop_back();

  std::string result = (negative ? "-" : "") + int128ToString(int_part);
  if (!frac_str.empty())
    result += "." + frac_str;
  return result;
}

double Decimal::ToDouble() const {
  return static_cast<double>(m_value) / static_cast<double>(kScaleFactor);
}

long long Decimal::ToLongLong() const {
  return static_cast<long long>(m_value / kScaleFactor);
}

std::ostream &operator<<(std::ostream &os, const Decimal &d) {
  return os << d.ToString();
}

} // namespace Zef::Math
