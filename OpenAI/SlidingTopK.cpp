// https://prachub.com/coding-questions/find-kth-element-and-sliding-window-kth-in-stream

#include <bits/stdc++.h>
using namespace std;

// sliding window kth smallest.
vector<int> slidingTopK(const vector<int> &arr, int k, int window) {
  assert(k <= window);
  using P = pair<int, int>;
  // smallest k elements
  priority_queue<P, vector<P>, less<P>> maxHeap;
  // remaining window - k elements
  priority_queue<P, vector<P>, greater<P>> minHeap;

  int maxHeapSize = 0;
  vector<int> ans;

  // remove stale elements, called lazily
  auto clean = [](auto &heap, int x) {
    while (!heap.empty() && heap.top().second <= x) {
      heap.pop();
    }
  };
  for (int i = 0; i < arr.size(); i++) {
    int x = arr[i];
    if (i < k) {
      maxHeap.push({x, i});
      maxHeapSize++;
    } else {
      if (make_pair(x, i) <= maxHeap.top()) {
        maxHeap.push({x, i});
        maxHeapSize++;
      } else {
        minHeap.push({x, i});
      }
      if (i >= window &&
          make_pair(arr[i - window], i - window) <= maxHeap.top()) {
        maxHeapSize--;
      }
      clean(maxHeap, i - window);
      clean(minHeap, i - window);
      if (maxHeapSize < k) {
        maxHeapSize++;
        maxHeap.push(minHeap.top());
        minHeap.pop();
      }
      if (maxHeapSize > k) {
        maxHeapSize--;
        minHeap.push(maxHeap.top());
        maxHeap.pop();
      }
      clean(maxHeap, i - window);
      clean(minHeap, i - window);
    }
    if (i >= window - 1) {
      ans.push_back(maxHeap.top().first);
    }
  }
  return ans;
}

int main() {
  vector<int> arr = {12, 5,  8,  12, -3, 7,  7,  15, 2,  9,  15, -8, 4,  11,
                     11, 3,  20, 6,  1,  20, -5, 14, 8,  8,  17, 2,  13, -10,
                     19, 19, 4,  6,  21, 3,  21, -2, 16, 5,  10, 10, 25, 1,
                     18, 7,  25, -4, 12, 22, 2,  22, 9,  30, -6, 14, 30, 5,
                     17, 3,  28, 28, 11, -9, 24, 6,  24, 13, 2,  31, 8,  31,
                     4,  20, -1, 27, 15, 27, 7,  33, 12, 33};
  for (int x : slidingTopK(arr, 3, 10)) {
    cout << x << " ";
  }
  cout << endl;
}
