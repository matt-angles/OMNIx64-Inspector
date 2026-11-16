#pragma once

#include "OmniInspector.hpp"

#include <QWidget>


class HomeScreen : public QWidget {
    Q_OBJECT
public:
    explicit HomeScreen(OmniInspector* appParent);
};
