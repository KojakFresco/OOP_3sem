#include "fraction_set.h"

#include <gtest/gtest.h>

#include <sstream>
#include <utility>
#include <initializer_list>

namespace {
FractionSet MakeSet(std::initializer_list<Fraction> fractions) {
    FractionSet result;
    for (const Fraction& fraction : fractions) {
        result.add(fraction);
    }
    return result;
}
}

TEST(FractionSetContract, EmptySetHasExpectedState) {
    const FractionSet set;

    EXPECT_EQ(set.size(), 0U);
    EXPECT_TRUE(set.empty());
    EXPECT_FALSE(set.contains(Fraction(1, 2)));
    EXPECT_FALSE(set(Fraction(1, 2)));
}

TEST(FractionSetContract, AddRejectsCanonicalDuplicates) {
    FractionSet set;

    EXPECT_TRUE(set.add(Fraction(1, 2)));
    EXPECT_FALSE(set.add(Fraction(2, 4)));
    EXPECT_EQ(set.size(), 1U);
    EXPECT_TRUE(set.contains(Fraction(-3, -6)));
}

TEST(FractionSetContract, RemoveReportsWhetherElementWasPresent) {
    FractionSet set = MakeSet({Fraction(1, 2), Fraction(2, 3)});

    EXPECT_TRUE(set.remove(Fraction(4, 6)));
    EXPECT_FALSE(set.remove(Fraction(4, 6)));
    EXPECT_EQ(set.size(), 1U);
    EXPECT_TRUE(set.contains(Fraction(1, 2)));
}

TEST(FractionSetContract, CallOperatorMatchesContains) {
    FractionSet set = MakeSet({Fraction(1, 2)});

    EXPECT_EQ(set(Fraction(2, 4)), set.contains(Fraction(2, 4)));
    EXPECT_EQ(set(Fraction(2, 3)), set.contains(Fraction(2, 3)));
}

TEST(FractionSetContract, CopyIsIndependent) {
    FractionSet original = MakeSet({Fraction(1, 2)});
    FractionSet copy(original);

    ASSERT_EQ(copy, original);
    ASSERT_TRUE(copy.add(Fraction(2, 3)));
    EXPECT_TRUE(copy.contains(Fraction(2, 3)));
    EXPECT_FALSE(original.contains(Fraction(2, 3)));
    EXPECT_EQ(original.size(), 1U);
}

TEST(FractionSetContract, CopyAssignmentAndSelfAssignmentPreserveValues) {
    FractionSet original = MakeSet({Fraction(1, 2), Fraction(2, 3)});
    FractionSet assigned;

    assigned = original;
    EXPECT_EQ(assigned, original);
    assigned = assigned;
    EXPECT_EQ(assigned, original);
}

TEST(FractionSetContract, MoveConstructionLeavesSourceEmpty) {
    FractionSet source = MakeSet({Fraction(1, 2), Fraction(2, 3)});
    FractionSet moved(std::move(source));

    EXPECT_TRUE(source.empty());
    EXPECT_EQ(moved.size(), 2);
    EXPECT_TRUE(moved.contains(Fraction(1, 2)));
    EXPECT_TRUE(moved.contains(Fraction(2, 3)));
}

TEST(FractionSetContract, MoveAssignmentLeavesSourceEmpty) {
    FractionSet source = MakeSet({Fraction(1, 2)});
    FractionSet target = MakeSet({Fraction(3, 4)});

    target = std::move(source);

    EXPECT_TRUE(source.empty());
    EXPECT_EQ(target, MakeSet({Fraction(1, 2)}));
}

TEST(FractionSetContract, CompoundOperatorsReturnThisAndModifySet) {
    FractionSet set;

    EXPECT_EQ(&(set += Fraction(1, 2)), &set);
    EXPECT_EQ(&(set += Fraction(2, 4)), &set);
    EXPECT_EQ(&(set -= Fraction(2, 4)), &set);
    EXPECT_TRUE(set.empty());
}

TEST(FractionSetContract, SetOperationsHaveExpectedSemantics) {
    const FractionSet left = MakeSet({Fraction(1, 2), Fraction(2, 3)});
    const FractionSet right = MakeSet({Fraction(2, 4), Fraction(3, 4)});

    EXPECT_EQ(left | right,
              MakeSet({Fraction(1, 2), Fraction(2, 3), Fraction(3, 4)}));
    EXPECT_EQ(left & right, MakeSet({Fraction(1, 2)}));
    EXPECT_EQ(left - right, MakeSet({Fraction(2, 3)}));
    EXPECT_EQ(left, MakeSet({Fraction(2, 3), Fraction(4, 8)}));
    EXPECT_NE(left, right);
    EXPECT_EQ(left, left);
}

TEST(FractionSetContract, SetOperationsDoNotModifyOperands) {
    const FractionSet left = MakeSet({Fraction(1, 2), Fraction(2, 3)});
    const FractionSet right = MakeSet({Fraction(3, 4)});

    const FractionSet union_set = left | right;
    const FractionSet intersection = left & right;
    const FractionSet difference = left - right;

    EXPECT_EQ(left, MakeSet({Fraction(1, 2), Fraction(2, 3)}));
    EXPECT_EQ(right, MakeSet({Fraction(3, 4)}));
    EXPECT_TRUE(intersection.empty());
    EXPECT_EQ(difference, left);
    EXPECT_EQ(union_set.size(), 3U);
}

TEST(FractionSetContract, StreamOutputUsesBracedCommaSeparatedFormat) {
    std::ostringstream output;
    output << MakeSet({Fraction(1, 2), Fraction(2, 3)});

    EXPECT_EQ(output.str(), "{ 1/2, 2/3 }");
}

TEST(FractionSetContract, StressAddKeepsAllUniqueCanonicalValues) {
    FractionSet set;

    for (int i = 1; i <= 1000; ++i) {
        EXPECT_TRUE(set.add(Fraction(i, 1)));
        EXPECT_FALSE(set.add(Fraction(i * 2, 2)));
    }

    EXPECT_EQ(set.size(), 1000);
    EXPECT_FALSE(set.empty());
    for (int i = 1; i <= 1000; ++i) {
        EXPECT_TRUE(set.contains(Fraction(i, 1)));
    }
}
