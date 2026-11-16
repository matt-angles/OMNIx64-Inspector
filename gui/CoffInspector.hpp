#pragma once

#include "parse/coff.hpp"
#include <QWidget>


class CoffInspector : public QWidget {
    Q_OBJECT
public:
    explicit CoffInspector(std::ifstream& coffFile);
    ~CoffInspector();

private:
    Coff* coff;
};
