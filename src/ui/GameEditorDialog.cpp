#include "GameEditorDialog.h"

#include <QDialogButtonBox>
#include <QDoubleSpinBox>
#include <QFormLayout>
#include <QLineEdit>
#include <QPlainTextEdit>
#include <QVBoxLayout>

GameEditorDialog::GameEditorDialog(QWidget *parent, const Game *existing)
    : QDialog(parent)
{
    setWindowTitle(existing ? "Edit Game Details" : "Add New Game");
    setMinimumWidth(460);

    auto *root = new QVBoxLayout(this);
    auto *form = new QFormLayout();
    form->setSpacing(10);

    m_title = new QLineEdit(this);
    m_title->setPlaceholderText("e.g., Elden Ring");

    m_developer = new QLineEdit(this);
    m_developer->setPlaceholderText("e.g., FromSoftware");

    m_publisher = new QLineEdit(this);
    m_publisher->setPlaceholderText("e.g., Bandai Namco");

    m_genre = new QLineEdit(this);
    m_genre->setPlaceholderText("e.g., Action RPG");

    m_price = new QDoubleSpinBox(this);
    m_price->setRange(0.0, 999.99);
    m_price->setDecimals(2);
    m_price->setPrefix("$");
    m_price->setValue(59.99);

    m_releaseDate = new QLineEdit(this);
    m_releaseDate->setPlaceholderText("YYYY-MM-DD (optional)");

    m_description = new QPlainTextEdit(this);
    m_description->setPlaceholderText("Game synopsis...");
    m_description->setMinimumHeight(90);

    if (existing) {
        m_gameId = existing->id;
        m_title->setText(existing->title);
        m_developer->setText(existing->developer);
        m_publisher->setText(existing->publisher);
        m_genre->setText(existing->genre);
        m_price->setValue(existing->basePrice);
        m_releaseDate->setText(existing->releaseDate);
        m_description->setPlainText(existing->description);
    }

    form->addRow("Title *:", m_title);
    form->addRow("Developer:", m_developer);
    form->addRow("Publisher:", m_publisher);
    form->addRow("Genre:", m_genre);
    form->addRow("Price:", m_price);
    form->addRow("Release Date:", m_releaseDate);
    form->addRow("Description:", m_description);

    root->addLayout(form);

    auto *buttons = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, this);
    connect(buttons, &QDialogButtonBox::accepted, this, &QDialog::accept);
    connect(buttons, &QDialogButtonBox::rejected, this, &QDialog::reject);
    root->addWidget(buttons);
}

Game GameEditorDialog::gameData() const
{
    Game g;
    g.id = m_gameId;
    g.title = m_title->text();
    g.developer = m_developer->text();
    g.publisher = m_publisher->text();
    g.genre = m_genre->text();
    g.basePrice = m_price->value();
    g.releaseDate = m_releaseDate->text();
    g.description = m_description->toPlainText();
    return g;
}
