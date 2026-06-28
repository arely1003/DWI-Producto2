require 'sinatra'

UNIDADES = %w[cero uno dos tres cuatro cinco seis siete ocho nueve
              diez once doce trece catorce quince dieciséis diecisiete
              dieciocho diecinueve].freeze

DECENAS = %w[_ _ veinte treinta cuarenta cincuenta sesenta setenta ochenta noventa].freeze

CENTENAS = %w[_ ciento doscientos trescientos cuatrocientos quinientos
              seiscientos setecientos ochocientos novecientos].freeze

def numero_a_letras(n)
  return 'cero' if n == 0
  return 'menos ' + numero_a_letras(-n) if n < 0
  return 'un billón' if n == 1_000_000_000_000

  partes = []

  if n >= 1_000_000_000_000
    b = n / 1_000_000_000_000
    partes << (b == 1 ? 'un billón' : "#{numero_a_letras(b)} billones")
    n %= 1_000_000_000_000
  end

  if n >= 1_000_000
    m = n / 1_000_000
    partes << (m == 1 ? 'un millón' : "#{numero_a_letras(m)} millones")
    n %= 1_000_000
  end

  if n >= 1000
    mil = n / 1000
    partes << (mil == 1 ? 'mil' : "#{numero_a_letras(mil)} mil")
    n %= 1000
  end

  if n >= 100
    if n == 100
      partes << 'cien'
    else
      c = n / 100
      resto = n % 100
      partes << (resto == 0 ? CENTENAS[c] : "#{CENTENAS[c]} #{numero_a_letras(resto)}")
    end
    n = 0
  end

  if n > 0
    if n < 20
      partes << UNIDADES[n]
    elsif n % 10 == 0
      partes << DECENAS[n / 10]
    else
      partes << "#{DECENAS[n / 10]} y #{UNIDADES[n % 10]}"
    end
  end

  partes.join(' ')
end

get '/:numero' do
  numero = params[:numero].to_i
  resultado = numero_a_letras(numero).capitalize

  content_type 'text/html; charset=utf-8'
  <<~HTML
    <html>
    <head><meta charset="utf-8"><title>Version 3 - Local Ruby</title></head>
    <body style="font-family:Arial; text-align:center; margin-top:80px;">
      <h1>Versión 3 — Conversión Local en Español</h1>
      <h2>Número: #{numero}</h2>
      <h2>En español: <strong>#{resultado}</strong></h2>
    </body>
    </html>
  HTML
end