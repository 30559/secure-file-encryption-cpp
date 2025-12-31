#ifndef KEY_MANAGER_H
#define KEY_MANAGER_H

#include <string>
#include <iostream>
#include <stdexcept>

using namespace std;

class KeyManager {
public:
    static string deriveKey(const string& password, const string& salt, size_t keyLength = 32) {
        if (password.empty()) {
            throw invalid_argument("Password cannot be empty for key derivation.");
        }

        string baseKey = password + salt + "SECRET_PEPPER";

        if (baseKey.length() < keyLength) {
            baseKey.append(keyLength - baseKey.length(), '0');
        }

        cout << "[KeyManager]: Derived key of length " << keyLength << " bytes.\n";
        return baseKey.substr(0, keyLength);
    }

    static string generateRandomSalt(size_t length = 16) {
        string salt = "";
        for (size_t i = 0; i < length; ++i) {
            salt += static_cast<char>('A' + (i % 26));
        }
        return salt;
    }

    static void storeKeySecurely(const string& key) {
        cout << "[KeyManager]: Key stored (Conceptual: Key not written to disk in this demo).\n";
    }

    static string retrieveKey() {
        return "";
    }
};

#endif
