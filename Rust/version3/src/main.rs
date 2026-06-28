use actix_web::{get, web, App, HttpServer, HttpResponse};

fn numero_a_letras(n: i64) -> String {
    let unidades = ["", "uno", "dos", "tres", "cuatro", "cinco",
        "seis", "siete", "ocho", "nueve", "diez", "once", "doce",
        "trece", "catorce", "quince", "dieciséis", "diecisiete",
        "dieciocho", "diecinueve"];
    let decenas = ["", "", "veinte", "treinta", "cuarenta",
        "cincuenta", "sesenta", "setenta", "ochenta", "noventa"];
    let centenas = ["", "ciento", "doscientos", "trescientos",
        "cuatrocientos", "quinientos", "seiscientos", "setecientos",
        "ochocientos", "novecientos"];

    if n == 0 { return "cero".to_string(); }
    if n < 0 { return format!("menos {}", numero_a_letras(-n)); }

    let mut resultado = Vec::new();
    let mut n = n;

    if n >= 1_000_000_000_000 {
        let b = n / 1_000_000_000_000;
        resultado.push(if b == 1 { "un billón".to_string() } else { format!("{} billones", numero_a_letras(b)) });
        n %= 1_000_000_000_000;
    }
    if n >= 1_000_000 {
        let m = n / 1_000_000;
        resultado.push(if m == 1 { "un millón".to_string() } else { format!("{} millones", numero_a_letras(m)) });
        n %= 1_000_000;
    }
    if n >= 1000 {
        let mil = n / 1000;
        resultado.push(if mil == 1 { "mil".to_string() } else { format!("{} mil", numero_a_letras(mil)) });
        n %= 1000;
    }
    if n >= 100 {
        if n == 100 {
            resultado.push("cien".to_string());
        } else {
            let c = (n / 100) as usize;
            let r = n % 100;
            if r == 0 {
                resultado.push(centenas[c].to_string());
            } else {
                resultado.push(format!("{} {}", centenas[c], numero_a_letras(r)));
            }
        }
        n = 0;
    }
    if n > 0 {
        let n = n as usize;
        if n < 20 {
            resultado.push(unidades[n].to_string());
        } else if n % 10 == 0 {
            resultado.push(decenas[n / 10].to_string());
        } else {
            resultado.push(format!("{} y {}", decenas[n / 10], unidades[n % 10]));
        }
    }

    resultado.join(" ")
}

#[get("/{numero}")]
async fn handler(numero: web::Path<String>) -> HttpResponse {
    let n: i64 = numero.parse().unwrap_or(0);
    let resultado = numero_a_letras(n);
    let resultado = {
        let mut c = resultado.chars();
        match c.next() {
            None => String::new(),
            Some(f) => f.to_uppercase().to_string() + c.as_str(),
        }
    };

    let html = format!(r#"<html>
<head><meta charset="utf-8"><title>Version 3 Rust</title></head>
<body style="font-family:Arial;text-align:center;margin-top:80px;">
  <h1>Versión 3 — Conversión Local en Español</h1>
  <h2>Número: {}</h2>
  <h2>En español: <strong>{}</strong></h2>
</body>
</html>"#, numero, resultado);

    HttpResponse::Ok().content_type("text/html; charset=utf-8").body(html)
}

#[actix_web::main]
async fn main() -> std::io::Result<()> {
    println!("Servidor Rust Version 3 en http://127.0.0.1:7003/{{numero}}");
    HttpServer::new(|| App::new().service(handler))
        .bind("0.0.0.0:7003")?
        .run()
        .await
}