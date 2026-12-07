// SPDX-License-Identifier: GPL-3.0-or-later
// Murrine drawing formulas adapted from Murrine 0.98.1.1:
// SPDX-FileCopyrightText: 2006-2009 Andrea Cimitan
// Original engine: LGPL-2.0-or-later. See docs/ambiance-reference.md.
// Qt implementation and theme parameters are kept separate from Human.
#include "ambiancesurfaces.h"

#include <QLinearGradient>
#include <QPainter>
#include <QPainterPath>
#include <array>

namespace Breeze::Ambiance
{
namespace
{
using Stops = std::array<qreal, 4>;
constexpr Stops defaultStops{1.1, 1.0, 1.0, 0.9};
constexpr qreal themeContrast = 0.6;

QColor alpha(QColor color, qreal opacity)
{
    color.setAlphaF(opacity);
    return color;
}

qreal decreased(qreal value, qreal factor)
{
    return 1.0 + (value - 1.0) / factor;
}

QLinearGradient glaze(const QRectF &r, const QColor &fill, const Stops &stops,
                      qreal light = 1.0, qreal opacity = 1.0)
{
    QLinearGradient gradient(r.topLeft(), r.bottomLeft());
    // Qt does not preserve two identical stop positions. Keep the
    // discontinuity at the original Murrine 0.49 position.
    constexpr std::array<qreal, 4> positions{0.0, 0.49, 0.490001, 1.0};
    for (size_t i = 0; i < stops.size(); ++i) {
        gradient.setColorAt(positions[i], alpha(shade(fill, stops[i] * light), opacity));
    }
    return gradient;
}

QLinearGradient borderGradient(const QRectF &r, const QColor &color, qreal top, qreal bottom, qreal opacity = 1.0)
{
    QLinearGradient gradient(r.topLeft(), r.bottomLeft());
    gradient.setColorAt(0.0, alpha(shade(color, top), opacity));
    gradient.setColorAt(1.0, alpha(shade(color, bottom), opacity));
    return gradient;
}

qreal radiusFor(const QRectF &r, qreal radius)
{
    return qMax(qreal(0), qMin(radius, qMin(r.width(), r.height()) / 2));
}

QPainterPath rounded(const QRectF &r, qreal radius)
{
    QPainterPath path;
    const qreal actual = radiusFor(r, radius);
    path.addRoundedRect(r, actual, actual);
    return path;
}

void inset(QPainter *p, const QRectF &r, const QColor &parent, qreal radius)
{
    if (r.isEmpty())
        return;
    QLinearGradient g(r.topLeft(), r.bottomLeft());
    g.setColorAt(0, shade(parent, 0.74));
    g.setColorAt(1, shade(parent, 1.3));
    p->setBrush(Qt::NoBrush);
    p->setPen(QPen(QBrush(g), 1));
    p->drawPath(rounded(r, radius));
}

// Low-cost vector approximation of Murrine glowstyle 5. The reference
// uses a blurred 4px stroke; this is intentionally provisional until the
// original blur kernel is ported and compared against GTK2 raster output.
void edgeGlow(QPainter *p, const QRectF &r, const QColor &color, qreal radius)
{
    p->save();
    p->setClipPath(rounded(r, radius), Qt::IntersectClip);
    p->setBrush(Qt::NoBrush);
    for (int width = 12; width >= 2; width -= 2) {
        p->setPen(QPen(alpha(color, 0.035), width));
        p->drawPath(rounded(r, radius));
    }
    p->restore();
}
}

QColor shade(const QColor &color, qreal factor)
{
    if (factor == 1.0)
        return color;
    const QColor hsl = color.toHsl();
    return QColor::fromHslF(hsl.hslHueF(),
                           qBound(qreal(0), qreal(hsl.hslSaturationF() * factor), qreal(1)),
                           qBound(qreal(0), qreal(hsl.lightnessF() * factor), qreal(1)),
                           color.alphaF());
}

QColor mix(const QColor &first, const QColor &second, qreal amount)
{
    const qreal f = qBound(qreal(0), amount, qreal(1));
    return QColor::fromRgbF(first.redF() * (1-f) + second.redF() * f,
                            first.greenF() * (1-f) + second.greenF() * f,
                            first.blueF() * (1-f) + second.blueF() * f,
                            first.alphaF() * (1-f) + second.alphaF() * f);
}

qreal contrast(qreal value, qreal factor)
{
    // murrine_get_contrast, including the asymmetric >1 branch.
    if (factor < 1)
        return 1 + (value - 1) * factor;
    if (value < 1)
        return value - value * (factor - 1);
    return value + (value - 1) * (factor - 1);
}

Profile profile(Appearance appearance, const QColor &customAccent)
{
    const bool dark = appearance == Appearance::Dark;
    Profile p;
    p.window = QColor(dark ? "#3c3b37" : "#f2f1f0");
    p.foreground = QColor(dark ? "#dfdbd2" : "#4c4c4c");
    p.base = QColor(dark ? "#333230" : "#ffffff");
    p.text = QColor(dark ? "#dfdbd2" : "#3c3c3c");
    p.button = QColor(dark ? "#4d4c48" : "#cdcdcd");
    p.disabledButton = dark ? QColor("#403f3b") : mix(p.window, QColor("#e2e1e1"), 0.75);
    p.disabledButtonText = QColor(dark ? "#99968e" : "#9c9c9c");
    p.chrome = QColor("#3c3b37");
    p.chromeText = QColor("#dfdbd2");
    p.menu = QColor("#43423f");
    p.menuDisabledText = shade(p.menu, 0.54);
    p.tooltip = QColor("#000000");
    p.tooltipText = QColor("#ffffff");
    p.accent = customAccent.isValid() ? customAccent.toRgb() : QColor("#f07746");
    p.accent.setAlpha(255);
    p.selectedText = QColor("#ffffff");
    p.link = QColor("#dd4814");
    p.disabledText = dark ? QColor("#99968e") : shade(p.window, 0.8);
    p.disabledBase = dark ? QColor("#3c3b37") : shade(p.window, 0.97);
    return p;
}

ThemeMetrics metrics()
{
    ThemeMetrics m;
    // GTK2 gtkrc values mapped to their nearest Qt geometry equivalents.
    // Unmapped values intentionally retain shared defaults until verified.
    m.CheckBox_Size = 16;
    m.Splitter_SplitterWidth = 6;
    m.ScrollBar_Extend = 13;
    m.ScrollBar_SliderWidth = 13;
    m.ScrollBar_MinSliderHeight = 31;
    m.ScrollBar_SingleButtonHeight = 13;
    m.ScrollBar_DoubleButtonHeight = 26;
    m.Slider_ControlThickness = 23;
    m.ProgressBar_Thickness = 14;
    m.ToolBar_ItemMargin = 1;
    m.Menu_FrameWidth = 0;
    m.MenuItem_MarginWidth = 2;
    m.MenuItem_MarginHeight = 3;
    m.LineEdit_FrameWidth = 3;
    m.ComboBox_FrameWidth = 3;
    m.SpinBox_FrameWidth = 4;
    m.Button_MarginWidth = 3;
    m.Frame_FrameRadius = 4;
    m.TabBar_TabOverlap = -1;
    return m;
}

QPalette palette(const Profile &p)
{
    QPalette result;
    for (auto group : {QPalette::Active, QPalette::Inactive, QPalette::Disabled}) {
        const bool disabled = group == QPalette::Disabled;
        const auto set = [&](QPalette::ColorRole role, const QColor &color) {
            result.setColor(group, role, color);
        };
        set(QPalette::Window, p.window);
        set(QPalette::WindowText, disabled ? p.disabledText : p.foreground);
        set(QPalette::Base, disabled ? p.disabledBase : p.base);
        set(QPalette::AlternateBase, shade(p.base, 0.98));
        set(QPalette::Text, disabled ? p.disabledText : p.text);
        set(QPalette::Button, disabled ? p.disabledButton : p.button);
        set(QPalette::ButtonText, disabled ? p.disabledButtonText : p.foreground);
        set(QPalette::Highlight, p.accent);
        set(QPalette::HighlightedText, p.selectedText);
        set(QPalette::ToolTipBase, p.tooltip);
        set(QPalette::ToolTipText, p.tooltipText);
        set(QPalette::Link, p.link);
        set(QPalette::LinkVisited, p.text);
        set(QPalette::Light, shade(p.window, 1.065));
        set(QPalette::Midlight, shade(p.window, 0.95));
        set(QPalette::Mid, shade(p.window, 0.82));
        set(QPalette::Dark, shade(p.window, 0.665));
        set(QPalette::Shadow, shade(p.window, 0.5));
        set(QPalette::BrightText, QColor("#ffffff"));
        set(QPalette::PlaceholderText, p.disabledText);
#if QT_VERSION >= QT_VERSION_CHECK(6, 6, 0)
        set(QPalette::Accent, p.accent);
#endif
    }
    return result;
}

void drawButton(QPainter *p, const QRectF &rect, const Profile &profile,
                QStyle::State state, bool defaultButton, ButtonKind kind)
{
    if (!p || rect.width() < 5 || rect.height() < 5)
        return;
    const bool enabled = state.testFlag(QStyle::State_Enabled);
    const bool active = enabled && (state.testFlag(QStyle::State_Sunken) || state.testFlag(QStyle::State_On));
    const bool hover = enabled && !active && state.testFlag(QStyle::State_MouseOver);
    const bool notebook = kind == ButtonKind::Notebook;
    QColor fill = notebook ? profile.window : profile.button;
    if (!enabled)
        fill = notebook ? profile.window : profile.disabledButton;
    else if (active)
        fill = shade(fill, 0.96);
    else if (hover)
        fill = shade(fill, 1.04);

    QColor border = shade(fill, contrast(enabled ? 0.475 : 0.75, themeContrast));
    if (defaultButton && enabled) {
        border = shade(border, contrast(0.8, themeContrast));
        fill = mix(fill, shade(profile.accent, 1.1), 0.8);
    }
    Stops stops = defaultStops;
    qreal top = notebook ? 0.95 : 1.0;
    qreal bottom = notebook ? 0.88 : 0.9;
    qreal light = notebook ? 1.32 : 1.26;
    qreal glow = notebook ? 1.02 : 1.1;
    if (!enabled) {
        for (auto &stop : stops)
            stop = decreased(stop, 3.0);
        top = decreased(top, 2);
        bottom = decreased(bottom, 2);
        light = decreased(light, 2);
        glow = decreased(glow, 2);
    }
    const QRectF relief = rect.adjusted(0.5, 0.5, -0.5, -0.5);
    const QRectF outer = rect.adjusted(1.5, 1.5, -1.5, -1.5);
    const QRectF inner = rect.adjusted(2, 2, -2, -2);
    p->save();
    p->setClipRect(rect, Qt::IntersectClip);
    p->setRenderHint(QPainter::Antialiasing, true);
    if (active || !enabled) {
        top = 2-top;
        bottom = 2-bottom;
        inset(p, relief, profile.window, 5);
    } else {
        p->setBrush(Qt::NoBrush);
        p->setPen(QPen(alpha(border, 0.08), 1));
        p->drawPath(rounded(relief, 5));
    }
    border = mix(border, fill, 0.4);
    const QPainterPath fillPath = rounded(inner, 3);
    p->fillPath(fillPath, glaze(inner, fill, stops));
    edgeGlow(p, inner, shade(fill, glow), 3);
    if (!active) {
        const QRectF bevel = inner.adjusted(0.5, 0.5, -0.5, -0.5);
        p->setBrush(Qt::NoBrush);
        p->setPen(QPen(QBrush(glaze(bevel, fill, stops, light, 0.5)), 1));
        p->drawPath(rounded(bevel, 2));
    } else {
        p->save();
        p->setClipPath(fillPath, Qt::IntersectClip);
        const QColor shadow = shade(fill, 0.94);
        QLinearGradient vertical(inner.topLeft(), inner.topLeft()+QPointF(0,3));
        vertical.setColorAt(0, alpha(shadow, 0.58));
        vertical.setColorAt(1, alpha(shadow, 0));
        p->fillRect(QRectF(inner.topLeft(), QSizeF(inner.width(), 3)), vertical);
        QLinearGradient horizontal(inner.topLeft(), inner.topLeft()+QPointF(3,0));
        horizontal.setColorAt(0, alpha(shadow, 0.58));
        horizontal.setColorAt(1, alpha(shadow, 0));
        p->fillRect(QRectF(inner.topLeft(), QSizeF(3, inner.height())), horizontal);
        p->restore();
    }
    p->setBrush(Qt::NoBrush);
    p->setPen(QPen(QBrush(borderGradient(outer, border, top, bottom)), 1));
    p->drawPath(rounded(outer, 4));
    p->restore();
}

void drawEntry(QPainter *p, const QRectF &rect, const Profile &profile, QStyle::State state)
{
    if (!p || rect.width() < 6 || rect.height() < 6)
        return;
    const bool enabled = state.testFlag(QStyle::State_Enabled);
    const bool focus = enabled && state.testFlag(QStyle::State_HasFocus);
    const QColor border = focus ? profile.accent : shade(profile.window, contrast(enabled ? 0.5 : 0.75, themeContrast));
    const QRectF relief = rect.adjusted(0.5,0.5,-0.5,-0.5);
    const QRectF frame = rect.adjusted(1.5,1.5,-1.5,-1.5);
    const QRectF inner = rect.adjusted(2.5,2.5,-2.5,-2.5);
    p->save();
    p->setClipRect(rect, Qt::IntersectClip);
    p->setRenderHint(QPainter::Antialiasing, true);
    p->fillRect(rect.adjusted(2,2,-2,-2), enabled ? profile.base : profile.disabledBase);
    inset(p, relief, profile.window, 4);
    p->setBrush(Qt::NoBrush);
    if (focus) {
        p->setPen(QPen(alpha(shade(border, 1.54), 0.5), 1));
        p->drawRect(inner);
    } else {
        p->setPen(QPen(alpha(shade(border, 0.925), enabled ? 0.15 : 0.05), 1));
        p->drawLine(inner.bottomLeft(), inner.topLeft());
        p->drawLine(inner.topLeft(), inner.topRight());
    }
    p->setPen(QPen(border, 1));
    p->drawPath(rounded(frame, 3));
    p->restore();
}

void drawMenuBar(QPainter *p, const QRectF &rect, const Profile &profile)
{
    if (!p || rect.isEmpty())
        return;
    p->save();
    p->setClipRect(rect, Qt::IntersectClip);
    p->fillRect(rect, profile.chrome);
    p->setPen(QPen(shade(profile.chrome, contrast(0.82, themeContrast)), 1));
    p->drawLine(rect.bottomLeft()-QPointF(0,0.5), rect.bottomRight()-QPointF(0,0.5));
    p->restore();
}

void drawMenuPanel(QPainter *p, const QRectF &rect, const Profile &profile)
{
    if (!p || rect.isEmpty())
        return;
    p->save();
    p->setClipRect(rect, Qt::IntersectClip);
    p->fillRect(rect, profile.menu);
    // Provisional vector version of menustyle 2's blurred top glow.
    const qreal height = qMin(qreal(300), rect.height());
    if (height > 1) {
        const QRectF glowRect(rect.topLeft(), QSizeF(rect.width(), height));
        QLinearGradient g(glowRect.topLeft(), glowRect.bottomLeft());
        g.setColorAt(0, shade(profile.menu, 1.14));
        g.setColorAt(0.25, shade(profile.menu, 1.14));
        g.setColorAt(1, profile.menu);
        p->fillRect(glowRect, g);
    }
    p->setBrush(Qt::NoBrush);
    p->setPen(QPen(shade(profile.menu, contrast(0.896, themeContrast)), 1));
    p->drawRect(rect.adjusted(0.5,0.5,-0.5,-0.5));
    p->restore();
}

void drawMenuSelection(QPainter *p, const QRectF &rect, const Profile &profile, bool menuBar)
{
    if (!p || rect.width() < 3 || rect.height() < 3)
        return;
    const Stops stops = menuBar ? Stops{1.1,1.0,1.0,0.88} : defaultStops;
    const QRectF outer = rect.adjusted(0.5,0.5,-0.5,-0.5);
    const QRectF inner = rect.adjusted(1,1,-1,-1);
    const QColor border = shade(profile.accent, contrast(0.65, themeContrast));
    p->save();
    p->setClipRect(rect, Qt::IntersectClip);
    p->fillRect(rect, glaze(rect, profile.accent, stops));
    if (!menuBar)
        edgeGlow(p, inner, shade(profile.accent, 1.1), 0);
    p->setBrush(Qt::NoBrush);
    p->setPen(QPen(QBrush(glaze(inner, profile.accent, stops, 1.26, menuBar ? 0.3 : 0.5)), 1));
    p->drawRect(inner.adjusted(0.5,0.5,-0.5,-0.5));
    p->setPen(QPen(QBrush(borderGradient(outer, border, menuBar ? 1.0 : 0.95, menuBar ? 0.9 : 0.85, 0.8)), 1));
    p->drawRect(outer);
    p->restore();
}
}
