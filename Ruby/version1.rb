require 'sinatra'
require 'net/http'
require 'uri'

set :bind, '0.0.0.0'

get '/:numero' do
  numero = params[:numero].to_i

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

  begin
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
    resultado = response.body.match(/<m:NumberToWordsResult>(.*?)<\/m:NumberToWordsResult>/m)
    palabras = resultado ? resultado[1].strip : "Sin resultado"
  rescue => e
    palabras = "Error: #{e.message}"
  end

  content_type 'text/html; charset=utf-8'
  <<~HTML
    <html>
    <head><meta charset="utf-8"><title>Version 1 - SOAP Ruby</title></head>
    <body style="font-family:Arial; text-align:center; margin-top:80px;">
      <h1>Versión 1 — Consumo SOAP</h1>
      <h2>Número: #{numero}</h2>
      <h2>Resultado: <strong>#{palabras}</strong></h2>
    </body>
    </html>
  HTML
end