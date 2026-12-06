// https://prachub.com/coding-questions/design-o-1-random-sampling-set

#include <bits/stdc++.h>
using namespace std;

class RandomSet {
public:
  void insert(int x) {
    auto [it, inserted] = idx.try_emplace(x);
    if (inserted) {
      it->second = elements.size();
      elements.push_back(x);
    }
  }
  void remove(int x) {
    auto it = idx.find(x);
    if (it == idx.end()) {
      return;
    }
    int last = elements.back();
    int pos = it->second;
    elements.pop_back();
    idx.erase(it);
    if (last == x) {
      return;
    }
    elements[pos] = last;
    idx[last] = pos;
  }
  int getRandom(int x) { return elements[x]; }

private:
  vector<int> elements;
  unordered_map<int, int> idx;
};

int main() {
  RandomSet set;
  set.insert(1);
  set.insert(2);
  cout << set.getRandom(0) << endl;
  set.remove(1);
  cout << set.getRandom(0) << endl;
}
