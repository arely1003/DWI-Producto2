using System.Net.Http;
using System.Text;
using System.Xml;

namespace Net10.Services;

public class SoapService
{
    private readonly HttpClient _httpClient = new HttpClient();

    public async Task<string> Convertir(long numero)
    {
        string soapEnvelope = $@"
        <soap:Envelope xmlns:soap='http://schemas.xmlsoap.org/soap/envelope/'>
            <soap:Body>
                <NumberToWords xmlns='http://www.dataaccess.com/webservicesserver/'>
                    <ubiNum>{numero}</ubiNum>
                </NumberToWords>
            </soap:Body>
        </soap:Envelope>";

        var content = new StringContent(soapEnvelope, Encoding.UTF8, "text/xml");

        var response = await _httpClient.PostAsync(
            "https://www.dataaccess.com/webservicesserver/NumberConversion.wso",
            content
        );

        var responseString = await response.Content.ReadAsStringAsync();

        var doc = new XmlDocument();
        doc.LoadXml(responseString);

        var nsmgr = new XmlNamespaceManager(doc.NameTable);
        nsmgr.AddNamespace("soap", "http://schemas.xmlsoap.org/soap/envelope/");
        nsmgr.AddNamespace("m", "http://www.dataaccess.com/webservicesserver/");

        var node = doc.SelectSingleNode("//m:NumberToWordsResult", nsmgr);

        if (node == null)
        {
            Console.WriteLine("RESPUESTA SOAP COMPLETA:");
            Console.WriteLine(responseString);

            return "Error en respuesta SOAP";
        }

        return node.InnerText;
    }
}