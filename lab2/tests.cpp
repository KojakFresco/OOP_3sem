#include <gtest/gtest.h>
#include "polynomial.h"
#include <sstream>
#include <utility>
#include <cmath>

class PolynomialTestAccessor {
public:
    static int getDegree(const Polynomial& p) { return p.degree; }
    static std::size_t getSize(const Polynomial& p) { return p.size; }
    static const double* getCoeffs(const Polynomial& p) { return p.coeffs; }
};

namespace {
    Polynomial makePoly(std::initializer_list<double> coeffs) {
        if (coeffs.size() == 0) {
            return {nullptr, -1};
        }
        return {coeffs.begin(), static_cast<int>(coeffs.size()) - 1};
    }

    void ASSERT_POLY_EQ(const Polynomial& p, std::initializer_list<double> expected) {
        ASSERT_EQ(PolynomialTestAccessor::getSize(p), expected.size());
        auto coeffs = PolynomialTestAccessor::getCoeffs(p);
        size_t i = 0;
        for (double val : expected) {
            ASSERT_NEAR(coeffs[i++], val, 1e-9);
        }
    }
}

// =========================================================================
// 1. EVALUATE TESTS
// =========================================================================

TEST(PolynomialEvaluate, ReturnsConstantValueForZeroDegree) {
    // Arrange
    const auto p = makePoly({5.0});
    // Act & Assert
    EXPECT_NEAR(p.evaluate(10.0), 5.0, 1e-9);
}

TEST(PolynomialEvaluate, CalculatesLinearPolynomialAtPositivePoint) {
    // Arrange
    const auto p = makePoly({1.0, 2.0}); // 1 + 2x
    // Act & Assert
    EXPECT_NEAR(p.evaluate(3.0), 7.0, 1e-9);
}

TEST(PolynomialEvaluate, CalculatesLinearPolynomialAtNegativePoint) {
    // Arrange
    const auto p = makePoly({1.0, 2.0});
    // Act & Assert
    EXPECT_NEAR(p.evaluate(-2.0), -3.0, 1e-9);
}

TEST(PolynomialEvaluate, ReturnsZeroForEmptyPolynomial) {
    // Arrange
    const auto p = makePoly({});
    // Act & Assert
    EXPECT_NEAR(p.evaluate(5.0), 0.0, 1e-9);
}

// =========================================================================
// 2. CONSTRUCTION TESTS
// =========================================================================

TEST(PolynomialConstruction, CorrectlyInitializesFieldsWithValidData) {
    // Arrange
    double data[] = {1.0, -2.5, 3.0};
    // Act
    Polynomial p(data, 2);
    // Assert
    EXPECT_EQ(PolynomialTestAccessor::getDegree(p), 2);
    ASSERT_POLY_EQ(p, {1.0, -2.5, 3.0});
}

TEST(PolynomialConstruction, ValidNullptrCreatesEmptyState) {
    // Arrange & Act
    // Передаем степень -1, что легально означает отсутствие элементов
    const Polynomial p(nullptr, -1);

    // Assert
    EXPECT_EQ(PolynomialTestAccessor::getCoeffs(p), nullptr);
    EXPECT_EQ(PolynomialTestAccessor::getSize(p), 0);
    EXPECT_EQ(PolynomialTestAccessor::getDegree(p), -1);
}

// =========================================================================
// 3. COPY AND MOVE TESTS
// =========================================================================

TEST(PolynomialCopy, DeepCopiesCoefficientsToNewMemoryBuffer) {
    // Arrange
    const auto original = makePoly({1.0, 2.0, 3.0});

    // Act
    const Polynomial copy(original);

    // Assert 1: Проверяем, что данные скопировались корректно
    ASSERT_POLY_EQ(copy, {1.0, 2.0, 3.0});

    // Assert 2: Проверяем независимость памяти напрямую по адресам указателей
    const double* original_ptr = PolynomialTestAccessor::getCoeffs(original);
    const double* copy_ptr = PolynomialTestAccessor::getCoeffs(copy);

    // Указатели не должны быть равны nullptr (на случай если makePoly вернул пустой объект)
    ASSERT_NE(original_ptr, nullptr);
    ASSERT_NE(copy_ptr, nullptr);

    // Главная проверка: адреса массивов в памяти ДОЛЖНЫ быть разными!
    EXPECT_NE(original_ptr, copy_ptr);
}


