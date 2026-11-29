#include <vector>
#include <unordered_map>
#include <unordered_set>
#include <iostream>

using namespace std;

class Solution
{
public:
    void destroyIsland(int x, int y, vector<vector<char>> &grid, unordered_map<int, unordered_set<int>> &unsearchedLandIndexes)
    {
        if (grid[x][y] == '0')
        {
            return;
        }
        else
        {
            grid[x][y] = '0';
            unsearchedLandIndexes[x].erase(y);
            if (unsearchedLandIndexes[x].empty())
            {
                unsearchedLandIndexes.erase(x);
            }
            if ((x + 1) < grid.size())
            {
                destroyIsland(x + 1, y, grid, unsearchedLandIndexes);
            }
            if ((x - 1) >= 0)
            {
                destroyIsland(x - 1, y, grid, unsearchedLandIndexes);
            }
            if ((y + 1) < grid[0].size())
            {
                destroyIsland(x, y + 1, grid, unsearchedLandIndexes);
            }
            if ((y - 1) >= 0)
            {
                destroyIsland(x, y - 1, grid, unsearchedLandIndexes);
            }
            return;
        }
    }

    int numIslands(vector<vector<char>> &grid)
    {
        unordered_map<int, unordered_set<int>> unsearchedLandIndexes;
        unordered_set<int> tempSet;

        for (int i = 0; i < grid.size(); i++)
        {
            for (int j = 0; j < grid[i].size(); j++)
            {
                if (grid[i][j] == '1')
                {
                    tempSet.emplace(j);
                }
            }
            if (!tempSet.empty())
            {
                unsearchedLandIndexes[i] = tempSet;
                tempSet.clear();
            }
        }

        int counter = 0;
        int x, y;

        while (true)
        {
            if (!unsearchedLandIndexes.empty())
            {
                counter++;
                x = (*(unsearchedLandIndexes.begin())).first;
                y = *(unsearchedLandIndexes[x].begin());
                destroyIsland(x, y, grid, unsearchedLandIndexes);
            }
            else
            {
                break;
            }
        }
        return counter;
    }
};

int main()
{
    Solution sol;
    vector<vector<char>> grid = { {'1', '1', '1', '1', '0'}, {'1', '1', '0', '1', '0'}, {'1', '1', '0', '0', '0'}, {'0', '0', '0', '0', '0'} };
    sol.numIslands(grid);
    return 0;
}

/*
IDEA

dfs to mark every connected ones
and a dictionary to keep track of the ones avaialble on the track which gets
    updated by the dfs as well so finding a new land next time is easier

ALGORITHM

destroyIsland(x, y, grid, oneIndexes) {
    if grid[x][y] == 0 {
        return
    } else {
        grid[x][y] = 0
        destroyIsland() // do for top bottom left and right
        // for each of these destroys check if they are not at the edge
        return
    }
}

main {
    create an unordered_map with <int, unordered_set> for tracking unvisited indexes

    counter = 0
    int x, y

    while true:
        if index available for 1
            counter++
            get x, y
        else
            break
        destroyIsland(x, y)

    return counter
}

remember to delete map key when value set is empty
*/

// https://leetcode.com/problems/number-of-islands/description/
