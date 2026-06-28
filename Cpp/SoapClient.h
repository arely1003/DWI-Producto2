#ifndef SOAPCLIENT_H
#define SOAPCLIENT_H

#include <string>

class SoapClient {
public:
    std::string getNumberInWords(const std::string& number);
};

#endif