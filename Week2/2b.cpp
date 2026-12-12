#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int N, Q;
    long long S;
    if (!(cin >> N >> S >> Q)) return 0;

    
    vector<int> l(Q), r(Q);
    vector<long long> min_ans(Q, 3000000000LL); 

    for (int q = 0; q < Q; q++) {
        cin >> l[q] >> r[q];
    }

    
    long long current_a = S;
    for (int i = 1; i <= N; i++) {
        
        for (int q = 0; q < Q; q++) {
            if (i >= l[q] && i <= r[q]) {
                min_ans[q] = min(min_ans[q], current_a);
            }
        }

        
        current_a = (current_a * 48271LL) % 2147483647LL;
    }

    
    for (int q = 0; q < Q; q++) {
        cout << min_ans[q] << "\n";
    }

    return 0;
}