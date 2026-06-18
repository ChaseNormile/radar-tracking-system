#include <gtest/gtest.h>

#include "target.h"

TEST(TargetTest, StoresInitialState)
{
    Target target(
        42,
        100.0,
        200.0,
        10.0,
        -5.0
    );

    EXPECT_EQ(target.getId(), 42);
    EXPECT_DOUBLE_EQ(target.getX(), 100.0);
    EXPECT_DOUBLE_EQ(target.getY(), 200.0);
    EXPECT_DOUBLE_EQ(target.getVelocityX(), 10.0);
    EXPECT_DOUBLE_EQ(target.getVelocityY(), -5.0);
}

TEST(TargetTest, UpdatesPositionUsingVelocity)
{
    Target target(
        1,
        100.0,
        200.0,
        10.0,
        -5.0
    );

    target.update(2.0);

    EXPECT_DOUBLE_EQ(target.getX(), 120.0);
    EXPECT_DOUBLE_EQ(target.getY(), 190.0);
}

TEST(TargetTest, HandlesFractionalTimeStep)
{
    Target target(
        1,
        0.0,
        0.0,
        10.0,
        4.0
    );

    target.update(0.5);

    EXPECT_DOUBLE_EQ(target.getX(), 5.0);
    EXPECT_DOUBLE_EQ(target.getY(), 2.0);
}

TEST(TargetTest, HandlesNegativeVelocity)
{
    Target target(
        1,
        50.0,
        50.0,
        -10.0,
        -20.0
    );

    target.update(1.5);

    EXPECT_DOUBLE_EQ(target.getX(), 35.0);
    EXPECT_DOUBLE_EQ(target.getY(), 20.0);
}

TEST(TargetTest, ZeroTimeStepDoesNotMoveTarget)
{
    Target target(
        1,
        25.0,
        75.0,
        10.0,
        10.0
    );

    target.update(0.0);

    EXPECT_DOUBLE_EQ(target.getX(), 25.0);
    EXPECT_DOUBLE_EQ(target.getY(), 75.0);
}