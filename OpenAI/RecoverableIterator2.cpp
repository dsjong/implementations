// https://prachub.com/coding-questions/design-a-resumable-iterator-with-checkpoint-and-restore
// Stage 2 - File Iterator

#include <bits/stdc++.h>
#include <filesystem>
using namespace std;

struct State {
  std::string fileName;
  int offset = 0;
};

struct RecoverableIterator {
public:
  bool hasNext() {
    return state.offset < std::filesystem::file_size(state.fileName);
  }

  string next() {
    if (!hasNext()) {
      throw std::out_of_range("No more elements");
    }
    string ans;
    getline(file, ans);
    ans.push_back('\n');
    state.offset += ans.size();
    return ans;
  }

  State saveState() { return state; }

  RecoverableIterator(State state) : state(state) {
    file.open(state.fileName);
    file.seekg(state.offset);
  }
  RecoverableIterator(const std::string &fileName) {
    state.fileName = fileName;
    file.open(fileName);
  }

private:
  State state;
  std::ifstream file;
};

int main() {
  RecoverableIterator it("RecoverableIterator.test");
  cout << it.next();
  cout << it.next();
  RecoverableIterator it2 = it.saveState();
  cout << it2.next();
  cout << it2.next();
}
