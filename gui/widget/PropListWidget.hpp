#pragma once

#include <QTreeWidget>


class PropListWidget : public QTreeWidget {
    Q_OBJECT
public:
    explicit PropListWidget(QWidget* parent=nullptr);

    void add_int(const QString& prop, uint64_t val);
    void add_hex(const QString& prop, uint64_t val, int nDigits);
    void add_size(const QString& prop, uint64_t val);
    void add_str(const QString& prop, const QString& val);
    void add_bytes(const QString& prop, const char* val, size_t size);
};
