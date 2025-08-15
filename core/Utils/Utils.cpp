#include "./Utils.h"
#include "../crypto/Crypto.h"
#include "../Serialization/Serialization.h"
// #include "../../console/UserInputCollector.h"
#include <boost/filesystem.hpp>
#include <fstream>

namespace fs = boost::filesystem;

static bool isInFile(const std::string &url, const std::string &filename) {
       std::ifstream file(filename);
        if (!file.is_open()) {
            std::cerr << "Error: Unable to open file " << filename << std::endl;
            return false; // Если файл не открывается, считаем, что адреса нет
        }

        std::string line;
        int lineNumber = 0; // Счётчик строк для отладки

        while (std::getline(file, line)) {
            ++lineNumber;

            // Удаляем пробелы и символы новой строки в начале и конце строки
            line.erase(0, line.find_first_not_of(" \t\r\n"));
            line.erase(line.find_last_not_of(" \t\r\n") + 1);

            // Логируем каждую строку для отладки
            // std::cout << "Checking line " << lineNumber << ": '" << line << "'" << std::endl;

            // Сравниваем строки
            if (line == url) {
                // std::cout << "Match found in line " << lineNumber << ": '" << line << "'" << std::endl;
                return true; // Адрес найден в файле
            }
        }

        std::cout << "No match found for URL: '" << url << "'" << std::endl;
        return false; // Адрес не найден
    }

bool Utils::isOnionUrl(const std::string &url) {
            // Предварительная проверка: длина строки должна быть >= 56 + 6 (".onion")
        if (url.length() < 62) { // 56 символов + ".onion"
            // std::cout << "The URL is too short to be a valid .onion address\n";
            return false;
        }

        // Предварительная проверка: строка должна заканчиваться на ".onion"
        if (url.substr(url.length() - 6) != ".onion") {
            // std::cout << "The URL does not end with '.onion': " << url << std::endl;
            return false;
        }

        if (isInFile(url, "./contacts.txt")) {
            // std::cout << "The URL already exists in the file: " << url << std::endl;
            return false;
        }

        return true;
}

bool Utils::fileExists(const std::string& filename) {
    return fs::exists(filename);
}


// void Utils::login(const std::string& privateKeyFilename,
//                 const std::string& publicKeyFilename,
//                 const std::string& pinHashFilename,
//                 std::string& hexPublicMasterKey,
//                 std::string& hexPrivateMasterKey) 
// {
//     bool keysExist = Utils::fileExists(privateKeyFilename) && Utils::fileExists(publicKeyFilename);
//     std::string pin, pinHash;

//     if (keysExist) {
//         // Загрузка существующего хеша PIN-кода
//         if (!Utils::fileExists(pinHashFilename)) {
//             throw std::runtime_error("Файл с хешем PIN-кода не найден. Пожалуйста, удалите ключи и повторите попытку.");
//         }

//         std::ifstream pinHashFile(pinHashFilename);
//         if (!pinHashFile.is_open()) {
//             throw std::runtime_error("Ошибка открытия файла с хешем PIN-кода.");
//         }
//         std::getline(pinHashFile, pinHash);

//         // Проверка PIN-кода
//         while (true) {
//             pin = UserInputCollector::getPINFromUser(false);
//             if (CryptoUtils::hashPIN(pin) == pinHash) break;
//             std::cout << "Неверный PIN-код. Попробуйте снова." << std::endl;
//         }
//     } else {
//         // Генерация нового PIN-кода
//         pin = UserInputCollector::getPINFromUser(true);
//         pinHash = CryptoUtils::hashPIN(pin);

//         // Сохранение хеша PIN-кода
//         std::ofstream pinHashFile(pinHashFilename);
//         if (!pinHashFile.is_open()) {
//             throw std::runtime_error("Ошибка создания файла с хешем PIN-кода.");
//         }
//         pinHashFile << pinHash;
//     }

//     if (keysExist) {
//         // Загрузка существующих ключей
//         std::ifstream privateKeyFile(privateKeyFilename);
//         if (!privateKeyFile.is_open()) {
//             throw std::runtime_error("Error opening private key file.");
//         }

//         std::stringstream privateKeyBuffer;
//         privateKeyBuffer << privateKeyFile.rdbuf();
//         std::string encryptedPrivateKey = privateKeyBuffer.str();

//         std::ifstream publicKeyFile(publicKeyFilename);
//         if (!publicKeyFile.is_open()) {
//             throw std::runtime_error("Error opening public key file.");
//         }

//         std::stringstream publicKeyBuffer;
//         publicKeyBuffer << publicKeyFile.rdbuf();
//         std::string hexPublicKey = publicKeyBuffer.str();

//         try {
//             std::string decryptedPrivateKey = CryptoUtils::decryptPrivateKey(encryptedPrivateKey, pin);
//             hexPublicMasterKey = hexPublicKey;
//             hexPrivateMasterKey = decryptedPrivateKey;
//         } catch (const std::exception& e) {
//             throw std::runtime_error("Error decrypting private key: " + std::string(e.what()));
//         }
//     } else {
//     std::cout << "No keys found. Generating new keys..." << std::endl;

//     // Генерация новых ключей
//     auto keys = CryptoUtils::generateECDSAKeys();
    
//     // Явное преобразование типов
//     const unsigned char* publicKeyData = 
//         reinterpret_cast<const unsigned char*>(keys.first.data());
//     const unsigned char* privateKeyData = 
//         reinterpret_cast<const unsigned char*>(keys.second.data());

//     // Преобразование в hex
//     std::string hexPublicKey = Serialization::bytesToHex(
//         publicKeyData, 
//         keys.first.size()
//     );
//     std::string hexPrivateKey = Serialization::bytesToHex(
//         privateKeyData, 
//         keys.second.size()
//     );

// }}


std::pair<std::string, std::string> Utils::generateSessionKeys() {
    // Генерация сессионных ключей
    auto session_keys = CryptoUtils::generateECDSAKeys();

    // Преобразование ключей в указатели unsigned char*
    const unsigned char* publicKeyData = reinterpret_cast<const unsigned char*>(session_keys.first.data());
    const unsigned char* privateKeyData = reinterpret_cast<const unsigned char*>(session_keys.second.data());

    // Преобразование ключей в шестнадцатеричный формат
    std::string hexPublicSessionKey = Serialization::bytesToHex(publicKeyData, session_keys.first.size());
    std::string hexPrivateSessionKey = Serialization::bytesToHex(privateKeyData, session_keys.second.size());

    // Возвращаем пару строк
    return {hexPublicSessionKey, hexPrivateSessionKey};
}

void Utils::print_hex(const std::vector<uint8_t>& data, const std::string& label) {
    if (!label.empty()) {
        std::cout << label << ": ";
    }
    for (uint8_t byte : data) {
        std::cout << std::hex << std::setw(2) << std::setfill('0') << static_cast<int>(byte) << " ";
    }
    std::cout << std::dec << std::endl;
}

