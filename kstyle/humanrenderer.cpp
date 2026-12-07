// SPDX-License-Identifier: GPL-3.0-or-later
#include "humanrenderer.h"
#include "humanqtcontrols.h"
#include "humanqtchrome.h"
#include "humanqtinputs.h"

#include <QGuiApplication>
#include <KColorUtils>
#include <QRegion>
#include <QTabBar>
#include <QFrame>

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

void HumanRenderer::drawSliderFocus(QPainter *painter, const QRect &rect, const QPalette &palette) const
{
    const QRectF focus =
        QRectF(rect).adjusted(0.5, 0.5, -0.5, -0.5);

    if (!focus.isEmpty()) {
        QColor background =
            HumanQtChrome::accent(palette, "#CADDF4");

        background.setAlphaF(0.18);

        painter->save();
        painter->setClipRect(rect, Qt::IntersectClip);
        painter->setRenderHint(QPainter::Antialiasing, true);
        painter->setPen(QPen(palette.color(QPalette::Highlight), 1));
        painter->setBrush(background);
        painter->drawRoundedRect(focus, 3, 3);
        painter->restore();
    }
}

void HumanRenderer::drawSlider(QPainter *painter, const QStyleOptionSlider *sliderOption, const QRect &grooveRect, const QRect &handleRect) const
{
    const auto &palette = sliderOption->palette;
    const bool enabled = sliderOption->state & QStyle::State_Enabled;
    const bool horizontal = sliderOption->orientation == Qt::Horizontal;

    // Human-blue slider rendering.
    // Reference: Human-blue/qt6/qt.qss and gtk-2.0/gtkrc.

    const QColor referenceWindow("#EDECEB");
    const QColor referenceAccent("#86ABD9");

    const QColor currentWindow =
        palette.color(QPalette::Window);

    const QColor currentAccent =
        palette.color(QPalette::Highlight);

    auto adapt = [](const QColor &source,
                    const QColor &reference,
                    const QColor &current) {

        return HumanQtChrome::adapt(source, reference, current);
    };

    auto neutral = [&](const char *color) {
        return adapt(
            QColor(color),
            referenceWindow,
            currentWindow
        );
    };

    auto selected = [&](const char *color) {
        return adapt(
            QColor(color),
            referenceAccent,
            currentAccent
        );
    };

    const qreal stops[] = {
        0.0, 0.49, 0.4901, 1.0
    };

    painter->save();
    painter->setRenderHint(
        QPainter::Antialiasing, true
    );

    // Original Human slider trough.
    if (sliderOption->subControls & QStyle::SC_SliderGroove) {

        const QRectF groove =
            QRectF(grooveRect).adjusted(
                0.5, 0.5, -0.5, -0.5
            );

        if (!groove.isEmpty()) {

            painter->setPen(
                QPen(neutral("#B1ADAA"), 1)
            );

            painter->setBrush(
                neutral("#D2D0CE")
            );

            painter->drawRoundedRect(groove, 2, 2);

            // Preserve Breeze's direction and
            // inversion semantics.
            if (enabled &&
                sliderOption->maximum >
                    sliderOption->minimum &&
                sliderOption->sliderPosition >
                    sliderOption->minimum) {

                QRectF fill = groove;

                bool reverse = sliderOption->upsideDown;

                if (horizontal &&
                    sliderOption->direction == Qt::RightToLeft) {
                    reverse = !reverse;
                }

                const QPointF center =
                    QRectF(handleRect).center();

                if (horizontal) {
                    if (reverse)
                        fill.setLeft(center.x());
                    else
                        fill.setRight(center.x());
                } else {
                    if (reverse)
                        fill.setTop(center.y());
                    else
                        fill.setBottom(center.y());
                }

                fill = fill.intersected(groove);

                if (!fill.isEmpty()) {

                    QPainterPath clip;
                    clip.addRoundedRect(groove, 2, 2);

                    painter->save();

                    painter->setClipPath(
                        clip, Qt::IntersectClip
                    );

                    QLinearGradient glaze(
                        fill.topLeft(),
                        horizontal
                            ? fill.bottomLeft()
                            : fill.topRight()
                    );

                    const char *colors[] = {
                        "#8FB2DE",
                        "#83A9D7",
                        "#6D96C9",
                        "#638DC1"
                    };

                    for (int i = 0; i < 4; ++i) {
                        QColor color = selected(colors[i]);
                        color.setAlphaF(0.80);
                        glaze.setColorAt(stops[i], color);
                    }

                    painter->setBrush(glaze);
                    painter->setPen(
                        QPen(selected("#5883B8"), 1)
                    );

                    painter->drawRoundedRect(fill, 2, 2);
                    painter->restore();
                }
            }
        }
    }

    // Original Human rectangular scale handle.
    if (sliderOption->subControls & QStyle::SC_SliderHandle) {

        const QRectF handle =
            QRectF(handleRect).adjusted(
                0.5, 0.5, -0.5, -0.5
            );

        if (!handle.isEmpty()) {

            QLinearGradient glaze(
                handle.topLeft(),
                horizontal
                    ? handle.bottomLeft()
                    : handle.topRight()
            );

            const char *colors[] = {
                "#F8F8F7",
                "#F4F3F2",
                "#E2E0DF",
                "#DBD9D7"
            };

            for (int i = 0; i < 4; ++i) {
                glaze.setColorAt(
                    stops[i],
                    neutral(colors[i])
                );
            }

            painter->setBrush(glaze);
            painter->setPen(
                QPen(neutral("#B1ADAA"), 1)
            );

            painter->drawRoundedRect(handle, 2, 2);
        }
    }

    painter->restore();

}

