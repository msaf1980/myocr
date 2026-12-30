#include "Page.hpp"

#include <QPixmap>

// TODO: may be lazy for reduce memory usage

Page::Page() {}

Page::Page(Page&& o) noexcept { _img = std::move(o._img); }

Page::~Page() {};

bool Page::load(const QString& fileName, const char* format) { return _img.load(fileName, format); }

QPixmap Page::preview() { return QPixmap::fromImage(_img.scaled(64, 64, Qt::KeepAspectRatio, Qt::SmoothTransformation)); }

QPixmap Page::pixmap() { return QPixmap::fromImage(_img); }
