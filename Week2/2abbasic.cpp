#include <iostream>
#include <vector>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n,q;
    cin >> n >> q ;

    vector<int> h(n+1); //starts at i = 1 for beauty

    for (int i = 1; i <=n ; i++){
        cin >> h[i];
    }

    while (q--){
        int l,r;
        cin >> l >> r;

        int mn = h[l]; //first is the min for start
        for (int i = l +1; i <= r; i++){
            if (h[i] < mn){
                mn = h[i];
            }
        } //loop find min
        cout << mn << '\n';
    }
}