TEST(PolynomialCopy, SafelyCopiesEmptyPolynomial) {
    // Arrange
    const auto original = makePoly({});
    // Act
    const Polynomial copy(original);
    // Assert
    EXPECT_EQ(PolynomialTestAccessor::getCoeffs(copy), nullptr);
    EXPECT_EQ(PolynomialTestAccessor::getSize(copy), 0);
}

TEST(PolynomialMove, StealsResourcesAndLeavesOriginalInValidState) {
    // Arrange
    auto original = makePoly({1.0, 2.0});
    // Act
    Polynomial moved(std::move(original));
    // Assert: Новый объект получил данные
    ASSERT_POLY_EQ(moved, {1.0, 2.0});
    // Assert: Старый занулен (Valid but unspecified state)
    EXPECT_EQ(PolynomialTestAccessor::getCoeffs(original), nullptr);
    EXPECT_EQ(PolynomialTestAccessor::getSize(original), 0);
}

TEST(PolynomialAssignment, SelfAssignmentDoesNotDestroyData) {
    // Arrange
    auto p = makePoly({1.0, 2.0, 3.0});
    // Act
    p = p;
    // Assert
    ASSERT_POLY_EQ(p, {1.0, 2.0, 3.0});
}

// =========================================================================
// 4. ADDITION TESTS
// =========================================================================

TEST(PolynomialAdd, AddsPolynomialWithHigherDegreeCorrectly) {
    // Arrange
    auto a = makePoly({1.0, 2.0});
    auto b = makePoly({3.0, 4.0, 5.0});
    // Act
    a.add(b);
    // Assert: (1+3) + (2+4)x + 5x^2 = 4 + 6x + 5x^2
    ASSERT_POLY_EQ(a, {4.0, 6.0, 5.0});
    // Assert: b did not changed
    ASSERT_POLY_EQ(b,{3.0, 4.0, 5.0});
}

TEST(PolynomialAdd, SupportsSelfAddition) {
    // Arrange
    auto p = makePoly({1.0, 2.0});
    // Act
    p.add(p);
    // Assert
    ASSERT_POLY_EQ(p, {2.0, 4.0});
}

TEST(PolynomialAdd, AddingZeroPolynomialDoesNotModifyTarget) {
    // Arrange
    auto p = makePoly({1.0, 2.0});
    auto zero = makePoly({});
    // Act
    p.add(zero);
    // Assert
    ASSERT_POLY_EQ(p, {1.0, 2.0});
}

// =========================================================================
// 5. MULTIPLICATION TESTS
// =========================================================================

TEST(PolynomialMul, MultipliesPolynomialsOfDifferentDegrees) {
    // Arrange
    auto a = makePoly({1.0, 2.0, 3.0}); // 1 + 2x + 3x^2
    auto b = makePoly({2.0, 1.0});      // 2 + x
    // Act
    a.mul(b);
    // Assert: 2 + 5x + 8x^2 + 3x^3
    ASSERT_POLY_EQ(a, {2.0, 5.0, 8.0, 3.0});
    // Assert: b did not changed
    ASSERT_POLY_EQ(b,{2.0, 1.0});
}

TEST(PolynomialMul, MultiplicationByZeroYieldsEmptyOrZeroState) {
    // Arrange
    auto p = makePoly({1.0, 2.0});
    auto zero = makePoly({});
    // Act
    p.mul(zero);
    // Assert: Степень или коэффициенты должны обнулиться
    EXPECT_NEAR(p.evaluate(5.0), 0.0, 1e-9);
}

TEST(PolynomialMul, SupportsSelfMultiplication) {
    // Arrange
    auto p = makePoly({1.0, 2.0}); // 1 + 2x
    // Act
    p.mul(p);
    // Assert: (1 + 2x)^2 = 1 + 4x + 4x^2
    ASSERT_POLY_EQ(p, {1.0, 4.0, 4.0});
}

// =========================================================================
// 6. TRIM TESTS
// =========================================================================

