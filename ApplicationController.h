#ifndef APPLICATION_CONTROLLER_H
#define APPLICATION_CONTROLLER_H

#include "CryptoAlgorithm.h"
#include "FileManager.h"
#include "KeyManager.h"  
#include "HashManager.h"
#include <iostream>
#include <memory>

using namespace std;

class ApplicationController {
private:
    unique_ptr<CryptoAlgorithm> currentAlgorithm;

public:
    ApplicationController() : currentAlgorithm(nullptr) {}

    void setAlgorithm(CryptoAlgorithm* newAlgo) {
        currentAlgorithm.reset(newAlgo);
    }

    void run() {
        showMenu();
        int choice;
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                setAlgorithm(new AES_Algorithm());
                process(true);
                break;
            case 2:
                setAlgorithm(new RSA_Algorithm());
                process(true);
                break;
            case 3:
                process(false);
                break;
            case 4:
                cout << "Exiting...\n";
                break;
            default:
                cout << "Invalid choice. Please try again.\n";
                break;
        }
    }

private:
    void showMenu() const {
        cout << "\n--- Secure File Encryption System (C++ OOP) ---\n";
        cout << "1. Encrypt File (AES)\n";
        cout << "2. Encrypt File (RSA)\n";
        cout << "3. Decrypt File (Auto-Detect)\n";
        cout << "4. Exit\n";
        cout << "-----------------------------------------------\n";
    }

    void process(bool encryptMode) {
        string filePath, password;
        cout << "Enter target file path: ";

        if (cin.peek() == '\n') cin.ignore(); 
        getline(cin, filePath);

        cout << "Enter secure password: ";
        cin >> password;

        string salt = "STATIC_SALT_FOR_DEMO"; 
        string key = KeyManager::deriveKey(password, salt);

        try {
            string fileData = FileManager::readFile(filePath);
            string processedData;
            string outputFilePath = filePath;

            if (encryptMode) {
                if (!currentAlgorithm) {
                    cout << "Error: No algorithm selected.\n";
                    return;
                }
                
                string originalHash = HashManager::computeHash(fileData);
                cout << "Integrity Check (Pre-Encrypt): " << originalHash << endl;

                processedData = currentAlgorithm->encrypt(fileData, key);
                outputFilePath += ".enc";
                cout << "Algorithm used: " << currentAlgorithm->getName() << endl;

            } else {
                if (fileData.find("AES_ENC::") == 0) {
                    currentAlgorithm.reset(new AES_Algorithm());
                } else if (fileData.find("RSA_ENC::") == 0) {
                    currentAlgorithm.reset(new RSA_Algorithm());
                } else {
                    throw runtime_error("Unknown file format or corrupted header.");
                }

                processedData = currentAlgorithm->decrypt(fileData, key);

                if (filePath.length() > 4 && filePath.substr(filePath.length() - 4) == ".enc") {
                    outputFilePath = filePath.substr(0, filePath.length() - 4);
                } else {
                    outputFilePath += ".dec";
                }
                cout << "Decryption complete. New Hash: " << HashManager::computeHash(processedData) << endl;
            }

            FileManager::writeFile(outputFilePath, processedData);

        } catch (const exception& e) {
            cerr << "Operation Failed: " << e.what() << endl;
        }
    }
};

#endif