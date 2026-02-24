#ifndef TRIE_H
#define TRIE_H

#include <bits/stdc++.h>
using namespace std;

struct TrieNode {
    unordered_map<char, TrieNode*> children;
    bool isEnd = false;
};

class Trie {
private:
    TrieNode* root;

    void dfs(TrieNode* node, string prefix, vector<string>& result) {
        if (node->isEnd)
            result.push_back(prefix);

        for (auto& p : node->children)
            dfs(p.second, prefix + p.first, result);
    }

public:
    Trie() { root = new TrieNode(); }

    void insert(string word) {
        TrieNode* curr = root;
        for (char c : word) {
            if (!curr->children[c])
                curr->children[c] = new TrieNode();
            curr = curr->children[c];
        }
        curr->isEnd = true;
    }

    vector<string> suggest(string prefix) {
        vector<string> result;
        TrieNode* curr = root;

        for (char c : prefix) {
            if (!curr->children[c])
                return result;
            curr = curr->children[c];
        }

        dfs(curr, prefix, result);
        return result;
    }
};

#endif
