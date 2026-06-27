package com.arely.java;

import com.arely.soap.NumberConversion;
import com.arely.soap.NumberConversionSoapType;
import org.springframework.web.bind.annotation.*;

import java.math.BigInteger;

@RestController
public class Clisoap1Controller {

    @GetMapping("/clisoap1")
    public String convertir(@RequestParam(defaultValue = "2005") long n) {

        NumberConversion servicio = new NumberConversion();

        NumberConversionSoapType soap = servicio.getNumberConversionSoap();

        return soap.numberToWords(BigInteger.valueOf(n));

    }

}