// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once
#include "themerenderer.h"
#include "ambiancesurfaces.h"

namespace Breeze
{
// Experimental native renderer. No Human painting inheritance.
class AmbianceRenderer final : public ThemeRenderer
{
public:
    AmbianceRenderer();
    void menuPalette(QPalette &, bool menuBar = false) const override;
    bool usesHumanQuickStyle() const override { return false; }
    bool usesAmbianceQuickStyle() const override { return true; }
    int passwordCharacter() const override { return 0x2022; }
    bool drawComboSurface(QPainter *, const QStyleOptionComboBox *, const QRect &) const override;
    bool drawComboArrow(QPainter *, const QStyleOptionComboBox *, const QRect &) const override;
    bool drawScrollStepper(QPainter *, const QRect &, const QStyleOptionSlider *, bool) const override;
    bool boundedProgressGeometry() const override { return true; }
    bool drawDeterminateProgress(QPainter *painter, const QStyleOptionProgressBar *option, const QRect &groove) const override;
    bool drawSpinPanel(QPainter *painter, const QStyleOptionSpinBox *option, const QRect &up, const QRect &down) const override;
    bool drawPrimitive(QStyle::PrimitiveElement element, const QStyleOption *option,
                               QPainter *painter, bool embeddedRadio) const override;
    bool drawControl(QStyle::ControlElement element, const QStyleOption *option,
                             QPainter *painter, bool embeddedProgress) const override;
    void drawBar(QPainter *painter, const QStyleOption *option, const QWidget *widget,
                         bool toolbar, bool horizontal) const override;
    void drawMenuSelection(QPainter *painter, const QStyleOption *option, bool menuBar) const override;
    void drawMenuMark(QPainter *painter, const QRect &rect, const QPalette &palette, bool exclusive, bool enabled, bool selected) const override;
    void drawEntry(QPainter *painter, const QRect &rect, const QPalette &palette, bool enabled, bool focused) const override;
    void drawInputButton(QPainter *painter, const QRect &rect, const QPalette &palette, bool enabled, bool focused, bool pressed, bool hovered) const override;
    void drawArrow(QPainter *painter, const QPointF &center, const QColor &color, bool up, qreal size) const override;
    void drawTableHeader(QPainter *painter, const QStyleOption *option, bool vertical) const override;
    bool drawCommandButton(QPainter *painter, const QStyleOption *option, const QWidget *widget, bool flat, bool roundButton, bool defaultButton, bool visualFocus) const override;
    void drawButtonFrame(QPainter *painter, const QRectF &rect, const QPalette &palette, const QHash<QByteArray, bool> &stateProperties, qreal bgAnimation, qreal penAnimation, const QColor &neutralHighlight) const override;
    bool drawTabShape(QPainter *painter, const QStyleOptionTab *tabOption, const QWidget *widget, bool dialogNotebook) const override;
    void inactiveTabLabelPalette(QPalette &palette, QPalette::ColorRole role) const override;
    void drawTabBarBase(QPainter *painter, const QStyleOptionTabBarBase *tab) const override;
    void drawDialogNotebookFrame(QPainter *painter, const QPalette &palette, const QRect &rect, const QRect &gap) const override;
    QColor tabPaneBackground(const QPalette &palette) const override;
    QColor tabPaneOutline(const QPalette &palette) const override;
    void drawGroupBoxFrame(QPainter *painter, const QStyleOption *option) const override;
    void drawTooltipFrame(QPainter *painter, const QStyleOption *option) const override;
    void drawTabClose(QPainter *painter, const QStyleOption *option) const override;
    int styledPanelFrameWidth() const override { return 1; }
    void drawStyledPanelFrame(QPainter *, const QStyleOption *, bool focused) const override;
    bool itemViewOwnsFrameFocus(const QWidget *) const override;
    bool itemSelectionPalette(QStyleOptionViewItem &, const QWidget *) const override;
    bool drawItemSelection(QPainter *painter, const QStyleOptionViewItem *option, const QWidget *widget) const override;
    bool drawItemFocus(QPainter *painter, const QStyleOption *option, const QWidget *widget) const override;
    void drawStatusBar(QPainter *painter, const QStyleOption *option) const override;
    bool drawEmbeddedStatusBar() const override { return true; }
    void drawRubberBand(QPainter *painter, const QStyleOption *option) const override;
    void drawSplitter(QPainter *painter, const QStyleOption *option) const override;
    void drawPopupFrame(QPainter *painter, const QStyleOption *option) const override;
    void drawMenuPanel(QPainter *painter, const QStyleOption *option) const override;
    QColor popupBackground(const QPalette &palette) const override;
    QColor popupOutline(const QPalette &palette) const override;
    void drawSliderFocus(QPainter *painter, const QRect &rect, const QPalette &palette) const override;
    void drawSlider(QPainter *painter, const QStyleOptionSlider *sliderOption, const QRect &grooveRect, const QRect &handleRect) const override;
    QColor verticalSliderTickColor(const QPalette &palette) const override;
    void drawDialGroove(QPainter *painter, const QRectF &groove, const QPalette &palette, qreal thickness, qreal first, qreal last, qreal current, bool enabled) const override;
    void drawScrollBarTrough(QPainter *painter, const QStyleOption *option) const override;
    void drawToolBoxTab(QPainter *painter, const QRect &rect, const QPalette &palette, bool selected) const override;
    void drawSizeGrip(QPainter *painter, const QStyleOption *option) const override;
    void drawToolbarSeparator(QPainter *painter, const QStyleOption *option, bool humanToolbar) const override;
    void drawMenuSeparator(QPainter *painter, const QRect &contentsRect, const QPalette &palette) const override;
    void drawShapedFrame(QPainter *painter, const QStyleOptionFrame *option) const override;
    bool drawJoinedToolButton(QPainter *, const QStyleOptionToolButton *, const QRect &, const QRect &, bool) const override;
    void drawToolbarButton(QPainter *painter, const QStyleOption *option) const override;
    void drawSpinStepper(QPainter *painter, const QRect &panel, const QPalette &palette, bool hover, Qt::LayoutDirection direction) const override;
    QColor frameOutline(const QPalette &palette) const override;
    QColor focusedFrameOutline(const QPalette &palette) const override;
    QColor sidePanelOutline(const QPalette &palette) const override;
    QColor entryOutline(const QPalette &palette) const override;
    QColor itemColumnSeparator(const QPalette &palette) const override;
    bool solidItemColumnSeparators() const override { return true; }
    QColor splitButtonSeparator(const QPalette &palette) const override;
    QColor entryOutline(const QPalette &palette, bool enabled) const override;

};
}
