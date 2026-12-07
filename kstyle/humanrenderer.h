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

    bool drawCommandButton(QPainter *painter, const QStyleOption *option, const QWidget *widget, bool flat, bool roundButton, bool defaultButton, bool visualFocus) const override
    {
        const auto *buttonOption = qstyleoption_cast<const QStyleOptionButton *>(option);
        const bool enabled = option->state & QStyle::State_Enabled;
        const bool activeFocus = option->state & QStyle::State_HasFocus;
        const bool hovered = option->state & QStyle::State_MouseOver;
        const bool down = option->state & QStyle::State_Sunken;
        const bool checked = option->state & QStyle::State_On;

        // Human GTK2 command-button rendering.
        // Colours sampled from the original Human-blue reference.
        const bool sunken = enabled && (down || checked);

        const bool humanFocus =
            enabled && activeFocus &&
            (!widget || !widget->focusProxy());

        const bool prelight =
            enabled && hovered && !sunken && !defaultButton;

        if (buttonOption && !flat && !roundButton
            && (!enabled || sunken || humanFocus
                || !(visualFocus || defaultButton))) {

            QPalette palette = option->palette;

            if (!enabled)
                palette.setCurrentColorGroup(QPalette::Disabled);

            const auto color = [&](const char *hex) {
                return HumanQtChrome::neutral(palette, hex);
            };

            // Human GTK2: bg[PRELIGHT] = shade (1.02, @bg_color).
            const auto surfaceColor = [&](const char *hex) {
                QColor source(hex);

                if (prelight)
                    source = source.lighter(102);

                return HumanQtChrome::adapt(
                    source,
                    QColor("#EDECEB"),
                    palette.color(QPalette::Window)
                );
            };

            struct ButtonProfile {
                const char *fill[4];
                const char *bevel[4];
                const char *border;
                const char *reliefTop;
                const char *reliefBottom;
            };

            static const ButtonProfile normalProfile = {
                {"#F1F0F0", "#F2F2F2", "#E9E8E6", "#E2E0DF"},
                {"#ECEBEA", "#EBEAE8", "#DEDDDB", "#DCDBD9"},
                "#ABA9A7", "#E4E3E2", "#E4E3E2"
            };

            static const ButtonProfile disabledProfile = {
                {"#EFEDED", "#F1EFEF", "#EEEDEC", "#E9E8E7"},
                {"#ECEAE9", "#EBEAE9", "#E7E6E5", "#E6E5E4"},
                "#CECCCA", "#E4E2E1", "#F4F4F3"
            };

            static const ButtonProfile pressedProfile = {
                {"#D1CFCD", "#D8D6D5", "#D1CFCD", "#C8C6C3"},
                {"#CFCCCA", "#CFCCCA", "#CAC8C6", "#C8C6C3"},
                "#979593", "#E4E2E1", "#F4F4F3"
            };

            const ButtonProfile &profile =
                !enabled ? disabledProfile :
                sunken ? pressedProfile :
                normalProfile;

            const QRectF outer =
                QRectF(option->rect).adjusted(0.5, 0.5, -0.5, -0.5);

            const QRectF frame =
                outer.adjusted(1, 1, -1, -1);

            const QRectF inner =
                frame.adjusted(1, 1, -1, -1);

            if (inner.width() > 2 && inner.height() > 2) {

                const qreal stops[] = {
                    0.0, 0.49, 0.4901, 1.0
                };

                QLinearGradient fill(
                    inner.topLeft(), inner.bottomLeft());

                QLinearGradient bevel(
                    inner.topLeft(), inner.bottomLeft());

                QLinearGradient relief(
                    outer.topLeft(), outer.bottomLeft());

                for (int i = 0; i < 4; ++i) {
                    fill.setColorAt(stops[i], surfaceColor(profile.fill[i]));
                    bevel.setColorAt(stops[i], surfaceColor(profile.bevel[i]));
                }

                relief.setColorAt(0, color(profile.reliefTop));
                relief.setColorAt(1, color(profile.reliefBottom));

                painter->save();
                painter->setClipRect(option->rect, Qt::IntersectClip);
                painter->setRenderHint(QPainter::Antialiasing, true);

                // Outer one-pixel relief.
                painter->setBrush(Qt::NoBrush);
                painter->setPen(QPen(QBrush(relief), 1.0));
                painter->drawRoundedRect(outer, 3.0, 3.0);

                // Main gradient and border.
                painter->setBrush(QBrush(fill));
                painter->setPen(QPen(
                    humanFocus
                        ? palette.color(QPalette::Highlight)
                        : color(profile.border),
                    1.0
                ));
                painter->drawRoundedRect(frame, 2.0, 2.0);

                // Inner bevel.
                painter->setBrush(Qt::NoBrush);
                painter->setPen(QPen(QBrush(bevel), 1.0));
                painter->drawRoundedRect(inner, 1.0, 1.0);

                painter->restore();
                return true;
            }
        }
        return false;
    }

    void drawButtonFrame(QPainter *painter, const QRectF &rect, const QPalette &palette, const QHash<QByteArray, bool> &stateProperties, qreal bgAnimation, qreal penAnimation, const QColor &neutralHighlight) const override
    {
        // HumanQt shared fallback button renderer.
        Q_UNUSED(bgAnimation);
        Q_UNUSED(penAnimation);

        const bool enabled =
            stateProperties.value("enabled", true);

        const bool focused =
            enabled && stateProperties.value("visualFocus");

        const bool hovered =
            enabled && stateProperties.value("hovered");

        const bool pressed = enabled &&
            (stateProperties.value("down") ||
             stateProperties.value("checked"));

        const bool flat = stateProperties.value("flat");

        const bool defaultButton = enabled &&
            stateProperties.value("defaultButton") &&
            stateProperties.value("isActiveWindow", true);

        const bool roundButton =
            stateProperties.value("roundButton");

        if (flat && !(focused || hovered ||
                      pressed || defaultButton))
            return;

        const QRectF bounds =
            rect.adjusted(0.5, 0.5, -0.5, -0.5);

        if (bounds.isEmpty())
            return;

        const char *normal[] = {
            "#F1F0F0", "#F2F2F2",
            "#E9E8E6", "#E2E0DF"
        };

        const char *prelight[] = {
            "#FFFFFF", "#F8F8F7",
            "#E4E3E1", "#DDDBDA"
        };

        const char *sunken[] = {
            "#D1CFCD", "#D8D6D5",
            "#D1CFCD", "#C8C6C3"
        };

        const char *disabled[] = {
            "#EFEDED", "#F1EFEF",
            "#EEEDEC", "#E9E8E7"
        };

        const auto colors = !enabled ? disabled
            : pressed ? sunken
            : hovered ? prelight : normal;

        const qreal stops[] = {
            0.0, 0.49, 0.4901, 1.0
        };

        QLinearGradient gradient(
            bounds.topLeft(), bounds.bottomLeft());

        for (int i = 0; i < 4; ++i) {
            gradient.setColorAt(stops[i],
                HumanQtChrome::neutral(palette, colors[i]));
        }

        QColor border = HumanQtChrome::neutral(
            palette, !enabled ? "#CECCCA"
                : pressed ? "#979593" : "#ABA9A7");

        if (focused || defaultButton)
            border = palette.color(QPalette::Highlight);

        if (enabled &&
            stateProperties.value("hasNeutralHighlight"))
            border = neutralHighlight;

        const qreal radius = roundButton
            ? qMin(bounds.width(), bounds.height()) / 2
            : 2.0;

        painter->save();
        painter->setClipRect(rect, Qt::IntersectClip);
        painter->setRenderHint(QPainter::Antialiasing, true);

        painter->setPen(QPen(border, 1));
        painter->setBrush(gradient);
        painter->drawRoundedRect(bounds, radius, radius);

        const QRectF inner =
            bounds.adjusted(1, 1, -1, -1);

        if (!inner.isEmpty()) {
            painter->setBrush(Qt::NoBrush);
            painter->setPen(QPen(
                HumanQtChrome::neutral(
                    palette, pressed ? "#CAC8C6" : "#EBEAE8"),
                1));

            painter->drawRoundedRect(
                inner, qMax(0.0, radius - 1),
                qMax(0.0, radius - 1));
        }

        painter->restore();
    }
};
}
