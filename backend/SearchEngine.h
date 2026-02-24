#ifndef SEARCH_ENGINE_H
#define SEARCH_ENGINE_H

#include "InvertedIndex.h"
#include "Trie.h"
using namespace std;

class SearchEngine {
public:
    InvertedIndex inv;
    Trie trie;

    void init(string filename) {
        inv.loadDocuments(filename);
        inv.build();

        for (auto& p : inv.index)
            trie.insert(p.first);
    }

    string searchAPI(string query) {

        unordered_map<int,double> score;
        vector<string> words;
        string word;

        stringstream ss(query);

        while (ss >> word) {
            transform(word.begin(), word.end(),
                      word.begin(), ::tolower);
            words.push_back(word);
        }

        for (auto &w : words) {

            if (inv.index.find(w) == inv.index.end())
                continue;

            int df = inv.docFreq[w];

            for (int docId : inv.index[w]) {

                int tf = count(inv.index[w].begin(),
                               inv.index[w].end(),
                               docId);

                double val = inv.tfidf(tf, df);
                score[docId] += val;
            }
        }

        priority_queue<pair<double,int>> pq;

        for (auto &p : score)
            pq.push({p.second, p.first});

        int k = 5;
        stringstream output;

        output << "{ \"results\": [";

        bool first = true;

        while (k-- && !pq.empty()) {
            auto top = pq.top(); pq.pop();

            if (!first) output << ",";
            first = false;

            output << "\"" << inv.docs[top.second] << "\"";
        }

        output << "] }";

        return output.str();
    }
};

#endif
