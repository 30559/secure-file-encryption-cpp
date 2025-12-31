#ifndef CRYPTO_ALGORITHM_H
#define CRYPTO_ALGORITHM_H

#include <string>
#include <iostream>
#include <algorithm>

using namespace std;

class CryptoAlgorithm {
public:
    virtual string encrypt(const string& data, const string& key) = 0;
    virtual string decrypt(const string& data, const string& key) = 0;
    virtual ~CryptoAlgorithm() = default;
    virtual string getName() const = 0;
};

class AES_Algorithm : public CryptoAlgorithm {
public:
    string getName() const override {
        return "AES (Symmetric)";
    }

    string encrypt(const string& rawData, const string& key) override {
        cout << "[AES]: Encrypting " << rawData.length() << " bytes...\n";
        string cipherText = rawData;
        reverse(cipherText.begin(), cipherText.end());
        return "AES_ENC::" + cipherText;
    }

    string decrypt(const string& cipherText, const string& key) override {
        cout << "[AES]: Decrypting " << cipherText.length() << " bytes...\n";
        string rawData = cipherText.substr(9);
        reverse(rawData.begin(), rawData.end());
        return rawData;
    }
};

class RSA_Algorithm : public CryptoAlgorithm {
public:
    string getName() const override {
        return "RSA (Asymmetric)";
    }

    string encrypt(const string& rawData, const string& key) override {
        cout << "[RSA]: Encrypting " << rawData.length() << " bytes...\n";
        string cipherText = rawData + "_RSA_SIGN";
        return "RSA_ENC::" + cipherText;
    }

    string decrypt(const string& cipherText, const string& key) override {
        cout << "[RSA]: Decrypting " << cipherText.length() << " bytes...\n";
        string rawData = cipherText.substr(9);
        rawData.erase(rawData.find("_RSA_SIGN"));
        return rawData;
    }
};

#endif
