#include <iostream>
#include <fstream>
#include <string>
#include <queue>
#include <map>

using namespace std;

struct Node
{
    char ch;
    string code;
    float freq;
    Node *left;
    Node *right;
    Node(char c, float f) : ch(c), freq(f), code(""), left(nullptr), right(nullptr) {}
    Node(char c, float f, Node *l, Node *r) : ch(c), freq(f), code(""), left(l), right(r) {}
};

class Compare
{
public:
    bool operator()(Node *a, Node *b)
    {
        return a->freq > b->freq;
    }
};

string readFile(string fileName, map<char, float> &freqs)
{
    string data;
    ifstream file(fileName);
    int count = 0;
    char ch;
    while (file.get(ch))
    {
        data += ch;
        freqs[ch]++;
        count++;
    }
    file.close();
    for (auto &[c, f] : freqs)
    {
        f = f / count;
    }
    return data;
}

Node *buildTree(map<char, float> freqs)
{
    priority_queue<Node *, vector<Node *>, Compare> tree;
    for (auto &[c, f] : freqs)
    {
        tree.push(new Node(c, f));
    }

    while (tree.size() > 1)
    {
        Node *left = tree.top();
        tree.pop();
        Node *right = tree.top();
        tree.pop();
        Node *sum = new Node('\0', left->freq + right->freq, left, right);
        tree.push(sum);
    }
    return tree.top();
}

void buildCodes(Node *root, string path, map<char, string> &dict)
{
    if (!root)
        return;
    root->code = path;
    // w liściach znaki
    if (!root->left && !root->right)
    {
        dict[root->ch] = path;
    }
    buildCodes(root->left, path + "1", dict);
    buildCodes(root->right, path + "0", dict);
}

void inOrder(Node *root)
{
    if (!root)
        return;
    inOrder(root->left);
    // tylko liście
    if (!root->left && !root->right)
    {
        cout << "char: " << root->ch << " | code: " << root->code << "\n";
    }
    inOrder(root->right);
}

void saveEncoded(string fileName, string data, map<char, string> dict)
{
    ofstream file(fileName);
    for (char c : data)
    {
        file << dict[c];
    }
    file.close();
}

void saveDict(string fileName, map<char, string> dict)
{
    ofstream file(fileName);
    for (auto [c, f] : dict)
    {
        file << c << " : " << f << "\n";
    }
    file.close();
}

void serializeTree(Node *root, ofstream &file)
{
    if (!root)
        return;
    if (!root->left && !root->right)
    {
        file << '1' << root->ch;
    }
    else
    {
        file << '0';
        serializeTree(root->left, file);
        serializeTree(root->right, file);
    }
}

void saveTree(string fileName, Node *root)
{
    ofstream file(fileName);
    serializeTree(root, file);
    file.close();
}

int main()
{
    map<char, float> freqs;
    string fileName = "test.txt";
    string data = readFile(fileName, freqs);
    Node *huffmanTree = buildTree(freqs);
    // cout << huffmanTree->freq << " " << huffmanTree->ch;
    map<char, string> dict;
    buildCodes(huffmanTree, "", dict);
    saveEncoded("encoded.txt", data, dict);
    // saveDict("dict.txt", dict);
    saveTree("tree.txt", huffmanTree);
    return 0;
}