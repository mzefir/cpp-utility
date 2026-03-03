#include <gtest/gtest.h>
#include <testing.hpp>

#include "Math/Decimal.hpp"

using Zef::Math::Decimal;

namespace Zef::Testing::Math {

// ── Construction ─────────────────────────────────────────────────────────────

TEST(DecimalTest, DefaultIsZero) {
  EXPECT_EQ(Decimal().ToString(), "0");
}

TEST(DecimalTest, ConstructFromInt) {
  EXPECT_EQ(Decimal(42).ToString(), "42");
  EXPECT_EQ(Decimal(-7).ToString(), "-7");
  EXPECT_EQ(Decimal(0).ToString(), "0");
}

TEST(DecimalTest, ConstructFromLongLong) {
  EXPECT_EQ(Decimal(1000000LL).ToString(), "1000000");
  EXPECT_EQ(Decimal(-1000000LL).ToString(), "-1000000");
}

TEST(DecimalTest, ConstructFromString) {
  EXPECT_EQ(Decimal("123.456").ToString(), "123.456");
  EXPECT_EQ(Decimal("-99.99").ToString(), "-99.99");
  EXPECT_EQ(Decimal("0.001").ToString(), "0.001");
}

TEST(DecimalTest, ConstructFromStringNoFraction) {
  EXPECT_EQ(Decimal("500").ToString(), "500");
}

TEST(DecimalTest, ConstructFromStringTrailingZerosStripped) {
  EXPECT_EQ(Decimal("1.500000").ToString(), "1.5");
  EXPECT_EQ(Decimal("3.000").ToString(), "3");
}

TEST(DecimalTest, ConstructFromStringFractionTruncatedToPrecision) {
  // 16+ decimal digits get truncated to 15
  Decimal d("1.1234567890123456789");
  EXPECT_EQ(d.ToString(), "1.123456789012345");
}

TEST(DecimalTest, ConstructFromCString) {
  EXPECT_EQ(Decimal("50000.5").ToString(), "50000.5");
}

TEST(DecimalTest, ConstructFromStringInvalidThrows) {
  EXPECT_THROW(Decimal("abc"), std::invalid_argument);
  EXPECT_THROW(Decimal("1.2x"), std::invalid_argument);
}

// ── Addition ─────────────────────────────────────────────────────────────────

TEST(DecimalTest, AddTwoPositive) {
  EXPECT_EQ((Decimal("1.5") + Decimal("2.5")).ToString(), "4");
}

TEST(DecimalTest, AddPositiveAndNegative) {
  EXPECT_EQ((Decimal("10") + Decimal("-3.5")).ToString(), "6.5");
}

TEST(DecimalTest, AddWithHighPrecision) {
  EXPECT_EQ((Decimal("0.000000000000001") + Decimal("0.000000000000001")).ToString(), "0.000000000000002");
}

TEST(DecimalTest, AddAssign) {
  Decimal d("1.1");
  d += Decimal("2.2");
  EXPECT_EQ(d.ToString(), "3.3");
}

// ── Subtraction ──────────────────────────────────────────────────────────────

TEST(DecimalTest, SubtractToNegative) {
  EXPECT_EQ((Decimal("1") - Decimal("5")).ToString(), "-4");
}

TEST(DecimalTest, SubtractPrecision) {
  EXPECT_EQ((Decimal("1.000000000000002") - Decimal("0.000000000000001")).ToString(), "1.000000000000001");
}

TEST(DecimalTest, SubtractAssign) {
  Decimal d("10");
  d -= Decimal("3.5");
  EXPECT_EQ(d.ToString(), "6.5");
}

// ── Unary minus ──────────────────────────────────────────────────────────────

TEST(DecimalTest, UnaryMinus) {
  EXPECT_EQ((-Decimal("42.5")).ToString(), "-42.5");
  EXPECT_EQ((-Decimal("-42.5")).ToString(), "42.5");
  EXPECT_EQ((-Decimal(0)).ToString(), "0");
}

// ── Multiplication ───────────────────────────────────────────────────────────

TEST(DecimalTest, MultiplyTwoIntegers) {
  EXPECT_EQ((Decimal(3) * Decimal(4)).ToString(), "12");
}

TEST(DecimalTest, MultiplyDecimals) {
  EXPECT_EQ((Decimal("2.5") * Decimal("4")).ToString(), "10");
}

TEST(DecimalTest, MultiplyFractional) {
  EXPECT_EQ((Decimal("0.1") * Decimal("0.1")).ToString(), "0.01");
}

TEST(DecimalTest, MultiplyNegative) {
  EXPECT_EQ((Decimal("-3") * Decimal("5")).ToString(), "-15");
  EXPECT_EQ((Decimal("-3") * Decimal("-5")).ToString(), "15");
}

TEST(DecimalTest, MultiplyByZero) {
  EXPECT_EQ((Decimal("12345.678") * Decimal(0)).ToString(), "0");
}

TEST(DecimalTest, MultiplyAssign) {
  Decimal d("6");
  d *= Decimal("7");
  EXPECT_EQ(d.ToString(), "42");
}

// ── Division ─────────────────────────────────────────────────────────────────

TEST(DecimalTest, DivideExact) {
  EXPECT_EQ((Decimal(10) / Decimal(2)).ToString(), "5");
}

TEST(DecimalTest, DivideToFraction) {
  EXPECT_EQ((Decimal(1) / Decimal(4)).ToString(), "0.25");
}

TEST(DecimalTest, DivideNegative) {
  EXPECT_EQ((Decimal("-9") / Decimal("3")).ToString(), "-3");
}

TEST(DecimalTest, DivideByZeroThrows) {
  EXPECT_THROW(Decimal(1) / Decimal(0), std::domain_error);
}

TEST(DecimalTest, DivideAssign) {
  Decimal d("9");
  d /= Decimal("3");
  EXPECT_EQ(d.ToString(), "3");
}

// ── Comparison ───────────────────────────────────────────────────────────────

TEST(DecimalTest, EqualityTrue) {
  EXPECT_TRUE(Decimal("1.5") == Decimal("1.5"));
}

TEST(DecimalTest, EqualityFalse) {
  EXPECT_FALSE(Decimal("1.5") == Decimal("1.6"));
}

TEST(DecimalTest, NotEqual) {
  EXPECT_TRUE(Decimal("1") != Decimal("2"));
}

TEST(DecimalTest, LessThan) {
  EXPECT_TRUE(Decimal("0.999") < Decimal("1.0"));
}

TEST(DecimalTest, GreaterThan) {
  EXPECT_TRUE(Decimal("100") > Decimal("99.999999999999999"));
}

TEST(DecimalTest, LessOrEqual) {
  EXPECT_TRUE(Decimal("5") <= Decimal("5"));
  EXPECT_TRUE(Decimal("4") <= Decimal("5"));
}

TEST(DecimalTest, GreaterOrEqual) {
  EXPECT_TRUE(Decimal("5") >= Decimal("5"));
  EXPECT_TRUE(Decimal("6") >= Decimal("5"));
}

TEST(DecimalTest, NegativeComparison) {
  EXPECT_TRUE(Decimal("-1") < Decimal("0"));
  EXPECT_TRUE(Decimal("-2") < Decimal("-1"));
}

// ── Conversion ───────────────────────────────────────────────────────────────

TEST(DecimalTest, ToDouble) {
  EXPECT_DOUBLE_EQ(Decimal("3.14").ToDouble(), 3.14);
}

TEST(DecimalTest, ToLongLong) {
  EXPECT_EQ(Decimal("99.9").ToLongLong(), 99LL);
  EXPECT_EQ(Decimal("-7.8").ToLongLong(), -7LL);
}

TEST(DecimalTest, StreamOutput) {
  std::ostringstream oss;
  oss << Decimal("42.5");
  EXPECT_EQ(oss.str(), "42.5");
}

// ── Precision edge cases ─────────────────────────────────────────────────────

TEST(DecimalTest, MaxFractionPrecision) {
  Decimal d("1.123456789012345");
  EXPECT_EQ(d.ToString(), "1.123456789012345");
}

TEST(DecimalTest, NegativeWithFraction) {
  EXPECT_EQ((-Decimal("0.000000000000001")).ToString(), "-0.000000000000001");
}

} // namespace Zef::Testing::Math
