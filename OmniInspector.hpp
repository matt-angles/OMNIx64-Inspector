#pragma once

#include <QMainWindow>


class OmniInspector : public QMainWindow {
    Q_OBJECT
public:
    explicit OmniInspector(QWidget* parent = nullptr, Qt::WindowFlags flags = Qt::WindowFlags());

public slots:
    void open_file();
    void close_file();
    void show_settings();
    void info_app();
    void info_qt();
};
