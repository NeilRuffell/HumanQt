// SPDX-License-Identifier: GPL-3.0-or-later
#include "humanrenderer.h"
#include "humanqtcontrols.h"
#include "humanqtchrome.h"
#include "humanqtinputs.h"

#include <QGuiApplication>
#include <KColorUtils>
#include <QRegion>
#include <QTabBar>

namespace Breeze
{
bool HumanRenderer::drawPrimitive(QStyle::PrimitiveElement element, const QStyleOption *option,
                       QPainter *painter, bool embeddedRadio) const
{
    return HumanQt::drawPrimitive(element, option, painter, embeddedRadio);
}

bool HumanRenderer::drawControl(QStyle::ControlElement element, const QStyleOption *option,
                     QPainter *painter, bool embeddedProgress) const
{
    return HumanQt::drawControl(element, option, painter, embeddedProgress);
}

void HumanRenderer::drawBar(QPainter *painter, const QStyleOption *option, const QWidget *widget,
                 bool toolbar, bool horizontal) const
{
    HumanQtChrome::bar(painter, option, widget, toolbar, horizontal);
}

void HumanRenderer::drawMenuSelection(QPainter *painter, const QStyleOption *option, bool menuBar) const
{
    HumanQtChrome::menuSelection(painter, option, menuBar);
}

void HumanRenderer::drawMenuMark(QPainter *painter, const QRect &rect, const QPalette &palette, bool exclusive, bool enabled, bool selected) const
{
    HumanQtChrome::menuMark(painter, rect, palette, exclusive, enabled, selected);
}

void HumanRenderer::drawEntry(QPainter *painter, const QRect &rect, const QPalette &palette, bool enabled, bool focused) const
{
    HumanQtInputs::entry(painter, rect, palette, enabled, focused);
}

void HumanRenderer::drawInputButton(QPainter *painter, const QRect &rect, const QPalette &palette, bool enabled, bool focused, bool pressed, bool hovered) const
{
    HumanQtInputs::button(painter, rect, palette, enabled, focused, pressed, hovered);
}

void HumanRenderer::drawArrow(QPainter *painter, const QPointF &center, const QColor &color, bool up, qreal size) const
{
    HumanQtInputs::arrow(painter, center, color, up, size);
}

void HumanRenderer::drawTableHeader(QPainter *painter, const QStyleOption *option, bool vertical) const
{
    HumanQtInputs::tableHeader(painter, option, vertical);
}

bool HumanRenderer::drawCommandButton(QPainter *painter, const QStyleOption *option, const QWidget *widget, bool flat, bool roundButton, bool defaultButton, bool visualFocus) const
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

void HumanRenderer::drawButtonFrame(QPainter *painter, const QRectF &rect, const QPalette &palette, const QHash<QByteArray, bool> &stateProperties, qreal bgAnimation, qreal penAnimation, const QColor &neutralHighlight) const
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

bool HumanRenderer::drawTabShape(QPainter *painter, const QStyleOptionTab *tabOption, const QWidget *widget, bool dialogNotebook) const
{
    // Human notebook rendering.
    // Reference: Human-blue/qt6/qt.qss.

    {
    const bool selected =
        tabOption->state & QStyle::State_Selected;

    const bool south =
        tabOption->shape == QTabBar::RoundedSouth ||
        tabOption->shape == QTabBar::TriangularSouth;

    const bool west =
        tabOption->shape == QTabBar::RoundedWest ||
        tabOption->shape == QTabBar::TriangularWest;

    const bool east =
        tabOption->shape == QTabBar::RoundedEast ||
        tabOption->shape == QTabBar::TriangularEast;

    const bool north = !south && !west && !east;
    const bool vertical = west || east;

    const QColor reference("#EDECEB");

    // HumanQt R31: insensitive tabs retain the neutral window base.
    const bool enabled = tabOption->state & QStyle::State_Enabled;

    const QColor current = enabled
        ? tabOption->palette.color(QPalette::Window)
        : (qobject_cast<const QTabBar *>(widget)
            ? tabOption->palette.color(QPalette::Active, QPalette::Window)
            : QGuiApplication::palette().color(QPalette::Active, QPalette::Window));

    auto adapt = [&](const char *value) {
        const QColor color(value);

        return HumanQtChrome::adapt(color, reference, current);
    };

    QRectF r(tabOption->rect);

    // Human inactive tabs are recessed by one pixel
    // relative to the selected tab.
    if (!selected) {
        if (north)
            r.adjust(0, 1, 0, 0);
        else if (south)
            r.adjust(0, 0, 0, -1);
        else if (west)
            r.adjust(1, 0, 0, 0);
        else
            r.adjust(0, 0, -1, 0);
    }

    r.adjust(0.5, 0.5, -0.5, -0.5);

    if (r.isEmpty())
        return true;

    QPointF from;
    QPointF to;

    if (north) {
        from = r.topLeft();
        to = r.bottomLeft();
    } else if (south) {
        from = r.bottomLeft();
        to = r.topLeft();
    } else if (west) {
        from = r.topLeft();
        to = r.topRight();
    } else {
        from = r.topRight();
        to = r.topLeft();
    }

    QLinearGradient glaze(from, to);

    if (dialogNotebook) {
        // Extend the shape into the pane so only the exposed corners are rounded.
        auto shape = r;
        auto clip = tabOption->rect;
        const int seam = selected ? 0 : 1;
        if (north) {
            shape.adjust(0, 0, 0, 3);
            clip.adjust(0, 0, 0, -seam);
        } else if (south) {
            shape.adjust(0, -3, 0, 0);
            clip.adjust(0, seam, 0, 0);
        } else if (west) {
            shape.adjust(0, 0, 3, 0);
            clip.adjust(0, 0, -seam, 0);
        } else {
            shape.adjust(-3, 0, 0, 0);
            clip.adjust(seam, 0, 0, 0);
        }

        // Match the GTK2 tab shades relative to the current dialog background.
        glaze.setColorAt(0, adapt(selected ? "#F5F5F7" : "#E5E2DF"));
        glaze.setColorAt(0.12, adapt(selected ? "#F3F3F4" : "#DDD9D4"));
        glaze.setColorAt(1, selected ? tabOption->palette.color(QPalette::Window) : adapt("#D8D3CE"));

        painter->save();
        painter->setClipRect(clip, Qt::IntersectClip);
        painter->setRenderHint(QPainter::Antialiasing);
        painter->setBrush(glaze);
        painter->setPen(adapt(selected ? "#B3ABA2" : "#B7AFA6"));
        painter->drawRoundedRect(shape, 2, 2);
        painter->restore();
        return true;
    }

    const qreal midpoint =
        vertical ? 0.5000 : 0.5100;

    const qreal stops[] = {
        0.0,
        midpoint,
        midpoint + 0.0001,
        1.0
    };

    const char *inactive[] = {
        "#EAE8E7",
        "#E9E7E6",
        "#DEDCDA",
        "#D9D7D5"
    };

    const char *active[] = {
        "#FFFFFF",
        "#FDFDFD",
        "#F2F1F0",
        "#F8F7F7"
    };

    for (int i = 0; i < 4; ++i) {
        glaze.setColorAt(
            stops[i],
            adapt(selected ? active[i] : inactive[i])
        );
    }

    const QColor border =
        adapt(selected ? "#B0ADAA" : "#C3C0BD");

    const QColor paneBorder = adapt("#B0ADAA");

    painter->save();
    painter->setRenderHint(
        QPainter::Antialiasing, false
    );

    painter->fillRect(r, glaze);
    painter->setPen(QPen(border, 1));

    // Paint all edges except the selected tab's
    // adjoining content-pane edge.
    if (!(selected && south))
        painter->drawLine(
            r.topLeft(), r.topRight()
        );

    if (!(selected && north))
        painter->drawLine(
            r.bottomLeft(), r.bottomRight()
        );

    if (!(selected && east))
        painter->drawLine(
            r.topLeft(), r.bottomLeft()
        );

    if (!(selected && west))
        painter->drawLine(
            r.topRight(), r.bottomRight()
        );

    // Inactive tabs retain the notebook border
    // along their content-facing edge.
    if (!selected) {
        painter->setPen(QPen(paneBorder, 1));

        if (north)
            painter->drawLine(
                r.bottomLeft(), r.bottomRight()
            );
        else if (south)
            painter->drawLine(
                r.topLeft(), r.topRight()
            );
        else if (west)
            painter->drawLine(
                r.topRight(), r.bottomRight()
            );
        else
            painter->drawLine(
                r.topLeft(), r.bottomLeft()
            );
    }

    painter->restore();
    return true;
    }
}

void HumanRenderer::drawTabBarBase(QPainter *painter, const QStyleOptionTabBarBase *tab) const
{
    const QRect r = tab->rect;

    if (r.isEmpty())
    return;

    const QColor outline =
    HumanQtChrome::neutral(tab->palette, "#B0ADAA");

    const bool vertical =
    tab->shape == QTabBar::RoundedWest ||
    tab->shape == QTabBar::TriangularWest ||
    tab->shape == QTabBar::RoundedEast ||
    tab->shape == QTabBar::TriangularEast;

    painter->save();
    painter->setClipRect(r, Qt::IntersectClip);
    painter->setRenderHint(QPainter::Antialiasing, false);
    painter->setBrush(Qt::NoBrush);
    painter->setPen(QPen(outline, 1));

    // Keep the selected document tab connected to its pane.
    if (tab->documentMode && !tab->selectedTabRect.isEmpty()) {

    const QRect gap = vertical
        ? tab->selectedTabRect.adjusted(0, 1, 0, -1)
        : tab->selectedTabRect.adjusted(1, 0, -1, 0);

    if (!gap.isEmpty()) {
        painter->setClipRegion(
            QRegion(r).subtracted(QRegion(gap)),
            Qt::IntersectClip);
    }
    }

    switch (tab->shape) {
    case QTabBar::RoundedNorth:
    case QTabBar::TriangularNorth:
    painter->drawLine(r.bottomLeft(), r.bottomRight());
    break;

    case QTabBar::RoundedSouth:
    case QTabBar::TriangularSouth:
    painter->drawLine(r.topLeft(), r.topRight());
    break;

    case QTabBar::RoundedWest:
    case QTabBar::TriangularWest:
    painter->drawLine(r.topRight(), r.bottomRight());
    break;

    case QTabBar::RoundedEast:
    case QTabBar::TriangularEast:
    painter->drawLine(r.topLeft(), r.bottomLeft());
    break;

    default:
    break;
    }

    painter->restore();
    return;
}

void HumanRenderer::drawDialogNotebookFrame(QPainter *painter, const QPalette &palette, const QRect &rect, const QRect &gap) const
{
    const QRectF border = QRectF(rect).adjusted(0.5, 0.5, -0.5, -0.5);
    painter->save();
    painter->setRenderHint(QPainter::Antialiasing);
    painter->setClipRegion(QRegion(rect).subtracted(QRegion(gap)), Qt::IntersectClip);
    painter->setBrush(palette.color(QPalette::Window));
    painter->setPen(HumanQtChrome::neutral(palette, "#B3ABA2"));
    painter->drawRoundedRect(border, 2, 2);
    painter->setBrush(Qt::NoBrush);
    painter->setPen(HumanQtChrome::neutral(palette, "#EFEEED"));
    painter->drawRoundedRect(border.adjusted(1, 1, -1, -1), 1, 1);
    painter->restore();
}

QColor HumanRenderer::tabPaneBackground(const QPalette &palette) const
{
    return HumanQtChrome::neutral(palette, "#F8F7F7");
}

QColor HumanRenderer::tabPaneOutline(const QPalette &palette) const
{
    return HumanQtChrome::neutral(palette, "#B0ADAA");
}

void HumanRenderer::drawGroupBoxFrame(QPainter *painter, const QStyleOption *option) const
{
    // Human etched group-box frame.
    const auto &palette = option->palette;

    const QRectF outer =
        QRectF(option->rect).adjusted(
            0.5, 0.5, -1.5, -1.5
        );

    if (outer.width() <= 3 || outer.height() <= 3)
        return;

    painter->save();
    painter->setRenderHint(QPainter::Antialiasing, true);
    painter->setBrush(Qt::NoBrush);

    painter->setPen(QPen(
        HumanQtChrome::neutral(palette, "#F6F6F5"), 1
    ));

    painter->drawRoundedRect(
        outer.translated(1, 1), 2, 2
    );

    painter->setPen(QPen(
        HumanQtChrome::neutral(palette, "#C8C6C3"), 1
    ));

    painter->drawRoundedRect(outer, 2, 2);

    painter->restore();

}

void HumanRenderer::drawTooltipFrame(QPainter *painter, const QStyleOption *option) const
{
    const auto &palette = option->palette;
    const QColor background =
        palette.color(QPalette::ToolTipBase);

    // Human-blue: tooltip background #F5F5B5,
    // tooltip border #C0C04C.
    const QColor outline =
        qGray(background.rgb()) < 128
        ? KColorUtils::mix(
            background,
            palette.color(QPalette::ToolTipText),
            0.35)
        : HumanQtChrome::adapt(
            QColor("#C0C04C"),
            QColor("#F5F5B5"),
            background);

    const QRect r = option->rect;

    if (r.isEmpty())
        return;

    painter->save();
    painter->setClipRect(r, Qt::IntersectClip);
    painter->setRenderHint(QPainter::Antialiasing, false);

    painter->fillRect(r, background);
    painter->setPen(QPen(outline, 1));
    painter->setBrush(Qt::NoBrush);
    painter->drawRect(r.adjusted(0, 0, -1, -1));

    painter->restore();
}

void HumanRenderer::drawTabClose(QPainter *painter, const QStyleOption *option) const
{
    const QRect rect = option->rect;

    if (rect.isEmpty())
        return;

    QPalette palette = option->palette;

    if (!(option->state & QStyle::State_Enabled))
        palette.setCurrentColorGroup(QPalette::Disabled);

    const QColor outline =
        HumanQtChrome::neutral(palette, "#727271");

    const QColor fill =
        HumanQtChrome::neutral(palette, "#A6A6A5");

    // Reconstruct the compact outlined cross visible
    // in the original Human GTK2 notebook reference.
    const QPolygonF cross {
        QPointF(-4.5, -2.8),
        QPointF(-2.8, -4.5),
        QPointF( 0.0, -1.7),
        QPointF( 2.8, -4.5),
        QPointF( 4.5, -2.8),
        QPointF( 1.7,  0.0),
        QPointF( 4.5,  2.8),
        QPointF( 2.8,  4.5),
        QPointF( 0.0,  1.7),
        QPointF(-2.8,  4.5),
        QPointF(-4.5,  2.8),
        QPointF(-1.7,  0.0)
    };

    const qreal scale =
        qMin(10, qMin(rect.width(), rect.height())) / 10.0;

    painter->save();
    painter->setClipRect(rect, Qt::IntersectClip);
    painter->setRenderHint(QPainter::Antialiasing, true);
    painter->translate(QRectF(rect).center());
    painter->scale(scale, scale);
    painter->setPen(QPen(outline, 1.0, Qt::SolidLine,
                         Qt::SquareCap, Qt::MiterJoin));
    painter->setBrush(fill);
    painter->drawPolygon(cross);
    painter->restore();

}

void HumanRenderer::drawStatusBar(QPainter *painter, const QStyleOption *option) const
{
    const QRect rect = option->rect;

    painter->save();

    painter->setRenderHint(
        QPainter::Antialiasing, false
    );

    painter->setPen(
        HumanQtChrome::neutral(
            option->palette, "#C9C6C3"
        )
    );

    painter->drawLine(
        rect.topLeft(),
        rect.topRight()
    );

    painter->restore();

}

void HumanRenderer::drawRubberBand(QPainter *painter, const QStyleOption *option) const
{
    const QRect r = option->rect;

    if (r.isEmpty())
        return;

    QColor fill = option->palette.color(QPalette::Highlight);
    fill.setAlphaF(0.20);

    const QColor outline =
        HumanQtChrome::accent(option->palette, "#5681B7");

    painter->save();
    painter->setClipRect(r, Qt::IntersectClip);
    painter->setRenderHint(QPainter::Antialiasing, false);
    painter->fillRect(r, fill);
    painter->setBrush(Qt::NoBrush);
    painter->setPen(QPen(outline, 1));
    painter->drawRect(r.adjusted(0, 0, -1, -1));
    painter->restore();

}

void HumanRenderer::drawSplitter(QPainter *painter, const QStyleOption *option) const
{
    const QRect r = option->rect;
    if (r.isEmpty())
        return;

    const QPoint c = r.center();
    const bool horizontal = option->state.testFlag(QStyle::State_Horizontal);
    const QColor grip = HumanQtChrome::neutral(option->palette, "#BAB7B4");

    painter->save();
    painter->setClipRect(r, Qt::IntersectClip);
    painter->setRenderHint(QPainter::Antialiasing, false);
    painter->fillRect(r, option->palette.color(QPalette::Window));

    for (int offset : {-3, 0, 3}) {
        const QRect line = horizontal
            ? QRect(c.x() - 1, c.y() + offset, 4, 1)
            : QRect(c.x() + offset, c.y() - 1, 1, 4);
        painter->fillRect(line, grip);
    }

    painter->restore();
}

void HumanRenderer::drawPopupFrame(QPainter *painter, const QStyleOption *option) const
{
    const QRect r = option->rect;

    if (r.isEmpty())
        return;

    const QColor background =
        HumanQtChrome::neutral(
            option->palette, "#F3F2F2");

    const QColor outline =
        HumanQtChrome::neutral(
            option->palette, "#B0ADAA");

    painter->save();
    painter->setClipRect(r, Qt::IntersectClip);
    painter->setRenderHint(QPainter::Antialiasing, false);
    painter->fillRect(r, background);
    painter->setBrush(Qt::NoBrush);
    painter->setPen(QPen(outline, 1));
    painter->drawRect(r.adjusted(0, 0, -1, -1));
    painter->restore();

}

void HumanRenderer::drawMenuPanel(QPainter *painter, const QStyleOption *option) const
{
    const auto &palette = option->palette;
    painter->save();

    painter->setRenderHint(
        QPainter::Antialiasing, false
    );

    painter->setBrush(
        HumanQtChrome::neutral(palette, "#F3F2F2")
    );

    painter->setPen(
        HumanQtChrome::neutral(palette, "#B0ADAA")
    );

    painter->drawRect(
        option->rect.adjusted(0, 0, -1, -1)
    );

    painter->restore();
}

QColor HumanRenderer::popupBackground(const QPalette &palette) const
{
    return HumanQtChrome::neutral(palette, "#F3F2F2");
}

QColor HumanRenderer::popupOutline(const QPalette &palette) const
{
    return HumanQtChrome::neutral(palette, "#B0ADAA");
}
}
