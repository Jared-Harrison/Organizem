#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include "NavigationManager.h"

class NavigationManagerTest : public ::testing::Test {
protected:
    NavigationManager nav;

    void setupInitialState() {
        nav.navigateTo("/home");
    }
};

// Test 1: Basic Navigation
TEST_F(NavigationManagerTest, NavigateToUpdatesCurrentPath) {
    nav.navigateTo("/home");
    EXPECT_EQ(nav.currentPath(), "/home");
    EXPECT_FALSE(nav.canGoBack());

    // 2. Second Navigation (User clicks a folder)
    nav.navigateTo("/home/documents");
    EXPECT_EQ(nav.currentPath(), "/home/documents");
    EXPECT_TRUE(nav.canGoBack());
}

// Test 2: Backtrack Logic
TEST_F(NavigationManagerTest, NavigateBackReturnsToPreviousPath) {
    // Setup a valid history
    nav.navigateTo("/home");
    nav.navigateTo("/home/docs");
    nav.navigateTo("/home/docs/work");

    EXPECT_EQ(nav.currentPath(), "/home/docs/work");

    QString path = nav.navigateBack();

    EXPECT_EQ(path, "/home/docs");
    EXPECT_EQ(nav.currentPath(), "/home/docs");
}

// Test 3: Edge Case - Back on Empty Stack
TEST_F(NavigationManagerTest, EdgeCase_NavigateBackOnEmptyStack) {
    nav.navigateTo("/root");

    QString result = nav.navigateBack();

    EXPECT_EQ(result, "/root");
    EXPECT_FALSE(nav.canGoBack());
}

// Test 4: Clearing History
TEST_F(NavigationManagerTest, ClearResetsState) {
    nav.navigateTo("/home");
    nav.navigateTo("/mnt");

    nav.clear();

    EXPECT_TRUE(nav.currentPath().isEmpty());
    EXPECT_FALSE(nav.canGoBack());
}

