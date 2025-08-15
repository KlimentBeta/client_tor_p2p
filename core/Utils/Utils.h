#ifndef UTILS_H
#define UTILS_H

#include <string>
#include <iomanip>
#include <vector>
#include <cstdint>
#include <iostream>
#include <sstream> 

class Utils {
public:
    static bool fileExists(const std::string& filename);

    static bool isOnionUrl(const std::string &url);

    static void login(const std::string& privateKeyFilename,const std::string& publicKeyFilename,const std::string& pinHashFilename,std::string& hexPublicMasterKey,std::string& hexPrivateMasterKey);
    
    static std::pair<std::string, std::string> generateSessionKeys();
    static void print_hex(const std::vector<uint8_t>& data, const std::string& label = "");
};

#endif