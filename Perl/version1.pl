use strict;
use warnings;
use Mojolicious::Lite;
use LWP::UserAgent;
use HTTP::Request;

get '/:numero' => sub {
    my $c = shift;
    my $numero = $c->param('numero');

    my $soap_body = <<XML;
<?xml version="1.0" encoding="utf-8"?>
<soap:Envelope xmlns:soap="http://schemas.xmlsoap.org/soap/envelope/">
  <soap:Body>
    <NumberToWords xmlns="http://www.dataaccess.com/webservicesserver/">
      <ubiNum>$numero</ubiNum>
    </NumberToWords>
  </soap:Body>
</soap:Envelope>
XML

    my $ua = LWP::UserAgent->new(timeout => 15);
    my $req = HTTP::Request->new(POST => 'https://www.dataaccess.com/webservicesserver/NumberConversion.wso');
    $req->header('Content-Type' => 'text/xml; charset=utf-8');
    $req->header('SOAPAction' => '""');
    $req->content($soap_body);

    my $res = $ua->request($req);
    my $resultado = 'Error al obtener resultado';
    if ($res->is_success) {
        my $body = $res->decoded_content;
        if ($body =~ /<m:NumberToWordsResult>(.*?)<\/m:NumberToWordsResult>/s) {
            $resultado = $1;
            $resultado =~ s/^\s+|\s+$//g;
        }
    }

    $c->render(inline => <<HTML);
<html>
<head><meta charset="utf-8"><title>Version 1 Perl</title></head>
<body style="font-family:Arial;text-align:center;margin-top:80px;">
  <h1>Versión 1 — Consumo SOAP</h1>
  <h2>Número: $numero</h2>
  <h2>Resultado: <strong>$resultado</strong></h2>
</body>
</html>
HTML
};

app->start;
