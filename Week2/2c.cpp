#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int N, Q;
    if (!(cin >> N >> Q)) return 0;

    
    int max_k = 0;
    while ((1 << (max_k + 1)) <= N) {
        max_k++;
    }

    
    vector<vector<int>> boss(max_k + 1, vector<int>(N + 1, 0));
    vector<int> depth(N + 1, 0);

    
    for (int i = 2; i <= N; i++) {
        int p;
        cin >> p;
        boss[0][i] = p;
        depth[i] = depth[p] + 1;
    }

    
    for (int k = 1; k <= max_k; k++) {
        for (int i = 1; i <= N; i++) {
            int mid_boss = boss[k - 1][i];
            if (mid_boss != 0) {
                boss[k][i] = boss[k - 1][mid_boss];
            }
        }
    }

    
    while (Q--) {
        int u, v;
        cin >> u >> v;

        
        if (depth[u] < depth[v]) {
            swap(u, v);
        }

       
        int diff = depth[u] - depth[v];
        for (int k = 0; k <= max_k; k++) {
            if ((diff >> k) & 1) {
                u = boss[k][u];
            }
        }

        
        if (u == v) {
            cout << u << "\n";
            continue;
        }

        
        for (int k = max_k; k >= 0; k--) {
            if (boss[k][u] != boss[k][v]) {
                u = boss[k][u];
                v = boss[k][v];
            }
        }

        cout << boss[0][u] << "\n";
    }

    return 0;
}