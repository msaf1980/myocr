#pragma once

#include "pages/Page.hpp"
#include "widgets/QImageRender.hpp"
#include "widgets/QImageSelector.hpp"
#include "widgets/QTableSelector.hpp"

#include <QStandardItemModel>

#include <deque>

class ProjectArea : public QObject
{
    Q_OBJECT

  public:
    ProjectArea(QWidget* parent);
    virtual ~ProjectArea() {};

    void reset();
    bool append(const QString& fileName);
    size_t pages();

    QTableSelector* pagesView();
    void pagesModelSet(int row, const QString& name, QPixmap& pagePreview);

    bool pageSelect(int pageNum);
  private:
    QTableSelector* _pagesView;
    QStandardItemModel* _pagesModel;
    QImageSelector* _imgRender;  // TODO: replace with custon contol with detect and organize text regions
    QImageRender* _ocrRender;  // TODO: replace with custon contol for ocr edit

    std::deque<Page> _pages;
};
