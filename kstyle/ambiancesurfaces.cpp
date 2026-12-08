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
#include <QPolygonF>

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
    p.appearance = appearance;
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
    // New dark adaptation: distinguish operable controls from the dark canvas.
    p.neutralControlBorder = dark ? QColor("#77746c") : QColor();
    p.rangeHandle = dark ? QColor("#77746c") : p.window;
    return p;
}

Profile profileFromPalette(const QPalette &palette)
{
    const auto active=QPalette::Active;
    const auto current=palette.currentColorGroup();
    Profile p;
    p.window=palette.color(current,QPalette::Window);
    p.foreground=palette.color(current,QPalette::WindowText);
    p.base=palette.color(current,QPalette::Base);
    p.text=palette.color(current,QPalette::Text);
    p.button=palette.color(current,QPalette::Button);
    p.disabledButton=palette.color(QPalette::Disabled,QPalette::Button);
    p.disabledButtonText=palette.color(QPalette::Disabled,QPalette::ButtonText);
    p.disabledText=palette.color(QPalette::Disabled,QPalette::Text);
    p.disabledBase=palette.color(QPalette::Disabled,QPalette::Base);
    p.appearance=palette.color(active,QPalette::Window).lightnessF()<palette.color(active,QPalette::WindowText).lightnessF() ? Appearance::Dark : Appearance::Light;
    const bool dark=p.appearance==Appearance::Dark;
    // Fallback chrome for non-KDE or explicitly local widget palettes.
    p.chrome=dark ? p.window : mix(p.foreground,p.window,0.08);
    p.chromeText=dark ? p.foreground : p.window;
    p.menu=shade(p.chrome,1.1);
    p.menuDisabledText=mix(p.chromeText,p.menu,0.55);
    p.tooltip=palette.color(current,QPalette::ToolTipBase);
    p.tooltipText=palette.color(current,QPalette::ToolTipText);
#if QT_VERSION >= QT_VERSION_CHECK(6, 6, 0)
    p.accent=palette.color(current,QPalette::Accent);
#else
    p.accent=palette.color(current,QPalette::Highlight);
#endif
    p.selectedText=palette.color(current,QPalette::HighlightedText);
    p.link=palette.color(current,QPalette::Link);
    p.neutralControlBorder=dark ? mix(p.window,p.foreground,0.35) : QColor();
    p.rangeHandle=dark ? p.neutralControlBorder : p.window;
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
    m.Slider_HandleLength = 14;
    m.Slider_HandleThickness = 23;
    m.Slider_GrooveThickness = 6;
    m.CheckBox_Radius = 2;
    m.ToolTip_FrameWidth = 4;
    m.ProgressBar_Thickness = 14;
    m.ToolBar_ItemMargin = 1;
    m.Menu_FrameWidth = 0;
    m.MenuItem_MarginWidth = 2;
    m.MenuItem_MarginHeight = 3;
    m.LineEdit_FrameWidth = 3;
    m.ComboBox_FrameWidth = 3;
    m.ComboBox_EditableButtonWidth = 24;
    m.ComboBox_EditableGap = 0;
    m.ComboBox_EditableFieldInset = 3;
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
    if (profile.appearance == Appearance::Dark && enabled && !defaultButton)
        border = mix(border, profile.neutralControlBorder, active ? 0.35 : 0.65);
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

// Reference: light-themes 0.1.8.2 treeview_header / notebook_button;
// Murrine 0.98.1.1 murrine_draw_list_view_header, style 1, square corners.
// highlight_shade and glow_shade are 1, so the curved highlight overlay
// has the same gradient as the underlying fill. Use the shared glaze.
void drawListHeader(QPainter *p, const QRectF &rect, const Profile &profile,
                    QStyle::State state, bool vertical, bool rtl, bool separator)
{
    if (!p || rect.isEmpty()) return;
    QColor fill=profile.window;
    if (state.testFlag(QStyle::State_Enabled)) {
        if (state.testFlag(QStyle::State_Sunken) || state.testFlag(QStyle::State_On))
            fill=shade(fill,0.96);
        else if (state.testFlag(QStyle::State_MouseOver))
            fill=shade(fill,1.04);
    }
    const QColor edge=shade(profile.window,contrast(0.82,0.8));
    p->save();
    p->setClipRect(rect,Qt::IntersectClip);
    p->setRenderHint(QPainter::Antialiasing,false);
    // Continuous opaque strip; no rounded corners or button insets.
    // The vertical row-header layout is a Qt-specific adaptation.
    // The running GTK2 tree header has a much shallower gradient than
    // the generic button. Match the observed treeview shades; the
    // glazestyle 1 Cairo lightborder is approximated by an inner stroke.
    p->fillRect(rect,glaze(rect,fill,Stops{1.04,1.0,1.0,0.96}));
    if (rect.height()>2) {
        p->fillRect(QRectF(rect.x(),rect.y(),rect.width(),1),
                    alpha(shade(fill,1.16),0.5));
        if (!vertical)
            p->fillRect(QRectF(rect.x(),rect.bottom()-2,rect.width(),1),
                        alpha(shade(fill,1.16),0.5));
    }
    if (vertical && rect.width()>2) {
        const qreal x=rtl ? rect.x()+1 : rect.right()-2;
        p->fillRect(QRectF(x,rect.y(),1,rect.height()),alpha(shade(fill,1.16),0.5));
    }
    if (vertical) {
        const qreal x=rtl ? rect.x() : rect.right()-1;
        p->fillRect(QRectF(x,rect.y(),1,rect.height()),shade(edge,0.88));
        if (separator)
            p->fillRect(QRectF(rect.x(),rect.bottom()-1,rect.width(),1),shade(edge,0.95));
    } else {
        p->fillRect(QRectF(rect.x(),rect.bottom()-1,rect.width(),1),shade(edge,0.88));
        if (separator) {
            const qreal x=rtl ? rect.x() : rect.right()-1;
            p->fillRect(QRectF(x,rect.y(),1,rect.height()),shade(edge,0.95));
        }
    }
    p->restore();
}

void drawEntry(QPainter *p, const QRectF &rect, const Profile &profile, QStyle::State state)
{
    if (!p || rect.width() < 6 || rect.height() < 6)
        return;
    const bool enabled = state.testFlag(QStyle::State_Enabled);
    const bool focus = enabled && state.testFlag(QStyle::State_HasFocus);
    const QColor border = focus ? profile.accent : profile.appearance == Appearance::Dark && enabled
        ? profile.neutralControlBorder : shade(profile.window, contrast(enabled ? 0.5 : 0.75, themeContrast));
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
    // Opaque rectangular chrome must not acquire antialiased edge seams
    // where Qt paints adjacent menu items at fractional device scales.
    p->setRenderHint(QPainter::Antialiasing, false);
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

namespace
{
// Cairo's orientation transforms become logical-coordinate transforms.
QRectF horizontalRect(QPainter *p, const QRectF &r, bool horizontal)
{
    p->translate(r.topLeft());
    if (!horizontal) {
        p->translate(r.width(), 0);
        p->rotate(90);
        return QRectF(0, 0, r.height(), r.width());
    }
    return QRectF(0, 0, r.width(), r.height());
}

void surface(QPainter *p, const QRectF &r, const QColor &fill, const QColor &border,
             const Stops &stops, qreal radius, qreal top, qreal bottom, qreal bevel)
{
    if (r.width() <= 2 || r.height() <= 2)
        return;
    const QRectF outer = r.adjusted(0.5, 0.5, -0.5, -0.5);
    const QRectF inner = r.adjusted(1, 1, -1, -1);
    p->fillPath(rounded(outer, radius), glaze(outer, fill, stops));
    p->setBrush(Qt::NoBrush);
    if (bevel > 1 && inner.width() > 1 && inner.height() > 1) {
        p->setPen(QPen(QBrush(glaze(inner, fill, stops, bevel, 0.5)), 1));
        p->drawPath(rounded(inner, radius-1));
    }
    p->setPen(QPen(QBrush(borderGradient(outer, border, top, bottom)), 1));
    p->drawPath(rounded(outer, radius));
}
}

void drawIndicator(QPainter *p, const QRectF &rect, const Profile &profile,
                   QStyle::State state, bool radio, bool inMenu)
{
    if (!p || rect.width() < 6 || rect.height() < 6)
        return;
    const bool enabled = state.testFlag(QStyle::State_Enabled);
    const bool mixed = state.testFlag(QStyle::State_NoChange);
    const bool marked = mixed || state.testFlag(QStyle::State_On);
    const bool hover = state.testFlag(QStyle::State_MouseOver);
    const qreal side = qMin(rect.width(), rect.height());
    const QRectF r(rect.center()-QPointF(side/2,side/2), QSizeF(side,side));
    const QColor bg = shade(profile.window, 0.92);
    QColor border = shade(bg, contrast(enabled ? 0.665 : 0.82, themeContrast));
    if (profile.appearance == Appearance::Dark && enabled)
        border = profile.neutralControlBorder;
    QColor fill = enabled ? profile.base : bg;
    QColor dot = enabled ? shade(profile.accent, hover ? 0.535*1.06 : 0.535) : border;
    if (marked && enabled) {
        fill = profile.accent;
        border = shade(fill, contrast(0.65, themeContrast));
    }
    if (inMenu)
        dot = enabled ? (state.testFlag(QStyle::State_Selected) ? profile.selectedText : profile.chromeText) : profile.menuDisabledText;
    p->save();
    p->setClipRect(rect, Qt::IntersectClip);
    p->setRenderHint(QPainter::Antialiasing);
    if (!inMenu) {
        const qreal radius = radio ? side/2 : 2;
        const QRectF relief = r.adjusted(0.5,0.5,-0.5,-0.5);
        if (!marked || !enabled)
            inset(p, relief, profile.window, radius+1);
        else {
            p->setBrush(Qt::NoBrush);
            p->setPen(QPen(alpha(shade(border,0.9),0.08),1));
            p->drawPath(rounded(relief,radius+1));
        }
        const QRectF box = r.adjusted(1,1,-1,-1);
        Stops stops = marked ? Stops{1.2,1,1,0.9} : Stops{1,1,1,1};
        if (!enabled)
            for (auto &v : stops) v = decreased(v,3);
        surface(p,box,fill,border,stops,radius,marked ? 1.0 : 1.0,marked ? 0.9 : 1.1,marked ? 1.26 : 1);
    }
    if (marked) {
        p->translate(r.topLeft());
        p->scale(side/18.0,side/18.0);
        p->setPen(Qt::NoPen);
        p->setBrush(dot);
        if (mixed) {
            // Original GTK2 check fixture displays an orange unmarked square.
            // Retain a visible mixed mark in radio and menu contexts.
            if (radio || inMenu) {
                p->setPen(QPen(dot,2,Qt::SolidLine,Qt::RoundCap));
                p->drawLine(QPointF(4,9),QPointF(14,9));
            }
        } else if (radio) {
            if (!inMenu) {
                p->setBrush(alpha(QColor("#ffffff"),enabled ? 0.3 : 0.06));
                p->drawEllipse(QPointF(9,9),5,5);
                p->setBrush(dot);
            }
            p->drawEllipse(QPointF(9,9),inMenu ? 5 : 4,inMenu ? 5 : 4);
        } else {
            if (!inMenu) {
                p->setBrush(alpha(QColor("#ffffff"),enabled ? 0.5 : 0.1));
                p->drawPolygon(QPolygonF{QPointF(5,5.65),QPointF(8.95,9.57),QPointF(16,2.54),
                    QPointF(16,8.36),QPointF(10.6,15.1),QPointF(7.6,15.1),QPointF(2.95,10.48),QPointF(2.95,7.65)});
                p->setBrush(dot);
            }
            p->translate(inMenu ? 2 : 4,inMenu ? 3 : 2);
            p->drawPolygon(QPolygonF{QPointF(0,6),QPointF(0,8),QPointF(4,12),QPointF(6,12),
                QPointF(15,1),QPointF(15,0),QPointF(14,0),QPointF(5,9),QPointF(1,5)});
        }
    }
    p->restore();
}

void drawScaleTrough(QPainter *p, const QRectF &rect, const Profile &profile,
                     QStyle::State state, qreal fraction, bool horizontal, bool reverse)
{
    fraction=qBound(qreal(0),fraction,qreal(1));
    drawScaleRangeTrough(p,rect,profile,state,reverse ? 1-fraction : 0,
                        reverse ? 1 : fraction,horizontal);
}

void drawScaleRangeTrough(QPainter *p, const QRectF &rect, const Profile &profile,
                          QStyle::State state, qreal start, qreal end, bool horizontal)
{
    if (!p || rect.width() <= 2 || rect.height() <= 2)
        return;
    p->save();
    p->setClipRect(rect,Qt::IntersectClip);
    p->setRenderHint(QPainter::Antialiasing);
    const QRectF r = horizontalRect(p,rect,horizontal);
    const QRectF track(0,(r.height()-6)/2,r.width(),6);
    inset(p,track.adjusted(0.5,0.5,-0.5,-0.5),profile.window,3);
    const QRectF inner=track.adjusted(1,1,-1,-1);
    const QColor fill=shade(profile.window,0.94);
    surface(p,inner,fill,shade(fill,contrast(0.82,themeContrast)),Stops{1,1,1,1},2,0.9,1.4,1);
    const qreal lower=qBound(qreal(0),qMin(start,end),qreal(1));
    const qreal upper=qBound(qreal(0),qMax(start,end),qreal(1));
    if (upper>lower && !inner.isEmpty()) {
        QRectF part=inner;
        part.setWidth(inner.width()*(upper-lower));
        part.moveLeft(inner.left()+inner.width()*lower);
        p->save();
        p->setClipPath(rounded(inner,2),Qt::IntersectClip);
        const bool enabled=state.testFlag(QStyle::State_Enabled);
        const QColor accent=enabled ? profile.accent : mix(profile.accent,profile.window,0.25);
        surface(p,part,accent,shade(accent,contrast(0.65,themeContrast)),defaultStops,2,1,1,enabled ? 1.32 : 1);
        p->restore();
    }
    p->restore();
}

void drawScaleHandle(QPainter *p, const QRectF &rect, const Profile &profile,
                     QStyle::State state, bool horizontal)
{
    if (!p || rect.width() < 4 || rect.height() < 4)
        return;
    p->save();
    p->setClipRect(rect,Qt::IntersectClip);
    p->setRenderHint(QPainter::Antialiasing);
    const QRectF r=horizontalRect(p,rect,horizontal).adjusted(0.5,1.5,-0.5,-0.5);
    const bool enabled=state.testFlag(QStyle::State_Enabled);
    const bool active=enabled && state.testFlag(QStyle::State_Sunken);
    const bool hover=enabled && state.testFlag(QStyle::State_MouseOver);
    const QColor fill=shade(enabled ? profile.rangeHandle : profile.window,active ? 0.94 : hover ? 1.06 : enabled ? 1.0 : 0.95);
    const QColor border=mix(shade(fill,contrast(enabled ? 0.475 : 0.75,themeContrast)),fill,0.2);
    Stops stops{1.1,1,1,0.8};
    if (!enabled) for (auto &v:stops) v=decreased(v,3);
    const qreal radius=radiusFor(r,5);
    const qreal shoulder=qMax(r.top()+radius,r.bottom()-r.width()/2);
    QPainterPath path;
    path.moveTo(r.left()+radius,r.top());
    path.lineTo(r.right()-radius,r.top());
    path.quadTo(r.topRight(),QPointF(r.right(),r.top()+radius));
    path.lineTo(r.right(),shoulder);
    path.lineTo(r.center().x(),r.bottom());
    path.lineTo(r.left(),shoulder);
    path.lineTo(r.left(),r.top()+radius);
    path.quadTo(r.topLeft(),QPointF(r.left()+radius,r.top()));
    path.closeSubpath();
    p->fillPath(path,glaze(r,fill,stops));
    p->save();
    p->setClipPath(path,Qt::IntersectClip);
    p->setBrush(Qt::NoBrush);
    if (!active) {
        p->setPen(QPen(QBrush(glaze(r,fill,stops,enabled ? 1.32 : 1.16,0.5)),2));
        p->drawPath(path);
    }
    p->restore();
    p->setBrush(Qt::NoBrush);
    p->setPen(QPen(QBrush(borderGradient(r,border,0.9,0.8)),1));
    p->drawPath(path);
    // Reference handle has three short etched horizontal grip marks.
    if (r.width() >= 8 && r.height() >= 12) {
        const QPointF center(r.center().x(),r.top()+r.height()*0.43);
        for (int row=-1;row<=1;++row) {
            const qreal y=center.y()+row*2;
            p->setPen(QPen(alpha(shade(fill,0.72),0.7),0.8));
            p->drawLine(QPointF(center.x()-2,y),QPointF(center.x()+2,y));
            p->setPen(QPen(alpha(shade(fill,1.3),0.6),0.8));
            p->drawLine(QPointF(center.x()-2,y+0.8),QPointF(center.x()+2,y+0.8));
        }
    }
    p->restore();
}

void drawScrollTrough(QPainter *p, const QRectF &rect, const Profile &profile, bool horizontal)
{
    if (!p || rect.width() <= 2 || rect.height() <= 2)
        return;
    p->save();
    p->setClipRect(rect,Qt::IntersectClip);
    p->setRenderHint(QPainter::Antialiasing);
    const QRectF r=horizontalRect(p,rect,horizontal);
    surface(p,r,shade(profile.window,0.97),shade(profile.window,0.86),
            Stops{0.92,0.95,0.95,0.98},20,0.9,0.98,1);
    p->restore();
}

void drawScrollHandle(QPainter *p, const QRectF &rect, const Profile &profile,
                      QStyle::State state, bool horizontal)
{
    if (!p || rect.width() < 4 || rect.height() < 4)
        return;
    p->save();
    p->setClipRect(rect,Qt::IntersectClip);
    p->setRenderHint(QPainter::Antialiasing);
    const QRectF r=horizontalRect(p,rect,horizontal);
    const bool active=state.testFlag(QStyle::State_Sunken);
    const bool hover=state.testFlag(QStyle::State_MouseOver);
    const QColor fill=shade(state.testFlag(QStyle::State_Enabled) ? profile.rangeHandle : profile.window,active ? 0.96 : hover ? 1.04 : 1);
    const QColor border=mix(shade(profile.window,0.5*0.95),fill,0.4);
    surface(p,r,fill,border,Stops{1.2,1,1,0.86},20,0.925,0.925,1.3);
    if (r.width() >= 22 && r.height() >= 8) {
        const QPointF center=r.center();
        for (int col=-1;col<=1;++col) {
            const qreal x=center.x()+col*3;
            p->setPen(QPen(alpha(shade(fill,0.68),0.65),0.8));
            p->drawLine(QPointF(x,center.y()-2),QPointF(x,center.y()+2));
            p->setPen(QPen(alpha(shade(fill,1.3),0.65),0.8));
            p->drawLine(QPointF(x+1,center.y()-2),QPointF(x+1,center.y()+2));
        }
    }
    p->restore();
}

namespace {
void paintProgressFill(QPainter *p, const QRectF &part, const Profile &profile)
{
    if (part.isEmpty()) return;
    // The normal beveled surface requires room for a border on each
    // side. Keep a nonzero fill visible when that geometry cannot fit.
    if (part.width()<=2 || part.height()<=2)
        p->fillRect(part,profile.accent);
    else
        surface(p,part,profile.accent,shade(profile.accent,contrast(0.65,themeContrast)),
                defaultStops,7,0.95,0.85,1.26);
}
}

void drawProgressContents(QPainter *p, const QRectF &rect, const Profile &profile, bool horizontal)
{
    if (!p || rect.isEmpty()) return;
    p->save();
    p->setClipRect(rect,Qt::IntersectClip);
    p->setRenderHint(QPainter::Antialiasing);
    const QRectF r=horizontalRect(p,rect,horizontal);
    // CE_ProgressBarContents owns only the supplied fill rectangle.
    // Never paint a second trough over a separately painted groove.
    const QRectF inner=r.adjusted(1,1,-1,-1);
    if (!inner.isEmpty()) paintProgressFill(p,inner,profile);
    else paintProgressFill(p,r,profile);
    p->restore();
}

void drawProgress(QPainter *p, const QRectF &rect, const Profile &profile,
                   qreal fraction, bool horizontal, bool reverse)
{
    if (!p || rect.isEmpty()) return;
    p->save();
    p->setClipRect(rect,Qt::IntersectClip);
    p->setRenderHint(QPainter::Antialiasing);
    const QRectF r=horizontalRect(p,rect,horizontal);
    const QColor fill=shade(profile.window,0.94);
    if (r.width()<4 || r.height()<4) {
        // A compact native capacity indicator may be shorter than the
        // bevel itself. Preserve the track and usage without overflow.
        p->fillRect(r,fill);
        QRectF part=r;
        part.setWidth(r.width()*qBound(qreal(0),fraction,qreal(1)));
        if (reverse) part.moveRight(r.right());
        paintProgressFill(p,part,profile);
        p->restore();
        return;
    }
    const QColor border=shade(fill,contrast(0.82,themeContrast));
    surface(p,r,fill,border,Stops{1,1,1,1},8,0.9,1.4,1);
    const QRectF inner=r.adjusted(1,1,-1,-1);
    if (!inner.isEmpty()) {
        p->save();
        p->setClipPath(rounded(inner,7),Qt::IntersectClip);
        QLinearGradient shadow(inner.topLeft(),inner.topLeft()+QPointF(0,4));
        shadow.setColorAt(0,alpha(shade(border,0.94),0.24));
        shadow.setColorAt(1,alpha(border,0));
        p->fillRect(QRectF(inner.topLeft(),QSizeF(inner.width(),4)),shadow);
        QRectF part=inner;
        part.setWidth(inner.width()*qBound(qreal(0),fraction,qreal(1)));
        if (reverse) part.moveRight(inner.right());
        paintProgressFill(p,part,profile);
        p->restore();
    }
    p->restore();
}

void drawItemSelection(QPainter *p, const QRectF &rect, const QColor &fill, bool icons)
{
    if (!p || rect.isEmpty()) return;
    p->save();
    p->setClipRect(rect,Qt::IntersectClip);
    if (icons && rect.width()>2 && rect.height()>2) {
        // GtkIconView: roundness 6, border_shades {1.16,1.0},
        // glowstyle 5, glow_shade 1.1. Shared vector glow approximation.
        p->setRenderHint(QPainter::Antialiasing);
        const QColor border=shade(fill,contrast(0.6,themeContrast));
        surface(p,rect,fill,border,defaultStops,6,1.16,1.0,1.26);
        edgeGlow(p,rect.adjusted(1,1,-1,-1),shade(fill,1.1),5);
    } else {
        // murrine_draw_selected_cell, default cellstyle 1, with the
        // treeview gtkrc gradient factors. No vertical cell seams.
        p->setRenderHint(QPainter::Antialiasing,false);
        p->fillRect(rect,glaze(rect,fill,Stops{1.04,1.0,1.0,0.96}));
        const QColor border=shade(fill,0.95);
        p->fillRect(QRectF(rect.left(),rect.top(),rect.width(),1),border);
        p->fillRect(QRectF(rect.left(),rect.bottom()-1,rect.width(),1),border);
    }
    p->restore();
}

void drawNotebookTab(QPainter *p, const QRectF &rect, const Profile &profile,
                     bool selected, Qt::Edge paneEdge)
{
    if (!p || rect.width() < 4 || rect.height() < 4)
        return;
    p->save();
    p->setClipRect(rect,Qt::IntersectClip);
    p->setRenderHint(QPainter::Antialiasing);
    p->translate(rect.center());
    const bool vertical=paneEdge==Qt::LeftEdge || paneEdge==Qt::RightEdge;
    if (paneEdge==Qt::TopEdge) p->rotate(180);
    else if (paneEdge==Qt::LeftEdge) p->rotate(90);
    else if (paneEdge==Qt::RightEdge) p->rotate(-90);
    const QSizeF size=vertical ? QSizeF(rect.height(),rect.width()) : rect.size();
    QRectF r(-size.width()/2+0.5,-size.height()/2+0.5,size.width()-1,size.height()+2);
    const QColor fill=shade(profile.window,selected ? 1.02 : 0.97);
    const QColor border=shade(fill,contrast(selected ? 0.665 : 0.75,0.8));
    // The inactive face gradient ends at the visible join, not at the
    // extended rounded path beyond the clip. Match the reference's darker
    // lower edge while leaving the selected pane join unchanged.
    const QPointF gradientEnd=selected ? r.bottomLeft()
        : QPointF(r.left(),size.height()/2-0.5);
    QLinearGradient g(r.topLeft(),gradientEnd);
    g.setColorAt(0,shade(fill,decreased(1.1,3)));
    g.setColorAt(0.45,fill);
    g.setColorAt(1,shade(fill,selected ? 1 : decreased(0.68,3)));
    p->fillPath(rounded(r,3),g);
    p->setBrush(Qt::NoBrush);
    p->setPen(QPen(alpha(shade(fill,selected ? 1.16 : 1.08),0.5),1));
    p->drawPath(rounded(r.adjusted(1,1,-1,-1),2));
    p->setPen(QPen(border,1));
    p->drawPath(rounded(r,3));
    if (!selected) {
        const qreal y=size.height()/2-0.5;
        p->drawLine(QPointF(r.left(),y),QPointF(r.right(),y));
    }
    p->restore();
}
}
