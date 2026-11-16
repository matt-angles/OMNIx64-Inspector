#include "OmniInspector.hpp"
#include "gui/HomeScreen.hpp"
#include "gui/CoffInspector.hpp"

#include <QApplication>
#include <QFileDialog>
#include <QMenuBar>
#include <QMessageBox>
#include <QScreen>
#include <QStandardPaths>


OmniInspector::OmniInspector(QWidget* parent, Qt::WindowFlags flags)
    : QMainWindow(parent, flags)
{
    resize(screen()->availableGeometry().size() * 0.5);
    setWindowTitle("OMNIx64 Inspector");
    // TODO: setWindowIcon()

    QMenuBar* menuBar = this->menuBar();
    QMenu* fileMenu = menuBar->addMenu(tr("File"));
    QAction* fileOpenAct = fileMenu->addAction(tr("Open..."), QKeySequence("Ctrl+O"));
    QAction* fileCloseAct = fileMenu->addAction(tr("Close file"), QKeySequence("Ctrl+W"));
    fileMenu->addSeparator();
    QAction* fileSettingsAct = fileMenu->addAction(tr("Settings"));
    QMenu* infoMenu = menuBar->addMenu(tr("Info"));
    QAction* infoAppAct = infoMenu->addAction(tr("Application"));
    QAction* infoQtAct = infoMenu->addAction(tr("Qt"));
    connect(fileOpenAct, &QAction::triggered, this, &OmniInspector::open_file);
    connect(fileCloseAct, &QAction::triggered, this, &OmniInspector::close_file);
    connect(fileSettingsAct, &QAction::triggered, this, &OmniInspector::show_settings);
    connect(infoAppAct, &QAction::triggered, this, &OmniInspector::info_app);
    connect(infoQtAct, &QAction::triggered, this, &OmniInspector::info_qt);
    menuCloseAct = fileCloseAct;
    menuCloseAct->setEnabled(false);

    homeScreen = new HomeScreen(this);
    setCentralWidget(homeScreen);
}

void OmniInspector::open_file()
{
    QString filename = QFileDialog::getOpenFileName(this, tr("Open file"),
                                                    QStandardPaths::standardLocations(QStandardPaths::HomeLocation).first(),
                                                    "All supported files (*.o *.obj);;Any files (*)");
    if (filename.isEmpty()) return;
    load_file(std::filesystem::path(filename.toStdU16String()));
}
void OmniInspector::close_file()
{
    file.close();
    setCentralWidget(homeScreen);
}
void OmniInspector::show_settings()
{
    //TODO
}
void OmniInspector::info_app()
{
    const auto aboutText = tr("File inspector for common x64 binary formats.\n\n"
        "By matt-angles");
    QMessageBox::about(this, tr("OMNIx64 Inspector"), aboutText);
}
void OmniInspector::info_qt()
{
    QMessageBox::aboutQt(this, tr("About Qt"));
}

OmniInspector::FileType OmniInspector::identify_file(std::ifstream& f)
{
    constexpr size_t SIGSIZE = 2;
    constexpr unsigned char COFF_SIG[SIGSIZE] = {0x64,0x86};

    char fSig[SIGSIZE];
    f.read(fSig, SIGSIZE);
    f.seekg(0);
    if (memcmp(fSig, COFF_SIG, SIGSIZE) == 0)
        return COFF_FILE;
    return UNSUPPORTED_FILE;
}

void OmniInspector::load_file(const std::filesystem::path& filename)
{
    if (file.is_open()) close_file();

    file = std::ifstream(filename, std::ios::binary);
    if (!file.is_open())
    {
        QMessageBox::warning(this, tr("I/O Error"), tr("Failed to open file"));
        return;
    }

    switch (identify_file(file))
    {
        case COFF_FILE: {
            takeCentralWidget();    // take ownership of homeScreen to prevent its deletion
            setCentralWidget(new CoffInspector(file));
            menuCloseAct->setEnabled(true);
            break;
        }
        default: {
            QMessageBox::warning(this, tr("Format Error"), tr("Unsupported file format"));
        }
    }
}


int main(int argc, char *argv[])
{
    QApplication qtInit(argc, argv);
    OmniInspector window;

    window.show();

    return QApplication::exec();
}
