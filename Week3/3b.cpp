#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

struct GownOrder {
    long long p, d;
};

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int N;
    if (!(cin >> N)) return 0;

    vector<GownOrder> orders(N);
    for (int i = 0; i < N; ++i) {
        cin >> orders[i].p >> orders[i].d;
    }

    
    sort(orders.begin(), orders.end(), [](const GownOrder &first, const GownOrder &second) {
        return first.d < second.d;
    });

    long long currentTime = 0;
    long long maxWaitTime = 0;

    for (const auto &currentOrder : orders) {
        currentTime += currentOrder.p;
        long long waitTime = currentTime - currentOrder.d;
        if (waitTime > maxWaitTime) {
            maxWaitTime = waitTime;
        }
    }

    cout << maxWaitTime << "\n";

    return 0;
}