#include "ProjectArea.hpp"

#include <QFileInfo>
#include <QHeaderView>
#include <QLayout>
#include <QScrollBar>
#include <QTableWidgetItem>

ProjectArea::ProjectArea(QWidget* parent)
{
    _pagesView = new QTableSelector(parent);
    _pagesView->setEditTriggers(QAbstractItemView::NoEditTriggers);  // disable edit
    _pagesView->horizontalHeader()->hide();
    _pagesModel = new QStandardItemModel();
    _pagesModel->setColumnCount(2);

    _pagesView->setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    _pagesView->setModel(_pagesModel);

    _imgRender = new QImageSelector(parent);
    _ocrRender = new QImageRender(parent);

    auto layout = parent->layout();
    layout->addWidget(_pagesView);
    layout->addWidget(_imgRender);
    layout->addWidget(_ocrRender->widget());
}

void ProjectArea::reset()
{
    _pages.clear();
    _pagesModel->clear();
    _imgRender->close();
    _ocrRender->close();
}

bool ProjectArea::append(const QString& fileName)
{
    auto lowerName = fileName.toLower();
    if (lowerName.endsWith(".pdf")) {
        return false;  // not supported at now
    } else {
        Page page;
        if (page.load(fileName)) {
            auto pagePreview = page.preview();
            auto pageNum = int(pages());
            _pages.push_back(std::move(page));  // TODO: need move or not ?

            pagesModelSet(pageNum, fileName, pagePreview);
        } else {
            return false;
        }
    }

    // TODO: redraw
    _pagesView->setModel(_pagesModel);
    pagesView()->resizeRowsToContents();

    return true;
}

void ProjectArea::pagesModelSet(int row, const QString& name, QPixmap& pagePreview)
{
    QStandardItem* previewItem = new QStandardItem();
    previewItem->setData(QVariant(pagePreview), Qt::DecorationRole);
    _pagesModel->setItem(row, 0, previewItem);

    QStandardItem* nameItem = new QStandardItem();
    const QFileInfo info(name);
    nameItem->setText(info.fileName());
    _pagesModel->setItem(row, 1, nameItem);

    // qDebug() << row;
}

size_t ProjectArea::pages() { return _pages.size(); }

QTableSelector* ProjectArea::pagesView() { return _pagesView; }

bool ProjectArea::pageSelect(int pageNum) {
    if (pageNum >= 0 && pageNum < _pages.size()) {
        auto& page = _pages[size_t(pageNum)];
        _imgRender->setPixmap(std::move(page.pixmap()));
        return true;
    }
    return false;
}
