package com.arely.java.service;

import org.springframework.stereotype.Service;
import org.springframework.web.client.RestTemplate;
import org.springframework.http.*;

import java.util.HashMap;
import java.util.Map;

@Service
public class TranslateService {

    private final RestTemplate restTemplate = new RestTemplate();

    public String translateToSpanish(String text) {

        try {
            String url = "https://libretranslate.com/translate";

            HttpHeaders headers = new HttpHeaders();
            headers.setContentType(MediaType.APPLICATION_JSON);

            Map<String, String> body = new HashMap<>();
            body.put("q", text);
            body.put("source", "en");
            body.put("target", "es");
            body.put("format", "text");

            HttpEntity<Map<String, String>> request =
                    new HttpEntity<>(body, headers);

            ResponseEntity<Map> response =
                    restTemplate.postForEntity(url, request, Map.class);

            if (response.getBody() != null &&
                response.getBody().get("translatedText") != null) {

                return response.getBody().get("translatedText").toString();
            }

            return text;

        } catch (Exception e) {
            // 🔥 importante para evitar 500
            System.out.println("ERROR TRADUCCION: " + e.getMessage());
            return text;
        }
    }
}