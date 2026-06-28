#include "SoapClient.h"
#include <curl/curl.h>
#include <string>
#include <sstream>

static size_t WriteCallback(void* contents, size_t size, size_t nmemb, std::string* userp)
{
    userp->append((char*)contents, size * nmemb);
    return size * nmemb;
}

std::string SoapClient::getNumberInWords(const std::string& number)
{
    CURL* curl = curl_easy_init();
    std::string response;

    if (curl)
    {
        std::string soapRequest =
            "<?xml version=\"1.0\" encoding=\"utf-8\"?>"
            "<soap:Envelope xmlns:soap=\"http://schemas.xmlsoap.org/soap/envelope/\">"
            "<soap:Body>"
            "<NumberToWords xmlns=\"http://www.dataaccess.com/webservicesserver/\">"
            "<ubiNum>" + number + "</ubiNum>"
            "</NumberToWords>"
            "</soap:Body>"
            "</soap:Envelope>";

        struct curl_slist* headers = NULL;
        headers = curl_slist_append(headers, "Content-Type: text/xml");

        curl_easy_setopt(curl, CURLOPT_URL,
            "https://www.dataaccess.com/webservicesserver/NumberConversion.wso");

        curl_easy_setopt(curl, CURLOPT_POSTFIELDS, soapRequest.c_str());
        curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers);
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, &response);

        curl_easy_perform(curl);
        curl_easy_cleanup(curl);
    }

    return response;
}