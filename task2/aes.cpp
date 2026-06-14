#include "aes.hpp"
#include <cstring>
#include <stdexcept>

using namespace std;

// S-Box
const unsigned char AES128::sbox[256] = {
    0x63, 0x7c, 0x77, 0x7b, 0xf2, 0x6b, 0x6f, 0xc5, 0x30, 0x01, 0x67, 0x2b, 0xfe, 0xd7, 0xab, 0x76,
    0xca, 0x82, 0xc9, 0x7d, 0xfa, 0x59, 0x47, 0xf0, 0xad, 0xd4, 0xa2, 0xaf, 0x9c, 0xa4, 0x72, 0xc0,
    0xb7, 0xfd, 0x93, 0x26, 0x36, 0x3f, 0xf7, 0xcc, 0x34, 0xa5, 0xe5, 0xf1, 0x71, 0xd8, 0x31, 0x15,
    0x04, 0xc7, 0x23, 0xc3, 0x18, 0x96, 0x05, 0x9a, 0x07, 0x12, 0x80, 0xe2, 0xeb, 0x27, 0xb2, 0x75,
    0x09, 0x83, 0x2c, 0x1a, 0x1b, 0x6e, 0x5a, 0xa0, 0x52, 0x3b, 0xd6, 0xb3, 0x29, 0xe3, 0x2f, 0x84,
    0x53, 0xd1, 0x00, 0xed, 0x20, 0xfc, 0xb1, 0x5b, 0x6a, 0xcb, 0xbe, 0x39, 0x4a, 0x4c, 0x58, 0xcf,
    0xd0, 0xef, 0xaa, 0xfb, 0x43, 0x4d, 0x33, 0x85, 0x45, 0xf9, 0x02, 0x7f, 0x50, 0x3c, 0x9f, 0xa8,
    0x51, 0xa3, 0x40, 0x8f, 0x92, 0x9d, 0x38, 0xf5, 0xbc, 0xb6, 0xda, 0x21, 0x10, 0xff, 0xf3, 0xd2,
    0xcd, 0x0c, 0x13, 0xec, 0x5f, 0x97, 0x44, 0x17, 0xc4, 0xa7, 0x7e, 0x3d, 0x64, 0x5d, 0x19, 0x73,
    0x60, 0x81, 0x4f, 0xdc, 0x22, 0x2a, 0x90, 0x88, 0x46, 0xee, 0xb8, 0x14, 0xde, 0x5e, 0x0b, 0xdb,
    0xe0, 0x32, 0x3a, 0x0a, 0x49, 0x06, 0x24, 0x5c, 0xc2, 0xd3, 0xac, 0x62, 0x91, 0x95, 0xe4, 0x79,
    0xe7, 0xc8, 0x37, 0x6d, 0x8d, 0xd5, 0x4e, 0xa9, 0x6c, 0x56, 0xf4, 0xea, 0x65, 0x7a, 0xae, 0x08,
    0xba, 0x78, 0x25, 0x2e, 0x1c, 0xa6, 0xb4, 0xc6, 0xe8, 0xdd, 0x74, 0x1f, 0x4b, 0xbd, 0x8b, 0x8a,
    0x70, 0x3e, 0xb5, 0x66, 0x48, 0x03, 0xf6, 0x0e, 0x61, 0x35, 0x57, 0xb9, 0x86, 0xc1, 0x1d, 0x9e,
    0xe1, 0xf8, 0x98, 0x11, 0x69, 0xd9, 0x8e, 0x94, 0x9b, 0x1e, 0x87, 0xe9, 0xce, 0x55, 0x28, 0xdf,
    0x8c, 0xa1, 0x89, 0x0d, 0xbf, 0xe6, 0x42, 0x68, 0x41, 0x99, 0x2d, 0x0f, 0xb0, 0x54, 0xbb, 0x16
};

