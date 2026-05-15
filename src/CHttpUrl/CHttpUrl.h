#ifndef OOP_L6_URL_CHTTPURL_H
#define OOP_L6_URL_CHTTPURL_H

#include <string>

enum class Protocol {HTTP, HTTPS};

class CHttpUrl
{
public:
    explicit CHttpUrl(const std::string& url);

    CHttpUrl(
        const std::string& domain,
        const std::string& document,
        Protocol protocol = Protocol::HTTP
    );

    CHttpUrl(
        const std::string& domain,
        const std::string& document,
        Protocol protocol,
        unsigned short port
    );

    std::string GetURL() const;
    std::string GetDomain() const;
    std::string GetDocument() const;
    Protocol GetProtocol() const;
    unsigned short GetPort() const;

private:
    std::string ValidateFormatsAndGetDomain(const std::string& urlParam);
    void ValidateDomainParametr(const std::string& param);
    void ValidatePortParametr(const unsigned param);
    void ValidateDocumentParametr(const std::string& param);
    unsigned GetDefaultPort() const;
    void SetProtocol(const std::string& urlParam);
    void TransformToLowerCase(std::string& str);
    void ProcessHostAndPort(const std::string& hostAndPort);

    Protocol protocol = Protocol::HTTP;
    unsigned port = 1;
    std::string domain;
    std::string document;
};


#endif//OOP_L6_URL_CHTTPURL_H
