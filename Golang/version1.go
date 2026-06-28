package main

import (
	"fmt"
	"io"
	"net/http"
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
		return "Error creando request"
	}
	req.Header.Set("Content-Type", "text/xml; charset=utf-8")
	req.Header.Set("SOAPAction", `""`)

	client := &http.Client{}
	resp, err := client.Do(req)
	if err != nil {
		return "Error: " + err.Error()
	}
	defer resp.Body.Close()

	data, _ := io.ReadAll(resp.Body)
	re := regexp.MustCompile(`<m:NumberToWordsResult>(.*?)</m:NumberToWordsResult>`)
	match := re.FindSubmatch(data)
	if match != nil {
		return strings.TrimSpace(string(match[1]))
	}
	return "Sin resultado"
}

func handler(w http.ResponseWriter, r *http.Request) {
	numero := strings.TrimPrefix(r.URL.Path, "/")
	if numero == "" || numero == "favicon.ico" {
		return
	}

	resultado := soapRequest(numero)

	w.Header().Set("Content-Type", "text/html; charset=utf-8")
	fmt.Fprintf(w, `<html>
<head><meta charset="utf-8"><title>Version 1 Golang</title></head>
<body style="font-family:Arial;text-align:center;margin-top:80px;">
  <h1>Versión 1 — Consumo SOAP</h1>
  <h2>Número: %s</h2>
  <h2>Resultado: <strong>%s</strong></h2>
</body>
</html>`, numero, resultado)
}

func main() {
	http.HandleFunc("/", handler)
	fmt.Println("Servidor Golang Version 1 en http://127.0.0.1:6001/{numero}")
	http.ListenAndServe(":6001", nil)
}