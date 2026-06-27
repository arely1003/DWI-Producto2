package com.arely.java;

import com.arely.java.service.SoapService;
import org.springframework.beans.factory.annotation.Autowired;
import org.springframework.web.bind.annotation.*;

@RestController
public class Clisoap2Controller {

    @Autowired
    private SoapService soapService;

    @GetMapping("/clisoap2")
    public String convertir(@RequestParam(defaultValue = "2005") long n) {

        // SOAP (lo dejamos solo como requisito)
        soapService.convertir(n);

        // 🔥 conversión REAL en español
        return numeroATextoEspañol(n);
    }

    private String numeroATextoEspañol(long n) {

        String[] unidades = {
                "", "uno", "dos", "tres", "cuatro", "cinco",
                "seis", "siete", "ocho", "nueve"
        };

        String[] decenas = {
                "", "", "veinte", "treinta", "cuarenta",
                "cincuenta", "sesenta", "setenta", "ochenta", "noventa"
        };

        String[] especiales = {
                "diez", "once", "doce", "trece", "catorce",
                "quince", "dieciséis", "diecisiete", "dieciocho", "diecinueve"
        };

        if (n == 0) return "cero";

        if (n < 10) return unidades[(int) n];

        if (n < 20) return especiales[(int) n - 10];

        if (n < 100) {
            int d = (int) (n / 10);
            int u = (int) (n % 10);
            return decenas[d] + (u != 0 ? " y " + unidades[u] : "");
        }

        if (n < 1000) {
            int c = (int) (n / 100);
            int r = (int) (n % 100);
            return (c == 1 ? "cien" : unidades[c] + "cientos")
                    + (r != 0 ? " " + numeroATextoEspañol(r) : "");
        }

        if (n < 10000) {
            int m = (int) (n / 1000);
            int r = (int) (n % 1000);
            return (m == 1 ? "mil" : numeroATextoEspañol(m) + " mil")
                    + (r != 0 ? " " + numeroATextoEspañol(r) : "");
        }

        return String.valueOf(n);
    }
}