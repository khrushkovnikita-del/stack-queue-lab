#define _SILENCE_TR1_NAMESPACE_DEPRECATION_WARNING
#define GTEST_HAS_TR1_TUPLE 0

#include "gtest.h"

int main(int argc, char** argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
