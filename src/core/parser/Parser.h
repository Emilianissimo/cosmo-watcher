//
// Created by Emil Erofeevskiy on 12/03/26.
//

#ifndef COSMOWATCHER_PARSER_H
#define COSMOWATCHER_PARSER_H

#include <string_view>
#include <vector>

#include "../dto/ArticleDTO.h"
#include "../dto/JwstObesrvationDTO.h"


class Parser {
public:
    Parser() = delete;

    static std::vector<ArticleDTO> parseArxivXMl(std::string_view rawXML);
    static std::vector<JwstObservationDTO> parseJwstJson(std::string_view rawJson);
};

#endif //COSMOWATCHER_PARSER_H
