#include <iostream>
#include <algorithm>
#include <vector>
using namespace std;

int main(){
    int n,k;
    cin >> n >> k;
    vector<int> a(n);

    for (int i = 0; i < n ; i++){
        cin >> a[i];
    }

    sort(a.begin(), a.end()); //sort first

    long long ans = 0;
    for (int i = 0; i < n; i++){
        int need = k - a[i]; // need = what num is need for +ai == k

        //นับขอบเขตของเลขที่เราต้องการ เพราะเรียงมาแล้วเลยนับลด้
        auto low = lower_bound(a.begin() + i + 1, a.end(), need); // >= need
        auto high = upper_bound(a.begin() + i + 1, a.end(), need); // > need
    
        ans += high - low;
    }

    cout << ans << endl;
    return 0;
}