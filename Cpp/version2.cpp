#define WIN32_LEAN_AND_MEAN
#include <winsock2.h>
#include <ws2tcpip.h>
#include <windows.h>
#include <wininet.h>
#include <iostream>
#include <string>
#pragma comment(lib, "wininet.lib")

std::string httpPost(const std::string& host, const std::string& path, const std::string& body) {
    HINTERNET hInternet = InternetOpenA("SOAPClient", INTERNET_OPEN_TYPE_DIRECT, NULL, NULL, 0);
    if (!hInternet) return "";
    HINTERNET hConnect = InternetConnectA(hInternet, host.c_str(), INTERNET_DEFAULT_HTTPS_PORT,
        NULL, NULL, INTERNET_SERVICE_HTTP, 0, 0);
    if (!hConnect) { InternetCloseHandle(hInternet); return ""; }
    DWORD flags = INTERNET_FLAG_SECURE | INTERNET_FLAG_RELOAD | INTERNET_FLAG_NO_CACHE_WRITE;
    HINTERNET hRequest = HttpOpenRequestA(hConnect, "POST", path.c_str(), NULL, NULL, NULL, flags, 0);
    if (!hRequest) { InternetCloseHandle(hConnect); InternetCloseHandle(hInternet); return ""; }
    std::string headers = "Content-Type: text/xml; charset=utf-8\r\nSOAPAction: \"\"\r\n";
    HttpSendRequestA(hRequest, headers.c_str(), headers.size(), (LPVOID)body.c_str(), body.size());
    std::string result;
    char buffer[4096];
    DWORD bytesRead;
    while (InternetReadFile(hRequest, buffer, sizeof(buffer) - 1, &bytesRead) && bytesRead > 0) {
        buffer[bytesRead] = '\0';
        result += buffer;
    }
    InternetCloseHandle(hRequest);
    InternetCloseHandle(hConnect);
    InternetCloseHandle(hInternet);
    return result;
}

std::string httpGet(const std::string& host, const std::string& path) {
    HINTERNET hInternet = InternetOpenA("Translator", INTERNET_OPEN_TYPE_DIRECT, NULL, NULL, 0);
    if (!hInternet) return "";
    HINTERNET hConnect = InternetConnectA(hInternet, host.c_str(), INTERNET_DEFAULT_HTTPS_PORT,
        NULL, NULL, INTERNET_SERVICE_HTTP, 0, 0);
    if (!hConnect) { InternetCloseHandle(hInternet); return ""; }
    DWORD flags = INTERNET_FLAG_SECURE | INTERNET_FLAG_RELOAD | INTERNET_FLAG_NO_CACHE_WRITE;
    HINTERNET hRequest = HttpOpenRequestA(hConnect, "GET", path.c_str(), NULL, NULL, NULL, flags, 0);
    if (!hRequest) { InternetCloseHandle(hConnect); InternetCloseHandle(hInternet); return ""; }
    HttpSendRequestA(hRequest, NULL, 0, NULL, 0);
    std::string result;
    char buffer[4096];
    DWORD bytesRead;
    while (InternetReadFile(hRequest, buffer, sizeof(buffer) - 1, &bytesRead) && bytesRead > 0) {
        buffer[bytesRead] = '\0';
        result += buffer;
    }
    InternetCloseHandle(hRequest);
    InternetCloseHandle(hConnect);
    InternetCloseHandle(hInternet);
    return result;
}

std::string extractTag(const std::string& xml, const std::string& tag) {
    std::string open = "<" + tag + ">";
    std::string close = "</" + tag + ">";
    size_t start = xml.find(open);
    if (start == std::string::npos) return "";
    start += open.size();
    size_t end = xml.find(close, start);
    if (end == std::string::npos) return "";
    return xml.substr(start, end - start);
}

std::string urlEncode(const std::string& s) {
    std::string result;
    for (unsigned char c : s) {
        if (isalnum(c) || c == '-' || c == '_' || c == '.' || c == '~') {
            result += c;
        } else if (c == ' ') {
            result += '+';
        } else {
            char buf[4];
            snprintf(buf, sizeof(buf), "%%%02X", c);
            result += buf;
        }
    }
    return result;
}

std::string extractJson(const std::string& json, const std::string& key) {
    std::string search = "\"" + key + "\":\"";
    size_t start = json.find(search);
    if (start == std::string::npos) return "";
    start += search.size();
    size_t end = json.find("\"", start);
    if (end == std::string::npos) return "";
    return json.substr(start, end - start);
}

std::string handleRequest(const std::string& numero) {
    std::string soapBody =
        "<?xml version=\"1.0\" encoding=\"utf-8\"?>"
        "<soap:Envelope xmlns:soap=\"http://schemas.xmlsoap.org/soap/envelope/\">"
        "<soap:Body>"
        "<NumberToWords xmlns=\"http://www.dataaccess.com/webservicesserver/\">"
        "<ubiNum>" + numero + "</ubiNum>"
        "</NumberToWords>"
        "</soap:Body>"
        "</soap:Envelope>";

    std::string soapResp = httpPost("www.dataaccess.com",
        "/webservicesserver/NumberConversion.wso", soapBody);
    std::string enIngles = extractTag(soapResp, "m:NumberToWordsResult");
    if (enIngles.empty()) enIngles = "Error SOAP";

    std::string path = "/get?q=" + urlEncode(enIngles) + "&langpair=en|es";
    std::string transResp = httpGet("api.mymemory.translated.net", path);
    std::string enEspanol = extractJson(transResp, "translatedText");
    if (enEspanol.empty()) enEspanol = "Error traduccion";

    std::string html =
        "<html><head><meta charset=\"utf-8\"><title>Version 2 C++</title></head>"
        "<body style=\"font-family:Arial;text-align:center;margin-top:80px;\">"
        "<h1>Version 2 - Traduccion SOAP a Espanol</h1>"
        "<h2>Numero: " + numero + "</h2>"
        "<p>En ingles: " + enIngles + "</p>"
        "<h2>En espanol: <strong>" + enEspanol + "</strong></h2>"
        "</body></html>";
    return html;
}

int main() {
    WSADATA wsaData;
    WSAStartup(MAKEWORD(2, 2), &wsaData);

    SOCKET serverSock = socket(AF_INET, SOCK_STREAM, 0);
    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(8082);
    addr.sin_addr.s_addr = INADDR_ANY;

    bind(serverSock, (sockaddr*)&addr, sizeof(addr));
    listen(serverSock, 10);
    std::cout << "Servidor C++ Version 2 en http://127.0.0.1:8082/{numero}" << std::endl;

    while (true) {
        SOCKET client = accept(serverSock, NULL, NULL);
        char buf[2048] = {};
        recv(client, buf, sizeof(buf) - 1, 0);

        std::string req(buf);
        std::string numero = "0";
        size_t get = req.find("GET /");
        if (get != std::string::npos) {
            size_t start = get + 5;
            size_t end = req.find(" ", start);
            if (end == std::string::npos) end = req.find("\r", start);
            std::string path = req.substr(start, end - start);
            if (!path.empty() && path != "favicon.ico") numero = path;
        }

        std::string body = handleRequest(numero);
        std::string response =
            "HTTP/1.1 200 OK\r\n"
            "Content-Type: text/html; charset=utf-8\r\n"
            "Content-Length: " + std::to_string(body.size()) + "\r\n"
            "Connection: close\r\n\r\n" + body;

        send(client, response.c_str(), response.size(), 0);
        closesocket(client);
    }

    WSACleanup();
    return 0;
}