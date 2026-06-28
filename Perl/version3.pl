use strict;
use warnings;
use Mojolicious::Lite;
use utf8;
use open ':std', ':encoding(UTF-8)';

my @unidades = ('', 'uno', 'dos', 'tres', 'cuatro', 'cinco',
    'seis', 'siete', 'ocho', 'nueve', 'diez', 'once', 'doce',
    'trece', 'catorce', 'quince', 'dieciséis', 'diecisiete',
    'dieciocho', 'diecinueve');

my @decenas = ('', '', 'veinte', 'treinta', 'cuarenta',
    'cincuenta', 'sesenta', 'setenta', 'ochenta', 'noventa');

my @centenas = ('', 'ciento', 'doscientos', 'trescientos',
    'cuatrocientos', 'quinientos', 'seiscientos', 'setecientos',
    'ochocientos', 'novecientos');

sub numero_a_letras {
    my ($n) = @_;
    return 'cero' if $n == 0;
    return 'menos ' . numero_a_letras(-$n) if $n < 0;

    my $resultado = '';

    if ($n >= 1_000_000_000_000) {
        my $b = int($n / 1_000_000_000_000);
        $resultado .= ($b == 1 ? 'un billón' : numero_a_letras($b) . ' billones');
        $n %= 1_000_000_000_000;
        $resultado .= ' ' if $n > 0;
    }
    if ($n >= 1_000_000) {
        my $m = int($n / 1_000_000);
        $resultado .= ($m == 1 ? 'un millón' : numero_a_letras($m) . ' millones');
        $n %= 1_000_000;
        $resultado .= ' ' if $n > 0;
    }
    if ($n >= 1000) {
        my $mil = int($n / 1000);
        $resultado .= ($mil == 1 ? 'mil' : numero_a_letras($mil) . ' mil');
        $n %= 1000;
        $resultado .= ' ' if $n > 0;
    }
    if ($n >= 100) {
        if ($n == 100) { $resultado .= 'cien'; }
        else {
            my $c = int($n / 100);
            my $r = $n % 100;
            $resultado .= $centenas[$c];
            $resultado .= ' ' . numero_a_letras($r) if $r > 0;
        }
        $n = 0;
    }
    if ($n > 0) {
        if ($n < 20) { $resultado .= $unidades[$n]; }
        elsif ($n % 10 == 0) { $resultado .= $decenas[int($n/10)]; }
        else { $resultado .= $decenas[int($n/10)] . ' y ' . $unidades[$n % 10]; }
    }

    return $resultado;
}

get '/:numero' => sub {
    my $c = shift;
    my $numero = $c->param('numero');
    my $resultado = numero_a_letras(int($numero));
    $resultado = ucfirst($resultado);

    $c->render(inline => <<HTML);
<html>
<head><meta charset="utf-8"><title>Version 3 Perl</title></head>
<body style="font-family:Arial;text-align:center;margin-top:80px;">
  <h1>Versión 3 — Conversión Local en Español</h1>
  <h2>Número: $numero</h2>
  <h2>En español: <strong>$resultado</strong></h2>
</body>
</html>
HTML
};

app->start;
