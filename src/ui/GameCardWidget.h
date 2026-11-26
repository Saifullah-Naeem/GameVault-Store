#pragma once

#include "models/Game.h"
#include "models/Review.h"
#include <QFrame>

/**
 * @brief Reusable Steam-style game card widget for Storefront and User Library grids.
 */
class GameCardWidget : public QFrame
{
    Q_OBJECT

public:
    /// Construct a Storefront card
    explicit GameCardWidget(const Game &game, QWidget *parent = nullptr);

    /// Construct a Library card
    explicit GameCardWidget(const LibraryItem &item, QWidget *parent = nullptr);

signals:
    void viewDetailsRequested(int gameId);
    void launchGameRequested(int gameId, const QString &title);
};
