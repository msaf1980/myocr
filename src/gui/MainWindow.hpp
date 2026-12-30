#pragma once

#include <gui/ProjectArea.hpp>

#include <QKeySequence>
#include <QLabel>
#include <QMainWindow>
#include <QMenu>

class MainWindow : public QMainWindow
{
    Q_OBJECT

  public:
    MainWindow(const char* NAME, const char* VERSION);

  protected:
    virtual void closeEvent(QCloseEvent* event) override;

  private slots:
    // File
    void import();
    void open();
    void save();
    void onPagesItemPressed(const QModelIndex& index);

    // Help
    void about();
    void aboutQt();

  private:
    void createActions();
    void createMenus();

    // File
    QMenu* fileMenu;
    QAction* importAct;
    QAction* openAct;
    QAction* saveAct;
    QAction* exitAct;

    // Help
    QMenu* helpMenu;
    QAction* aboutAct;
    QAction* aboutQtAct;

    // QLabel* infoLabel;

    ProjectArea *project;
};
