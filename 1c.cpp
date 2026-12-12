#include <iostream>
#include <set>
#include <iterator>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    multiset<int> s;

    int q;
    cin >> q;

    for (int i = 0; i < q ; i++){
        int t,p;
        cin >> t >> p;

        switch (t){
            case 1: //insert
                s.insert(p);
                break;
            case 2: //find and delete
            {
                auto pos = s.find(p);
                s.erase(pos);
                break;
            }
            case 3:
                if (s.empty()){
                    cout << -1 << '\n';
                }
                else{
                    auto  pos = s.lower_bound(p);
                    if (pos == s.end()){
                        cout << *prev(pos) << '\n';
                    }else if (pos == s.begin()){
                        cout << *pos << '\n';
                    }else{
                        int big = *pos;
                        int small = *prev(pos);
                        if (big-p >= p-small){
                            cout << small <<'\n';
                        }else{
                            cout << big << '\n';
                        }
                    }
                }
        }

    }
}