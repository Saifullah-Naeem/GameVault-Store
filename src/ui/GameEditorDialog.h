#pragma once

#include "models/Game.h"
#include <QDialog>

class QLineEdit;
class QDoubleSpinBox;
class QPlainTextEdit;

/**
 * @brief Modal dialog for Admins to add or edit a game's catalog fields.
 */
class GameEditorDialog : public QDialog
{
    Q_OBJECT

public:
    explicit GameEditorDialog(QWidget *parent = nullptr, const Game *existing = nullptr);
    Game gameData() const;

private:
    int m_gameId = -1;
    QLineEdit *m_title = nullptr;
    QLineEdit *m_developer = nullptr;
    QLineEdit *m_publisher = nullptr;
    QLineEdit *m_genre = nullptr;
    QDoubleSpinBox *m_price = nullptr;
    QLineEdit *m_releaseDate = nullptr;
    QPlainTextEdit *m_description = nullptr;
};
