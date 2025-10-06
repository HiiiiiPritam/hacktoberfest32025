#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    vector<vector<int>> pacificAtlantic(vector<vector<int>>& heights) {
        if (heights.empty() || heights[0].empty()) return {};
        int n = heights.size();
        int m = heights[0].size();

        using T = tuple<int,int,int>; // (height, x, y)
        queue<T> pq;

        vector<vector<int>> vis(n, vector<int>(m, 0));

        // Left column (Pacific)
        for (int i = 0; i < n; ++i) {
            pq.push(make_tuple(heights[i][0], i, 0));
            vis[i][0] = 1;
        }
        // Top row (Pacific) - start from col 1 to avoid duplicating (0,0)
        for (int j = 1; j < m; ++j) {
            pq.push(make_tuple(heights[0][j], 0, j));
            vis[0][j] = 1;
        }

        vector<pair<int,int>> dirs = {{0,1},{1,0},{-1,0},{0,-1}};

        // Expand for Pacific
        while (!pq.empty()) {
            T node = pq.front(); pq.pop();
            int h = get<0>(node);
            int x = get<1>(node);
            int y = get<2>(node);

            for (int i = 0; i < 4; ++i) {
                int nx = x + dirs[i].first;
                int ny = y + dirs[i].second;
                if (nx >= 0 && nx < n && ny >= 0 && ny < m && vis[nx][ny] != 1) {
                    if (heights[nx][ny] >= h) {
                        pq.push(make_tuple(heights[nx][ny], nx, ny));
                        vis[nx][ny] = 1;
                    }
                }
            }
        }

        for(auto &el: vis){
            for(auto &k: el)cout<<k<<" ";
            cout<<endl;
        }

        // Right column (Atlantic)
        for (int i = 0; i < n; ++i) {
            
            pq.push(make_tuple(heights[i][m-1], i, m-1));
            vis[i][m-1] += 2;
            
        }
        // Bottom row (Atlantic) - up to m-1 to avoid duplicating (n-1,m-1)
        for (int j = 0; j < m-1; ++j) {
            
            pq.push(make_tuple(heights[n-1][j], n-1, j));
            vis[n-1][j] += 2;
            
        }

        vector<vector<int>> ans;

        // Expand for Atlantic (and collect answers as your original flow did)
        while (!pq.empty()) {
            T node = pq.front(); pq.pop();
            int h = get<0>(node);
            int x = get<1>(node);
            int y = get<2>(node);

            // push coordinate (original code pushed every popped node)
            if(vis[x][y]==3)ans.push_back({x, y});

            for (int i = 0; i < 4; ++i) {
                int nx = x + dirs[i].first;
                int ny = y + dirs[i].second;
                if (nx >= 0 && nx < n && ny >= 0 && ny < m && vis[nx][ny] <2) {
                    if (heights[nx][ny] >= h) {
                        pq.push(make_tuple(heights[nx][ny], nx, ny));
                        vis[nx][ny] +=2;
                    }
                }
            }
        }

        return ans;
    }
};