// Inverse S-Box
const unsigned char AES128::inv_sbox[256] = {
    0x52, 0x09, 0x6a, 0xd5, 0x30, 0x36, 0xa5, 0x38, 0xbf, 0x40, 0xa3, 0x9e, 0x81, 0xf3, 0xd7, 0xfb,
    0x7c, 0xe3, 0x39, 0x82, 0x9b, 0x2f, 0xff, 0x87, 0x34, 0x8e, 0x43, 0x44, 0xc4, 0xde, 0xe9, 0xcb,
    0x54, 0x7b, 0x94, 0x32, 0xa6, 0xc2, 0x23, 0x3d, 0xee, 0x4c, 0x95, 0x0b, 0x42, 0xfa, 0xc3, 0x4e,
    0x08, 0x2e, 0xa1, 0x66, 0x28, 0xd9, 0x24, 0xb2, 0x76, 0x5b, 0xa2, 0x49, 0x6d, 0x8b, 0xd1, 0x25,
    0x72, 0xf8, 0xf6, 0x64, 0x86, 0x68, 0x98, 0x16, 0xd4, 0xa4, 0x5c, 0xcc, 0x5d, 0x65, 0xb6, 0x92,
    0x6c, 0x70, 0x48, 0x50, 0xfd, 0xed, 0xb9, 0xda, 0x5e, 0x15, 0x46, 0x57, 0xa7, 0x8d, 0x9d, 0x84,
    0x90, 0xd8, 0xab, 0x00, 0x8c, 0xbc, 0xd3, 0x0a, 0xf7, 0xe4, 0x58, 0x05, 0xb8, 0xb3, 0x45, 0x06,
    0xd0, 0x2c, 0x1e, 0x8f, 0xca, 0x3f, 0x0f, 0x02, 0xc1, 0xaf, 0xbd, 0x03, 0x01, 0x13, 0x8a, 0x6b,
    0x3a, 0x91, 0x11, 0x41, 0x4f, 0x67, 0xdc, 0xea, 0x97, 0xf2, 0xcf, 0xce, 0xf0, 0xb4, 0xe6, 0x73,
    0x96, 0xac, 0x74, 0x22, 0xe7, 0xad, 0x35, 0x85, 0xe2, 0xf9, 0x37, 0xe8, 0x1c, 0x75, 0xdf, 0x6e,
    0x47, 0xf1, 0x1a, 0x71, 0x1d, 0x29, 0xc5, 0x89, 0x6f, 0xb7, 0x62, 0x0e, 0xaa, 0x18, 0xbe, 0x1b,
    0xfc, 0x56, 0x3e, 0x4b, 0xc6, 0xd2, 0x79, 0x20, 0x9a, 0xdb, 0xc0, 0xfe, 0x78, 0xcd, 0x5a, 0xf4,
    0x1f, 0xdd, 0xa8, 0x33, 0x88, 0x07, 0xc7, 0x31, 0xb1, 0x12, 0x10, 0x59, 0x27, 0x80, 0xec, 0x5f,
    0x60, 0x51, 0x7f, 0xa9, 0x19, 0xb5, 0x4a, 0x0d, 0x2d, 0xe5, 0x7a, 0x9f, 0x93, 0xc9, 0x9c, 0xef,
    0xa0, 0xe0, 0x3b, 0x4d, 0xae, 0x2a, 0xf5, 0xb0, 0xc8, 0xeb, 0xbb, 0x3c, 0x83, 0x53, 0x99, 0x61,
    0x17, 0x2b, 0x04, 0x7e, 0xba, 0x77, 0xd6, 0x26, 0xe1, 0x69, 0x14, 0x63, 0x55, 0x21, 0x0c, 0x7d
};

// Rcon
const unsigned char AES128::rcon[11] = {
    0x00, 0x01, 0x02, 0x04, 0x08, 0x10, 0x20, 0x40, 0x80, 0x1b, 0x36
};

AES128::AES128(const unsigned char* userKey) {
    memcpy(key, userKey, 16);
    keyExpansion();
}

void AES128::keyExpansion() {
    for (int i = 0; i < 16; i++) {
        roundKeys[i] = key[i];
    }
    
    int bytesGenerated = 16;
    int rconIndex = 1;
    unsigned char temp[4];
    
    while (bytesGenerated < 176) {
        for (int i = 0; i < 4; i++) {
            temp[i] = roundKeys[bytesGenerated - 4 + i];
        }
        
        if (bytesGenerated % 16 == 0) {
            // RotWord
            unsigned char k = temp[0];
            temp[0] = temp[1];
            temp[1] = temp[2];
            temp[2] = temp[3];
            temp[3] = k;
            
            // SubWord
            for (int i = 0; i < 4; i++) {
                temp[i] = sbox[temp[i]];
            }
            
            // Rcon
            temp[0] ^= rcon[rconIndex++];
        }
        
        for (int i = 0; i < 4; i++) {
            roundKeys[bytesGenerated] = roundKeys[bytesGenerated - 16] ^ temp[i];
            bytesGenerated++;
        }
    }
}

