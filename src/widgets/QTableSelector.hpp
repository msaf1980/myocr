#pragma once

#include <QTableView>

class QTableSelector : public QTableView
{
    Q_OBJECT
  public:
    using QTableView::QTableView;

  signals:
    void leftDoubleClicked(const QModelIndex& index);
    void enterPressed(const QModelIndex& index);

  protected:
    void mouseDoubleClickEvent(QMouseEvent* event) override;
    void keyPressEvent(QKeyEvent *event) override;
};
