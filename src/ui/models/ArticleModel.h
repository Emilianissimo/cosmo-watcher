//
// Created by user on 12.03.2026.
//

#ifndef COSMOWATCHER_ARTICLEMODEL_H
#define COSMOWATCHER_ARTICLEMODEL_H

#include <QAbstractListModel>

#include "../../core/dto/ArticleDTO.h"

class ArticleModel final : public QAbstractListModel
{
    Q_OBJECT
public:
    enum ArticleRoles
    {
        IdRole = Qt::UserRole + 1,
        TitleRole,
        SummaryRole,
        PublishedRole,
    };

    explicit ArticleModel(QObject *parent = nullptr);

    [[nodiscard]] int rowCount(const QModelIndex &index) const override;
    [[nodiscard]] QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;
    [[nodiscard]] QHash<int, QByteArray> roleNames() const override;

    void update(const std::vector<ArticleDTO> &newArticles);

private:
    std::vector<ArticleDTO> m_articles;
};

#endif //COSMOWATCHER_ARTICLEMODEL_H