unsigned char AES128::gfMultiply(unsigned char a, unsigned char b) {
    unsigned char result = 0;
    unsigned char highBit;
    
    for (int i = 0; i < 8; i++) {
        if (b & 1) {
            result ^= a;
        }
        highBit = a & 0x80;
        a <<= 1;
        if (highBit) {
            a ^= 0x1b;
        }
        b >>= 1;
    }
    return result;
}

void AES128::subBytes(unsigned char state[4][4]) {
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            state[i][j] = sbox[state[i][j]];
        }
    }
}

void AES128::invSubBytes(unsigned char state[4][4]) {
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            state[i][j] = inv_sbox[state[i][j]];
        }
    }
}

void AES128::shiftRows(unsigned char state[4][4]) {
    unsigned char temp;
    
    // row 1: сдвиг на 1
    temp = state[1][0];
    state[1][0] = state[1][1];
    state[1][1] = state[1][2];
    state[1][2] = state[1][3];
    state[1][3] = temp;
    
    // row 2: сдвиг на 2
    temp = state[2][0];
    state[2][0] = state[2][2];
    state[2][2] = temp;
    temp = state[2][1];
    state[2][1] = state[2][3];
    state[2][3] = temp;
    
    // row 3: сдвиг на 3
    temp = state[3][3];
    state[3][3] = state[3][2];
    state[3][2] = state[3][1];
    state[3][1] = state[3][0];
    state[3][0] = temp;
}

void AES128::invShiftRows(unsigned char state[4][4]) {
    unsigned char temp;
    
    // row 1: сдвиг вправо на 1
    temp = state[1][3];
    state[1][3] = state[1][2];
    state[1][2] = state[1][1];
    state[1][1] = state[1][0];
    state[1][0] = temp;
    
    // row 2: сдвиг вправо на 2
    temp = state[2][0];
    state[2][0] = state[2][2];
    state[2][2] = temp;
    temp = state[2][1];
    state[2][1] = state[2][3];
    state[2][3] = temp;
    
    // row 3: сдвиг вправо на 3
    temp = state[3][0];
    state[3][0] = state[3][1];
    state[3][1] = state[3][2];
    state[3][2] = state[3][3];
    state[3][3] = temp;
}

void AES128::mixColumns(unsigned char state[4][4]) {
    unsigned char temp[4];
    
    for (int i = 0; i < 4; i++) {
        temp[0] = state[0][i];
        temp[1] = state[1][i];
        temp[2] = state[2][i];
        temp[3] = state[3][i];
        
        state[0][i] = gfMultiply(0x02, temp[0]) ^ gfMultiply(0x03, temp[1]) ^ temp[2] ^ temp[3];
        state[1][i] = temp[0] ^ gfMultiply(0x02, temp[1]) ^ gfMultiply(0x03, temp[2]) ^ temp[3];
        state[2][i] = temp[0] ^ temp[1] ^ gfMultiply(0x02, temp[2]) ^ gfMultiply(0x03, temp[3]);
        state[3][i] = gfMultiply(0x03, temp[0]) ^ temp[1] ^ temp[2] ^ gfMultiply(0x02, temp[3]);
    }
}

void AES128::invMixColumns(unsigned char state[4][4]) {
    unsigned char temp[4];
    
    for (int i = 0; i < 4; i++) {
        temp[0] = state[0][i];
        temp[1] = state[1][i];
        temp[2] = state[2][i];
        temp[3] = state[3][i];
        
        state[0][i] = gfMultiply(0x0e, temp[0]) ^ gfMultiply(0x0b, temp[1]) ^ 
                      gfMultiply(0x0d, temp[2]) ^ gfMultiply(0x09, temp[3]);
        state[1][i] = gfMultiply(0x09, temp[0]) ^ gfMultiply(0x0e, temp[1]) ^ 
                      gfMultiply(0x0b, temp[2]) ^ gfMultiply(0x0d, temp[3]);
        state[2][i] = gfMultiply(0x0d, temp[0]) ^ gfMultiply(0x09, temp[1]) ^ 
                      gfMultiply(0x0e, temp[2]) ^ gfMultiply(0x0b, temp[3]);
        state[3][i] = gfMultiply(0x0b, temp[0]) ^ gfMultiply(0x0d, temp[1]) ^ 
                      gfMultiply(0x09, temp[2]) ^ gfMultiply(0x0e, temp[3]);
    }
}

