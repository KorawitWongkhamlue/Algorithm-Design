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

    sort(a.begin(), a.end()); //sort first 0nlogn


    long long ans = 0;
    //onlogn
    for (int i = 0; i < n; i++){
        int need = k - a[i]; // need = what num is need for +ai == k

        //หาว่า need มีกี่ตัว
        //ตัวแรกที่  >= need      //เริ่ม             //จบ        //หาอะไร
        auto low = lower_bound(a.begin() + i + 1, a.end(), need);
        //ตัวแรกที่ > need
        auto high = upper_bound(a.begin() + i + 1, a.end(), need);

        //จะนับว่ามีเลข need จำนวนกี่ตัว เพื่อบวกจำนวนการแมทซ์ได่
        /* need = 5
        เช่น 1 2 2 5 5 5 5  7 8 9 
                  l        h
            7-3 = 4
        */
        ans += high - low;
    }

    cout << ans << endl;
    return 0;
}
//onlogn