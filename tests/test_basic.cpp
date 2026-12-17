#include "add.h"

#include <gtest/gtest.h>

TEST(AdditionTest, BasicAddition) {
    EXPECT_EQ(add(1, 1), 2);
}