#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

//from day D, how many days to count to reach the expected X.

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;
    vector<long long> p(n + 1, 0);
    vector<int> ans(q);

    for (int i = 1; i <= n; i++){
        long long a;
        cin >> a;
        p[i] = p[i - 1] + a;
    }

    for (int i = 0; i < q; i++){
        int s;
        long long x;
        cin >> s >> x;

        long long target = p[s-1] + x;
        int j = lower_bound(p.begin() + s, p.end(), target) - p.begin();

        if (j == n+1){
            ans[i] = -1;
        } else{
            ans[i] = j-s+1;
        }
    }

    for (int i = 0; i < q; i++){
        cout << ans[i] << '\n';
    }
    return 0;
}
