#include "HomeScreen.hpp"

#include <QVBoxLayout>
#include <QPushButton>
#include <QLabel>


HomeScreen::HomeScreen(OmniInspector* parent)
    : QWidget(parent)
{
    auto layout = new QVBoxLayout(this);
    layout->setAlignment(Qt::AlignCenter);
    layout->setSpacing(10);

    auto openHint = new QLabel(tr("Open a binary to get started."));
    openHint->setAlignment(Qt::AlignCenter);
    layout->addWidget(openHint);

    auto openBtn = new QPushButton(tr("Open..."));
    connect(openBtn, &QPushButton::clicked, parent, &OmniInspector::open_file);
    layout->addWidget(openBtn);
}
