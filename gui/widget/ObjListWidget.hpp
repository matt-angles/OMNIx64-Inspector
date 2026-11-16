#pragma once

#include "PropListWidget.hpp"
#include <QWidget>
#include <QListWidget>
#include <QStackedWidget>


class ObjListWidget : public QWidget {
    Q_OBJECT
public:
    explicit ObjListWidget(QWidget* parent=nullptr);

    void add_obj(const QString& name, PropListWidget* props);

private:
    QListWidget* l;
    QStackedWidget* s;
};
