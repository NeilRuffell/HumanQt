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


    const qreal factors[] = {1.02, 1.01, 0.96, 0.95};
    const qreal stops[] = {0.0, 0.49, 0.491, 1.0};

    for (int i = 0; i < 4; ++i) {
        const qreal factor = factors[i];

        QColor shade = factor >= 1.0
            ? base.lighter(qRound(factor * 100))
            : base.darker(qRound(100 / factor));

        if (sunken)
            shade = shade.darker(108);

        gradient.setColorAt(stops[i], shade);
    }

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
        : QColor(255, 255, 255, 75));

    bevel.setColorAt(1, sunken
        ? QColor(255, 255, 255, 100)
        : QColor(0, 0, 0, 12));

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

    QColor border = mix(button, text, 0.28);

    if (enabled && (focused || hovered))
        border = mix(border, accent, 0.65);

    switch (element) {

    case QStyle::PE_PanelLineEdit:
    case QStyle::PE_FrameLineEdit: {
        const auto *frame =
            qstyleoption_cast<const QStyleOptionFrame *>(option);

        if (frame && frame->lineWidth == 0)
            return false;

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

        QColor fill = (checked || partial)
            ? mix(base, accent, 0.40)
            : base;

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
            text, 1.5,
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

        gradient.setColorAt(0, mix(base, Qt::black, 0.18));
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
    const QColor border = mix(button, text, 0.28);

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

    case QStyle::CE_ProgressBarContents: {
        const auto *progress =
            qstyleoption_cast<const QStyleOptionProgressBar *>(option);

        if (!progress || progress->maximum <= progress->minimum)
            return false;

        if (progress->progress < progress->minimum)
            return true;

        const qreal fraction = qBound(
            0.0,
            (qreal(progress->progress) - progress->minimum)
                / (qreal(progress->maximum) - progress->minimum),
            1.0
        );

        QRectF r(progress->rect);
        r.adjust(1, 1, -1, -1);

        if (r.isEmpty() || fraction <= 0)
            return true;

        if (horizontal) {
            const qreal width = r.width() * fraction;

            const bool reverse =
                (progress->direction == Qt::RightToLeft)
                != progress->invertedAppearance;

            if (reverse)
                r.setLeft(r.right() - width);
            else
                r.setWidth(width);
        } else {
            const qreal height = r.height() * fraction;

            if (progress->invertedAppearance)
                r.setHeight(height);
            else
                r.setTop(r.bottom() - height);
        }

        if (r.width() > 1 && r.height() > 1) {
            raisedPanel(
                painter, r, accent,
                mix(accent, text, 0.30),
                false, !horizontal, 1.0
            );
        }

        return true;
    }


    case QStyle::CE_ScrollBarAddPage:
    case QStyle::CE_ScrollBarSubPage:
        // The continuous trough is painted by the
        // complex-control renderer.
        return true;

    case QStyle::CE_ScrollBarSlider: {
        QColor fill = hovered
            ? mix(button, accent, 0.15)
            : button;

        raisedPanel(
            painter, option->rect,
            fill, border, pressed, !horizontal, 2
        );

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
