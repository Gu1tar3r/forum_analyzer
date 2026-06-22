#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <algorithm>
#include <chrono>
#include <cstring>

#include "Comment.h"
#include "Filter.h"
#include "GraphBuilder.h"
#include "PageRank.h"

using namespace std;

vector<Comment> loadComments(const string& filename) {
    vector<Comment> comments;
    ifstream file(filename);
    if (!file.is_open()) {
        cerr << "Error: Cannot open file " << filename << endl;
        return comments;
    }
    string line;
    while (getline(file, line)) {
        if (line.empty()) continue;
        stringstream ss(line);
        string id_str, content, parent_str;
        getline(ss, id_str, ',');
        getline(ss, content, ',');
        getline(ss, parent_str, ',');
        int id = stoi(id_str);
        int parent = stoi(parent_str);
        comments.emplace_back(id, content, parent);
    }
    return comments;
}

vector<string> loadSensitiveWords(const string& filename) {
    vector<string> words;
    ifstream file(filename);
    if (!file.is_open()) {
        cerr << "Warning: Cannot open file " << filename << endl;
        return words;
    }
    string word;
    while (getline(file, word)) {
        if (!word.empty()) words.push_back(word);
    }
    return words;
}

void writeResult(const vector<Comment>& comments, const string& filename) {
    ofstream file(filename);
    for (const auto& c : comments) {
        file << c.id << ","
             << c.pagerank << ","
             << (c.has_sensitive ? 1 : 0) << ","
             << c.filtered_content << "\n";
    }
}

void printTopResults(const vector<Comment>& comments, int topN = 10) {
    cout << "\n===== Top " << topN << " Comments (by PageRank) =====\n";
    for (int i = 0; i < min(topN, (int)comments.size()); ++i) {
        const auto& c = comments[i];
        cout << "ID:" << c.id
             << " | PR:" << c.pagerank
             << " | Sensitive:" << (c.has_sensitive ? "Yes" : "No")
             << " | " << c.filtered_content.substr(0, 50)
             << (c.filtered_content.size() > 50 ? "..." : "") << "\n";
    }
}

void printUsage(const char* progName) {
    cout << "Usage: " << progName << " [options]\n"
         << "  --comments <file>   CSV file (default: comments.csv)\n"
         << "  --sensitive <file>  Sensitive words (default: sensitive.txt)\n"
         << "  --output <file>     Output file (default: result.txt)\n"
         << "  --help              Show this help\n";
}

int main(int argc, char* argv[]) {
    auto start_total = chrono::high_resolution_clock::now();

    string comment_file = "comments.csv";
    string sensitive_file = "sensitive.txt";
    string output_file = "result.txt";

    for (int i = 1; i < argc; ++i) {
        if (strcmp(argv[i], "--comments") == 0 && i + 1 < argc) {
            comment_file = argv[++i];
        } else if (strcmp(argv[i], "--sensitive") == 0 && i + 1 < argc) {
            sensitive_file = argv[++i];
        } else if (strcmp(argv[i], "--output") == 0 && i + 1 < argc) {
            output_file = argv[++i];
        } else if (strcmp(argv[i], "--help") == 0) {
            printUsage(argv[0]);
            return 0;
        }
    }

    cout << "=== Forum Comment Analyzer ===\n";
    cout << "Comments: " << comment_file << "\n";
    cout << "Sensitive: " << sensitive_file << "\n\n";

    auto t1 = chrono::high_resolution_clock::now();
    auto comments = loadComments(comment_file);
    auto sensitiveWords = loadSensitiveWords(sensitive_file);
    auto t2 = chrono::high_resolution_clock::now();
    cout << "[1] Load data: " << chrono::duration<double, milli>(t2 - t1).count() << " ms\n";
    cout << "    " << comments.size() << " comments, " << sensitiveWords.size() << " words\n";

    if (comments.empty()) {
        cerr << "Error: No comments loaded.\n";
        return 1;
    }

    auto t3 = chrono::high_resolution_clock::now();
    for (auto& c : comments) {
        auto result = filterText(c.content, sensitiveWords);
        c.has_sensitive = result.first;
        c.filtered_content = result.second;
    }
    auto t4 = chrono::high_resolution_clock::now();
    cout << "[2] KMP Filter: " << chrono::duration<double, milli>(t4 - t3).count() << " ms\n";

    int sensitiveCount = 0;
    for (const auto& c : comments) {
        if (c.has_sensitive) sensitiveCount++;
    }
    cout << "    Found " << sensitiveCount << " sensitive comments.\n";

    auto t5 = chrono::high_resolution_clock::now();
    unordered_map<int, vector<int>> graph, rev_graph;
    unordered_map<int, int> out_degree;
    buildGraph(comments, graph, rev_graph, out_degree);
    auto pr = pageRank(rev_graph, out_degree, comments.size());
    for (auto& c : comments) {
        if (pr.find(c.id) != pr.end()) c.pagerank = pr[c.id];
    }
    auto t6 = chrono::high_resolution_clock::now();
    cout << "[3] PageRank: " << chrono::duration<double, milli>(t6 - t5).count() << " ms\n";

    auto t7 = chrono::high_resolution_clock::now();
    sort(comments.begin(), comments.end(),
         [](const Comment& a, const Comment& b) {
             return a.pagerank > b.pagerank;
         });
    writeResult(comments, output_file);
    auto t8 = chrono::high_resolution_clock::now();
    cout << "[4] Sort & Output: " << chrono::duration<double, milli>(t8 - t7).count() << " ms\n";

    printTopResults(comments, 10);

    auto end_total = chrono::high_resolution_clock::now();
    cout << "\n=== Total: " << chrono::duration<double, milli>(end_total - start_total).count() << " ms ===";
    cout << "\nResult written to " << output_file << "\n";

    return 0;
}