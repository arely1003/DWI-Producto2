use strict;
use warnings;
use Mojolicious::Lite;
use LWP::UserAgent;
use HTTP::Request;
use JSON;

sub soap_request {
    my ($numero) = @_;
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
    return undef unless $res->is_success;
    my $body = $res->decoded_content;
    if ($body =~ /<m:NumberToWordsResult>(.*?)<\/m:NumberToWordsResult>/s) {
        my $r = $1;
        $r =~ s/^\s+|\s+$//g;
        return $r;
    }
    return undef;
}

sub traducir {
    my ($texto) = @_;
    my $encoded = $texto;
    $encoded =~ s/([^A-Za-z0-9\-_.~])/sprintf("%%%02X", ord($1))/ge;

    my $ua = LWP::UserAgent->new(timeout => 15);
    my $url = "https://api.mymemory.translated.net/get?q=$encoded&langpair=en|es";
    my $res = $ua->get($url);
    return 'Error al traducir' unless $res->is_success;

    my $data = decode_json($res->decoded_content);
    return $data->{responseData}{translatedText} // 'Error al traducir';
}

get '/:numero' => sub {
    my $c = shift;
    my $numero = $c->param('numero');

    my $en_ingles = soap_request($numero) // 'Error SOAP';
    my $en_espanol = traducir($en_ingles);

    $c->render(inline => <<HTML);
<html>
<head><meta charset="utf-8"><title>Version 2 Perl</title></head>
<body style="font-family:Arial;text-align:center;margin-top:80px;">
  <h1>Versión 2 — Traducción SOAP → Español</h1>
  <h2>Número: $numero</h2>
  <p>En inglés: $en_ingles</p>
  <h2>En español: <strong>$en_espanol</strong></h2>
</body>
</html>
HTML
};

app->start;