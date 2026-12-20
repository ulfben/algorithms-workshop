// Challenge 3: Check for a selected enemy
//
// The HUD keeps its selected enemy IDs in selection order. Check whether
// an exact ID is selected.

#include <gtest/gtest.h>

#include <algorithm>
#include <vector>

// https://en.cppreference.com/cpp/algorithm/find
bool is_enemy_selected(const std::vector<int>& selectedIds, int id) {
    // TODO: Use std::find. What does it return when the ID is absent?
    for (int selectedId : selectedIds) {
        if (selectedId == id) {
            return true;
        }
    }
    return false;
}

TEST(SelectedEnemyTest, FindsAnExactIdInAnUnsortedSelection) {
    const std::vector<int> selectedIds{7, 42, 3};
    EXPECT_TRUE(is_enemy_selected(selectedIds, 42));
    EXPECT_FALSE(is_enemy_selected(selectedIds, 4));
}

TEST(SelectedEnemyTest, EmptySelectionHasNoMatch) {
    const std::vector<int> selectedIds;
    EXPECT_FALSE(is_enemy_selected(selectedIds, 42));
}

int main(int argc, char** argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
