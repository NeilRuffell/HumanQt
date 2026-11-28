
#pragma once

#include "humanqtchrome.h"

#include <QBuffer>
#include <QImageReader>
#include <QPainter>
#include <QLinearGradient>
#include <QStyleOption>
#include <QtMath>

namespace HumanQtInputs
{

using HumanQtChrome::neutral;
using HumanQtChrome::accent;

// Original Human-blue SVG artwork.
inline void arrow(
    QPainter *painter,
    const QPointF &center,
    const QColor &color,
    bool up,
    qreal size)
{
    static const QByteArray downSvg =
        R"SVG(<svg xmlns="http://www.w3.org/2000/svg" version="1.1" viewBox="0 0 16 16">
<g fill="#000000" class="theme_fg">
<path d="m2.78 4a1.0001 1.0001 0 0 0-0.5 1.7188l5 5 0.71875 0.6875 0.71875-0.6875 5-5a1.0165 1.0165 0 1 0-1.4375-1.4375l-4.2812 4.2812-4.2812-4.2812a1.0001 1.0001 0 0 0-0.9375-0.28125z"/>
</g>
</svg>)SVG";

    static const QByteArray upSvg =
        R"SVG(<svg xmlns="http://www.w3.org/2000/svg" version="1.1" viewBox="0 0 16 16">
<g transform="rotate(180 8 8)" fill="#000000" class="theme_fg">
<path d="m2.78 4a1.0001 1.0001 0 0 0-0.5 1.7188l5 5 0.71875 0.6875 0.71875-0.6875 5-5a1.0165 1.0165 0 1 0-1.4375-1.4375l-4.2812 4.2812-4.2812-4.2812a1.0001 1.0001 0 0 0-0.9375-0.28125z"/>
</g>
</svg>)SVG";

    QBuffer buffer;
    buffer.setData(up ? upSvg : downSvg);
    buffer.open(QIODevice::ReadOnly);

    const qreal dpr = painter->device()
        ? painter->device()->devicePixelRatioF()
        : 1.0;

    const int pixels = qMax(1, qCeil(size * dpr));

    QImageReader reader(&buffer, "svg");
    reader.setScaledSize(QSize(pixels, pixels));

    QImage image = reader.read().convertToFormat(
        QImage::Format_ARGB32_Premultiplied
    );

    if (image.isNull()) {
        // Fallback if the Qt SVG image plugin is unavailable.
        painter->save();
        painter->setRenderHint(
            QPainter::Antialiasing, true
        );
        painter->setPen(QPen(
            color, size / 8,
            Qt::SolidLine,
            Qt::RoundCap,
            Qt::RoundJoin
        ));

        const qreal direction = up ? -1 : 1;
        QPolygonF points;

        points
            << center + QPointF(-size / 3, -direction * size / 6)
            << center + QPointF(0, direction * size / 6)
            << center + QPointF(size / 3, -direction * size / 6);

        painter->drawPolyline(points);
        painter->restore();
        return;
    }

    // Preserve the asset's alpha geometry while
    // inheriting the KDE foreground colour.
    QPainter tint(&image);
    tint.setCompositionMode(
        QPainter::CompositionMode_SourceIn
    );
    tint.fillRect(image.rect(), color);
    tint.end();

    painter->drawImage(
        QRectF(
            center.x() - size / 2,
            center.y() - size / 2,
            size, size
        ),
        image
    );
}

// Human-blue QComboBox background and border.
// Deliberate midpoint transition retained.
inline void button(
    QPainter *painter,
    const QRect &rect,
    const QPalette &palette,
    bool enabled,
    bool focused,
    bool pressed,
    bool hovered)
{
    const QRectF r = QRectF(rect).adjusted(
        0.5, 0.5, -0.5, -0.5
    );

    if (r.width() <= 2 || r.height() <= 2)
        return;

    const QColor background =
        palette.color(QPalette::Window);

    QColor border = neutral(
        palette,
        enabled ? "#A7A4A0" : "#BAB7B4"
    );

    if (enabled && focused)
        border = palette.color(QPalette::Highlight);

    const char *normal[] = {
        "#FFFFFF", "#F4F3F2",
        "#DDDBDA", "#E2E0DF"
    };

    const int normalAlpha[] = {
        43, 204, 230, 230
    };

    const char *hover[] = {
        "#FFFFFF", "#F8F8F7",
        "#E4E3E1", "#DDDBDA"
    };

    const int hoverAlpha[] = {
        204, 204, 204, 204
    };

    const char *active[] = {
        "#D4D2D0", "#C4C2BF",
        "#B6B3B0", "#C0BDBA"
    };

    const int activeAlpha[] = {
        199, 204, 204, 201
    };

    const qreal stops[] = {
        0, 0.49, 0.4901, 1
    };

    QLinearGradient glaze(
        r.topLeft(), r.bottomLeft()
    );

    for (int i = 0; i < 4; ++i) {
        const char *source = normal[i];
        int alpha = normalAlpha[i];

        if (enabled && pressed) {
            source = active[i];
            alpha = activeAlpha[i];
        } else if (enabled && hovered) {
            source = hover[i];
            alpha = hoverAlpha[i];
        }

        QColor c = neutral(palette, source);
        c.setAlpha(alpha);
        glaze.setColorAt(stops[i], c);
    }

    painter->save();
    painter->setRenderHint(
        QPainter::Antialiasing, true
    );

    painter->setPen(Qt::NoPen);
    painter->setBrush(background);
    painter->drawRoundedRect(r, 2.4, 2.4);

    painter->setBrush(glaze);
    painter->setPen(QPen(border, 1));
    painter->drawRoundedRect(r, 2.4, 2.4);

    painter->restore();
}