QColor HumanRenderer::verticalSliderTickColor(const QPalette &palette) const
{
    return HumanQtChrome::neutral(palette, "#CECCCA");
}

void HumanRenderer::drawDialGroove(QPainter *painter, const QRectF &groove, const QPalette &palette, qreal thickness, qreal first, qreal last, qreal current, bool enabled) const
{
    auto arc = [&](qreal end, const QColor &color,
                   qreal width) {
        painter->setBrush(Qt::NoBrush);
        painter->setPen(QPen(color, width,
            Qt::SolidLine, Qt::FlatCap));

        painter->drawArc(
            groove,
            qRound(first * 2880 / 3.14159265358979323846),
            qRound((end - first) * 2880 / 3.14159265358979323846));
    };

    if (!groove.isEmpty()) {
        arc(last, HumanQtChrome::neutral(
            palette, "#B1ADAA"), thickness);

        arc(last, HumanQtChrome::neutral(
            palette, "#D2D0CE"), qMax(1.0, thickness - 2));

        if (enabled) {
            arc(current, HumanQtChrome::accent(
                palette, "#5883B8"), thickness);

            arc(current, HumanQtChrome::accent(
                palette, "#83A9D7"),
                qMax(1.0, thickness - 2));
        }
    }
}

void HumanRenderer::drawScrollBarTrough(QPainter *painter, const QStyleOption *option) const
{
    const QColor referenceWindow("#EDECEB");

    const QColor currentWindow =
        option->palette.color(QPalette::Window);

    auto adapt = [&](const char *value) {

        const QColor source(value);

        return HumanQtChrome::adapt(source, referenceWindow, currentWindow);
    };

    QRectF r(option->rect);
    r.adjust(0.5, 0.5, -0.5, -0.5);

    painter->save();
    painter->setRenderHint(
        QPainter::Antialiasing, true
    );

    painter->setBrush(adapt("#F3F2F1"));
    painter->setPen(
        QPen(adapt("#C4C2BF"), 1)
    );

    painter->drawRoundedRect(r, 2, 2);
    painter->restore();
}

