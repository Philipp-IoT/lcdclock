/**
 * @file
 * @date 2026-12-28
 * @author Philipp Bolte (philipp@bolte.engineer)
 *
 * @brief Unit tests for the semantic-version parsing and comparison
 */

#include "Version.hpp"

#include <cstdint>
#include <limits>
#include <ostream>

#include <gtest/gtest.h>

namespace
{
    using Ota::Version;

    struct ValidVersion
    {
        const char* text;
        Version expected;
    };

    /// Lets GoogleTest show the text instead of the raw bytes in the test name
    void PrintTo(const ValidVersion& version, std::ostream* stream)
    {
        *stream << version.text;
    }

    class VersionValidTest : public testing::TestWithParam<ValidVersion>
    {
    };

    TEST_P(VersionValidTest, IsParsed)
    {
        Version version{};

        ASSERT_TRUE(Version::TryParse(GetParam().text, version)) << GetParam().text;

        EXPECT_EQ(version.major, GetParam().expected.major);
        EXPECT_EQ(version.minor, GetParam().expected.minor);
        EXPECT_EQ(version.patch, GetParam().expected.patch);
    }

    INSTANTIATE_TEST_SUITE_P(Versions, VersionValidTest,
                             testing::Values(ValidVersion{"0.0.0", {0, 0, 0}},
                                             ValidVersion{"1.10.0", {1, 10, 0}},
                                             ValidVersion{"1.2.3", {1, 2, 3}},
                                             ValidVersion{"4294967295.0.0", {std::numeric_limits<uint32_t>::max(), 0, 0}}));

    class VersionInvalidTest : public testing::TestWithParam<const char*>
    {
    };

    TEST_P(VersionInvalidTest, IsRejectedWithoutChangingTheDestination)
    {
        Version version{7, 8, 9};

        EXPECT_FALSE(Version::TryParse(GetParam(), version)) << '"' << GetParam() << '"';

        EXPECT_EQ(version.major, 7U);
        EXPECT_EQ(version.minor, 8U);
        EXPECT_EQ(version.patch, 9U);
    }

    INSTANTIATE_TEST_SUITE_P(MissingParts, VersionInvalidTest,
                             testing::Values("", "1", "1.2", "1.2.", ".1.2", "1..2"));

    INSTANTIATE_TEST_SUITE_P(PrefixOrSuffix, VersionInvalidTest,
                             testing::Values("v1.2.3", "1.2.3-4-gabcdef", "1.2.3-dirty", "1.2.3.4", " 1.2.3", "1.2.3 "));

    INSTANTIATE_TEST_SUITE_P(InvalidNumber, VersionInvalidTest,
                             testing::Values("-1.2.3", "4294967296.0.0"));

    TEST(VersionTest, NullIsRejectedWithoutChangingTheDestination)
    {
        Version version{7, 8, 9};

        EXPECT_FALSE(Version::TryParse(nullptr, version));

        EXPECT_EQ(version.major, 7U);
        EXPECT_EQ(version.minor, 8U);
        EXPECT_EQ(version.patch, 9U);
    }

    TEST(VersionTest, EachPartDecidesWhichVersionIsNewer)
    {
        EXPECT_TRUE((Version{1, 2, 4}.IsNewerThan({1, 2, 3})));
        EXPECT_TRUE((Version{1, 3, 3}.IsNewerThan({1, 2, 3})));
        EXPECT_TRUE((Version{2, 2, 3}.IsNewerThan({1, 2, 3})));
    }

    TEST(VersionTest, PartsAreComparedNumerically)
    {
        EXPECT_TRUE((Version{1, 10, 0}.IsNewerThan({1, 9, 0})));
        EXPECT_FALSE((Version{1, 9, 0}.IsNewerThan({1, 10, 0})));
    }

    TEST(VersionTest, HigherPartsTakePrecedence)
    {
        EXPECT_TRUE((Version{2, 0, 0}.IsNewerThan({1, 99, 99})));
        EXPECT_FALSE((Version{1, 99, 99}.IsNewerThan({2, 0, 0})));
    }

    TEST(VersionTest, EqualVersionIsNotNewer)
    {
        EXPECT_FALSE((Version{1, 2, 3}.IsNewerThan({1, 2, 3})));
    }
}
