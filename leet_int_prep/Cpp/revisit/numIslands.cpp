#include <vector>

using namespace std;

class Solution {
public:
    void destroyIsland(vector<vector<char>>& grid, int i, int j) {
        if (grid[i][j] == '0') {
            return;
        }
        grid[i][j] = '0';
        
        if (i > 0) {
            destroyIsland(grid, i-1, j);
        }
        if (j < grid[0].size()-1) {
            destroyIsland(grid, i, j+1);
        }
        if (i < grid.size()-1) {
            destroyIsland(grid, i+1, j);
        }
        if (j > 0) {
            destroyIsland(grid, i, j-1);
        }
    }

    int numIslands(vector<vector<char>>& grid) {
        int numIslands = 0;
        for (int i = 0; i < grid.size(); i++) {
            for (int j = 0; j < grid[i].size(); j++) {
                if (grid[i][j] == '1') {
                    destroyIsland(grid, i, j);
                    numIslands++;
                }
            }
        }
        return numIslands;
    }
};

/*
IDEA

loop through the entire map
when you see a 1, start destroying neighbours by calling a recursive function and increment numLands by 1
repeat the process until the end of the map is reached and no more one is left
*/