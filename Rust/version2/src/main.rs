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
            String::new()
        }
        Err(_) => String::new(),
    }
}

async fn traducir(texto: &str) -> String {
    let url = format!(
        "https://api.mymemory.translated.net/get?q={}&langpair=en|es",
        urlencoding::encode(texto)
    );
    let client = reqwest::Client::new();
    let res = client.get(&url).send().await;
    match res {
        Ok(r) => {
            let json: serde_json::Value = r.json().await.unwrap_or_default();
            json["responseData"]["translatedText"]
                .as_str()
                .unwrap_or("Error al traducir")
                .to_string()
        }
        Err(_) => "Error al traducir".to_string(),
    }
}

#[get("/{numero}")]
async fn handler(numero: web::Path<String>) -> HttpResponse {
    let en_ingles = soap_request(&numero).await;
    let en_ingles_display = if en_ingles.is_empty() { "Error SOAP".to_string() } else { en_ingles.clone() };
    let en_espanol = if en_ingles.is_empty() { "Error SOAP".to_string() } else { traducir(&en_ingles).await };

    let html = format!(r#"<html>
<head><meta charset="utf-8"><title>Version 2 Rust</title></head>
<body style="font-family:Arial;text-align:center;margin-top:80px;">
  <h1>Versión 2 — Traducción SOAP → Español</h1>
  <h2>Número: {}</h2>
  <p>En inglés: {}</p>
  <h2>En español: <strong>{}</strong></h2>
</body>
</html>"#, numero, en_ingles_display, en_espanol);

    HttpResponse::Ok().content_type("text/html; charset=utf-8").body(html)
}

#[actix_web::main]
async fn main() -> std::io::Result<()> {
    println!("Servidor Rust Version 2 en http://127.0.0.1:7002/{{numero}}");
    HttpServer::new(|| App::new().service(handler))
        .bind("0.0.0.0:7002")?
        .run()
        .await
}