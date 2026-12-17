#include <gtest/gtest.h>

#include "utils.hpp"

TEST(Utils, ParseLogLevel) {
    EXPECT_EQ(ens::parseLogLevel("SPAM"), ens::LogLevel::Spam);
    EXPECT_EQ(ens::parseLogLevel("DEBUG"), ens::LogLevel::Debug);
    EXPECT_EQ(ens::parseLogLevel("INFO"), ens::LogLevel::Info);
    EXPECT_EQ(ens::parseLogLevel("WARN"), ens::LogLevel::Warn);
    EXPECT_EQ(ens::parseLogLevel("ERROR"), ens::LogLevel::Error);
    EXPECT_EQ(ens::parseLogLevel("INVALID"), ens::LogLevel::Info);
}