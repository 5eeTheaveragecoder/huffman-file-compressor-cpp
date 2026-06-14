#include "Huffman.h"

string unpackBits(
    const string &packedData);

string packBits(const string &bits);

void saveCompressedFile(
    const string &filename,
    const string &packedData,
    const unordered_map<char, string> &codes,
    int encodedBitCount);

void readFrequencyTable(
    const string &filename);

Node::Node(char c, int f)
{
    ch = c;
    freq = f;
    left = nullptr;
    right = nullptr;
}

bool Compare::operator()(Node *a, Node *b)
{
    if (a->freq == b->freq)
    {
        return a->ch > b->ch;
    }

    return a->freq > b->freq;
}

Huffman::Huffman()
{
    root = nullptr;
}

void Huffman::buildFrequencyMap(
    const string &text)
{
    freqMap.clear();

    for (char c : text)
    {
        freqMap[c]++;
    }
}

Node *Huffman::buildTree()
{
    priority_queue<
        Node *,
        vector<Node *>,
        Compare>
        pq;

    for (auto &p : freqMap)
    {
        pq.push(
            new Node(
                p.first,
                p.second));
    }

    while (pq.size() > 1)
    {
        Node *left = pq.top();
        pq.pop();

        Node *right = pq.top();
        pq.pop();

        Node *merged =
            new Node(
                '\0',
                left->freq + right->freq);

        merged->left = left;
        merged->right = right;

        pq.push(merged);
    }

    return pq.top();
}

void Huffman::generateCodes(
    Node *node,
    string code)
{
    if (node == nullptr)
        return;

    if (node->left == nullptr &&
        node->right == nullptr)
    {
        codes[node->ch] = code;
    }

    generateCodes(
        node->left,
        code + "0");

    generateCodes(
        node->right,
        code + "1");
}

string packBits(const string &bits)
{
    string result;

    for (size_t i = 0; i < bits.size(); i += 8)
    {
        string byteString = bits.substr(i, 8);

        while (byteString.size() < 8)
            byteString += '0';

        char byte = static_cast<char>(
            stoi(byteString, nullptr, 2));

        result += byte;
    }

    return result;
}

string unpackBits(
    const string &packedData)
{
    string bits;

    for (unsigned char byte : packedData)
    {
        for (int i = 7; i >= 0; i--)
        {
            bits +=
                ((byte >> i) & 1)
                    ? '1'
                    : '0';
        }
    }

    return bits;
}

void saveCompressedFile(
    const string &filename,
    const string &packedData,
    const unordered_map<char, string> &codes,
    int encodedBitCount)
{
    ofstream out(
        filename,
        ios::binary);

    if (!out)
    {
        cout << "Failed to create file\n";
        return;
    }

    int codeCount =
        codes.size();

    out.write(
        reinterpret_cast<char *>(&codeCount),
        sizeof(codeCount));

    for (const auto &p : codes)
    {
        char ch = p.first;

        int len =
            p.second.size();

        out.write(
            &ch,
            sizeof(ch));

        out.write(
            reinterpret_cast<char *>(&len),
            sizeof(len));

        out.write(
            p.second.c_str(),
            len);
    }

    out.write(
        reinterpret_cast<char *>(&encodedBitCount),
        sizeof(encodedBitCount));

    out.write(
        packedData.data(),
        packedData.size());

    out.close();
}

void readFrequencyTable(
    const string &filename)
{
    ifstream in(
        filename,
        ios::binary);

    if (!in)
    {
        cout << "Failed to open file\n";
        return;
    }

    int uniqueChars;

    in.read(
        reinterpret_cast<char *>(&uniqueChars),
        sizeof(uniqueChars));

    cout << "\nUnique Characters: "
         << uniqueChars
         << endl;

    for (int i = 0; i < uniqueChars; i++)
    {
        char ch;
        int freq;

        in.read(&ch, sizeof(char));

        in.read(
            reinterpret_cast<char *>(&freq),
            sizeof(int));

        if (ch == ' ')
            cout << "[SPACE]";
        else if (ch == '\n')
            cout << "[NEWLINE]";
        else
            cout << ch;

        cout << " : "
             << freq
             << endl;
    }

    in.close();
}

void Huffman::compress(
    const string &inputFile,
    const string &outputFile)
{
    ifstream file(inputFile);

    if (!file)
    {
        cout << "Failed to open file\n";
        return;
    }

    string text(
        (istreambuf_iterator<char>(file)),
        istreambuf_iterator<char>());

    buildFrequencyMap(text);

    root = buildTree();

    codes.clear();

    generateCodes(root, "");

    string encodedText;

    for (char c : text)
    {
        encodedText += codes[c];
    }

    string packed =
        packBits(encodedText);

    saveCompressedFile(
        outputFile,
        packed,
        codes,
        encodedText.size());

    cout << "\nOriginal Size: "
         << text.size() * 8
         << " bits\n";

    cout << "Encoded Size: "
         << encodedText.size()
         << " bits\n";

    cout << "Packed Size: "
         << packed.size()
         << " bytes\n";

    cout << "Saved to "
         << outputFile
         << endl;
}

void Huffman::decompress(
    const string &inputFile,
    const string &outputFile)
{
    ifstream in(
        inputFile,
        ios::binary);

    if (!in)
    {
        cout << "Failed to open compressed file\n";
        return;
    }

    reverseCodes.clear();

    int codeCount;

    in.read(
        reinterpret_cast<char *>(&codeCount),
        sizeof(codeCount));

    for (int i = 0; i < codeCount; i++)
    {
        char ch;
        int len;

        in.read(
            &ch,
            sizeof(ch));

        in.read(
            reinterpret_cast<char *>(&len),
            sizeof(len));

        string code(len, ' ');

        in.read(
            &code[0],
            len);

        reverseCodes[code] = ch;
    }

    int encodedBitCount;

    in.read(
        reinterpret_cast<char *>(&encodedBitCount),
        sizeof(encodedBitCount));

    string packedData(
        (istreambuf_iterator<char>(in)),
        istreambuf_iterator<char>());

    in.close();

    string bits =
        unpackBits(packedData);

    bits =
        bits.substr(
            0,
            encodedBitCount);

    string decoded;
    string current;

    for (char bit : bits)
    {
        current += bit;

        auto it =
            reverseCodes.find(current);

        if (it != reverseCodes.end())
        {
            decoded += it->second;
            current.clear();
        }
    }

    ofstream out(outputFile);

    out << decoded;

    out.close();

    cout << "\nDecompression Complete\n";
    cout << "Output saved to "
         << outputFile
         << endl;
}