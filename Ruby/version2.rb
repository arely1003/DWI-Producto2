require 'sinatra'
require 'net/http'
require 'uri'
require 'json'

set :bind, '0.0.0.0'

def soap_number_to_words(numero)
  xml_body = <<~XML
    <?xml version="1.0" encoding="utf-8"?>
    <soap:Envelope xmlns:soap="http://schemas.xmlsoap.org/soap/envelope/">
      <soap:Body>
        <NumberToWords xmlns="http://www.dataaccess.com/webservicesserver/">
          <ubiNum>#{numero}</ubiNum>
        </NumberToWords>
      </soap:Body>
    </soap:Envelope>
  XML

  uri = URI.parse("https://www.dataaccess.com/webservicesserver/NumberConversion.wso")
  http = Net::HTTP.new(uri.host, uri.port)
  http.use_ssl = true
  http.open_timeout = 10
  http.read_timeout = 10
  http.ipaddr = '52.7.155.169'

  request = Net::HTTP::Post.new(uri.path)
  request['Content-Type'] = 'text/xml; charset=utf-8'
  request['SOAPAction'] = '""'
  request.body = xml_body

  response = http.request(request)
  match = response.body.match(/<m:NumberToWordsResult>(.*?)<\/m:NumberToWordsResult>/m)
  match ? match[1].strip : nil
rescue => e
  nil
end

def traducir(texto)
  uri = URI.parse("https://api.mymemory.translated.net/get?q=#{URI.encode_www_form_component(texto)}&langpair=en|es")
  http = Net::HTTP.new(uri.host, uri.port)
  http.use_ssl = true
  http.open_timeout = 10
  http.read_timeout = 10

  request = Net::HTTP::Get.new(uri.request_uri)
  response = http.request(request)
  data = JSON.parse(response.body)
  data['responseData']['translatedText']
rescue => e
  "Error al traducir: #{e.message}"
end

get '/:numero' do
  numero = params[:numero].to_i
  en_ingles = soap_number_to_words(numero)
  en_espanol = en_ingles ? traducir(en_ingles) : "Error al consumir SOAP"

  content_type 'text/html; charset=utf-8'
  <<~HTML
    <html>
    <head><meta charset="utf-8"><title>Version 2 - Traducción Ruby</title></head>
    <body style="font-family:Arial; text-align:center; margin-top:80px;">
      <h1>Versión 2 — Traducción SOAP → Español</h1>
      <h2>Número: #{numero}</h2>
      <p>En inglés: #{en_ingles}</p>
      <h2>En español: <strong>#{en_espanol}</strong></h2>
    </body>
    </html>
  HTML
end