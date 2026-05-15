#ifndef OOP_L6_URL_CURLPARSINGERROR_H
#define OOP_L6_URL_CURLPARSINGERROR_H

#include <stdexcept>

class CUrlParsingError : public std::invalid_argument
{
public:
    explicit CUrlParsingError(const std::string& msg) : std::invalid_argument(msg)
    {}
};





#endif//OOP_L6_URL_CURLPARSINGERROR_H
