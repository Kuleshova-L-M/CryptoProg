#include <iostream>
#include <string>
#include <cryptopp/sha.h>
#include <cryptopp/hex.h>
#include <cryptopp/files.h>

using namespace std;
using namespace CryptoPP;

int main(int argc, char* argv[]) {
     if (argc != 2) {
        cout << "Использование: ./hash_prog <имя_файла>" << endl;
        return 1;
    }

    string filename = argv[1];
    string digest;

    try {
        SHA256 hash;
        FileSource(filename.c_str(), true,
            new HashFilter(hash,
                new HexEncoder(
                    new StringSink(digest),
                    false
               )
            )
        );

        cout << "SHA-256: " << digest << endl;

    } catch (const Exception& e) {
        cerr << "Ошибка: " << e.what() << endl;
        return 1;
    }

    return 0;
}
