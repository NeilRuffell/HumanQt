// SPDX-License-Identifier: GPL-2.0-or-later
#pragma once

#include <QStyle>

class QPainter;
class QStyleOption;
class QWidget;

namespace Breeze
{
// A renderer supplies theme-specific painting for a Style instance.
// Returning false leaves dispatch to the existing shared style implementation.
class ThemeRenderer
{
public:
    virtual ~ThemeRenderer() = default;

    virtual bool drawPrimitive(QStyle::PrimitiveElement element, const QStyleOption *option,
                               QPainter *painter, bool embeddedRadio) const = 0;
    virtual bool drawControl(QStyle::ControlElement element, const QStyleOption *option,
                             QPainter *painter, bool embeddedProgress) const = 0;
    virtual void drawBar(QPainter *painter, const QStyleOption *option, const QWidget *widget,
                         bool toolbar, bool horizontal) const = 0;
};
}
