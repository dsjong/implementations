// https://prachub.com/interview-questions/hand-write-a-parallel-sort-using-multiple-worker-threads-or-processes

#include <bits/stdc++.h>
using namespace std;

template <typename T> void parallelSort(T begin, T end, int numThreads) {
  vector<pair<T, T>> ranges;
  int totalSize = distance(begin, end);
  int chunkSize = totalSize / numThreads;
  for (int i = 0; i < numThreads; ++i) {
    T chunkBegin = begin + i * chunkSize;
    T chunkEnd = (i == numThreads - 1) ? end : chunkBegin + chunkSize;
    ranges.emplace_back(chunkBegin, chunkEnd);
  }
  vector<thread> threads;
  for (auto &[chunkBegin, chunkEnd] : ranges) {
    threads.emplace_back(
        [chunkBegin, chunkEnd]() { sort(chunkBegin, chunkEnd); });
  }
  for (auto &thread : threads) {
    thread.join();
  }
  priority_queue<pair<typename T::value_type, int>,
                 vector<pair<typename T::value_type, int>>,
                 greater<pair<typename T::value_type, int>>>
      minHeap;
  vector<typename T::value_type> merged;
  for (int i = 0; i < ranges.size(); ++i) {
    if (ranges[i].first != ranges[i].second) {
      minHeap.emplace(*ranges[i].first, i);
      ++ranges[i].first;
    }
  }
  while (!minHeap.empty()) {
    auto [val, idx] = minHeap.top();
    minHeap.pop();
    merged.push_back(val);
    if (ranges[idx].first != ranges[idx].second) {
      minHeap.emplace(*ranges[idx].first, idx);
      ++ranges[idx].first;
    }
  }
  copy(merged.begin(), merged.end(), begin);
}

int main() {
  vector<int> arr;
  for (int i = 0; i < 1000; i++) {
    arr.push_back(rand() % 1000);
  }
  parallelSort(arr.begin(), arr.end(), 4);
  for (int num : arr) {
    cout << num << " ";
  }
  cout << endl;
}