void HumanRenderer::drawToolBoxTab(QPainter *painter, const QRect &rect, const QPalette &palette, bool selected) const
{
    // Human toolbox header.
    const QColor outline = selected
        ? HumanQtChrome::accent(palette, "#5681B7")
        : HumanQtChrome::neutral(palette, "#B0ADAA");

    QLinearGradient gradient(rect.topLeft(), rect.bottomLeft());

    gradient.setColorAt(0,
        HumanQtChrome::neutral(palette,
            selected ? "#D1CFCD" : "#F1F0F0"));

    gradient.setColorAt(0.49,
        HumanQtChrome::neutral(palette,
            selected ? "#D8D6D5" : "#F2F2F2"));

    gradient.setColorAt(0.4901,
        HumanQtChrome::neutral(palette,
            selected ? "#D1CFCD" : "#E9E8E6"));

    gradient.setColorAt(1,
        HumanQtChrome::neutral(palette,
            selected ? "#C8C6C3" : "#E2E0DF"));

    painter->save();
    painter->setClipRect(rect, Qt::IntersectClip);
    painter->setRenderHint(QPainter::Antialiasing, false);

    painter->fillRect(rect, gradient);
    painter->setBrush(Qt::NoBrush);
    painter->setPen(QPen(outline, 1));
    painter->drawRect(rect.adjusted(0, 0, -1, -1));

    painter->restore();

}

void HumanRenderer::drawSizeGrip(QPainter *painter, const QStyleOption *option) const
{
    // HumanQt etched resize grip.
    if (!option || !painter)
        return;

    const QRect r = option->rect;

    const auto *grip =
        qstyleoption_cast<const QStyleOptionSizeGrip *>(option);

    const Qt::Corner corner = grip
        ? grip->corner
        : option->direction == Qt::RightToLeft
            ? Qt::BottomLeftCorner
            : Qt::BottomRightCorner;

    const bool left =
        corner == Qt::BottomLeftCorner ||
        corner == Qt::TopLeftCorner;

    const bool top =
        corner == Qt::TopLeftCorner ||
        corner == Qt::TopRightCorner;

    const QColor shadow =
        HumanQtChrome::neutral(
            option->palette, "#B0ADAA");

    const QColor light =
        HumanQtChrome::neutral(
            option->palette, "#FFFFFF");

    painter->save();
    painter->setClipRect(r, Qt::IntersectClip);
    painter->setRenderHint(
        QPainter::Antialiasing, false);

    for (int row = 0; row < 4; ++row) {
        for (int col = 0; col < 4 - row; ++col) {
            const int dx = 3 + col * 3;
            const int dy = 3 + row * 3;

            const int x = left
                ? r.left() + dx
                : r.right() - dx;

            const int y = top
                ? r.top() + dy
                : r.bottom() - dy;

            painter->setPen(shadow);
            painter->drawPoint(x, y);

            painter->setPen(light);
            painter->drawPoint(
                x + (left ? -1 : 1),
                y + (top ? -1 : 1));
        }
    }

    painter->restore();
}

void HumanRenderer::drawToolbarSeparator(QPainter *painter, const QStyleOption *option, bool humanToolbar) const
{
    const QRect r = option->rect;

    const bool vertical =
        option->state & QStyle::State_Horizontal;

    QColor dark = HumanQtChrome::neutral(
        option->palette, "#AFACA9"
    );

    QColor light = HumanQtChrome::neutral(
        option->palette, "#FFFFFF"
    );

    dark.setAlphaF(0.50);
    light.setAlphaF(0.50);

    painter->save();

    painter->setRenderHint(
        QPainter::Antialiasing, false
    );

    const int margin = humanToolbar ? 6 : 0;

    if (vertical && r.height() > 2 * margin + 1) {
        const int x = r.center().x();

        painter->setPen(dark);
        painter->drawLine(
            x, r.top() + margin,
            x, r.bottom() - margin - (humanToolbar ? 1 : 0)
        );

        painter->setPen(light);
        painter->drawLine(
            x + 1, r.top() + margin,
            x + 1, r.bottom() - margin - (humanToolbar ? 1 : 0)
        );

    } else if (!vertical && r.width() > 2 * margin + 1) {
        const int y = r.center().y();

        painter->setPen(dark);
        painter->drawLine(
            r.left() + margin, y,
            r.right() - margin - (humanToolbar ? 1 : 0), y
        );

        painter->setPen(light);
        painter->drawLine(
            r.left() + margin, y + 1,
            r.right() - margin - (humanToolbar ? 1 : 0), y + 1
        );
    }

    painter->restore();
}