void AES128::addRoundKey(unsigned char state[4][4], int round) {
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            state[i][j] ^= roundKeys[round * 16 + i * 4 + j];
        }
    }
}

void AES128::encryptBlock(unsigned char* input, unsigned char* output) {
    unsigned char state[4][4];
    
    // Преобразование в матрицу
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            state[j][i] = input[i * 4 + j];
        }
    }
    
    // Начальный AddRoundKey
    addRoundKey(state, 0);
    
    // 9 раундов
    for (int round = 1; round <= Nr - 1; round++) {
        subBytes(state);
        shiftRows(state);
        mixColumns(state);
        addRoundKey(state, round);
    }
    
    // Финальный раунд
    subBytes(state);
    shiftRows(state);
    addRoundKey(state, Nr);
    
    // Обратное преобразование из матрицы
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            output[i * 4 + j] = state[j][i];
        }
    }
}

void AES128::decryptBlock(unsigned char* input, unsigned char* output) {
    unsigned char state[4][4];
    
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            state[j][i] = input[i * 4 + j];
        }
    }
    
    addRoundKey(state, Nr);
    
    for (int round = Nr - 1; round >= 1; round--) {
        invShiftRows(state);
        invSubBytes(state);
        addRoundKey(state, round);
        invMixColumns(state);
    }
    
    invShiftRows(state);
    invSubBytes(state);
    addRoundKey(state, 0);
    
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            output[i * 4 + j] = state[j][i];
        }
    }
}

vector<unsigned char> AES128::pkcs7Pad(const vector<unsigned char>& data) {
    size_t paddingLen = 16 - (data.size() % 16);
    vector<unsigned char> padded = data;
    
    for (size_t i = 0; i < paddingLen; i++) {
        padded.push_back((unsigned char)paddingLen);
    }
    
    return padded;
}

vector<unsigned char> AES128::pkcs7Unpad(const vector<unsigned char>& data) {
    if (data.empty()) return data;
    
    unsigned char paddingLen = data.back();
    
    if (paddingLen < 1 || paddingLen > 16) {
        throw runtime_error("Invalid padding");
    }
    
    for (size_t i = data.size() - paddingLen; i < data.size(); i++) {
        if (data[i] != paddingLen) {
            throw runtime_error("Invalid padding");
        }
    }
    
    return vector<unsigned char>(data.begin(), data.end() - paddingLen);
}

vector<unsigned char> AES128::encryptOFB(const vector<unsigned char>& plaintext, 
                                          const unsigned char* iv) {
    vector<unsigned char> padded = pkcs7Pad(plaintext);
    vector<unsigned char> ciphertext;
    ciphertext.resize(padded.size());
    
    unsigned char feedback[16];
    unsigned char encryptedFeedback[16];
    memcpy(feedback, iv, 16);
    
    for (size_t block = 0; block < padded.size() / 16; block++) {
        encryptBlock(feedback, encryptedFeedback);
        
        for (int i = 0; i < 16; i++) {
            ciphertext[block * 16 + i] = padded[block * 16 + i] ^ encryptedFeedback[i];
        }
        
        memcpy(feedback, encryptedFeedback, 16);
    }
    
    return ciphertext;
}

vector<unsigned char> AES128::decryptOFB(const vector<unsigned char>& ciphertext, 
                                          const unsigned char* iv) {
    vector<unsigned char> plaintext;
    plaintext.resize(ciphertext.size());
    
    unsigned char feedback[16];
    unsigned char encryptedFeedback[16];
    memcpy(feedback, iv, 16);
    
    for (size_t block = 0; block < ciphertext.size() / 16; block++) {
        encryptBlock(feedback, encryptedFeedback);
        
        for (int i = 0; i < 16; i++) {
            plaintext[block * 16 + i] = ciphertext[block * 16 + i] ^ encryptedFeedback[i];
        }
        
        memcpy(feedback, encryptedFeedback, 16);
    }
    
    return pkcs7Unpad(plaintext);
}

string AES128::bytesToString(const vector<unsigned char>& data) {
    return string(data.begin(), data.end());
}

vector<unsigned char> AES128::stringToBytes(const string& str) {
    return vector<unsigned char>(str.begin(), str.end());
}