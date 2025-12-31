# Secure File Encryption System (C++)

## Group Members
- Ajeet Kumar (30559)
- Tanisha Devi (31685)


## Problem Statement
Nowadays, most files contain sensitive information such as personal data and important documents.  
If these files are stored or shared without any protection, unauthorized users can access or modify them, leading to serious privacy and security risks.
Many basic file systems do not provide built-in encryption or data integrity checking. Existing security tools are often too complex for normal users to understand and use. Therefore, there is a need for a simple, user-friendly file encryption system developed using  Object-Oriented Programming (OOP) principles.

## Purpose of the Project
The main purpose of this project is to develop a Secure File Encryption System that:
- Protects files using encryption
- Allows users to easily encrypt and decrypt files
- Supports more than one encryption algorithm (AES and RSA)
- Demonstrates core OOP concepts such as:
  - Abstraction
  - Inheritance
  - Polymorphism
  - Encapsulation

## Solution Overview

### ApplicationController
The ApplicationController class is the main controller of the program. It displays the menu, takes user input such as file path and password, and decides which encryption or decryption process to execute.  
It dynamically selects the encryption algorithm based on user choice and ensures safe memory management using unique_ptr. This class connects all other components and controls the overall program flow.

### CryptoAlgorithm
The CryptoAlgorithm class acts as an abstract base class that defines a common interface for all encryption algorithms. It declares essential functions such as encrypt() and decrypt().
The AES_Algorithm and RSA_Algorithm classes inherit from this base class and provide their own implementations. Due to this design, the system can switch between AES and RSA without changing the main application logic.

### FileManager
The FileManager class handles file operations such as reading data from files and writing encrypted or decrypted data back to files. Separating file handling into its own class improves code clarity and maintainability.

### KeyManager
The KeyManager class manages passwords and key generation. It converts user-provided passwords into encryption keys. Although a simple method is used in this project, the class demonstrates how key management is handled in real-world systems.

### HashManager
The HashManager class is used to verify data integrity. It generates hash values before and after encryption or decryption to detect whether file data has been altered or corrupted.

## Object-Oriented Concepts Used
- Abstraction: Implemented using the CryptoAlgorithm base class
- Inheritance: AES and RSA algorithms inherit from CryptoAlgorithm
- Polymorphism: Encryption algorithms are selected at runtime
- Encapsulation: Separate classes handle encryption, file management, hashing, and key management
- Memory Safety: Managed using  unique_ptr

## Note
This project uses simplified encryption logic for educational purposes and does not implement real cryptographic standards.

## Conclusion
This Secure File Encryption System demonstrates how OOP principles can be applied to design a modular, extensible, and user-friendly security application in C++.
