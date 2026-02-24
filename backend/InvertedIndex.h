#ifndef INVERTED_INDEX_H
#define INVERTED_INDEX_H

#include <bits/stdc++.h>
using namespace std;

class InvertedIndex {
public:
    unordered_map<string, vector<int>> index;
    unordered_map<string, int> docFreq;
    vector<string> docs;

    void loadDocuments(string filename) {
        ifstream file(filename);
        string line;
        while (getline(file, line))
            docs.push_back(line);
    }

    string toLower(string s) {
        transform(s.begin(), s.end(), s.begin(), ::tolower);
        return s;
    }

    void build() {
        for (int i = 0; i < docs.size(); i++) {

            unordered_set<string> unique;
            stringstream ss(docs[i]);
            string word;

            while (ss >> word) {
                word = toLower(word);
                index[word].push_back(i);
                unique.insert(word);
            }

            for (auto& w : unique)
                docFreq[w]++;
        }
    }

    double tfidf(int tf, int df) {
        return tf * log((double)docs.size() / (1 + df));
    }
};

#endif
