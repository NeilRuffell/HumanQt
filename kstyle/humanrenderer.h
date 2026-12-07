// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once

#include "themerenderer.h"
#include "humanqtcontrols.h"
#include "humanqtchrome.h"
#include "humanqtinputs.h"

namespace Breeze
{
// Delegate to the existing Human routines unchanged.
class HumanRenderer final : public ThemeRenderer
{
public:
    bool drawPrimitive(QStyle::PrimitiveElement element, const QStyleOption *option,
                       QPainter *painter, bool embeddedRadio) const override
    {
        return HumanQt::drawPrimitive(element, option, painter, embeddedRadio);
    }

    bool drawControl(QStyle::ControlElement element, const QStyleOption *option,
                     QPainter *painter, bool embeddedProgress) const override
    {
        return HumanQt::drawControl(element, option, painter, embeddedProgress);
    }

    void drawBar(QPainter *painter, const QStyleOption *option, const QWidget *widget,
                 bool toolbar, bool horizontal) const override
    {
        HumanQtChrome::bar(painter, option, widget, toolbar, horizontal);
    }
    void drawMenuSelection(QPainter *painter, const QStyleOption *option, bool menuBar) const override
    {
        HumanQtChrome::menuSelection(painter, option, menuBar);
    }
    void drawMenuMark(QPainter *painter, const QRect &rect, const QPalette &palette, bool exclusive, bool enabled, bool selected) const override
    {
        HumanQtChrome::menuMark(painter, rect, palette, exclusive, enabled, selected);
    }
    void drawEntry(QPainter *painter, const QRect &rect, const QPalette &palette, bool enabled, bool focused) const override
    {
        HumanQtInputs::entry(painter, rect, palette, enabled, focused);
    }
    void drawInputButton(QPainter *painter, const QRect &rect, const QPalette &palette, bool enabled, bool focused, bool pressed, bool hovered) const override
    {
        HumanQtInputs::button(painter, rect, palette, enabled, focused, pressed, hovered);
    }
    void drawArrow(QPainter *painter, const QPointF &center, const QColor &color, bool up, qreal size) const override
    {
        HumanQtInputs::arrow(painter, center, color, up, size);
    }
    void drawTableHeader(QPainter *painter, const QStyleOption *option, bool vertical) const override
    {
        HumanQtInputs::tableHeader(painter, option, vertical);
    }
};
}