void HumanRenderer::drawMenuSeparator(QPainter *painter, const QRect &contentsRect, const QPalette &palette) const
{
    painter->save();

    QColor dark =
        HumanQtChrome::neutral(palette, "#B9B6B3");

    QColor light =
        HumanQtChrome::neutral(palette, "#FFFFFF");

    dark.setAlphaF(0.50);
    light.setAlphaF(0.50);

    const int y = contentsRect.top() + 4;

    painter->setPen(dark);
    painter->drawLine(
        contentsRect.left(), y,
        contentsRect.right(), y
    );

    painter->setPen(light);
    painter->drawLine(
        contentsRect.left(), y + 1,
        contentsRect.right(), y + 1
    );

    painter->restore();
}

void HumanRenderer::drawShapedFrame(QPainter *painter, const QStyleOptionFrame *option) const
{
    const bool sunken = option->state & QStyle::State_Sunken;
    const bool etched = option->frameShape == QFrame::Box;

    const QRectF outer =
        QRectF(option->rect).adjusted(
            0.5, 0.5, -0.5, -0.5);

    const QRectF inner =
        outer.adjusted(1, 1, -1, -1);

    if (inner.width() < 3 || inner.height() < 3)
        return;

    const auto color = [&](const char *hex) {
        return HumanQtChrome::neutral(option->palette, hex);
    };

    // Colours measured from the Human-blue GTK2 reference.
    const QColor outline = color("#BAB7B4");
    const QColor shadow = color("#E4E2E1");
    const QColor light = color("#F6F6F5");
    const QColor etchedDark = color("#C8C6C3");

    painter->save();
    painter->setClipRect(option->rect, Qt::IntersectClip);
    painter->setRenderHint(QPainter::Antialiasing, true);
    painter->setBrush(Qt::NoBrush);

    if (etched) {

        painter->setPen(QPen(
            sunken ? etchedDark : light, 1));

        painter->drawRoundedRect(outer, 2, 2);

        painter->setPen(QPen(
            sunken ? light : etchedDark, 1));

        painter->drawRoundedRect(inner, 1, 1);

    } else {

        painter->setPen(QPen(outline, 1));
        painter->drawRoundedRect(outer, 2, 2);

        painter->setPen(QPen(
            sunken ? shadow : light, 1));

        painter->drawLine(
            inner.topLeft(), inner.topRight());

        painter->drawLine(
            inner.topLeft(), inner.bottomLeft());

        painter->setPen(QPen(
            sunken ? light : shadow, 1));

        painter->drawLine(
            inner.bottomLeft(), inner.bottomRight());

        painter->drawLine(
            inner.topRight(), inner.bottomRight());
    }

    painter->restore();
}

