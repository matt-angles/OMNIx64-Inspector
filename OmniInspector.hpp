#pragma once

#include <QMainWindow>
#include <filesystem>
#include <fstream>


class OmniInspector : public QMainWindow {
    Q_OBJECT
public:
    enum FileType {
        COFF_FILE,
        UNSUPPORTED_FILE
    };

    explicit OmniInspector(QWidget* parent=nullptr, Qt::WindowFlags flags=Qt::WindowFlags());

public slots:
    void open_file();
    void close_file();
    void show_settings();
    void info_app();
    void info_qt();

private:
    static FileType identify_file(std::ifstream& f);
    void load_file(const std::filesystem::path& filename);

    std::ifstream file;
    QWidget* homeScreen;
    QAction* menuCloseAct;
};
