#include "aes.hpp"
#include <iostream>
#include <iomanip>
#include <cstdlib>
#include <ctime>

using namespace std;

void printHex(const vector<unsigned char>& data) {
    for (size_t i = 0; i < data.size(); i++) {
        cout << hex << setw(2) << setfill('0') << (int)data[i] << " ";
        if ((i + 1) % 16 == 0) cout << endl;
    }
    cout << dec << endl;
}

int main() {
    srand(time(0));
    
    // Ключ 128 бит (16 байт)
    unsigned char key[16] = {
        0x2b, 0x7e, 0x15, 0x16, 0x28, 0xae, 0xd2, 0xa6,
        0xab, 0xf7, 0x15, 0x88, 0x09, 0xcf, 0x4f, 0x3c
    };
    
    // Вектор инициализации (случайный)
    unsigned char iv[16];
    for (int i = 0; i < 16; i++) {
        iv[i] = rand() % 256;
    }
    
    AES128 aes(key);
    

    cout << "============AES-128 OFB ШИФРОВАНИЕ================\n";

    
    // Исходный текст (русский в UTF-8)
    string plaintext = "Привет, бро! Это тестовое сообщение для AES128 в режиме OFB.";
    cout << "Исходный текст: " << plaintext << "\n\n";
    
    vector<unsigned char> plainBytes = aes.stringToBytes(plaintext);
    cout << "Длина исходного текста: " << plaintext.size() << " байт\n\n";
    
    // Шифрование
    cout << "=== ШИФРОВАНИЕ ===\n";
    cout << "IV (вектор инициализации):\n";
    printHex(vector<unsigned char>(iv, iv + 16));
    
    vector<unsigned char> ciphertext = aes.encryptOFB(plainBytes, iv);
    cout << "\nЗашифрованный текст (HEX):\n";
    printHex(ciphertext);
    
    // Расшифрование
    cout << "\n=== РАСШИФРОВАНИЕ ===\n";
    vector<unsigned char> decryptedBytes = aes.decryptOFB(ciphertext, iv);
    string decryptedText = aes.bytesToString(decryptedBytes);
    
    cout << "Расшифрованный текст: " << decryptedText << "\n\n";
    
    // Проверка
    if (plaintext == decryptedText) {
        cout << "УСПЕХ! Текст успешно зашифрован и расшифрован!\n";
    } else {
        cout << "ОШИБКА! Расшифрованный текст не совпадает с исходным!\n";
    }
    
    return 0;
}