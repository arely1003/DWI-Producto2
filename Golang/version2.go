package main

import (
	"encoding/json"
	"fmt"
	"io"
	"net/http"
	"net/url"
	"regexp"
	"strings"
)

func soapRequest(numero string) string {
	body := `<?xml version="1.0" encoding="utf-8"?>
<soap:Envelope xmlns:soap="http://schemas.xmlsoap.org/soap/envelope/">
  <soap:Body>
    <NumberToWords xmlns="http://www.dataaccess.com/webservicesserver/">
      <ubiNum>` + numero + `</ubiNum>
    </NumberToWords>
  </soap:Body>
</soap:Envelope>`

	req, err := http.NewRequest("POST",
		"https://www.dataaccess.com/webservicesserver/NumberConversion.wso",
		strings.NewReader(body))
	if err != nil {
		return ""
	}
	req.Header.Set("Content-Type", "text/xml; charset=utf-8")
	req.Header.Set("SOAPAction", `""`)

	client := &http.Client{}
	resp, err := client.Do(req)
	if err != nil {
		return ""
	}
	defer resp.Body.Close()

	data, _ := io.ReadAll(resp.Body)
	re := regexp.MustCompile(`<m:NumberToWordsResult>(.*?)</m:NumberToWordsResult>`)
	match := re.FindSubmatch(data)
	if match != nil {
		return strings.TrimSpace(string(match[1]))
	}
	return ""
}

func traducir(texto string) string {
	apiURL := "https://api.mymemory.translated.net/get?q=" +
		url.QueryEscape(texto) + "&langpair=en|es"

	resp, err := http.Get(apiURL)
	if err != nil {
		return "Error al traducir"
	}
	defer resp.Body.Close()

	data, _ := io.ReadAll(resp.Body)
	var result map[string]interface{}
	if err := json.Unmarshal(data, &result); err != nil {
		return "Error al parsear"
	}

	if rd, ok := result["responseData"].(map[string]interface{}); ok {
		if t, ok := rd["translatedText"].(string); ok {
			return t
		}
	}
	return "Error al traducir"
}

func handler(w http.ResponseWriter, r *http.Request) {
	numero := strings.TrimPrefix(r.URL.Path, "/")
	if numero == "" || numero == "favicon.ico" {
		return
	}

	enIngles := soapRequest(numero)
	if enIngles == "" {
		enIngles = "Error SOAP"
	}
	enEspanol := traducir(enIngles)

	w.Header().Set("Content-Type", "text/html; charset=utf-8")
	fmt.Fprintf(w, `<html>
<head><meta charset="utf-8"><title>Version 2 Golang</title></head>
<body style="font-family:Arial;text-align:center;margin-top:80px;">
  <h1>Versión 2 — Traducción SOAP → Español</h1>
  <h2>Número: %s</h2>
  <p>En inglés: %s</p>
  <h2>En español: <strong>%s</strong></h2>
</body>
</html>`, numero, enIngles, enEspanol)
}

func main() {
	http.HandleFunc("/", handler)
	fmt.Println("Servidor Golang Version 2 en http://127.0.0.1:6002/{numero}")
	http.ListenAndServe(":6002", nil)
}