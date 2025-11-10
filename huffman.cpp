#include <iostream>
#include <queue>
#include <unordered_map>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <iomanip>
using namespace std;

struct Node {
    char ch;
    int freq;
    Node *left, *right;
    Node(char c, int f) : ch(c), freq(f), left(NULL), right(NULL) {}
};

struct Compare {
    bool operator()(Node* a, Node* b) {
        return a->freq > b->freq;
    }
};

void generateCodes(Node* root, string code, unordered_map<char, string>& huffmanCode) {
    if (!root)
        return;
    if (!root->left && !root->right)
        huffmanCode[root->ch] = code;
    generateCodes(root->left, code + "0", huffmanCode);
    generateCodes(root->right, code + "1", huffmanCode);
}

unordered_map<char, string> huffmanEncode(unordered_map<char, int>& freqMap) {
    priority_queue<Node*, vector<Node*>, Compare> pq;
    for (auto pair : freqMap)
        pq.push(new Node(pair.first, pair.second));
    while (pq.size() > 1) {
        Node* left = pq.top(); pq.pop();
        Node* right = pq.top(); pq.pop();
        Node* merged = new Node('\0', left->freq + right->freq);
        merged->left = left;
        merged->right = right;
        pq.push(merged);
    }
    Node* root = pq.top();
    unordered_map<char, string> huffmanCode;
    generateCodes(root, "", huffmanCode);
    return huffmanCode;
}

double runExperiment(int distinctChars) {
    unordered_map<char, int> freqMap;
    int totalChars = 1000;
    int baseFreq = totalChars / distinctChars;
    for (int i = 0; i < distinctChars; ++i) {
        char ch = 'A' + (i % 26);
        freqMap[ch] = baseFreq + rand() % 50;
    }
    clock_t start = clock();
    huffmanEncode(freqMap);
    clock_t end = clock();
    double time_taken_ms = double(end - start) * 1000.0 / CLOCKS_PER_SEC;
    return time_taken_ms;
}

int main() {
    srand(time(0));
    cout << "=== HUFFMAN CODING DEMONSTRATION ===\n";
    unordered_map<char, int> demoFreq = {
        {'A', 20}, {'B', 15}, {'C', 30}, {'D', 25}, {'E', 10}, {'F', 5}
    };
    cout << "Character Frequencies (approx 100 total):\n";
    for (auto p : demoFreq)
        cout << "  " << p.first << " : " << p.second << endl;
    cout << "\nGenerated Huffman Codes:\n";
    unordered_map<char, string> huffmanCode = huffmanEncode(demoFreq);
    for (auto p : huffmanCode)
        cout << "  " << p.first << " : " << p.second << endl;
    cout << "\n=== TIME ANALYSIS (in milliseconds) ===\n";
    int distinctSizes[] = {5, 10, 20, 50};
    int numSizes = 4;
    cout << "------------------------------------------------------------------------\n";
    cout << "Input Size |   Time1 (ms) |   Time2 (ms) |   Time3 (ms) |    Mean (ms) |\n";
    cout << "------------------------------------------------------------------------\n";

    for (int i = 0; i < numSizes; ++i) {
        int n = distinctSizes[i];
        double t1 = runExperiment(n);
        double t2 = runExperiment(n);
        double t3 = runExperiment(n);
        double mean = (t1 + t2 + t3) / 3.0;

        cout << setw(10) << n << " |"
             << setw(13) << fixed << setprecision(3) << t1 << " |"
             << setw(13) << fixed << setprecision(3) << t2 << " |"
             << setw(13) << fixed << setprecision(3) << t3 << " |"
             << setw(13) << fixed << setprecision(3) << mean << " |\n";
    }

    cout << "------------------------------------------------------------------------\n";

    cout << "\nExpected Time Complexity: O(n log n)\n";
    return 0;
}
