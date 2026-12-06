// https://prachub.com/coding-questions/design-a-resumable-iterator-with-checkpoint-and-restore
// Stage 1 — List iterator

#include <bits/stdc++.h>
using namespace std;

struct State {
  int position = 0;
};

struct RecoverableIterator {
public:
  bool hasNext() { return position < src.size(); }

  int next() {
    if (!hasNext()) {
      throw std::out_of_range("No more elements");
    }
    return src[position++];
  }

  State saveState() { return State{position}; }

  RecoverableIterator(const vector<int> &_src, State state)
      : src(_src), position(state.position) {}

private:
  int position = 0;
  const std::vector<int> &src;
};

int main() {
  vector<int> src = {1, 2, 3, 4, 5, 6, 7};
  State state;
  RecoverableIterator it{src, state};
  cout << it.next() << endl;
  cout << it.next() << endl;
  State newState = it.saveState();
  RecoverableIterator it2{src, newState};
  cout << it2.next() << endl;
  cout << it2.next() << endl;
}
