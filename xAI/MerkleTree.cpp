// https://prachub.com/interview-questions/build-a-merkle-tree-over-a-directory-with-hash-lookup-and-tree-diff

#include <bits/stdc++.h>
using namespace std;

namespace fs = std::filesystem;

struct Node {
  bool isDirectory;
  size_t hash;
  // ordered map for deterministic iteration when diffing.
  map<string, Node *> children;
};

Node *build(const std::string &path) {
  if (fs::is_directory(path)) {
    Node *node = new Node();
    node->isDirectory = true;
    std::string data;
    for (const auto &entry : fs::directory_iterator(path)) {
      std::string baseName = entry.path().filename().string();
      auto &child = node->children[baseName];
      child = build(entry.path().string());
      data.append(baseName);
      data.append(child->isDirectory ? "/d" : "/f");
      data.append(reinterpret_cast<const char *>(&child->hash),
                  sizeof(child->hash));
    }
    node->hash = hash<string>{}(data);
    return node;
  } else {
    Node *node = new Node();
    node->isDirectory = false;
    ifstream file(path, ios::binary);
    std::stringstream buffer;
    buffer << file.rdbuf();
    node->hash = hash<string>{}(buffer.str());
    return node;
  }
}

void diff(Node *a, Node *b, const std::string &path) {
  if (a->isDirectory != b->isDirectory) {
    cout << "Type difference: " << path << endl;
    return;
  }
  if (a->hash == b->hash) {
    return;
  }
  if (!a->isDirectory) {
    cout << "Modified: " << path << endl;
    return;
  }
  for (auto [childPath, child] : a->children) {
    if (!b->children.contains(childPath)) {
      cout << "Removed " << path + "/" + childPath << endl;
    } else {
      diff(child, b->children[childPath], path + "/" + childPath);
    }
  }
  for (auto [childPath, child] : b->children) {
    if (!a->children.contains(childPath)) {
      cout << "Added " << path + "/" + childPath << endl;
    }
  }
}

Node *file(const std::string &content) {
  Node *node = new Node();
  node->isDirectory = false;
  node->hash = std::hash<std::string>{}(content);
  return node;
}

Node *dir(std::map<std::string, Node *> children) {
  Node *node = new Node();
  node->isDirectory = true;
  string data;
  for (const auto &[name, child] : children) {
    data.append(name);
    data.append(child->isDirectory ? "/d" : "/f");
    data.append(reinterpret_cast<const char *>(&child->hash),
                sizeof(child->hash));
  }
  node->hash = std::hash<std::string>{}(data);
  node->children = std::move(children);
  return node;
}

int main() {
  Node *base = dir({
      {"README", file("hello")},
      {"src",
       dir({{"main.cpp", file("int main() {}")}, {"util.cpp", file("util")}})},
  });

  Node *renamed = dir({
      {"README", file("hello")},
      {"src", dir({{"main.cpp", file("int main() {}")},
                   {"helpers.cpp", file("util")}})},
  });

  Node *edited = dir({
      {"README", file("hello")},
      {"src", dir({{"main.cpp", file("int main() { return 1; }")},
                   {"util.cpp", file("util")}})},
  });

  diff(base, renamed, "");
  diff(base, edited, "");
}