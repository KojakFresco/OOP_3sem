#include "fraction.h"

#include <gtest/gtest.h>

#include <sstream>
#include <stdexcept>

TEST(FractionContract, DefaultFractionIsZero) {
    EXPECT_EQ(Fraction(), Fraction(0, 1));
    EXPECT_EQ(Fraction(0, 7), Fraction(0, 1));
}

TEST(FractionContract, DenominatorMustNotBeZero) {
    EXPECT_THROW(Fraction(1, 0), std::invalid_argument);
}

TEST(FractionContract, CanonizeReducesFractionAndNormalizesSign) {
    EXPECT_EQ(Fraction(6, -8).canonize(), Fraction(-3, 4));
    EXPECT_EQ(Fraction(-6, -8).canonize(), Fraction(3, 4));
    EXPECT_EQ(Fraction(15, 5).canonize(), Fraction(3, 1));
    EXPECT_EQ(Fraction(0, 7).canonize(), Fraction(0, 1));
}

TEST(FractionContract, EqualityUsesCanonicalValue) {
    EXPECT_TRUE(Fraction(1, 2) == Fraction(2, 4));
    EXPECT_TRUE(Fraction(-1, 2) == Fraction(1, -2));
    EXPECT_FALSE(Fraction(1, 2) == Fraction(2, 3));
}

TEST(FractionContract, CanonizationIsIdempotent) {
    const Fraction fraction(18, -24);
    EXPECT_EQ(fraction.canonize().canonize(), fraction.canonize());
}

TEST(FractionContract, StreamOutputUsesFractionFormat) {
    std::ostringstream output;
    output << Fraction(3, 4) << ' ' << Fraction(-2, 1) << ' '
           << Fraction(1, -3);

    EXPECT_EQ(output.str(), "3/4 -2 1/(-3)");
}
