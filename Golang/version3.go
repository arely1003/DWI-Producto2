package main

import (
	"fmt"
	"net/http"
	"strconv"
	"strings"
)

var unidades = []string{"", "uno", "dos", "tres", "cuatro", "cinco",
	"seis", "siete", "ocho", "nueve", "diez", "once", "doce",
	"trece", "catorce", "quince", "dieciséis", "diecisiete",
	"dieciocho", "diecinueve"}

var decenas = []string{"", "", "veinte", "treinta", "cuarenta",
	"cincuenta", "sesenta", "setenta", "ochenta", "noventa"}

var centenas = []string{"", "ciento", "doscientos", "trescientos",
	"cuatrocientos", "quinientos", "seiscientos", "setecientos",
	"ochocientos", "novecientos"}

func numeroALetras(n int64) string {
	if n == 0 {
		return "cero"
	}
	if n < 0 {
		return "menos " + numeroALetras(-n)
	}

	var partes []string

	if n >= 1_000_000_000_000 {
		b := n / 1_000_000_000_000
		if b == 1 {
			partes = append(partes, "un billón")
		} else {
			partes = append(partes, numeroALetras(b)+" billones")
		}
		n %= 1_000_000_000_000
	}
	if n >= 1_000_000 {
		m := n / 1_000_000
		if m == 1 {
			partes = append(partes, "un millón")
		} else {
			partes = append(partes, numeroALetras(m)+" millones")
		}
		n %= 1_000_000
	}
	if n >= 1000 {
		mil := n / 1000
		if mil == 1 {
			partes = append(partes, "mil")
		} else {
			partes = append(partes, numeroALetras(mil)+" mil")
		}
		n %= 1000
	}
	if n >= 100 {
		if n == 100 {
			partes = append(partes, "cien")
		} else {
			c := n / 100
			r := n % 100
			if r == 0 {
				partes = append(partes, centenas[c])
			} else {
				partes = append(partes, centenas[c]+" "+numeroALetras(r))
			}
		}
		n = 0
	}
	if n > 0 {
		if n < 20 {
			partes = append(partes, unidades[n])
		} else if n%10 == 0 {
			partes = append(partes, decenas[n/10])
		} else {
			partes = append(partes, decenas[n/10]+" y "+unidades[n%10])
		}
	}

	return strings.Join(partes, " ")
}

func handler(w http.ResponseWriter, r *http.Request) {
	numeroStr := strings.TrimPrefix(r.URL.Path, "/")
	if numeroStr == "" || numeroStr == "favicon.ico" {
		return
	}

	n, err := strconv.ParseInt(numeroStr, 10, 64)
	if err != nil {
		n = 0
	}

	resultado := numeroALetras(n)
	if len(resultado) > 0 {
		resultado = strings.ToUpper(resultado[:1]) + resultado[1:]
	}

	w.Header().Set("Content-Type", "text/html; charset=utf-8")
	fmt.Fprintf(w, `<html>
<head><meta charset="utf-8"><title>Version 3 Golang</title></head>
<body style="font-family:Arial;text-align:center;margin-top:80px;">
  <h1>Versión 3 — Conversión Local en Español</h1>
  <h2>Número: %s</h2>
  <h2>En español: <strong>%s</strong></h2>
</body>
</html>`, numeroStr, resultado)
}

func main() {
	http.HandleFunc("/", handler)
	fmt.Println("Servidor Golang Version 3 en http://127.0.0.1:6003/{numero}")
	http.ListenAndServe(":6003", nil)
}