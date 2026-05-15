#include "CHttpUrl.h"
#include "../CUrlParsingError/CUrlParsingError.h"
#include <regex>

CHttpUrl::CHttpUrl(const std::string& url)
{
    auto domainPart = ValidateFormatsAndGetDomain(url);
    SetProtocol(url);

    ProcessHostAndPort(domainPart);
}

void CHttpUrl::ProcessHostAndPort(const std::string &hostAndPort)
{
    size_t colonInd = hostAndPort.find(":");
    if (colonInd == std::string::npos)
    {
        domain = hostAndPort;
        port = GetDefaultPort();
        return;
    }
    domain = hostAndPort.substr(0, colonInd);

    auto portCandidate = std::stoi(hostAndPort.substr(colonInd + 1));

    ValidatePortParametr(portCandidate);
    port = portCandidate;
}

void CHttpUrl::SetProtocol(const std::string& urlParam)
{
    const uint maxProtocolLength = 6;
    std::string protocolPart = urlParam.substr(0, maxProtocolLength);
    TransformToLowerCase(protocolPart);

    std::vector<std::pair<std::string, Protocol>> pairs {
            std::make_pair("https", Protocol::HTTPS),
            std::make_pair("http", Protocol::HTTP),
    };

    for (const auto& p : pairs)
    {
        if (protocolPart.find(p.first) != std::string::npos)
        {
            protocol = p.second;
            return;
        }
    }

    throw CUrlParsingError("can not get protocol");
}

void CHttpUrl::TransformToLowerCase(std::string &str)
{
    std::ranges::transform(
            str.begin(),
            str.end(),
            str.begin(),
            [](unsigned char c){ return std::tolower(c); }
    );
}

std::string CHttpUrl::ValidateFormatsAndGetDomain(const std::string &urlParam)
{
    std::string separator = "://";
    size_t sepInd = urlParam.find(separator);
    if (sepInd == std::string::npos)
    {
        throw CUrlParsingError("invalid url format");
    }

    size_t sepSize = 3;
    std::string urlDomain = urlParam.substr(sepInd + sepSize);
    if (urlDomain.empty())
    {
        throw CUrlParsingError("invalid url format");
    }

    return urlDomain;
}

CHttpUrl::CHttpUrl(
        const std::string &domain,
        const std::string &document,
        Protocol protocol,
        unsigned short port
) : CHttpUrl(domain, document, protocol) {
    ValidatePortParametr(port);
    this->port = port;
}

CHttpUrl::CHttpUrl(
        const std::string &domain,
        const std::string &document,
        Protocol protocol
) {
    ValidateDomainParametr(domain);
    ValidateDocumentParametr(document);

    this->domain = domain;
    this->protocol = protocol;
    this->port = GetDefaultPort();

    if (document[0] != '/')
    {
        this->document = "/" + document;
    }
    else
    {
        this->document = document;
    }
}

std::string CHttpUrl::GetURL() const
{
    std::string url;

    if (protocol == Protocol::HTTP)
    {
        url += "http";
    }
    else if (protocol == Protocol::HTTPS)
    {
        url += "https";
    }
    url += "://";

    url += domain;

    if (port != GetDefaultPort())
    {
        url += ":";
        url += std::to_string(port);
    }

    url += document;

    return url;
}

std::string CHttpUrl::GetDomain() const
{
    return domain;
}

std::string CHttpUrl::GetDocument() const
{
    return document;
}

Protocol CHttpUrl::GetProtocol() const
{
    return protocol;
}

unsigned short CHttpUrl::GetPort() const
{
    return port;
}

void CHttpUrl::ValidateDomainParametr(const std::string &param)
{
    static const std::regex pattern(
            "(^(?:[a-zA-Z0-9](?:[a-zA-Z0-9-]{0,61}[a-zA-Z0-9])?\\.)+[a-zA-Z][a-zA-Z0-9-]{0,61}[a-zA-Z0-9]$)"
    );
    if (!std::regex_match(param, pattern)) {
        throw CUrlParsingError("invalid domain");
    }
}

void CHttpUrl::ValidatePortParametr(const unsigned int param)
{
    const unsigned minPort = 1;
    const unsigned maxPort = 65535;

    if (param < minPort)
    {
        throw CUrlParsingError("port must be >= 1");
    }

    if (param > maxPort)
    {
        throw CUrlParsingError("port must be <= 65535");
    }
}

void CHttpUrl::ValidateDocumentParametr(const std::string &param)
{
    static const std::regex pattern(
            "^[^<>\"\\\\|*\\s]+$"
    );
    if (!std::regex_match(param, pattern)) {
        throw CUrlParsingError("invalid document");
    }
}

unsigned int CHttpUrl::GetDefaultPort() const
{
    switch (protocol) {
        case Protocol::HTTP:
            return 80;
        case Protocol::HTTPS:
            return 443;
    }
}
