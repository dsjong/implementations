// https://prachub.com/coding-questions/design-a-least-frequently-used-lfu-cache-with-o-1-operations
// LFU, ties broken by LRU.

#include <bits/stdc++.h>
using namespace std;

class LFUCache {
public:
  LFUCache(int capacity) : capacity(capacity) {}
  int get(int key) {
    if (keyToValue.find(key) == keyToValue.end()) {
      return -1;
    }
    updateFrequency(key);
    return keyToValue[key];
  }

  void put(int key, int value) {
    if (keyToValue.size() == capacity &&
        keyToValue.find(key) == keyToValue.end()) {
      // evict least frequently used key, ties broken by least recently used
      int keyToEvict = frequencyToKeys[minFrequency].front();
      frequencyToKeys[minFrequency].pop_front();
      if (frequencyToKeys[minFrequency].empty()) {
        frequencyToKeys.erase(minFrequency);
      }
      keyToValue.erase(keyToEvict);
      keyToFrequency.erase(keyToEvict);
      keyToIterator.erase(keyToEvict);
      minFrequency = 1;
    }
    keyToValue[key] = value;
    updateFrequency(key);
  }

private:
  int capacity;
  unordered_map<int, int> keyToValue;
  unordered_map<int, int> keyToFrequency;
  unordered_map<int, list<int>::iterator> keyToIterator;
  unordered_map<int, list<int>> frequencyToKeys;
  // minFrequency is always 1 if we evict (because we are putting in a new
  // element), otherwise it can only increase by 1 or stay the same.
  int minFrequency = 1;

  void updateFrequency(int key) {
    int freq = 0;
    if (keyToFrequency.find(key) != keyToFrequency.end()) {
      freq = keyToFrequency[key];
      frequencyToKeys[freq].erase(keyToIterator[key]);
      if (frequencyToKeys[freq].empty()) {
        frequencyToKeys.erase(freq);
        minFrequency = (minFrequency == freq) ? freq + 1 : minFrequency;
      }
    }
    keyToFrequency[key]++;
    frequencyToKeys[freq + 1].push_back(key);
    keyToIterator[key] = --frequencyToKeys[freq + 1].end();
    minFrequency = min(minFrequency, freq + 1);
  }
};

int main() {
  LFUCache cache(3);

  cache.put(1, 10);
  cache.put(2, 20);
  cache.put(3, 30);

  cout << cache.get(1) << endl; // 10
  cout << cache.get(1) << endl; // 10
  cout << cache.get(2) << endl; // 20

  cache.put(4, 40);

  cout << cache.get(3) << endl; // -1
  cout << cache.get(4) << endl; // 40
  cout << cache.get(2) << endl; // 20

  cache.put(5, 50);

  cout << cache.get(1) << endl; // 10
  cout << cache.get(2) << endl; // 20
  cout << cache.get(5) << endl; // 50

  cache.put(6, 60);

  cout << cache.get(5) << endl; // -1
  cout << cache.get(6) << endl; // 60

  cache.put(1, 100);

  cout << cache.get(1) << endl; // 100
  cache.put(7, 70);

  cout << cache.get(6) << endl; // -1
  cout << cache.get(7) << endl; // 70
  cout << cache.get(2) << endl; // 20

  return 0;
}
