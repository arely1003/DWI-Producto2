#include "crow.h"
#include "SoapClient.h"

int main()
{
    crow::SimpleApp app;

    CROW_ROUTE(app, "/clisoap1")
    ([](const crow::request& req){

        auto n = req.url_params.get("n");
        std::string numero = (n ? n : "2005");

        SoapClient client;
        std::string xml = client.getNumberInWords(numero);

        return xml;
    });

    app.port(18080).multithreaded().run();
}