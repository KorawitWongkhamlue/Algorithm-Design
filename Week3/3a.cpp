#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

struct Request {
    long long s, f;
};

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int N;
    if (!(cin >> N)) return 0;

    vector<Request> requests(N);
    for (int i = 0; i < N; ++i) {
        cin >> requests[i].s >> requests[i].f;
    }

    sort(requests.begin(), requests.end(), [](const Request &first, const Request &second) {
        if (first.f != second.f) return first.f < second.f;
        return first.s < second.s;
    });

    int acceptedCount = 0;
    long long lastFinishTime = -1;

    for (const auto &current : requests) {
        if (current.s >= lastFinishTime) {
            acceptedCount++;
            lastFinishTime = current.f;
        }
    }

    cout << acceptedCount << "\n";

    return 0;
}