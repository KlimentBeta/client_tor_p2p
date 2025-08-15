#ifndef NETWORK_UTILS_H
#define NETWORK_UTILS_H

#include <string>


class NetworkUtils {
public:
    NetworkUtils();
    ~NetworkUtils();

    static bool isTorRunning(int control_port = 9050);
    static std::string get_available_port();
};

#endif // NETWORK_UTILS_H