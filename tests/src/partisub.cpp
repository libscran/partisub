#include <gtest/gtest.h>
#include "partisub/partisub.hpp"

TEST(Partisub, NoOp) {
    const int nobs = 100;
    std::vector<unsigned> partitions(nobs);

    // Asking for too many.
    auto selected = partisub::compute(nobs, partitions.data(), 1000, {});
    EXPECT_EQ(selected.size(), nobs);
    EXPECT_EQ(selected.front(), 0);
    EXPECT_EQ(selected.back(), nobs - 1);

    // Asking for none.
    selected = partisub::compute(nobs, partitions.data(), 0, {});
    EXPECT_EQ(selected.size(), 0);

    selected = partisub::compute(0, partitions.data(), 0, {});
    EXPECT_EQ(selected.size(), 0);
}

TEST(Partisub, Basic) {
    const int nobs = 100;
    std::vector<unsigned> partitions(nobs);
    std::fill(partitions.begin() + 10, partitions.begin() + 30, 1);
    std::fill(partitions.begin() + 30, partitions.begin() + 60, 2);
    std::fill(partitions.begin() + 60, partitions.end(), 3);

    auto selected = partisub::compute(nobs, partitions.data(), 20, {});
    {
        std::vector<int> counts(4);
        for (auto s : selected) {
            counts[partitions[s]] += 1;
        }
        EXPECT_EQ(counts[0], 2);
        EXPECT_EQ(counts[1], 4);
        EXPECT_EQ(counts[2], 6);
        EXPECT_EQ(counts[3], 8);
    }

    // Same counts if the partitions are scrambled.
    std::mt19937_64 rng(69);
    std::shuffle(partitions.begin(), partitions.end(), rng);
    selected = partisub::compute(nobs, partitions.data(), 20, {});
    {
        std::vector<int> counts(4);
        for (auto s : selected) {
            counts[partitions[s]] += 1;
        }
        EXPECT_EQ(counts[0], 2);
        EXPECT_EQ(counts[1], 4);
        EXPECT_EQ(counts[2], 6);
        EXPECT_EQ(counts[3], 8);
    }
}

TEST(Partisub, SmallPartitions) {
    const int nobs = 100;
    std::vector<unsigned> partitions(nobs);
    std::fill(partitions.begin() + 49, partitions.begin() + 98, 1);
    partitions[98] = 2;
    partitions[99] = 3;

    // Guarantee that the smallest compartments get a say.
    auto selected = partisub::compute(nobs, partitions.data(), 20, {});
    {
        std::vector<int> counts(4);
        for (auto s : selected) {
            counts[partitions[s]] += 1;
        }
        EXPECT_EQ(counts[0], 9);
        EXPECT_EQ(counts[1], 9);
        EXPECT_EQ(counts[2], 1);
        EXPECT_EQ(counts[3], 1);
    }

    // Unless we disable it.
    partisub::Options opt;
    opt.force_non_empty = false;
    selected = partisub::compute(nobs, partitions.data(), 20, opt);
    {
        std::vector<int> counts(4);
        for (auto s : selected) {
            counts[partitions[s]] += 1;
        }
        EXPECT_EQ(counts[0], 10);
        EXPECT_EQ(counts[1], 10); // 2 and 3 probably won't get selected.
    }

    // Same counts after shuffling.
    std::mt19937_64 rng(69);
    std::shuffle(partitions.begin(), partitions.end(), rng);
    selected = partisub::compute(nobs, partitions.data(), 20, {});
    {
        std::vector<int> counts(4);
        for (auto s : selected) {
            counts[partitions[s]] += 1;
        }
        EXPECT_EQ(counts[0], 9);
        EXPECT_EQ(counts[1], 9);
        EXPECT_EQ(counts[2], 1);
        EXPECT_EQ(counts[3], 1);
    }
}

TEST(Partisub, EmptyPartitions) {
    const int nobs = 100;
    std::vector<unsigned> partitions(nobs);
    partitions[99] = 2;

    auto selected = partisub::compute(nobs, partitions.data(), 20, {});
    std::vector<int> counts(3);
    for (auto s : selected) {
        counts[partitions[s]] += 1;
    }

    EXPECT_EQ(counts[0], 19);
    EXPECT_EQ(counts[1], 0);
    EXPECT_EQ(counts[2], 1);
}

TEST(Partisub, Fractional) {
    const int nobs = 100;
    std::vector<unsigned> partitions(nobs);
    std::fill(partitions.begin() + 33, partitions.begin() + 67, 1);
    std::fill(partitions.begin() + 67, partitions.end(), 2);

    auto selected = partisub::compute(nobs, partitions.data(), 10, {});
    EXPECT_EQ(selected.size(), 10);

    std::vector<int> counts(3);
    for (auto s : selected) {
        counts[partitions[s]] += 1;
    }
    EXPECT_GE(counts[0], 3);
    EXPECT_GE(counts[1], 3);
    EXPECT_GE(counts[2], 3);
}
