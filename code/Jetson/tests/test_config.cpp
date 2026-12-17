#include <gtest/gtest.h>

#include "config.hpp"

TEST(Config, LoadsDefaultFile) {
    ens::Config cfg;
    EXPECT_EQ(ens::Config::load(ENSMASTEEL_CONFIG_PATH, cfg), ens::Result::Ok);
}

// TODO(10 nov)
TEST(Config, MissingKeyIsAnError) { GTEST_SKIP() << "10 nov"; }
TEST(Config, PerModuleLogLevel) { GTEST_SKIP() << "10 nov"; }
