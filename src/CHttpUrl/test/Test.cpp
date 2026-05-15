#include <catch2/catch_test_macros.hpp>
#include <string>
#include "../CHttpUrl.h"
#include "../../CUrlParsingError/CUrlParsingError.h"

TEST_CASE("hello")
{
    std::string url = "hello world";
    REQUIRE_THROWS_AS(std::make_unique<CHttpUrl>(url), CUrlParsingError);
}

TEST_CASE("simple restore")
{
    CHttpUrl url("http://example.com/index.html");
    REQUIRE(url.GetURL() == "http://example.com/index.html");
}

TEST_CASE("capital protocol http")
{
    CHttpUrl url("HTTP://example.com/index.html");
    REQUIRE(url.GetURL() == "http://example.com/index.html");
}

TEST_CASE("capital protocol https")
{
    CHttpUrl url("HTTPS://example.com/index.html");
    REQUIRE(url.GetURL() == "https://example.com/index.html");
}

TEST_CASE("short incorrect protocol")
{
    REQUIRE_THROWS_AS(
            CHttpUrl("grpc://example.com/index.html"),
            CUrlParsingError
    );
}

TEST_CASE("long incorrect protocol")
{
    REQUIRE_THROWS_AS(
            CHttpUrl("hello_world!://example.com/index.html"),
            CUrlParsingError
    );
}

TEST_CASE("protocol incorrect splitter")
{
    REQUIRE_THROWS_AS(
            CHttpUrl("http:/example.com/index.html"),
            CUrlParsingError
    );
}

TEST_CASE("url constructor 3rd lvl domain")
{
    CHttpUrl url("test.example.com", "/index.html");
    REQUIRE(url.GetURL() == "http://test.example.com/index.html");
}

TEST_CASE("construct from domain and document")
{
    CHttpUrl url("example.com", "/index.html");
    REQUIRE(url.GetURL() == "http://example.com/index.html");
}

TEST_CASE("construct from domain and document with query")
{
    CHttpUrl url("example.com", "/index.html?hello=hello&world=world");
    REQUIRE(url.GetURL() == "http://example.com/index.html?hello=hello&world=world");
}

TEST_CASE("construct https from domain, document, protocol, port")
{
    CHttpUrl url("example.com", "/index.html", Protocol::HTTPS, 40);
    REQUIRE(url.GetURL() == "https://example.com:40/index.html");
}

TEST_CASE("construct http from domain, document, protocol, port")
{
    CHttpUrl url("example.com", "/index.html", Protocol::HTTP, 40);
    REQUIRE(url.GetURL() == "http://example.com:40/index.html");
}

TEST_CASE("construct https from domain, document, protocol, port with query")
{
    CHttpUrl url("example.com", "/index.html?hello=hello&world=world", Protocol::HTTPS, 40);
    REQUIRE(url.GetURL() == "https://example.com:40/index.html?hello=hello&world=world");
}

TEST_CASE("construct http from domain, document, protocol, port with query")
{
    CHttpUrl url("example.com", "/index.html?hello=hello&world=world", Protocol::HTTP, 10);
    REQUIRE(url.GetURL() == "http://example.com:10/index.html?hello=hello&world=world");
}

TEST_CASE("domain document constructor 3rd lvl domain")
{
    CHttpUrl url("test.example.com", "/index.html");
    REQUIRE(url.GetURL() == "http://test.example.com/index.html");
}

TEST_CASE("construct http from domain, document, protocol, port 3rd lvl domain")
{
    CHttpUrl url("test.example.com", "/index.html?hello=hello&world=world", Protocol::HTTP, 10);
    REQUIRE(url.GetURL() == "http://test.example.com:10/index.html?hello=hello&world=world");
}

TEST_CASE("capital domain")
{
    CHttpUrl url("EXAMPLE.com", "/index.html");
    REQUIRE(url.GetURL() == "http://EXAMPLE.com/index.html");
}

TEST_CASE("no comma domain")
{
    REQUIRE_THROWS_AS(
            CHttpUrl("EXAMPLE", "/index.html"),
            CUrlParsingError
    );
}

TEST_CASE("comma ends domain")
{
    REQUIRE_THROWS_AS(
            CHttpUrl("EXAMPLE.", "/index.html"),
            CUrlParsingError
    );
}

TEST_CASE("comma starts domain")
{
    REQUIRE_THROWS_AS(
            CHttpUrl(".EXAMPLE", "/index.html"),
            CUrlParsingError
    );
}

TEST_CASE("short dash start domain")
{
    REQUIRE_THROWS_AS(
            CHttpUrl("-example.com", "/index.html"),
            CUrlParsingError
    );
}

TEST_CASE("short dash end domain")
{
    REQUIRE_THROWS_AS(
            CHttpUrl("example.com-", "/index.html"),
            CUrlParsingError
    );
}

TEST_CASE("middle dash start domain")
{
    REQUIRE_THROWS_AS(
            CHttpUrl("–example.com", "/index.html"),
            CUrlParsingError
    );
}

TEST_CASE("middle dash end domain")
{
    REQUIRE_THROWS_AS(
            CHttpUrl("example.com–", "/index.html"),
            CUrlParsingError
    );
}

TEST_CASE("long dash start domain")
{
    REQUIRE_THROWS_AS(
            CHttpUrl("—example.com", "/index.html"),
            CUrlParsingError
    );
}

TEST_CASE("long dash end domain")
{
    REQUIRE_THROWS_AS(
            CHttpUrl("example.com—", "/index.html"),
            CUrlParsingError
    );
}

TEST_CASE("numbers domain")
{
    auto url = CHttpUrl("123.com", "/index.html");
    REQUIRE(url.GetURL() == "http://123.com/index.html");
}

TEST_CASE("numbers all domain")
{
    REQUIRE_THROWS_AS(
            CHttpUrl("123.456", "/index.html"),
            CUrlParsingError
    );
}

TEST_CASE("one letter and numbers domain")
{
    auto url = CHttpUrl("123.c45", "/index.html");
    REQUIRE(url.GetURL() == "http://123.c45/index.html");
}

TEST_CASE("no slash document")
{
    CHttpUrl url("example.com", "index.html");
    REQUIRE(url.GetURL() == "http://example.com/index.html");
}

TEST_CASE("document without extension")
{
    CHttpUrl url("example.com", "index");
    REQUIRE(url.GetURL() == "http://example.com/index");
}
