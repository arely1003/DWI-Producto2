const express = require("express");
const soap = require("soap");

const app = express();

const url =
  "https://www.dataaccess.com/webservicesserver/NumberConversion.wso?WSDL";

app.get("/clisoap1", (req, res) => {

    const numero = req.query.n || 2005;

    soap.createClient(url, function(err, client){

        if(err){
            return res.send(err);
        }

        client.NumberToWords({ubiNum: numero}, function(err, result){

            if(err){
                return res.send(err);
            }

            res.send(result.NumberToWordsResult);

        });

    });

});

app.listen(3000, ()=>{
    console.log("Servidor en http://localhost:3000/clisoap1?n=2005");
});