inline void entry(
    QPainter *painter,
    const QRect &rect,
    const QPalette &palette,
    bool enabled,
    bool focused)
{
    const QRectF r = QRectF(rect).adjusted(
        0.5, 0.5, -0.5, -0.5
    );

    if (r.width() <= 2 || r.height() <= 2)
        return;

    QColor border = neutral(
        palette,
        enabled ? "#85827E" : "#BAB7B4"
    );

    if (enabled && focused)
        border = palette.color(QPalette::Highlight);

    painter->save();
    painter->setRenderHint(
        QPainter::Antialiasing, true
    );

    painter->setPen(QPen(border, 1));

    painter->setBrush(
        palette.color(
            enabled ? QPalette::Base : QPalette::Window
        )
    );

    painter->drawRoundedRect(r, 2, 2);
    painter->restore();
}

// Human table-header background.
inline void tableHeader(
    QPainter *painter,
    const QStyleOption *option,
    bool vertical = false)
{
    // HumanQt R25: orientation-aware table headers.
    const QRect r = option->rect;
    const bool reverseLayout =
        option->direction == Qt::RightToLeft;
    const auto &palette = option->palette;

    painter->save();
    painter->setRenderHint(
        QPainter::Antialiasing, false
    );

    painter->fillRect(
        r, palette.color(QPalette::Window)
    );

    QLinearGradient glaze(
        vertical && reverseLayout
            ? r.topRight() : r.topLeft(),
        vertical
            ? (reverseLayout ? r.topLeft() : r.topRight())
            : r.bottomLeft()
    );

    const char *colors[] = {
        "#EDECEB", "#F4F3F2",
        "#DDDBDA", "#E2E0DF"
    };

    const int opacity[] = {
        255, 204, 230, 230
    };

    const qreal stops[] = {
        0, 0.49, 0.4901, 1
    };

    for (int i = 0; i < 4; ++i) {
        QColor c = neutral(palette, colors[i]);
        c.setAlpha(opacity[i]);
        glaze.setColorAt(stops[i], c);
    }

    painter->fillRect(r, glaze);

    painter->setPen(
        neutral(palette, "#C9C6C3")
    );

    if (vertical) {
        painter->drawLine(
            reverseLayout ? r.topLeft() : r.topRight(),
            reverseLayout ? r.bottomLeft() : r.bottomRight()
        );
    } else {
        painter->drawLine(
            r.bottomLeft(), r.bottomRight()
        );
    }

    if (const auto *section =
        qstyleoption_cast<const QStyleOptionHeader *>(option)) {

        QColor light = neutral(palette, "#FFFFFF");
        QColor dark = neutral(palette, "#AFACA9");

        light.setAlphaF(0.50);
        dark.setAlphaF(0.50);

        const bool rtl =
            option->direction == Qt::RightToLeft;

        const bool first =
            section->position == QStyleOptionHeader::Beginning ||
            section->position == QStyleOptionHeader::OnlyOneSection;

        const bool last =
            section->position == QStyleOptionHeader::End ||
            section->position == QStyleOptionHeader::OnlyOneSection;

        if (vertical) {
            if (r.width() > 6) {
                if (!first) {
                    painter->setPen(light);
                    painter->drawLine(
                        r.left() + 3, r.top(),
                        r.right() - 3, r.top()
                    );
                }

                if (!last) {
                    painter->setPen(dark);
                    painter->drawLine(
                        r.left() + 3, r.bottom(),
                        r.right() - 3, r.bottom()
                    );
                }
            }

            painter->restore();
            return;
        }

        if (!(rtl ? last : first)) {
            painter->setPen(light);
            painter->drawLine(
                r.left(), r.top() + 3,
                r.left(), r.bottom() - 3
            );
        }

        if (!(rtl ? first : last)) {
            painter->setPen(dark);
            painter->drawLine(
                r.right(), r.top() + 3,
                r.right(), r.bottom() - 3
            );
        }
    }

    painter->restore();
}

}
