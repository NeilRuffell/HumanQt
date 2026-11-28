#pragma once

#include "humanqtchrome.h"

#include <QPainter>
#include <QPainterPath>
#include <QLinearGradient>
#include <QStyleOption>
#include <QPalette>
#include "breezemetrics.h"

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
    QPainter *painter,
    bool embeddedRadio = false)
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

        const QColor referenceWindow("#EDECEB");
        const QColor currentWindow =
            palette.color(QPalette::Window);

        auto neutral = [&](const char *value) {
            const QColor c(value);

            return HumanQtChrome::adapt(c, referenceWindow, currentWindow);
        };

        const QRectF r = QRectF(option->rect)
            .adjusted(0.5, 0.5, -0.5, -0.5);

        if (r.width() <= 2 || r.height() <= 2)
            return true;

        QColor entryBorder = neutral(
            enabled ? "#85827E" : "#BAB7B4"
        );

        if (enabled && focused)
            entryBorder = accent;

        const QColor entryBackground = enabled
            ? base
            : currentWindow;

        painter->save();

        painter->setRenderHint(
            QPainter::Antialiasing, true
        );

        painter->setPen(QPen(entryBorder, 1));

        if (element == QStyle::PE_PanelLineEdit)
            painter->setBrush(entryBackground);
        else
            painter->setBrush(Qt::NoBrush);

        painter->drawRoundedRect(r, 2, 2);

        // The subtle inner top edge visible
        // in the Human GTK2 reference.
        const QColor shadow = neutral(
            enabled ? "#EBEBEA" : "#EAE9E8"
        );

        painter->setPen(QPen(shadow, 1));

        painter->drawLine(
            QPointF(r.left() + 2, r.top() + 1),
            QPointF(r.right() - 2, r.top() + 1)
        );

        painter->restore();

        return true;
    }


    case QStyle::PE_IndicatorCheckBox:
    case QStyle::PE_IndicatorItemViewItemCheck:
    case QStyle::PE_IndicatorRadioButton: {

        const bool radio =
            element == QStyle::PE_IndicatorRadioButton;

        const bool itemView =
            element == QStyle::PE_IndicatorItemViewItemCheck
            || (radio && embeddedRadio);

        const bool selected = checked || partial;

        const QColor referenceWindow("#EDECEB");
        const QColor referenceAccent("#86ABD9");

        const QColor currentWindow =
            palette.color(QPalette::Window);

        const QColor currentAccent =
            palette.color(QPalette::Highlight);

        auto adapt = [](const QColor &c,
                        const QColor &reference,
                        const QColor &current) {

            return HumanQtChrome::adapt(c, reference, current);
        };

        auto neutral = [&](const char *value) {
            return adapt(
                QColor(value),
                referenceWindow,
                currentWindow
            );
        };

        auto selection = [&](const char *value) {
            return adapt(
                QColor(value),
                referenceAccent,
                currentAccent
            );
        };

        const QRectF r(option->rect);

        if (r.width() <= 2 || r.height() <= 2)
            return true;

        const qreal scale =
            qMin(r.width(), r.height()) / 14.0;

        // Human GTK2 screenshot:
        // standalone indicators remain neutral.
        QColor indicatorBorder = neutral(
            enabled
                ? (selected ? "#B0B0AF" : "#A8A5A2")
                : "#C8C6C3"
        );

        QColor fill = enabled
            ? base
            : currentWindow;

        QColor mark = enabled
            ? text
            : neutral("#C8C6C3");

        // Table indicators use Human-blue
        // selection colours.
        if (itemView && selected && enabled) {
            indicatorBorder = selection("#5883B8");
            fill = selection("#86ABD9");
        }

        if (sunken && enabled)
            fill = neutral("#E7E6E5");

        if (itemView && enabled &&
            (state & QStyle::State_Selected)) {
            mark = selectedText;
        }

        painter->save();

        painter->setRenderHint(
            QPainter::Antialiasing, true
        );

        painter->translate(r.center());
        painter->scale(scale, scale);
        painter->translate(-8, -8);

        // Outer relief sampled from the screenshot.
        QLinearGradient relief(0, 1, 0, 15);

        relief.setColorAt(
            0, neutral("#E4E2E1")
        );

        relief.setColorAt(
            1, neutral("#F4F4F3")
        );

        painter->setPen(Qt::NoPen);
        painter->setBrush(relief);

        if (radio)
            painter->drawEllipse(
                QPointF(8, 8), 7, 7
            );
        else
            painter->drawRoundedRect(
                QRectF(1, 1, 14, 14), 3, 3
            );

        // Original Human indicator geometry.
        painter->setBrush(indicatorBorder);

        if (radio)
            painter->drawEllipse(
                QPointF(8, 8), 6, 6
            );
        else
            painter->drawRoundedRect(
                QRectF(2, 2, 12, 12), 2, 2
            );

        painter->setBrush(fill);

        if (radio)
            painter->drawEllipse(
                QPointF(8, 8), 5, 5
            );
        else
            painter->drawRoundedRect(
                QRectF(3, 3, 10, 10), 2, 2
            );

        if (partial) {

            // Human checkbox-mixed.svg /
            // radio-mixed.svg mark geometry.
            painter->setBrush(mark);
            painter->drawRect(
                QRectF(5, 7, 6, 2)
            );

        } else if (checked && radio) {

            // Original Human radio-checked.svg.
            painter->setBrush(mark);

            painter->drawEllipse(
                QPointF(8, 8), 2, 2
            );

        } else if (checked) {

            // Exact polygon coordinates from
            // Human checkbox-checked.svg.
            QPolygonF outline;

            outline
                << QPointF(2.65, 8)
                << QPointF(6.75, 13)
                << QPointF(9.25, 13)
                << QPointF(16, 2.95)
                << QPointF(15, 1.9)
                << QPointF(8, 8.29)
                << QPointF(4.97, 5.25);

            painter->setBrush(fill);
            painter->drawPolygon(outline);

            QPolygonF checkmark;

            checkmark
                << QPointF(3.95, 8)
                << QPointF(7.235, 12)
                << QPointF(8.745, 12)
                << QPointF(15.35, 3.05)
                << QPointF(15, 2.7)
                << QPointF(8, 9.7)
                << QPointF(5.03, 6.73);

            painter->setBrush(mark);
            painter->drawPolygon(checkmark);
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
    QPainter *painter,
    bool embeddedProgress = false)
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


    case QStyle::CE_ProgressBarGroove: {
        // Human-blue qt6/qt.qss:
        // trough: #D2D0CE
        // border: #B1ADAA
        // radius: 2px

        const QColor referenceWindow("#EDECEB");
        const QColor currentWindow =
            palette.color(QPalette::Window);

        auto adapt = [&](const QColor &source) {
            return HumanQtChrome::adapt(source, referenceWindow, currentWindow);
        };

        QRectF r = QRectF(option->rect)
            .adjusted(0.5, 0.5, -0.5, -0.5);

        painter->save();
        painter->setRenderHint(QPainter::Antialiasing, true);
        painter->setBrush(adapt(QColor(
            embeddedProgress ? "#EDECEB" : "#D2D0CE"
        )));

        painter->setPen(QPen(adapt(QColor(
            embeddedProgress ? "#A9A5A2" : "#B1ADAA"
        )), 1));

        if (embeddedProgress)
            painter->drawRect(r);
        else
            painter->drawRoundedRect(r, 2, 2);
        painter->restore();

        return true;
    }

    case QStyle::CE_ProgressBarContents: {
        const auto *progress =
            qstyleoption_cast<const QStyleOptionProgressBar *>(
                option
            );

        if (!progress)
            return false;

        const bool busy =
            progress->minimum == 0 && progress->maximum == 0;

        if (!busy && progress->maximum <= progress->minimum)
            return false;

        if (!busy && progress->progress <= progress->minimum)
            return true;

        // Breeze has already calculated the filled rectangle.
        const QRectF r(progress->rect);

        if (r.width() <= 1 || r.height() <= 1)
            return true;

        // Original Human-blue selected background colour.
        const QColor referenceAccent("#86ABD9");

        const bool darkDisabled =
            !(option->state & QStyle::State_Enabled)
            && qGray(palette.color(QPalette::Window).rgb()) < 128;

        const QColor neutralTrough = HumanQtChrome::neutral(
            palette, "#D2D0CE");

        const QColor disabledFill = mix(
            neutralTrough,
            palette.color(QPalette::Active, QPalette::Text),
            0.32
        );

        auto adapt = [&](const QColor &source) {

            if (darkDisabled) {
                const int delta = qRound(
                    (qGray(source.rgb()) -
                     qGray(referenceAccent.rgb())) * 0.5
                );

                return QColor(
                    qBound(0, disabledFill.red() + delta, 255),
                    qBound(0, disabledFill.green() + delta, 255),
                    qBound(0, disabledFill.blue() + delta, 255)
                );
            }

            return HumanQtChrome::adapt(
                source, referenceAccent, accent);
        };

        const bool reversed = horizontal
            ? ((progress->direction == Qt::RightToLeft)
                != progress->invertedAppearance)
            : progress->invertedAppearance;

        painter->save();
        painter->setRenderHint(QPainter::Antialiasing, true);

        // Normalize vertical and horizontal painting.
        painter->translate(r.topLeft());

        if (!horizontal) {
            painter->translate(r.width(), 0);
            painter->rotate(90);
        }

        const qreal length =
            horizontal ? r.width() : r.height();

        const qreal thickness =
            horizontal ? r.height() : r.width();

        const QRectF bounds(
            0.5, 0.5,
            length - 1,
            thickness - 1
        );

        QPainterPath clip;
        const qreal radius = embeddedProgress ? 0 : 2;

        clip.addRoundedRect(bounds, radius, radius);

        painter->save();
        painter->setClipPath(clip, Qt::IntersectClip);

        // Original SVG pattern colours and opacity.
        QColor stripeLight = adapt(QColor("#B7D0EE"));
        QColor stripeDark = adapt(QColor("#4F79AE"));

        stripeLight.setAlphaF(0.80);
        stripeDark.setAlphaF(0.80);

        // SVG rectangles are 15 units wide, rotated 45 degrees.
        // Their projected width is 15 * sqrt(2).
        constexpr qreal stripeWidth =
            15.0 * 1.414213562373095;

        painter->save();

        if (reversed) {
            painter->translate(length, 0);
            painter->scale(-1, 1);
        }

        painter->setPen(Qt::NoPen);

        // Reuse the existing Breeze animation clock,
        // mapped onto one complete Human stripe period.
        constexpr int animationCycle =
            2 * Breeze::Metrics::ProgressBar_BusyIndicatorSize;

        const qreal phase = busy
            ? (2 * stripeWidth)
                * qBound(0, progress->progress, animationCycle)
                / animationCycle
                * (horizontal ? 1.0 : -1.0)
            : 0.0;

        const qreal firstStripe =
            -thickness - stripeWidth + phase
            - (busy ? 2 * stripeWidth : 0);

        for (qreal x = firstStripe;
             x < length + stripeWidth;
             x += stripeWidth * 2) {

            for (int i = 0; i < 2; ++i) {
                const qreal left = x + i * stripeWidth;

                QPolygonF polygon;

                polygon
                    << QPointF(left, 0)
                    << QPointF(left + stripeWidth, 0)
                    << QPointF(
                        left + stripeWidth - thickness,
                        thickness
                    )
                    << QPointF(
                        left - thickness,
                        thickness
                    );

                painter->setBrush(
                    i == 0 ? stripeLight : stripeDark
                );

                painter->drawPolygon(polygon);
            }
        }

        painter->restore();

        // Original SVG glaze colours and opacity.
        // Preserve the deliberate midpoint transition.
        QLinearGradient glaze(
            0, horizontal ? 0 : thickness,
            0, horizontal ? thickness : 0
        );

        const QColor sourceColors[] = {
            QColor("#8FB2DE"),
            QColor("#83A9D7"),
            QColor("#6D96C9"),
            QColor("#638DC1")
        };

        const qreal stops[] = {
            0.0, 0.49, 0.4901, 1.0
        };

        for (int i = 0; i < 4; ++i) {
            QColor color = adapt(sourceColors[i]);
            color.setAlphaF(0.74);
            glaze.setColorAt(stops[i], color);
        }

        painter->fillRect(bounds, glaze);
        painter->restore();

        // Original Human-blue QSS chunk border.
        painter->setBrush(Qt::NoBrush);
        painter->setPen(
            QPen(adapt(QColor("#5883B8")), 1)
        );
        painter->drawRoundedRect(bounds, radius, radius);

        painter->restore();
        return true;
    }

    case QStyle::CE_ScrollBarAddPage:
    case QStyle::CE_ScrollBarSubPage:
        // The continuous trough is painted by the
        // complex-control renderer.
        return true;


    case QStyle::CE_ScrollBarSlider:
    case QStyle::CE_ScrollBarAddLine:
    case QStyle::CE_ScrollBarSubLine: {

        const QColor referenceWindow("#EDECEB");
        const QColor currentWindow =
            palette.color(QPalette::Window);

        auto adapt = [&](const char *value) {

            const QColor source(value);

            return HumanQtChrome::adapt(source, referenceWindow, currentWindow);
        };

        QRectF r(option->rect);

        if (r.width() <= 2 || r.height() <= 2)
            return true;

        painter->save();
        painter->setRenderHint(
            QPainter::Antialiasing, true
        );

        if (element == QStyle::CE_ScrollBarSlider) {

            r.adjust(0.5, 0.5, -0.5, -0.5);

            QLinearGradient gradient(
                r.topLeft(),
                horizontal
                    ? r.bottomLeft()
                    : r.topRight()
            );

            // Original Human-blue scrollbar glaze.
            gradient.setColorAt(
                0.0, adapt("#C6C3C1")
            );

            gradient.setColorAt(
                0.49, adapt("#D0CDCB")
            );

            gradient.setColorAt(
                0.4901, adapt("#BCB9B6")
            );

            gradient.setColorAt(
                1.0, adapt("#B6B3B0")
            );

            painter->setBrush(gradient);
            painter->setPen(
                QPen(adapt("#989591"), 1)
            );

            painter->drawRoundedRect(r, 2, 2);

        } else {

            // Human uses integrated steppers, rather
            // than independent raised square buttons.

            bool forward =
                element == QStyle::CE_ScrollBarAddLine;

            if (horizontal &&
                option->direction == Qt::RightToLeft) {
                forward = !forward;
            }

            painter->translate(r.center());

            if (horizontal) {
                painter->rotate(forward ? -90 : 90);
            } else if (!forward) {
                painter->rotate(180);
            }

            // Original go-down-black.svg path,
            // normalized from its 16x16 viewBox.
            painter->scale(10.0 / 16, 10.0 / 16);
            painter->translate(-8, -8);

            QPainterPath arrow;

            arrow.moveTo(2.78, 4);
            arrow.arcTo(
                QRectF(1.78, 4, 2, 2),
                90, 135
            );

            arrow.lineTo(7.28, 10.7188);
            arrow.lineTo(7.99875, 11.4063);
            arrow.lineTo(8.7175, 10.7188);
            arrow.lineTo(13.7175, 5.7188);

            arrow.quadTo(
                14.45, 4.98,
                13.7175, 4.2813
            );

            arrow.quadTo(
                13.0, 3.56,
                12.28, 4.2813
            );

            arrow.lineTo(7.9988, 8.5625);
            arrow.lineTo(3.7176, 4.2813);

            arrow.quadTo(
                3.32, 3.88,
                2.78, 4
            );

            arrow.closeSubpath();

            painter->setPen(Qt::NoPen);
            painter->setBrush(
                palette.color(QPalette::WindowText)
            );

            painter->drawPath(arrow);
        }

        painter->restore();
        return true;
    }

    default:
        return false;
    }
}

}
