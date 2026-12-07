// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once

#include "themerenderer.h"
#include "humanqtcontrols.h"
#include "humanqtchrome.h"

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
};
}
