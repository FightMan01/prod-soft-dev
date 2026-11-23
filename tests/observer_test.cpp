#include <gtest/gtest.h>

#include <stdexcept>

#include "heat/observer.hpp"

using heat::Observer;
using heat::ResidualHistory;

TEST(ResidualHistory, StartsEmpty) {
    ResidualHistory history;
    EXPECT_TRUE(history.entries().empty());
}

TEST(ResidualHistory, KeepsResidualsInArrivalOrder) {
    ResidualHistory history;
    history.onIteration(1, 8.0);
    history.onIteration(2, 2.0);
    history.onIteration(3, 0.5);
    ASSERT_EQ(history.entries().size(), 3u);
    EXPECT_DOUBLE_EQ(history.entries()[0], 8.0);
    EXPECT_DOUBLE_EQ(history.entries()[2], 0.5);
}

TEST(ResidualHistory, LastReturnsNewestResidual) {
    ResidualHistory history;
    history.onIteration(1, 4.0);
    history.onIteration(2, 1.0);
    EXPECT_DOUBLE_EQ(history.last(), 1.0);
}

TEST(ResidualHistory, LastOnEmptyHistoryThrows) {
    ResidualHistory history;
    EXPECT_THROW(history.last(), std::out_of_range);
}

TEST(ResidualHistory, WorksThroughTheObserverInterface) {
    ResidualHistory history;
    Observer& observer = history;
    observer.onIteration(1, 3.0);
    EXPECT_EQ(history.entries().size(), 1u);
}
