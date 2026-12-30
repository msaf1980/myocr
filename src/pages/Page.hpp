#pragma once

#include "Page.hpp"

#include <QImage>
#include <QPixmap>
#include <QString>

class Page
{
  public:
    Page();
    Page(Page&& o) noexcept;
    ~Page();

    bool load(const QString& fileName, const char* format = nullptr);
    QPixmap preview();
    QPixmap pixmap();
    
  protected:
    QImage _img;
};
