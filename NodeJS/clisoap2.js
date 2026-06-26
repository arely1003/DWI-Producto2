const express = require("express");
const soap = require("soap");
const { translate } = require("@vitalets/google-translate-api");

const app = express();

const url =
  "https://www.dataaccess.com/webservicesserver/NumberConversion.wso?WSDL";

app.get("/clisoap2", (req, res) => {

    const numero = req.query.n || 2005;

    soap.createClient(url, function(err, client){

        if(err){
            return res.send(err);
        }

        client.NumberToWords({ubiNum: numero}, async function(err, result){

            if(err){
                return res.send(err);
            }

            try{

                const texto = result.NumberToWordsResult;

                const traduccion = await translate(texto,{
                    to:"es"
                });

                res.send(traduccion.text);

            }catch(error){

                res.send(error);

            }

        });

    });

});

app.listen(3001, ()=>{
    console.log("Servidor en http://localhost:3000/clisoap2?n=2005");
});