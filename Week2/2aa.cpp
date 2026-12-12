#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int N, Q;
    if (!(cin >> N >> Q)) return 0;

    
    vector<int> power2(N + 1, 0);
    for (int len = 2; len <= N; len++) {
        power2[len] = power2[len / 2] + 1;
    }

    int max_k = power2[N];
    
    vector<vector<int>> min_val(max_k + 1, vector<int>(N + 1));

    for (int i = 1; i <= N; i++) {
        cin >> min_val[0][i];
    }

    
    for (int k = 1; k <= max_k; k++) {
        int half = 1 << (k - 1);
        int step = 1 << k;

        for (int i = 1; i + step - 1 <= N; i++) {
            int left = min_val[k - 1][i];
            int right = min_val[k - 1][i + half];
            min_val[k][i] = min(left, right);
        }
    }

    
    while (Q--) {
        int l, r;
        cin >> l >> r;

        int len = r - l + 1;
        int k = power2[len];
        int step = 1 << k;

        int ans_left = min_val[k][l];
        int ans_right = min_val[k][r - step + 1];

        cout << min(ans_left, ans_right) << "\n";
    }

    return 0;
}