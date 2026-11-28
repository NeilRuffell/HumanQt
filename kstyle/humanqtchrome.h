// SPDX-License-Identifier: GPL-3.0-or-later
// Human-blue stylesheet references:
// Fabrice Creuzot (luigifab), human-theme.
#pragma once

#include <QPainter>
#include <QLinearGradient>
#include <QPalette>
#include <QStyleOption>
#include <QPolygonF>
#include <QWidget>

namespace HumanQtChrome {

inline QColor adapt(
    const QColor &source,
    const QColor &reference,
    const QColor &current)
{
    // Dark Human palettes reverse neutral shade offsets
    // to preserve contrast instead of clipping to black.
    const bool darkNeutral =
        reference == QColor("#EDECEB")
        && qGray(current.rgb()) < 128;

    const int direction = darkNeutral ? -1 : 1;

    return QColor(
        qBound(0, current.red() + direction *
            (source.red() - reference.red()), 255),
        qBound(0, current.green() + direction *
            (source.green() - reference.green()), 255),
        qBound(0, current.blue() + direction *
            (source.blue() - reference.blue()), 255)
    );
}

inline QColor neutral(const QPalette &p, const char *hex)
{
    return adapt(
        QColor(hex),
        QColor("#EDECEB"),
        p.color(QPalette::Window)
    );
}

inline QColor accent(const QPalette &p, const char *hex)
{
    return adapt(
        QColor(hex),
        QColor("#86ABD9"),
        p.color(QPalette::Highlight)
    );
}

inline void bar(
    QPainter *p,
    const QStyleOption *o,
    const QWidget *w,
    bool toolbar,
    bool horizontal)
{
    const QRect r = w ? w->rect() : o->rect;

    if (r.isEmpty())
        return;

    p->save();
    p->setClipRect(o->rect, Qt::IntersectClip);

    QLinearGradient g(
        r.topLeft(),
        horizontal ? r.bottomLeft() : r.topRight()
    );

    g.setColorAt(0, neutral(o->palette, "#EDECEB"));
    g.setColorAt(
        1,
        neutral(
            o->palette,
            toolbar ? "#E2E0DF" : "#E2E1DF"
        )
    );

    p->fillRect(r, g);
    p->setRenderHint(QPainter::Antialiasing, false);

    if (toolbar) {
        p->setPen(neutral(o->palette, "#FAFAFA"));
        p->drawLine(
            r.topLeft(),
            horizontal ? r.topRight() : r.bottomLeft()
        );
    }

    p->setPen(neutral(o->palette, "#C9C6C3"));

    p->drawLine(
        horizontal ? r.bottomLeft() : r.topRight(),
        r.bottomRight()
    );

    p->restore();
}

inline void menuSelection(
    QPainter *p,
    const QStyleOption *o,
    bool menuBar)
{
    QRectF r = QRectF(o->rect).adjusted(
        0.5, 0.5, -0.5, -0.5
    );

    if (r.isEmpty())
        return;

    QLinearGradient g(r.topLeft(), r.bottomLeft());

    g.setColorAt(0, accent(o->palette, "#90B3DE"));
    g.setColorAt(0.5, accent(o->palette, "#7DA4D4"));
    g.setColorAt(0.5001, accent(o->palette, "#7DA4D4"));
    g.setColorAt(1, accent(o->palette, "#7EA4D4"));

    p->save();
    p->setRenderHint(QPainter::Antialiasing, true);
    p->setBrush(g);
    p->setPen(QPen(accent(o->palette, "#5681B7"), 1));
    p->drawRoundedRect(r, 2, 2);

    if (menuBar) {
        p->setPen(QPen(accent(o->palette, "#7EA4D4"), 1));
        p->drawLine(r.bottomLeft(), r.bottomRight());
    }

    p->restore();
}

inline void menuMark(
    QPainter *p,
    const QRect &r,
    const QPalette &pal,
    bool exclusive,
    bool enabled,
    bool selected)
{
    if (r.isEmpty())
        return;

    const QColor color = !enabled
        ? pal.color(QPalette::Disabled, QPalette::Text)
        : pal.color(
            selected
                ? QPalette::HighlightedText
                : QPalette::Text
        );

    p->save();
    p->setRenderHint(QPainter::Antialiasing, true);
    p->translate(QRectF(r).center());

    const qreal size = qMin(r.width(), r.height());

    p->scale(size / 16.0, size / 16.0);
    p->translate(-8, -8);
    p->setPen(Qt::NoPen);
    p->setBrush(color);

    if (exclusive) {
        p->drawEllipse(QPointF(8, 8), 3, 3);
    } else {
        QPolygonF mark;

        mark << QPointF(2.3, 8.65)
             << QPointF(5.585, 12.65)
             << QPointF(7.095, 12.65)
             << QPointF(13.7, 3.7)
             << QPointF(13.35, 3.35)
             << QPointF(6.35, 10.35)
             << QPointF(3.38, 7.38);

        p->drawPolygon(mark);
    }

    p->restore();
}

}
