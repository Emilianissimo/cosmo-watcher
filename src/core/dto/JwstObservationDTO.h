//
// Created by Emil Erofeevskiy on 12/03/26.
//

#ifndef COSMOWATCHER_JWSTOBESRVATIONDTO_H
#define COSMOWATCHER_JWSTOBESRVATIONDTO_H

#include <string>

struct JwstObservationDTO {
    std::string id;             // ID наблюдения
    std::string programId;      // Номер научной программы
    std::string observationId;  // Номер конкретной сессии
    std::string details;        // Описание (что снимали)
    std::string imageUrl;       // Ссылка на превью (JPG)
    std::string fileType;       // Тип файла
};

#endif //COSMOWATCHER_JWSTOBESRVATIONDTO_H