//
// Created by user on 12.03.2026.
//

#ifndef COSMOWATCHER_OBSERVATIONMODEL_H
#define COSMOWATCHER_OBSERVATIONMODEL_H

#include <QAbstractListModel>

#include "../../core/dto/JwstObesrvationDTO.h"

class ObservationModel final : public QAbstractListModel
{
    Q_OBJECT
public:
    enum ObservationRoles
    {
        IdRole = Qt::UserRole + 1,
        ProgramIdRole,
        ObservationIdRole,
        DetailsRole,
        ImageURLRole,
        FileTypeRole,
    };

    explicit ObservationModel(QObject *parent = nullptr);

    int rowCount(const QModelIndex &index) const override;
    QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;
    QHash<int, QByteArray> roleNames() const override;

    void update(const std::vector<JwstObservationDTO> &newObservations);

private:
    std::vector<JwstObservationDTO> m_observations;
};

#endif //COSMOWATCHER_OBSERVATIONMODEL_H
