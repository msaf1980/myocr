#include "MainWindow.hpp"

#include <QCloseEvent>
#include <QErrorMessage>
#include <QFileDialog>
#include <QHBoxLayout>
#include <QKeySequence>
#include <QMenuBar>
#include <QStatusBar>

MainWindow::MainWindow(const char* NAME, const char* VERSION)
{
    QWidget* widget = new QWidget;

    // QWidget* topFiller = new QWidget;
    // topFiller->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);

    QWidget* bottomFiller = new QWidget;
    bottomFiller->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);

    QHBoxLayout* layout = new QHBoxLayout;
    layout->setContentsMargins(5, 5, 5, 5);

    widget->setLayout(layout);
    setCentralWidget(widget);

    // layout->addWidget(topFiller);

    project = new ProjectArea(centralWidget());

    // layout->addWidget(bottomFiller);

    createActions();
    createMenus();

    QString message = tr("A context menu is available by right-clicking");
    statusBar()->showMessage(message);

    setWindowTitle(NAME);
    setMinimumSize(160, 160);
}

void MainWindow::createActions()
{
    // select page
    connect(project->pagesView(), &QTableSelector::leftDoubleClicked, this, &MainWindow::onPagesItemPressed);
    connect(project->pagesView(), &QTableSelector::enterPressed, this, &MainWindow::onPagesItemPressed);

    // File

    importAct = new QAction(QIcon::fromTheme(QIcon::ThemeIcon::DocumentNew), tr("&Import"), this);
    importAct->setShortcut(QKeySequence(Qt::CTRL | Qt::Key_I));
    importAct->setStatusTip(tr("Import files and start new project"));
    connect(importAct, &QAction::triggered, this, &MainWindow::import);

    openAct = new QAction(QIcon::fromTheme(QIcon::ThemeIcon::DocumentOpen), tr("&Open"), this);
    openAct->setShortcut(QKeySequence::Open);
    openAct->setStatusTip(tr("Open project"));
    connect(openAct, &QAction::triggered, this, &MainWindow::open);

    saveAct = new QAction(QIcon::fromTheme(QIcon::ThemeIcon::DocumentSave), tr("&Save"), this);
    saveAct->setShortcut(QKeySequence::Save);
    saveAct->setStatusTip(tr("Save project"));
    connect(saveAct, &QAction::triggered, this, &MainWindow::save);

    exitAct = new QAction("E&xit", this);
    connect(exitAct, &QAction::triggered, this, &MainWindow::close, Qt::QueuedConnection);
}

void MainWindow::createMenus()
{
    fileMenu = menuBar()->addMenu(tr("&File"));
    fileMenu->addAction(importAct);
    fileMenu->addAction(openAct);
    fileMenu->addAction(saveAct);
    fileMenu->addSeparator();
    fileMenu->addAction(exitAct);

    // helpMenu = menuBar()->addMenu(tr("&Help"));
    // helpMenu->addAction(aboutAct);
    // helpMenu->addAction(aboutQtAct);
}

void MainWindow::import()
{
    // TODO: detect unsaved
    project->reset();

    QStringList files =
        QFileDialog::getOpenFileNames(this, tr("Open Files"), QDir::homePath(),
                                      tr("Images (*.png *.jpg *.bmp);;PNG (*.png);;JPG (*.jpg);;BMP (*.bmp)"));
    for (const auto& f : files) {
        if (!project->append(f)) {
            project->reset();
            auto msgDlg = QErrorMessage(this);
            QString msg = "failed to load '";
            msg.append(f);
            msg.append("'");
            msgDlg.showMessage(msg);
            break;
        }
    }
}

void MainWindow::open() {}

void MainWindow::save() {}

void MainWindow::closeEvent(QCloseEvent* event)
{
    // qDebug() << Q_FUNC_INFO;
    event->accept();
}

void MainWindow::about() {}

void MainWindow::aboutQt() {}

void MainWindow::onPagesItemPressed(const QModelIndex& index)
{
    if (!index.isValid())
        return;

    // qDebug() << "Row clicked:" << index.row();

    project->pageSelect(index.row());
}
