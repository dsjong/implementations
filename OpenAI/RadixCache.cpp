// https://prachub.com/coding-questions/implement-a-radix-cache-for-integer-sequences

#include <bits/stdc++.h>
using namespace std;

struct Node {
  struct Cmp {
    bool operator()(const Node *a, const Node *b) const {
      return a->val < b->val;
    }
  };

  int val;
  set<Node *, Cmp> children;

  Node() = default;
  Node(int x) : val(x) {}
};

void insert(Node *node, int idx, const vector<int> &seq) {
  if (idx == seq.size()) {
    return;
  }
  auto &children = node->children;
  auto tmp = Node{seq[idx]};
  auto it = children.lower_bound(&tmp);
  if (it != children.end() && (*it)->val == seq[idx]) {
    insert(*it, idx + 1, seq);
    return;
  }
  auto newNode = new Node(seq[idx]);
  children.insert(newNode);
  insert(newNode, idx + 1, seq);
}

void print(int level, const vector<int> &run) {
  if (run.size() <= 1) {
    return;
  }
  for (int i = 0; i < 2 * level; i++) {
    cout << ' ';
  }
  cout << '[';
  cout << run[0];
  for (int i = 1; i + 1 < run.size(); i++) {
    cout << ", " << run[i];
  }
  cout << "]\n";
}

void print(Node *node, int level, vector<int> &run) {
  if (node->children.empty()) {
    print(level, run);
  } else if (node->children.size() == 1) {
    Node *child = *node->children.begin();
    run.push_back(child->val);
    print(child, level, run);
  } else {
    int newLevel = level;
    if (!run.empty()) {
      run.push_back(-1);
      print(level, run);
      newLevel = level + 1;
    }
    for (Node *child : node->children) {
      vector<int> newRun;
      newRun.push_back(child->val);
      print(child, newLevel, newRun);
    }
  }
}

void solve(const vector<vector<int>> &sequences) {
  Node *root = new Node();
  for (auto seq : sequences) {
    seq.push_back(-1);
    insert(root, 0, seq);
  }
  vector<int> run;
  print(root, 0, run);
}

int main() {
  solve({{10, 20}, {1, 2, 3}, {1, 2, 3, 4, 5, 6}});
  cout << "\n";
  solve({{10, 20},
         {1, 2, 3},
         {1, 2, 3, 4, 5, 6},
         {1, 2, 3, 40, 50, 60, 70, 80},
         {1, 2, 3, 40, 50, 60, 700, 800}});
}
