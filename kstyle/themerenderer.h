// SPDX-License-Identifier: GPL-2.0-or-later
#pragma once

#include "thememetrics.h"

#include <QStyle>
#include <QPalette>
#include <QHash>
#include <QByteArray>

class QColor;
class QPalette;
class QPointF;
class QRect;
class QRectF;
class QPainter;
class QStyleOption;
class QStyleOptionTab;
class QStyleOptionViewItem;
class QStyleOptionToolButton;
class QStyleOptionFrame;
class QStyleOptionSlider;
class QStyleOptionSpinBox;
class QStyleOptionComboBox;
class QStyleOptionProgressBar;
class QStyleOptionTabBarBase;
class QWidget;

namespace Breeze
{
// A renderer supplies theme-specific painting for a Style instance.
// Returning false leaves dispatch to the existing shared style implementation.
class ThemeRenderer
{
public:
    virtual ~ThemeRenderer() = default;

    // Human preserves the caller's palette. Other renderers may supply fixed roles.
    virtual void polishPalette(QPalette &) const {}
    virtual void menuPalette(QPalette &, bool menuBar = false) const {}
    // Zero keeps the inherited frame geometry and shadow implementation.
    virtual int styledPanelFrameWidth() const { return 0; }
    virtual void drawStyledPanelFrame(QPainter *, const QStyleOption *, bool) const {}
    virtual bool itemViewOwnsFrameFocus(const QWidget *) const { return false; }
    virtual bool itemSelectionPalette(QStyleOptionViewItem &, const QWidget *) const { return false; }
    virtual bool drawItemSelection(QPainter *, const QStyleOptionViewItem *, const QWidget *) const { return false; }
    virtual bool drawItemFocus(QPainter *, const QStyleOption *, const QWidget *) const { return false; }
    // Enabled, unselected notebook labels; default preserves Human rendering.
    virtual void inactiveTabLabelPalette(QPalette &, QPalette::ColorRole) const {}
    virtual bool usesHumanQuickStyle() const { return true; }
    virtual bool usesAmbianceQuickStyle() const { return false; }
    // Zero preserves the platform's password-mask choice.
    virtual int passwordCharacter() const { return 0; }
    virtual bool drawComboSurface(QPainter *, const QStyleOptionComboBox *, const QRect &) const { return false; }
    virtual bool drawComboArrow(QPainter *, const QStyleOptionComboBox *, const QRect &) const { return false; }
    virtual bool drawScrollStepper(QPainter *, const QRect &, const QStyleOptionSlider *, bool) const { return false; }
    virtual bool boundedProgressGeometry() const { return false; }
    virtual bool drawDeterminateProgress(QPainter *painter, const QStyleOptionProgressBar *option, const QRect &groove) const { return false; }
    virtual bool drawSpinPanel(QPainter *painter, const QStyleOptionSpinBox *option, const QRect &up, const QRect &down) const { return false; }

    const ThemeMetrics &metrics() const noexcept
    {
        return _metrics;
    }

