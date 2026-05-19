#include <iostream>
#include <fstream>
#include <string>
#include <queue>
#include <map>

using namespace std;

struct Node
{
    char ch;
    Node *left;
    Node *right;
    Node(char c) : ch(c), left(nullptr), right(nullptr) {}
    Node(char c, Node *l, Node *r) : ch(c), left(l), right(r) {}
};

Node *deserializeTree(ifstream &file)
{
    char type;
    if (!file.get(type))
        return nullptr;

    if (type == '1')
    {
        char c;
        file.get(c);
        return new Node(c);
    }
    else
    {
        Node *l = deserializeTree(file);
        Node *r = deserializeTree(file);
        return new Node('\0', l, r);
    }
}

void decode(string encodedFile, Node *root, string decodedFile)
{
    ifstream encFile(encodedFile);
    ofstream decFile(decodedFile);

    Node *cur = root;
    char bit;

    while (encFile.get(bit))
    {
        if (bit == '1')
            cur = cur->left;
        else if (bit == '0')
            cur = cur->right;
        if (!cur->left && !cur->right)
        {
            decFile << cur->ch;
            cur = root;
        }
    }
    encFile.close();
    decFile.close();
}

int main()
{
    ifstream file("tree.txt");
    Node *huffmanTree = deserializeTree(file);
    file.close();
    decode("encoded.txt", huffmanTree, "decoded.txt");
    return 0;
}