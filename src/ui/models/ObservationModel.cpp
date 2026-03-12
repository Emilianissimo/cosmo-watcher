//
// Created by user on 12.03.2026.
//

#include "ObservationModel.h"

ObservationModel::ObservationModel(QObject *parent) : QAbstractListModel(parent) {}

int ObservationModel::rowCount(const QModelIndex &index) const
{
    if (index.isValid()) return 0;
    return static_cast<int>(m_observations.size());
}

QVariant ObservationModel::data(const QModelIndex &index, const int role) const
{
    if (!index.isValid() || index.row() >= static_cast<int>(m_observations.size())) return QVariant();

    const auto & [id, programId, observationId, details, imageUrl, fileType] = m_observations[index.row()];

    switch (role)
    {
        case ProgramIdRole:     return QString::fromStdString(programId);
        case ObservationIdRole: return QString::fromStdString(observationId);
        case DetailsRole:       return QString::fromStdString(details);
        case ImageURLRole:      return QString::fromStdString(imageUrl);
        case FileTypeRole:      return QString::fromStdString(fileType);
        case IdRole:            return QString::fromStdString(id);
        default:                return QVariant();
    }
}

QHash<int, QByteArray> ObservationModel::roleNames() const
{
    QHash<int, QByteArray> roles;
    roles[ProgramIdRole]        = "programId";
    roles[ObservationIdRole]    = "observationId";
    roles[DetailsRole]          = "details";
    roles[ImageURLRole]         = "imageUrl";
    roles[FileTypeRole]         = "fileType";
    roles[IdRole]               = "id";
    return roles;
}

void ObservationModel::update(const std::vector<JwstObservationDTO> &newObservations)
{
    beginResetModel();
    m_observations = newObservations;
    endResetModel();
}
