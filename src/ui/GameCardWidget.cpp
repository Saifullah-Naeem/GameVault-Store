#include "GameCardWidget.h"

#include <QHBoxLayout>
#include <QLabel>
#include <QPixmap>
#include <QPushButton>
#include <QVBoxLayout>

namespace {

QLabel* makeCoverLabel(const QString &imgPath, int width, int height)
{
    auto *lbl = new QLabel();
    lbl->setFixedSize(width, height);
    lbl->setAlignment(Qt::AlignCenter);
    lbl->setStyleSheet("background-color: #171a21; border-radius: 6px; border: none;");

    QPixmap pix(imgPath);
    if (!pix.isNull()) {
        lbl->setPixmap(pix.scaled(width, height, Qt::KeepAspectRatio, Qt::SmoothTransformation));
    } else {
        lbl->setText("No Cover");
        lbl->setStyleSheet("background-color: #171a21; color: #67707b; border-radius: 6px; "
                           "font-weight: bold; border: none;");
    }
    return lbl;
}

} // namespace

GameCardWidget::GameCardWidget(const Game &game, QWidget *parent)
    : QFrame(parent)
{
    setFixedSize(238, 348);
    setObjectName("GameCard");
    setStyleSheet(
        "QFrame#GameCard {"
        "  background-color: #213447;"
        "  border: 1px solid #355570;"
        "  border-radius: 10px;"
        "}"
        "QFrame#GameCard:hover {"
        "  border: 2px solid #66c0f4;"
        "  background-color: #284259;"
        "}");

    auto *root = new QVBoxLayout(this);
    root->setContentsMargins(12, 12, 12, 12);
    root->setSpacing(8);

    root->addWidget(makeCoverLabel(game.coverImagePath, 214, 152));

    auto *lblTitle = new QLabel(game.title);
    lblTitle->setWordWrap(true);
    lblTitle->setMaximumHeight(42);
    lblTitle->setStyleSheet("color: #ffffff; font-size: 13px; font-weight: bold; "
                            "background: transparent; border: none;");
    root->addWidget(lblTitle);

    const QString meta = game.genre.isEmpty()
                             ? game.developer
                             : (game.developer.isEmpty() ? game.genre
                                                         : game.genre + " • " + game.developer);
    auto *lblMeta = new QLabel(meta);
    lblMeta->setWordWrap(false);
    lblMeta->setStyleSheet("color: #8f98a0; font-size: 11px; background: transparent; border: none;");
    root->addWidget(lblMeta);

    root->addStretch();

    auto *bottomRow = new QHBoxLayout();
    bottomRow->setSpacing(8);

    if (game.isOwned) {
        auto *lblOwned = new QLabel("✓ IN LIBRARY");
        lblOwned->setStyleSheet("color: #a4d007; font-size: 11px; font-weight: bold; "
                                "background: #2f4320; padding: 4px 8px; border-radius: 4px; border: none;");
        bottomRow->addWidget(lblOwned);
    } else {
        auto *lblPrice = new QLabel(QString("$%1").arg(game.basePrice, 0, 'f', 2));
        lblPrice->setStyleSheet("color: #a4d007; font-size: 15px; font-weight: bold; "
                                "background: transparent; border: none;");
        bottomRow->addWidget(lblPrice);
    }

    bottomRow->addStretch();

    auto *btnOpen = new QPushButton("View Details");
    btnOpen->setCursor(Qt::PointingHandCursor);
    btnOpen->setStyleSheet(
        "QPushButton {"
        "  background-color: #3d6b8e; color: #ffffff; border: none;"
        "  border-radius: 4px; padding: 6px 12px; font-size: 12px; font-weight: bold;"
        "}"
        "QPushButton:hover { background-color: #66c0f4; color: #0f1923; }");
    bottomRow->addWidget(btnOpen);

    root->addLayout(bottomRow);

    const int id = game.id;
    connect(btnOpen, &QPushButton::clicked, this, [this, id]() {
        emit viewDetailsRequested(id);
    });
}

GameCardWidget::GameCardWidget(const LibraryItem &item, QWidget *parent)
    : QFrame(parent)
{
    setFixedSize(210, 290);
    setObjectName("LibraryCard");
    setStyleSheet(
        "QFrame#LibraryCard {"
        "  background-color: #213447;"
        "  border: 1px solid #355570;"
        "  border-radius: 10px;"
        "}"
        "QFrame#LibraryCard:hover {"
        "  border: 2px solid #5ba32b;"
        "}");

    auto *root = new QVBoxLayout(this);
    root->setContentsMargins(10, 10, 10, 10);
    root->setSpacing(8);

    root->addWidget(makeCoverLabel(item.coverImagePath, 190, 145));

    auto *lblTitle = new QLabel(item.title);
    lblTitle->setWordWrap(true);
    lblTitle->setAlignment(Qt::AlignCenter);
    lblTitle->setStyleSheet("color: #ffffff; font-size: 13px; font-weight: bold; "
                            "background: transparent; border: none;");
    root->addWidget(lblTitle);

    if (!item.purchaseDate.isEmpty()) {
        auto *lblDate = new QLabel("Purchased " + item.purchaseDate);
        lblDate->setAlignment(Qt::AlignCenter);
        lblDate->setStyleSheet("color: #8f98a0; font-size: 11px; background: transparent; border: none;");
        root->addWidget(lblDate);
    }

    root->addStretch();

    auto *btnPlay = new QPushButton("▶  PLAY");
    btnPlay->setCursor(Qt::PointingHandCursor);
    btnPlay->setStyleSheet(
        "QPushButton {"
        "  background-color: #5ba32b; color: #ffffff; border: none;"
        "  border-radius: 4px; padding: 8px; font-size: 12px; font-weight: bold;"
        "}"
        "QPushButton:hover { background-color: #6cc034; }");
    root->addWidget(btnPlay);

    const int id = item.gameId;
    const QString title = item.title;
    connect(btnPlay, &QPushButton::clicked, this, [this, id, title]() {
        emit launchGameRequested(id, title);
    });
}
