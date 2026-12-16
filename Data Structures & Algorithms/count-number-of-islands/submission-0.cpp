class Solution {
public:
    int numIslands(vector<vector<char>>& grid) {
        /*
            offsets:
                (-1, 0) -> up
                (0, 1) -> right
                (1, 0) -> down
                (0, -1) -> left
        */

        int islands {};

        int rows = grid.size();
        int cols = grid[0].size();
        for (int r = 0; r < rows; r++) {
            for (int c = 0; c < cols; c++) {
                if (grid[r][c] == '1') {
                    islands++;
                    flood(r, c, grid);
                }
            }
        }

        return islands;
    }

private:
    void flood(const int r, const int c, std::vector<std::vector<char>>& grid) const {
        const std::vector<std::pair<int, int>> offsets = {
            {-1, 0}, {0, 1}, {1, 0}, {0, -1}
        };
        std::queue<std::pair<int, int>> bfsQueue {};
        
        grid[r][c] = '0';
        bfsQueue.push({r, c});
        
        while (!bfsQueue.empty()) {
            const auto [cr, cc] = bfsQueue.front();
            bfsQueue.pop();

            for (const auto& o : offsets) {
                int nr = cr + o.first;
                int nc = cc + o.second;

                if ((nr >= 0 && nr < grid.size()) && (nc >= 0 && nc < grid[0].size())) {
                    if (grid[nr][nc] == '1') {
                        grid[nr][nc] = '0';
                        bfsQueue.push({nr, nc});
                    }
                }
            }
        }
    }
};
