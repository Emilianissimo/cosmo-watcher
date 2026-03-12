//
// Created by user on 12.03.2026.
//

#include "ArticleModel.h"

ArticleModel::ArticleModel(QObject *parent) : QAbstractListModel(parent) {}

int ArticleModel::rowCount(const QModelIndex &index) const
{
    if (index.isValid()) return 0;
    return static_cast<int>(m_articles.size());
}

QVariant ArticleModel::data(const QModelIndex &index, const int role) const
{
    if (!index.isValid() || index.row() >= static_cast<int>(m_articles.size())) return QVariant();

    const auto & [id, title, summary, published] = m_articles[index.row()];

    switch (role)
    {
        case TitleRole:     return QString::fromStdString(title);
        case SummaryRole:   return QString::fromStdString(summary);
        case PublishedRole: return QString::fromStdString(published);
        case IdRole:        return QString::fromStdString(id);
        default:            return QVariant();
    }
}

QHash<int, QByteArray> ArticleModel::roleNames() const
{
    QHash<int, QByteArray> roles;
    roles[TitleRole]        = "title";
    roles[SummaryRole]      = "summary";
    roles[PublishedRole]    = "published";
    roles[IdRole]           = "id";
    return roles;
}

void ArticleModel::update(const std::vector<ArticleDTO> &newArticles)
{
    beginResetModel();
    m_articles = newArticles;
    endResetModel();
}
