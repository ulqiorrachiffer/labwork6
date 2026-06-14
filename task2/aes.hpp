#ifndef AES_HPP
#define AES_HPP

#include <string>
#include <vector>

using namespace std;

class AES128 {
private:
    static const int Nb = 4;  // количество столбцов
    static const int Nk = 4;  // количество слов в ключе (128 бит)
    static const int Nr = 10; // количество раундов
    
    unsigned char key[16];
    unsigned char roundKeys[176]; // 44 слова * 4 байта
    
    // S-Box
    static const unsigned char sbox[256];
    static const unsigned char inv_sbox[256];
    
    // Rcon для расширения ключа
    static const unsigned char rcon[11];
    
    void subBytes(unsigned char state[4][4]);
    void invSubBytes(unsigned char state[4][4]);
    void shiftRows(unsigned char state[4][4]);
    void invShiftRows(unsigned char state[4][4]);
    void mixColumns(unsigned char state[4][4]);
    void invMixColumns(unsigned char state[4][4]);
    void addRoundKey(unsigned char state[4][4], int round);
    void keyExpansion();
    
    unsigned char gfMultiply(unsigned char a, unsigned char b);
    
    void encryptBlock(unsigned char* input, unsigned char* output);
    void decryptBlock(unsigned char* input, unsigned char* output);
    
    vector<unsigned char> pkcs7Pad(const vector<unsigned char>& data);
    vector<unsigned char> pkcs7Unpad(const vector<unsigned char>& data);
    
public:
    AES128(const unsigned char* userKey);
    
    vector<unsigned char> encryptOFB(const vector<unsigned char>& plaintext, 
                                      const unsigned char* iv);
    vector<unsigned char> decryptOFB(const vector<unsigned char>& ciphertext, 
                                      const unsigned char* iv);
    
    string bytesToString(const vector<unsigned char>& data);
    vector<unsigned char> stringToBytes(const string& str);
};

#endif