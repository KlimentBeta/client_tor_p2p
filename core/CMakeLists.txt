# Создаем статическую библиотеку core
add_library(core STATIC
    ./crypto/Crypto.cpp
    ./Node/Node.cpp
    ./Serialization/Serialization.cpp 
    ./Utils/Utils.cpp
    ./contact/Contact.cpp
    ./Tor_work/Torw.cpp
    ./NetworkUtils/NetworkUtils.cpp
    ./ICECandidateFinder/ICECandidateFinder.cpp
    ./Server/Server.cpp
)



# Подключаем заголовочные файлы
target_include_directories(core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

find_package(Qt6 REQUIRED COMPONENTS Core)
include_directories(${Qt6Core_INCLUDE_DIRS})


# Связываем библиотеки
target_link_libraries(core PRIVATE
    Qt6::Core
    PkgConfig::GLIB
    PkgConfig::NICE
    PkgConfig::SECP256K1
    PkgConfig::MINIUPNPC
    CURL::libcurl
    OpenSSL::Crypto 
)