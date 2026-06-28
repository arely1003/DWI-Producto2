#define WIN32_LEAN_AND_MEAN
#include <winsock2.h>
#include <ws2tcpip.h>
#include <windows.h>
#include <iostream>
#include <string>
#include <vector>

std::string unidades[] = {"", "uno", "dos", "tres", "cuatro", "cinco",
    "seis", "siete", "ocho", "nueve", "diez", "once", "doce", "trece",
    "catorce", "quince", "diecis\xc3\xa9is", "diecisiete", "dieciocho", "diecinueve"};
std::string decenas[] = {"", "", "veinte", "treinta", "cuarenta",
    "cincuenta", "sesenta", "setenta", "ochenta", "noventa"};
std::string centenas[] = {"", "ciento", "doscientos", "trescientos",
    "cuatrocientos", "quinientos", "seiscientos", "setecientos",
    "ochocientos", "novecientos"};

std::string numeroALetras(long long n) {
    if (n == 0) return "cero";
    if (n < 0) return "menos " + numeroALetras(-n);

    std::string resultado = "";

    if (n >= 1000000000000LL) {
        long long b = n / 1000000000000LL;
        resultado += (b == 1 ? "un bill\xc3\xb3n" : numeroALetras(b) + " billones");
        n %= 1000000000000LL;
        if (n > 0) resultado += " ";
    }
    if (n >= 1000000) {
        long long m = n / 1000000;
        resultado += (m == 1 ? "un mill\xc3\xb3n" : numeroALetras(m) + " millones");
        n %= 1000000;
        if (n > 0) resultado += " ";
    }
    if (n >= 1000) {
        long long mil = n / 1000;
        resultado += (mil == 1 ? "mil" : numeroALetras(mil) + " mil");
        n %= 1000;
        if (n > 0) resultado += " ";
    }
    if (n >= 100) {
        if (n == 100) resultado += "cien";
        else {
            int c = n / 100;
            int r = n % 100;
            resultado += centenas[c];
            if (r > 0) resultado += " " + numeroALetras(r);
        }
        n = 0;
    }
    if (n > 0) {
        if (n < 20) resultado += unidades[n];
        else if (n % 10 == 0) resultado += decenas[n / 10];
        else resultado += decenas[n / 10] + " y " + unidades[n % 10];
    }

    return resultado;
}

std::string handleRequest(const std::string& numeroStr) {
    long long numero = 0;
    try { numero = std::stoll(numeroStr); } catch (...) { numero = 0; }

    std::string resultado = numeroALetras(numero);
    if (!resultado.empty()) resultado[0] = toupper(resultado[0]);

    std::string html =
        "<html><head><meta charset=\"utf-8\"><title>Version 3 C++</title></head>"
        "<body style=\"font-family:Arial;text-align:center;margin-top:80px;\">"
        "<h1>Version 3 - Conversion Local en Espanol</h1>"
        "<h2>Numero: " + numeroStr + "</h2>"
        "<h2>En espanol: <strong>" + resultado + "</strong></h2>"
        "</body></html>";
    return html;
}

int main() {
    WSADATA wsaData;
    WSAStartup(MAKEWORD(2, 2), &wsaData);

    SOCKET serverSock = socket(AF_INET, SOCK_STREAM, 0);
    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(8083);
    addr.sin_addr.s_addr = INADDR_ANY;

    bind(serverSock, (sockaddr*)&addr, sizeof(addr));
    listen(serverSock, 10);
    std::cout << "Servidor C++ Version 3 en http://127.0.0.1:8083/{numero}" << std::endl;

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