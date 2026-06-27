package com.arely.java.service;

import java.math.BigInteger;

import org.springframework.stereotype.Service;

import com.arely.soap.NumberConversion;
import com.arely.soap.NumberConversionSoapType;

@Service
public class SoapService {

    public String convertir(long numero) {

        NumberConversion servicio = new NumberConversion();

        NumberConversionSoapType soap =
                servicio.getNumberConversionSoap();

        return soap.numberToWords(BigInteger.valueOf(numero));

    }

}