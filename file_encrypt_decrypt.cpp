#include <iostream>
#include <fstream>
#include <string>
#include <cstdlib>
#include <iomanip>
using namespace std;

const string PASSWORD = "bachdinh.com";

void processFile(const string& filename) {
    string outputFilename;
    bool isEncrypt = true;
    size_t dotPos = filename.rfind('.');
    string ext = (dotPos != string::npos) ? filename.substr(dotPos) : "";
    if (ext == ".enc") {
        isEncrypt = false;
        outputFilename = filename.substr(0, dotPos);
    } else outputFilename = filename + ".enc";

    ifstream inputFile(filename, ios::binary);
    if (!inputFile) { cerr << "Cannot open input file.\n"; return; }
    ofstream outputFile(outputFilename, ios::binary);
    if (!outputFile) { cerr << "Cannot open output file.\n"; return; }

    inputFile.seekg(0, ios::end);
    size_t fileSize = inputFile.tellg();
    inputFile.seekg(0, ios::beg);

    cout << (isEncrypt ? "Encrypting..." : "Decrypting...") << endl;

    char ch; size_t keyIndex = 0, processed = 0;
    while (inputFile.get(ch)) {
        ch ^= PASSWORD[keyIndex % PASSWORD.length()];
        outputFile.put(ch);
        keyIndex++; processed++;
        if (fileSize > 0 && processed % (fileSize / 20 + 1) == 0) {
            double percent = (double)processed / fileSize * 100;
            cout << "\rProgress: " << fixed << setprecision(1) << percent << "%" << flush;
        }
    }
    cout << "\rProgress: 100.0%\n"
         << (isEncrypt ? "Encryption completed: " : "Decryption completed: ") 
         << outputFilename << endl;
}

int main(int argc, char* argv[]) {
    cout << "=== File Encrypt/Decrypt Tool - BachDinh.com ===\n";
    if (argc != 2) { cout << "Drag and drop file onto this exe.\n"; return 1; }
    processFile(argv[1]);
    system("pause");
    return 0;
}