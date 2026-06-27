using Microsoft.AspNetCore.Mvc;
using Net10.Services;

namespace Net10.Controllers;

[ApiController]
[Route("clisoap2")]
public class Clisoap2Controller : ControllerBase
{
    private readonly SoapService _soapService;

    public Clisoap2Controller()
    {
        _soapService = new SoapService();
    }

    [HttpGet]
    public async Task<string> Convertir([FromQuery] long n = 2005)
    {
        string ingles = await _soapService.Convertir(n);

        return ConvertirAEspanol(n);
    }

    private string ConvertirAEspanol(long n)
    {
        string[] unidades = { "", "uno", "dos", "tres", "cuatro", "cinco", "seis", "siete", "ocho", "nueve" };
        string[] especiales = { "diez", "once", "doce", "trece", "catorce", "quince", "dieciséis", "diecisiete", "dieciocho", "diecinueve" };
        string[] decenas = { "", "", "veinte", "treinta", "cuarenta", "cincuenta", "sesenta", "setenta", "ochenta", "noventa" };

        if (n == 0) return "cero";
        if (n < 10) return unidades[n];
        if (n < 20) return especiales[n - 10];

        if (n < 100)
        {
            int d = (int)n / 10;
            int u = (int)n % 10;
            return decenas[d] + (u > 0 ? " y " + unidades[u] : "");
        }

        if (n < 1000)
        {
            int c = (int)n / 100;
            int r = (int)n % 100;
            return (c == 1 ? "cien" : unidades[c] + "cientos") +
                   (r > 0 ? " " + ConvertirAEspanol(r) : "");
        }

        if (n < 10000)
        {
            int m = (int)n / 1000;
            int r = (int)n % 1000;
            return (m == 1 ? "mil" : ConvertirAEspanol(m) + " mil") +
                   (r > 0 ? " " + ConvertirAEspanol(r) : "");
        }

        return n.ToString();
    }
}