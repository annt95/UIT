

#include <iostream>
#include <vector>
#include <unordered_map>

using namespace std;

long long countSubarraysWithSum(const vector<long long> &arr, long long k) {
    unordered_map<long long, long long> prefixCount;
    prefixCount.reserve(arr.size() + 1);
    prefixCount[0] = 1;

    long long currentSum = 0;
    long long count = 0;

    for (long long x : arr) {
        currentSum += x;
        auto it = prefixCount.find(currentSum - k);
        if (it != prefixCount.end()) {
            count += it->second;
        }
        prefixCount[currentSum]++;
    }

    return count;
}


int main() {
    int n;
    long long k;
    cin >> n >> k;

    vector<long long> arr(n);
    for (int i = 0; i < n; i++) cin >> arr[i];

    cout << countSubarraysWithSum(arr, k) << endl;
    return 0;
}
