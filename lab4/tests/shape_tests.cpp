#include "shape_collection.h"
#include "cone.h"
#include "cube.h"
#include "sphere.h"

#include <gtest/gtest.h>

#include <cmath>
#include <numbers>
#include <sstream>

TEST(ShapeMetricTest, CubeMetricForKnownEdge) {
    EXPECT_DOUBLE_EQ(Cube(2.0).metric(), 8.0);
}

TEST(ShapeMetricTest, ConeMetricForKnownDimensions) {
    EXPECT_DOUBLE_EQ(Cone(3.0, 4.0).metric(), 12.0 * std::numbers::pi);
}

TEST(ShapeMetricTest, SphereMetricForKnownRadius) {
    EXPECT_DOUBLE_EQ(Sphere(3.0).metric(), 36.0 * std::numbers::pi);
}

TEST(ShapeMetricTest, EmptyCollectionHasZeroMetric) {
    EXPECT_DOUBLE_EQ(ShapeCollection().metric(), 0.0);
}

TEST(ShapeCharacteristicTest, CubeEdgeIsReturned) {
    EXPECT_DOUBLE_EQ(Cube(2.5).edge(), 2.5);
}

TEST(ShapeCharacteristicTest, ConeSlantHeightIsReturned) {
    EXPECT_DOUBLE_EQ(Cone(3.0, 4.0).slantHeight(), 5.0);
}

TEST(ShapeTypeTest, DynamicCastFindsTheActualType) {
    Shape3d* shape = new Cube(2.0);
    EXPECT_NE(dynamic_cast<Cube*>(shape), nullptr);
    delete shape;
}

TEST(ShapeTypeTest, DynamicCastRejectsAnIncorrectType) {
    Shape3d* shape = new Cube(2.0);
    EXPECT_EQ(dynamic_cast<Cone*>(shape), nullptr);
    delete shape;
}

TEST(ShapeCollectionRuleOfFiveTest, CopyConstructorCreatesDeepCopy) {
    ShapeCollection col1;
    col1.append(new Cube(2.0)); // V = 8.0

    ShapeCollection col2 = col1;

    EXPECT_EQ(col2.size(), 1U);
    EXPECT_DOUBLE_EQ(col2.metric(), 8.0);
    col1.remove(col1[0]);

    EXPECT_EQ(col1.size(), 0U);
    EXPECT_EQ(col2.size(), 1U);
    EXPECT_DOUBLE_EQ(col2.metric(), 8.0);
}

TEST(ShapeCollectionRuleOfFiveTest, MoveConstructorTransfersResources) {
    ShapeCollection col1;
    col1.append(new Cube(2.0));

    ShapeCollection col2 = std::move(col1);

    EXPECT_EQ(col1.size(), 0U);
    EXPECT_EQ(col2.size(), 1U);
    EXPECT_DOUBLE_EQ(col2.metric(), 8.0);
}

TEST(ShapeCollectionTest, PolymorphicCollectionSumsMetrics) {
    ShapeCollection collection;
    collection.append(new Cube(2.0));
    collection.append(new Cone(3.0, 4.0));

    EXPECT_DOUBLE_EQ(collection.metric(), 8.0 + 12.0 * std::numbers::pi);
    EXPECT_EQ(collection.size(), 2U);
}

TEST(ShapeStreamTest, OutputContainsClassNameAndFields) {
    std::ostringstream output;
    output << Cube(2.0);

    EXPECT_NE(output.str().find("Cube"), std::string::npos);
    EXPECT_NE(output.str().find("a = 2.000000"), std::string::npos);
}

TEST(ShapeStreamTest, InputUpdatesCubeMetric) {
    Cube cube(1.0);
    std::istringstream input("3");
    input >> cube;

    EXPECT_DOUBLE_EQ(cube.metric(), 27.0);
}

TEST(ShapeEqualityTest, EqualMetricsCompareEqual) {
    EXPECT_TRUE(Cube(2.0) == Cube(2.0));
    EXPECT_TRUE(Cube(1.0) == Cone(std::sqrt(1.0 / std::numbers::pi), 3.0));
}

TEST(ShapeEqualityTest, DifferentMetricsCompareUnequal) {
    EXPECT_FALSE(Cube(2.0) == Cube(3.0));
}

TEST(ShapeConversionTest, ExplicitDoubleConversionReturnsMetric) {
    const Cone cone(3.0, 4.0);

    EXPECT_DOUBLE_EQ(static_cast<double>(cone), cone.metric());
}

TEST(ShapeCollectionTest, RemovingAnObjectAndDeletingThroughBaseIsSafe) {
    ShapeCollection collection;
    auto* cube = new Cube(2.0);
    collection.append(cube);
    collection.append(new Cone(1.0, 3.0));

    collection.remove(cube);

    EXPECT_EQ(collection.size(), 1U);
    EXPECT_DOUBLE_EQ(collection.metric(), std::numbers::pi);
}
