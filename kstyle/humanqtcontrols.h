#pragma once

#include <QPainter>
#include <QLinearGradient>
#include <QStyleOption>
#include <QPalette>

namespace HumanQt
{

inline QColor mix(const QColor &a, const QColor &b, qreal amount)
{
    return QColor::fromRgbF(
        a.redF()   * (1 - amount) + b.redF()   * amount,
        a.greenF() * (1 - amount) + b.greenF() * amount,
        a.blueF()  * (1 - amount) + b.blueF()  * amount,
        a.alphaF() * (1 - amount) + b.alphaF() * amount
    );
}

inline void raisedPanel(
    QPainter *painter,
    const QRectF &rect,
    const QColor &base,
    const QColor &border,
    bool sunken = false,
    bool horizontal = false,
    qreal radius = 2.0)
{
    QRectF bounds = rect.adjusted(0.5, 0.5, -0.5, -0.5);

    if (bounds.width() <= 1 || bounds.height() <= 1)
        return;

    QLinearGradient gradient(
        bounds.topLeft(),
        horizontal ? bounds.topRight() : bounds.bottomLeft()
    );

    const QColor light = mix(base, Qt::white, 0.17);
    const QColor dark = mix(base, Qt::black, 0.13);

    gradient.setColorAt(0.0, sunken ? dark : light);
    gradient.setColorAt(0.45, base);
    gradient.setColorAt(1.0, sunken ? light : dark);

    painter->save();
    painter->setRenderHint(QPainter::Antialiasing, true);
    painter->setBrush(gradient);
    painter->setPen(QPen(border, 1));
    painter->drawRoundedRect(bounds, radius, radius);

    QLinearGradient bevel(
        bounds.topLeft(),
        horizontal ? bounds.topRight() : bounds.bottomLeft()
    );

    bevel.setColorAt(0, sunken
        ? QColor(0, 0, 0, 45)
        : QColor(255, 255, 255, 160));

    bevel.setColorAt(1, sunken
        ? QColor(255, 255, 255, 100)
        : QColor(0, 0, 0, 35));

    painter->setBrush(Qt::NoBrush);
    painter->setPen(QPen(QBrush(bevel), 1));

    painter->drawRoundedRect(
        bounds.adjusted(1, 1, -1, -1),
        qMax(0.0, radius - 1),
        qMax(0.0, radius - 1)
    );

    painter->restore();
}

inline bool drawPrimitive(
    QStyle::PrimitiveElement element,
    const QStyleOption *option,
    QPainter *painter)
{
    if (!option || !painter)
        return false;

    const auto &palette = option->palette;
    const auto state = option->state;

    const bool enabled = state & QStyle::State_Enabled;
    const bool focused = state & QStyle::State_HasFocus;
    const bool hovered = state & QStyle::State_MouseOver;
    const bool checked = state & QStyle::State_On;
    const bool partial = state & QStyle::State_NoChange;
    const bool sunken = state & QStyle::State_Sunken;

    const auto group = enabled
        ? palette.currentColorGroup()
        : QPalette::Disabled;

    const QColor base = palette.color(group, QPalette::Base);
    const QColor button = palette.color(group, QPalette::Button);
    const QColor text = palette.color(group, QPalette::Text);
    const QColor accent = palette.color(group, QPalette::Highlight);
    const QColor selectedText =
        palette.color(group, QPalette::HighlightedText);

    QColor border = mix(button, text, 0.45);

    if (enabled && (focused || hovered))
        border = mix(border, accent, 0.65);

    switch (element) {

    case QStyle::PE_PanelLineEdit:
    case QStyle::PE_FrameLineEdit: {
        QRectF r(option->rect);
        r.adjust(0.5, 0.5, -0.5, -0.5);

        painter->save();
        painter->setRenderHint(QPainter::Antialiasing, true);

        painter->setBrush(
            element == QStyle::PE_PanelLineEdit
                ? QBrush(base)
                : QBrush(Qt::NoBrush)
        );

        painter->setPen(QPen(border, 1));
        painter->drawRoundedRect(r, 2, 2);

        QRectF inner = r.adjusted(1, 1, -1, -1);

        painter->setBrush(Qt::NoBrush);
        painter->setPen(QPen(mix(base, Qt::black, 0.20), 1));

        painter->drawLine(inner.topLeft(), inner.topRight());
        painter->drawLine(inner.topLeft(), inner.bottomLeft());

        painter->setPen(QPen(mix(base, Qt::white, 0.45), 1));
        painter->drawLine(inner.bottomLeft(), inner.bottomRight());

        painter->restore();
        return true;
    }

    case QStyle::PE_IndicatorCheckBox: {
        QRectF r(option->rect);

        const qreal size = qMin(r.width(), r.height()) - 2;

        r = QRectF(
            r.center().x() - size / 2,
            r.center().y() - size / 2,
            size, size
        );

        QColor fill = (checked || partial) ? accent : base;

        if (hovered && enabled)
            fill = mix(fill, button, 0.12);

        raisedPanel(
            painter, r, fill, border,
            sunken || (!checked && !partial),
            false, 1.5
        );

        painter->save();
        painter->setRenderHint(QPainter::Antialiasing, true);
        painter->setPen(QPen(
            selectedText, 1.8,
            Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin
        ));

        if (partial) {
            painter->drawLine(
                QPointF(r.left() + r.width() * 0.24, r.center().y()),
                QPointF(r.right() - r.width() * 0.24, r.center().y())
            );
        } else if (checked) {
            QPolygonF mark;
            mark << QPointF(r.left() + r.width() * 0.23,
                            r.top() + r.height() * 0.50)
                 << QPointF(r.left() + r.width() * 0.43,
                            r.top() + r.height() * 0.72)
                 << QPointF(r.left() + r.width() * 0.79,
                            r.top() + r.height() * 0.27);

            painter->drawPolyline(mark);
        }

        painter->restore();
        return true;
    }

    case QStyle::PE_IndicatorRadioButton: {
        QRectF r(option->rect);

        const qreal size = qMin(r.width(), r.height()) - 3;

        r = QRectF(
            r.center().x() - size / 2,
            r.center().y() - size / 2,
            size, size
        );

        QLinearGradient gradient(r.topLeft(), r.bottomLeft());

        gradient.setColorAt(0, mix(base, Qt::black, 0.13));
        gradient.setColorAt(1, base);

        painter->save();
        painter->setRenderHint(QPainter::Antialiasing, true);
        painter->setPen(QPen(border, 1));
        painter->setBrush(gradient);
        painter->drawEllipse(r);

        if (checked) {
            QRectF dot = r.adjusted(
                size * 0.28, size * 0.28,
                -size * 0.28, -size * 0.28
            );

            painter->setBrush(accent);
            painter->setPen(QPen(mix(accent, text, 0.22), 1));
            painter->drawEllipse(dot);
        }

        painter->restore();
        return true;
    }

    default:
        return false;
    }
}

inline bool drawControl(
    QStyle::ControlElement element,
    const QStyleOption *option,
    QPainter *painter)
{
    if (!option || !painter)
        return false;

    const auto &palette = option->palette;

    const QColor base = palette.color(QPalette::Base);
    const QColor button = palette.color(QPalette::Button);
    const QColor text = palette.color(QPalette::ButtonText);
    const QColor accent = palette.color(QPalette::Highlight);
    const QColor border = mix(button, text, 0.40);

    const bool pressed = option->state & QStyle::State_Sunken;
    const bool hovered = option->state & QStyle::State_MouseOver;
    const bool horizontal = option->state & QStyle::State_Horizontal;

    switch (element) {

    case QStyle::CE_ProgressBarGroove:
        raisedPanel(
            painter, option->rect,
            mix(base, text, 0.09),
            border, true, false, 1
        );
        return true;

    case QStyle::CE_ProgressBarContents:
        // Retain Breeze's progress calculation and animation.
        return false;

    case QStyle::CE_ScrollBarSlider: {
        QColor fill = hovered
            ? mix(button, accent, 0.15)
            : button;

        raisedPanel(
            painter, option->rect,
            fill, border, pressed, !horizontal, 2
        );

        painter->save();
        painter->setPen(QPen(mix(fill, text, 0.30), 1));

        const QPoint center = option->rect.center();

        if (horizontal && option->rect.width() > 24) {
            for (int i = -3; i <= 3; i += 3)
                painter->drawLine(
                    center.x() + i, center.y() - 3,
                    center.x() + i, center.y() + 3
                );
        } else if (!horizontal && option->rect.height() > 24) {
            for (int i = -3; i <= 3; i += 3)
                painter->drawLine(
                    center.x() - 3, center.y() + i,
                    center.x() + 3, center.y() + i
                );
        }

        painter->restore();
        return true;
    }

    case QStyle::CE_ScrollBarAddLine:
    case QStyle::CE_ScrollBarSubLine: {
        if (option->rect.isEmpty())
            return true;

        raisedPanel(
            painter, option->rect,
            button, border, pressed, !horizontal, 1
        );

        bool forward = element == QStyle::CE_ScrollBarAddLine;

        if (horizontal && option->direction == Qt::RightToLeft)
            forward = !forward;

        const QPointF c = QRectF(option->rect).center();
        QPolygonF arrow;

        if (horizontal) {
            const qreal d = forward ? 1 : -1;

            arrow << c + QPointF(-3*d, -4)
                  << c + QPointF( 3*d,  0)
                  << c + QPointF(-3*d,  4);
        } else {
            const qreal d = forward ? 1 : -1;

            arrow << c + QPointF(-4, -3*d)
                  << c + QPointF( 0,  3*d)
                  << c + QPointF( 4, -3*d);
        }

        painter->save();
        painter->setPen(Qt::NoPen);
        painter->setBrush(text);
        painter->drawPolygon(arrow);
        painter->restore();
        return true;
    }

    default:
        return false;
    }
}

}
