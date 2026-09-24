#include "OmniInspector.hpp"
#include "gui/HomeScreen.hpp"

#include <QApplication>
#include <QScreen>
#include <QMenuBar>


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
    fileCloseAct->setEnabled(false);

    auto homeScreen = new HomeScreen(this);
    setCentralWidget(homeScreen);
}

void OmniInspector::open_file()
{
    //TODO
}
void OmniInspector::close_file()
{
    //TODO
}
void OmniInspector::show_settings()
{
    //TODO
}
void OmniInspector::info_app()
{
    //TODO
}
void OmniInspector::info_qt()
{
    //TODO
}


int main(int argc, char *argv[])
{
    QApplication qtInit(argc, argv);
    OmniInspector window;

    window.show();

    return QApplication::exec();
}
