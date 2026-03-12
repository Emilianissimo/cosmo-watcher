//
// Created by Emil Erofeevskiy on 12/03/26.
//

#include "Parser.h"

#include "pugixml.hpp"
#include <nlohmann/json.hpp>
#include <iostream>

using json = nlohmann::json;

std::vector<ArticleDTO> Parser::parseArxivXMl(const std::string_view rawXML) {
    std::vector<ArticleDTO> articles;
    pugi::xml_document doc;

    if (const pugi::xml_parse_result result = doc.load_buffer(rawXML.data(), rawXML.size()); !result) return articles;

    const pugi::xml_node feed = doc.child("feed");

    for (pugi::xml_node entry = feed.child("entry"); entry; entry = entry.next_sibling("entry")) {
        ArticleDTO article;

        article.id = entry.child_value("id");
        article.title = entry.child_value("title");
        article.summary = entry.child_value("summary");
        article.published = entry.child_value("published");

        // std::replace(article.title.begin(), article.title.end(), '\n', ' ');

        articles.push_back(std::move(article));
    }
    return articles;
}

std::vector<JwstObservationDTO> Parser::parseJwstJson(std::string_view rawJson) {
    std::vector<JwstObservationDTO> observations;

    try {
        json root = json::parse(rawJson);

        if (!root.contains("body") || !root["body"].is_array()) {
            return observations;
        }

        for (const auto& item : root["body"]) {
            JwstObservationDTO observation;

            observation.id = item.value("id", "");
            observation.programId = std::to_string(item.value("program", 0));
            observation.observationId = item.value("observation_id", "");
            if (item.contains("details") && item["details"].is_object()) {
                observation.details = item["details"].value("description", "No description provided");
            } else {
                observation.details = "N/A";
            }

            observation.fileType = item.value("file_type", "");
            if (observation.fileType == "jpg" || observation.fileType == "png" || observation.fileType == "jpeg") {
                observation.imageUrl = item.value("location", "");
            }
            observations.push_back(std::move(observation));
        }
    } catch (const json::exception& e) {
        std::cerr << "[Parser Error] Failed to parse JWST JSON: " << e.what() << std::endl;
    }

    return observations;
}
