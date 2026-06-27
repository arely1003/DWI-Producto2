using Microsoft.AspNetCore.Mvc;
using Net10.Services;

namespace Net10.Controllers;

[ApiController]
[Route("clisoap1")]
public class Clisoap1Controller : ControllerBase
{
    private readonly SoapService _soapService;

    public Clisoap1Controller()
    {
        _soapService = new SoapService();
    }

    [HttpGet]
    public async Task<string> Convertir([FromQuery] long n)
    {
        Console.WriteLine("NUMERO RECIBIDO: " + n);
        return await _soapService.Convertir(n);
    }
}