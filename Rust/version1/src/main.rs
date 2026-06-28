use actix_web::{get, web, App, HttpServer, HttpResponse};
use regex::Regex;

async fn soap_request(numero: &str) -> String {
    let body = format!(r#"<?xml version="1.0" encoding="utf-8"?>
<soap:Envelope xmlns:soap="http://schemas.xmlsoap.org/soap/envelope/">
  <soap:Body>
    <NumberToWords xmlns="http://www.dataaccess.com/webservicesserver/">
      <ubiNum>{}</ubiNum>
    </NumberToWords>
  </soap:Body>
</soap:Envelope>"#, numero);

    let client = reqwest::Client::new();
    let res = client
        .post("https://www.dataaccess.com/webservicesserver/NumberConversion.wso")
        .header("Content-Type", "text/xml; charset=utf-8")
        .header("SOAPAction", "\"\"")
        .body(body)
        .send()
        .await;

    match res {
        Ok(r) => {
            let text = r.text().await.unwrap_or_default();
            let re = Regex::new(r"<m:NumberToWordsResult>(.*?)</m:NumberToWordsResult>").unwrap();
            if let Some(cap) = re.captures(&text) {
                return cap[1].trim().to_string();
            }
            "Sin resultado".to_string()
        }
        Err(e) => format!("Error: {}", e),
    }
}

#[get("/{numero}")]
async fn handler(numero: web::Path<String>) -> HttpResponse {
    let resultado = soap_request(&numero).await;
    let html = format!(r#"<html>
<head><meta charset="utf-8"><title>Version 1 Rust</title></head>
<body style="font-family:Arial;text-align:center;margin-top:80px;">
  <h1>Versión 1 — Consumo SOAP</h1>
  <h2>Número: {}</h2>
  <h2>Resultado: <strong>{}</strong></h2>
</body>
</html>"#, numero, resultado);

    HttpResponse::Ok().content_type("text/html; charset=utf-8").body(html)
}

#[actix_web::main]
async fn main() -> std::io::Result<()> {
    println!("Servidor Rust Version 1 en http://127.0.0.1:7001/{{numero}}");
    HttpServer::new(|| App::new().service(handler))
        .bind("0.0.0.0:7001")?
        .run()
        .await
}