    virtual bool drawPrimitive(QStyle::PrimitiveElement element, const QStyleOption *option,
                               QPainter *painter, bool embeddedRadio) const = 0;
    virtual bool drawControl(QStyle::ControlElement element, const QStyleOption *option,
                             QPainter *painter, bool embeddedProgress) const = 0;
    virtual void drawBar(QPainter *painter, const QStyleOption *option, const QWidget *widget,
                         bool toolbar, bool horizontal) const = 0;
    virtual void drawMenuSelection(QPainter *painter, const QStyleOption *option, bool menuBar) const = 0;
    virtual void drawMenuMark(QPainter *painter, const QRect &rect, const QPalette &palette, bool exclusive, bool enabled, bool selected) const = 0;
    virtual void drawEntry(QPainter *painter, const QRect &rect, const QPalette &palette, bool enabled, bool focused) const = 0;
    virtual void drawInputButton(QPainter *painter, const QRect &rect, const QPalette &palette, bool enabled, bool focused, bool pressed, bool hovered) const = 0;
    virtual void drawArrow(QPainter *painter, const QPointF &center, const QColor &color, bool up, qreal size) const = 0;
    virtual void drawTableHeader(QPainter *painter, const QStyleOption *option, bool vertical) const = 0;
    virtual bool drawCommandButton(QPainter *painter, const QStyleOption *option, const QWidget *widget, bool flat, bool roundButton, bool defaultButton, bool visualFocus) const = 0;
    virtual void drawButtonFrame(QPainter *painter, const QRectF &rect, const QPalette &palette, const QHash<QByteArray, bool> &stateProperties, qreal bgAnimation, qreal penAnimation, const QColor &neutralHighlight) const = 0;
    virtual bool drawTabShape(QPainter *painter, const QStyleOptionTab *tabOption, const QWidget *widget, bool dialogNotebook) const = 0;
    virtual void drawTabBarBase(QPainter *painter, const QStyleOptionTabBarBase *tab) const = 0;
    virtual void drawDialogNotebookFrame(QPainter *painter, const QPalette &palette, const QRect &rect, const QRect &gap) const = 0;
    virtual QColor tabPaneBackground(const QPalette &palette) const = 0;
    virtual QColor tabPaneOutline(const QPalette &palette) const = 0;
    virtual void drawGroupBoxFrame(QPainter *painter, const QStyleOption *option) const = 0;
    virtual void drawTooltipFrame(QPainter *painter, const QStyleOption *option) const = 0;
    virtual void drawTabClose(QPainter *painter, const QStyleOption *option) const = 0;
    virtual void drawStatusBar(QPainter *painter, const QStyleOption *option) const = 0;
    virtual bool drawEmbeddedStatusBar() const { return false; }
    virtual void drawRubberBand(QPainter *painter, const QStyleOption *option) const = 0;
    virtual void drawSplitter(QPainter *painter, const QStyleOption *option) const = 0;
    virtual void drawPopupFrame(QPainter *painter, const QStyleOption *option) const = 0;
    virtual void drawMenuPanel(QPainter *painter, const QStyleOption *option) const = 0;
    virtual QColor popupBackground(const QPalette &palette) const = 0;
    virtual QColor popupOutline(const QPalette &palette) const = 0;
    virtual void drawSliderFocus(QPainter *painter, const QRect &rect, const QPalette &palette) const = 0;
    virtual void drawSlider(QPainter *painter, const QStyleOptionSlider *sliderOption, const QRect &grooveRect, const QRect &handleRect) const = 0;
    virtual QColor verticalSliderTickColor(const QPalette &palette) const = 0;
    virtual void drawDialGroove(QPainter *painter, const QRectF &groove, const QPalette &palette, qreal thickness, qreal first, qreal last, qreal current, bool enabled) const = 0;
    virtual void drawScrollBarTrough(QPainter *painter, const QStyleOption *option) const = 0;
    virtual void drawToolBoxTab(QPainter *painter, const QRect &rect, const QPalette &palette, bool selected) const = 0;
    virtual void drawSizeGrip(QPainter *painter, const QStyleOption *option) const = 0;
    virtual void drawToolbarSeparator(QPainter *painter, const QStyleOption *option, bool humanToolbar) const = 0;
    virtual void drawMenuSeparator(QPainter *painter, const QRect &contentsRect, const QPalette &palette) const = 0;
    virtual void drawShapedFrame(QPainter *painter, const QStyleOptionFrame *option) const = 0;
    virtual bool drawJoinedToolButton(QPainter *, const QStyleOptionToolButton *, const QRect &, const QRect &, bool) const { return false; }
    virtual void drawToolbarButton(QPainter *painter, const QStyleOption *option) const = 0;
    virtual void drawSpinStepper(QPainter *painter, const QRect &panel, const QPalette &palette, bool hover, Qt::LayoutDirection direction) const = 0;
    virtual QColor frameOutline(const QPalette &palette) const = 0;
    virtual QColor focusedFrameOutline(const QPalette &palette) const = 0;
    virtual QColor sidePanelOutline(const QPalette &palette) const = 0;
    virtual QColor entryOutline(const QPalette &palette) const = 0;
    virtual QColor itemColumnSeparator(const QPalette &palette) const = 0;
    virtual bool solidItemColumnSeparators() const { return false; }
    virtual QColor splitButtonSeparator(const QPalette &palette) const = 0;
    virtual QColor entryOutline(const QPalette &palette, bool enabled) const = 0;
protected:
    explicit ThemeRenderer(ThemeMetrics metrics = {})
        : _metrics(metrics)
    {
    }

private:
    const ThemeMetrics _metrics;
};
}