void HumanRenderer::drawToolbarButton(QPainter *painter, const QStyleOption *option) const
{
    const bool enabled =
        option->state & QStyle::State_Enabled;

    const bool pressed =
        enabled &&
        (option->state & (QStyle::State_On | QStyle::State_Sunken));

    const bool mouseOver =
        enabled &&
        (option->state & QStyle::State_MouseOver);

    const bool keyboardFocus =
        enabled &&
        (option->state & QStyle::State_HasFocus) &&
        (option->state & QStyle::State_KeyboardFocusChange);

    const QRectF r = QRectF(option->rect)
        .adjusted(0.5, 0.5, -0.5, -0.5);

    const auto &palette = option->palette;

    if (!r.isEmpty() &&
        (pressed || mouseOver || keyboardFocus)) {

        const char *hoverColors[] = {
            "#FFFFFF",
            "#F8F8F7",
            "#E4E3E1",
            "#DDDBDA"
        };

        const char *activeColors[] = {
            "#D4D2D0",
            "#C4C2BF",
            "#B6B3B0",
            "#C0BDBA"
        };

        const qreal activeOpacity[] = {
            0.78, 0.80, 0.80, 0.79
        };

        const qreal middle =
            pressed ? 0.49 : 0.50;

        const qreal stops[] = {
            0, middle, middle + 0.0001, 1
        };

        QLinearGradient glaze(
            r.topLeft(),
            r.bottomLeft()
        );

        for (int i = 0; i < 4; ++i) {
            QColor color = HumanQtChrome::neutral(
                palette,
                pressed
                    ? activeColors[i]
                    : hoverColors[i]
            );

            color.setAlphaF(
                pressed
                    ? activeOpacity[i]
                    : 0.80
            );

            glaze.setColorAt(stops[i], color);
        }

        QColor border = HumanQtChrome::neutral(
            palette, "#A7A4A0"
        );

        if (keyboardFocus)
            border = palette.color(QPalette::Highlight);

        painter->save();

        painter->setRenderHint(
            QPainter::Antialiasing, true
        );

        painter->setPen(QPen(border, 1));

        if (pressed || mouseOver)
            painter->setBrush(glaze);
        else
            painter->setBrush(Qt::NoBrush);

        painter->drawRoundedRect(r, 3, 3);

        painter->restore();
    }
}

void HumanRenderer::drawSpinStepper(QPainter *painter, const QRect &panel, const QPalette &palette, bool hover, Qt::LayoutDirection direction) const
{
    QColor fill = HumanQtInputs::neutral(
        palette, "#EDECEB"
    );

    if (hover) {
        fill = KColorUtils::mix(
            fill,
            HumanQtInputs::neutral(
                palette, "#F8F8F7"
            ),
            0.80
        );
    }

    painter->fillRect(panel, fill);

    painter->setPen(
        HumanQtInputs::neutral(
            palette, "#A7A4A0"
        )
    );

    // Original Human integrated column:
    // no heavy divider between the two steppers.
    if (direction == Qt::RightToLeft) {
        painter->drawLine(
            panel.topRight(),
            panel.bottomRight()
        );
    } else {
        painter->drawLine(
            panel.topLeft(),
            panel.bottomLeft()
        );
    }
}

QColor HumanRenderer::frameOutline(const QPalette &palette) const
{
    return HumanQtChrome::neutral(palette, "#B0ADAA");
}

QColor HumanRenderer::focusedFrameOutline(const QPalette &palette) const
{
    return HumanQtChrome::accent(palette, "#5681B7");
}

QColor HumanRenderer::sidePanelOutline(const QPalette &palette) const
{
    return HumanQtChrome::neutral(palette, "#C8C6C3");
}

QColor HumanRenderer::entryOutline(const QPalette &palette) const
{
    return HumanQtChrome::neutral(palette, "#85827E");
}

QColor HumanRenderer::itemColumnSeparator(const QPalette &palette) const
{
    return HumanQtChrome::neutral(palette, "#9F9F9F");
}

QColor HumanRenderer::splitButtonSeparator(const QPalette &palette) const
{
    return HumanQtChrome::neutral(palette, "#A7A4A0");
}

QColor HumanRenderer::entryOutline(const QPalette &palette, bool enabled) const
{
    return HumanQtChrome::neutral(palette, enabled ? "#85827E" : "#BAB7B4");
}
}
