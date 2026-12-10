#include <iostream>
#include <queue>
#include <unordered_map>
using namespace std;

// Node structure for Huffman Tree
struct Node {
    char ch;
    int freq;
    Node *left, *right;

    Node(char c, int f) {
        ch = c;
        freq = f;
        left = right = NULL;
    }
};

// Compare nodes based on frequency
struct Compare {
    bool operator()(Node* a, Node* b) {
        return a->freq > b->freq;
    }
};

// Generate Huffman Codes
void generateCodes(Node* root, string code) {
    if (root == NULL)
        return;

    // Leaf node contains a character
    if (root->left == NULL && root->right == NULL) {
        cout << root->ch << " : " << code << endl;
        return;
    }

    generateCodes(root->left, code + "0");
    generateCodes(root->right, code + "1");
}

int main() {
    string str;

    cout << "Enter a string: ";
    cin >> str;

    // Calculate character frequencies
    unordered_map<char, int> freq;

    for (char ch : str) {
        freq[ch]++;
    }

    // Create a min priority queue
    priority_queue<Node*, vector<Node*>, Compare> pq;

    for (auto p : freq) {
        pq.push(new Node(p.first, p.second));
    }

    // Build Huffman Tree
    while (pq.size() > 1) {
        Node* left = pq.top();
        pq.pop();

        Node* right = pq.top();
        pq.pop();

        Node* parent = new Node('$', left->freq + right->freq);
        parent->left = left;
        parent->right = right;

        pq.push(parent);
    }

    // Generate Huffman Codes
    cout << "\nHuffman Codes:\n";
    generateCodes(pq.top(), "");

    return 0;
}
