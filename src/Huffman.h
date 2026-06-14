#pragma once

#include <iostream>
#include <fstream>
#include <unordered_map>
#include <queue>
#include <string>

using namespace std;

struct Node
{
    char ch;
    int freq;

    Node *left;
    Node *right;

    Node(char c, int f);
};

struct Compare
{
    bool operator()(Node *a, Node *b);
};

class Huffman
{
private:
    unordered_map<char, int> freqMap;
    unordered_map<char, string> codes;
    unordered_map<string, char> reverseCodes;

    Node *root;

    void buildFrequencyMap(const string &text);
    void generateCodes(Node *node, string code);
    Node *buildTree();

public:
    Huffman();

    void compress(const string &inputFile,
                  const string &outputFile);

    void decompress(const string &inputFile,
                    const string &outputFile);
};