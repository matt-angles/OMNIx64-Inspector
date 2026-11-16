#include "HomeScreen.hpp"

#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>


HomeScreen::HomeScreen(OmniInspector* appParent)
{
    auto layout = new QVBoxLayout(this);
    layout->setAlignment(Qt::AlignCenter);
    layout->setSpacing(10);

    auto openHint = new QLabel(tr("Open a binary to get started."));
    openHint->setAlignment(Qt::AlignCenter);
    layout->addWidget(openHint);

    auto openBtn = new QPushButton(tr("Open..."));
    connect(openBtn, &QPushButton::clicked, appParent, &OmniInspector::open_file);
    layout->addWidget(openBtn);
}
