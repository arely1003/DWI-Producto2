const express = require("express");
const writtenNumber = require("written-number");

const app = express();

writtenNumber.defaults.lang = "es";

app.get("/conintl", (req, res) => {

    const numero = parseInt(req.query.n || 2005);

    const letras = writtenNumber(numero);

    res.send(letras);

});

app.listen(3002, ()=>{

    console.log("Servidor en http://localhost:3002/conintl?n=2005");
});