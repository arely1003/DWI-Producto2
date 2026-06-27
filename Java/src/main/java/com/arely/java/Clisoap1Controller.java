package com.arely.java;

import com.arely.java.service.SoapService;

import org.springframework.beans.factory.annotation.Autowired;
import org.springframework.web.bind.annotation.*;

@RestController
public class Clisoap1Controller {

    @Autowired
    private SoapService soapService;

    @GetMapping("/clisoap1")
    public String convertir(
            @RequestParam(defaultValue = "2005") long n) {

        return soapService.convertir(n);

    }

}