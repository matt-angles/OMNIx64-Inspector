#include "ObjListWidget.hpp"

#include <QVBoxLayout>


ObjListWidget::ObjListWidget(QWidget* parent)
    : QWidget(parent)
{
    auto lyt = new QVBoxLayout(this);
    l = new QListWidget();
    s = new QStackedWidget();
    lyt->addWidget(l);
    lyt->addWidget(s);

    connect(l, &QListWidget::currentRowChanged,
        s, &QStackedWidget::setCurrentIndex);
}

void ObjListWidget::add_obj(const QString& name, PropListWidget* props)
{
    l->addItem(name);
    s->addWidget(props);
}