TEST(PolynomialTrim, StripsTrailingZeroCoefficientsFromSize) {
    // Arrange
    auto p = makePoly({1.0, 2.0, 0.0, 0.0});
    // Act
    p.trim();
    // Assert: Физический размер логических коэффициентов урезается до 2
    ASSERT_POLY_EQ(p, {1.0, 2.0});
}

TEST(PolynomialTrim, CompressesAllZeroPolynomialToMinimumState) {
    // Arrange
    auto p = makePoly({0.0, 0.0, 0.0});
    // Act
    p.trim();
    // Assert
    EXPECT_LE(PolynomialTestAccessor::getSize(p), 1); // Должен остаться либо 1 ноль, либо пустой массив
}

// =========================================================================
// 7. PRINTING TESTS
// =========================================================================

TEST(PolynomialPrint, FormatsZeroPolynomialToStreamCorrectly) {
    // Arrange
    auto p = makePoly({});
    std::ostringstream os;
    // Act
    p.print(os);
    // Assert
    EXPECT_EQ(os.str(), "0");
}

TEST(PolynomialPrint, FormatsComplexPolynomialInSingleTest) {
    // Arrange: Создаем один полином, содержащий ВСЕ граничные случаи:
    const auto p = makePoly({0.0, 1.0, -3.0, 0.0, 2.5, -1.0});
    std::ostringstream os;

    // Act: Выводим его в поток строки
    p.print(os);

    // Assert: Проверяем всё форматирование за один раз
    EXPECT_EQ(os.str(), "x + (-3)x^2 + 2.5x^4 + (-1)x^5\n");
}

// =========================================================================
// 8. FIND ROOT TESTS
// =========================================================================

TEST(PolynomialFindRoot, FindsRootInLinearPolynomial) {
    // Arrange: Полином P(x) = -3 + 2x. Корень: x = 1.5
    auto p = makePoly({-3.0, 2.0});

    // Act
    double root = p.find_root(0.0, 3.0);

    // Assert
    EXPECT_NEAR(root, 1.5, 1e-6);
}

TEST(PolynomialFindRoot, FindsRootInCubicPolynomial) {
    // Arrange: P(x) = x^3 - 2x^2 - 5x + 6
    // Корни: x = -2, x = 1, x = 3
    auto p = makePoly({6.0, -5.0, -2.0, 1.0});

    // Act & Assert для разных изолированных отрезков
    EXPECT_NEAR(p.find_root(2.0, 4.0), 3.0, 1e-6);   // Корень 3
    EXPECT_NEAR(p.find_root(0.0, 2.0), 1.0, 1e-6);   // Корень 1
    EXPECT_NEAR(p.find_root(-3.0, -1.0), -2.0, 1e-6); // Корень -2
}

TEST(PolynomialFindRoot, RootIsExactlyAtLeftBoundary) {
    // Arrange: P(x) = -2 + x. Корень: x = 2
    auto p = makePoly({-2.0, 1.0});

    // Act
    double root = p.find_root(2.0, 5.0); // Корень совпадает с левой границей 'a'

    // Assert
    EXPECT_NEAR(root, 2.0, 1e-6);
}

TEST(PolynomialFindRoot, RootIsExactlyAtRightBoundary) {
    // Arrange: P(x) = -5 + x. Корень: x = 5
    auto p = makePoly({-5.0, 1.0});

    // Act
    double root = p.find_root(0.0, 5.0); // Корень совпадает с правой границей 'b'

    // Assert
    EXPECT_NEAR(root, 5.0, 1e-6);
}

TEST(PolynomialFindRoot, ReturnsNanWhenNoRootExists) {
    // Arrange: P(x) = 1 + x^2 (парабола, не пересекающая ось X)
    auto p = makePoly({1.0, 0.0, 1.0});

    EXPECT_TRUE(std::isnan(p.find_root(-2.0, 2.0)));
}

TEST(PolynomialFindRoot, ReturnsNanOnEmptyPolynomial) {
    // Arrange: Нулевой полином P(x) = 0
    auto p = makePoly({});

    EXPECT_TRUE(std::isnan(p.find_root(0.0, 1.0)));
}
