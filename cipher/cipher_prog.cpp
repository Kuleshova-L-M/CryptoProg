#include <iostream>
#include <string>
#include <cryptopp/aes.h>
#include <cryptopp/modes.h>
#include <cryptopp/filters.h>
#include <cryptopp/files.h>
#include <cryptopp/pwdbased.h>
#include <cryptopp/sha.h>

using namespace std;
using namespace CryptoPP;

int main() {
    int mode;
    string inFile, outFile, password;

    cout << "Выберите режим (1 - зашифровать, 2 - расшифровать): ";
    cin >> mode;

    cout << "Введите имя исходного файла: ";
    cin >> inFile;

    cout << "Введите имя выходного файла: ";
    cin >> outFile;

    cout << "Введите пароль: ";
    cin >> password;

    CryptoPP::byte key[AES::DEFAULT_KEYLENGTH];
    CryptoPP::byte iv[AES::BLOCKSIZE];
    CryptoPP::byte salt[] = "12345678";

    PKCS5_PBKDF2_HMAC<SHA256> pbkdf;
    pbkdf.DeriveKey(key, sizeof(key), 0, (CryptoPP::byte*)password.data(), password.size(), salt, sizeof(salt), 1000);
    pbkdf.DeriveKey(iv, sizeof(iv), 0, (CryptoPP::byte*)password.data(), password.size(), salt, sizeof(salt), 2000);

    try {
        if (mode == 1) {
            CBC_Mode<AES>::Encryption encryptor;
            encryptor.SetKeyWithIV(key, sizeof(key), iv);

            FileSource(inFile.c_str(), true,
                new StreamTransformationFilter(encryptor,
                    new FileSink(outFile.c_str())
                )
            );
            cout << "Файл успешно зашифрован!" << endl;

        } else if (mode == 2) {
            CBC_Mode<AES>::Decryption decryptor;
            decryptor.SetKeyWithIV(key, sizeof(key), iv);

            FileSource(inFile.c_str(), true,
                new StreamTransformationFilter(decryptor,
                    new FileSink(outFile.c_str())
                )
            );
            cout << "Файл успешно расшифрован!" << endl;

        } else {
            cout << "Неверный режим работы!" << endl;
            return 1;
        }
    } catch (const Exception& e) {
        cerr << "Ошибка криптографии (возможно, неверный пароль или файл): " << e.what() << endl;
        return 1;
    }

    return 0;
}
