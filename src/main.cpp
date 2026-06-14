#include "Huffman.h"

int main()
{
    Huffman h;

    int choice;

    while(true)
    {
        cout << "\n=========================\n";
        cout << " Huffman Compressor\n";
        cout << "=========================\n";

        cout << "1. Compress File\n";
        cout << "2. Decompress File\n";
        cout << "3. Exit\n";

        cout << "\nChoice: ";
        cin >> choice;

        switch(choice)
        {
            case 1:
                h.compress(
                    "files/input.txt",
                    "files/compressed.bin"
                );
                break;

            case 2:
                h.decompress(
                    "files/compressed.bin",
                    "files/output.txt"
                );
                break;

            case 3:
                return 0;

            default:
                cout << "Invalid choice\n";
        }
    }
}