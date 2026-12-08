// SPDX-License-Identifier: GPL-3.0-or-later
#include "ambiancerenderer.h"
#include <QPainter>
#include <QPolygonF>
#include <QRegion>
#include <QStyleOption>
#include <QTabBar>
#include <QListView>
#include <QApplication>
#include <QGraphicsWidget>
#include <QAbstractSpinBox>
#include <KColorScheme>
#include <QCoreApplication>
#include <QObject>
#include <QVariant>

namespace Breeze
{
namespace A = Ambiance;
namespace
{
QStyle::State flags(bool enabled,bool focus,bool pressed,bool hover)
{
    QStyle::State result;
    result.setFlag(QStyle::State_Enabled,enabled);
    result.setFlag(QStyle::State_HasFocus,focus);
    result.setFlag(QStyle::State_Sunken,pressed);
    result.setFlag(QStyle::State_MouseOver,hover);
    return result;
}
void frame(QPainter *p,const QRectF &rect,const QColor &fill,const QColor &border)
{
    if (rect.isEmpty()) return;
    p->save();
    p->setClipRect(rect,Qt::IntersectClip);
    p->setBrush(fill.isValid() ? QBrush(fill) : QBrush(Qt::NoBrush));
    p->setPen(QPen(border,1));
    p->drawRect(rect.adjusted(0.5,0.5,-0.5,-0.5));
    p->restore();
}
// Murrine focusstyle 3: translucent accent border and relief.
void focusBorder(QPainter *p, const QRectF &rect, const QColor &accent, bool button, bool defaultButton = false)
{
    if (rect.width() < 5 || rect.height() < 5) return;
    p->save();
    p->setClipRect(rect,Qt::IntersectClip);
    p->setRenderHint(QPainter::Antialiasing);
    QColor color=accent;
    if (button) {
        color.setAlphaF(0.4);
        p->setBrush(Qt::NoBrush);
        p->setPen(QPen(color,1));
        p->drawRoundedRect(rect.adjusted(0.5,0.5,-0.5,-0.5),5,5);
    } else {
        color.setAlphaF(0.18);
        p->setPen(Qt::NoPen);
        p->setBrush(color);
        p->drawRoundedRect(rect.adjusted(1,1,-1,-1),4,4);
    }
    color.setAlphaF(button ? (defaultButton ? 0.2 : 0.8) : 0.72);
    p->setBrush(Qt::NoBrush);
    p->setPen(QPen(color,1));
    p->drawRoundedRect(rect.adjusted(1.5,1.5,-1.5,-1.5),4,4);
    p->restore();
}
void line(QPainter *p,const QPoint &a,const QPoint &b,const QColor &color)
{
    p->save(); p->setPen(color); p->drawLine(a,b); p->restore();
}
}

AmbianceRenderer::AmbianceRenderer()
    : ThemeRenderer(A::metrics())
{
}

namespace
{
// Native KDE schemes supply the dark menu bar and popup roles. If an
// application explicitly chooses an unrelated local palette, respect it
// instead of importing unrelated system chrome.
A::Profile menuProfile(const QPalette &palette)
{
    auto p=A::profileFromPalette(palette);
    if (!QCoreApplication::instance()) return p;
    const KColorScheme window(QPalette::Active,KColorScheme::Window);
    if (window.background().color()!=palette.color(QPalette::Active,QPalette::Window)
        || window.foreground().color()!=palette.color(QPalette::Active,QPalette::WindowText))
        return p;
    const auto group=palette.currentColorGroup();
    const KColorScheme header(group,KColorScheme::Header);
    const KColorScheme menu(group,KColorScheme::Complementary);
    const KColorScheme disabled(QPalette::Disabled,KColorScheme::Complementary);
    p.chrome=header.background().color();
    p.chromeText=header.foreground().color();
    p.menu=menu.background().color();
    p.menuDisabledText=disabled.foreground().color();
    return p;
}
}

void AmbianceRenderer::menuPalette(QPalette &palette, bool menuBar) const
{
    const QPalette source=palette;
    for (auto group : {QPalette::Active,QPalette::Inactive,QPalette::Disabled}) {
        QPalette copy=source;
        copy.setCurrentColorGroup(group);
        const auto p=menuProfile(copy);
        // For popup text, use the complementary foreground if the KDE
        // scheme matches. Otherwise use the palette-derived chrome text.
        QColor fg=group==QPalette::Disabled ? p.menuDisabledText : p.chromeText;
        const KColorScheme window(QPalette::Active,KColorScheme::Window);
        if (!menuBar && window.background().color()==source.color(QPalette::Active,QPalette::Window)
            && window.foreground().color()==source.color(QPalette::Active,QPalette::WindowText))
            fg=KColorScheme(group,KColorScheme::Complementary).foreground().color();
        for (auto role : {QPalette::WindowText,QPalette::Text,QPalette::ButtonText}) palette.setColor(group,role,fg);
        for (auto role : {QPalette::Window,QPalette::Base,QPalette::Button}) palette.setColor(group,role,menuBar ? p.chrome : p.menu);
    }
}
bool AmbianceRenderer::drawPrimitive(QStyle::PrimitiveElement element, const QStyleOption *option,
                               QPainter *painter, bool embeddedRadio) const
{
    if (!option || !painter) return false;
    const auto profile=A::profileFromPalette(option->palette);
    switch(element) {
    case QStyle::PE_PanelMenuBar:
        A::drawMenuBar(painter,option->rect,menuProfile(option->palette));
        return true;
    case QStyle::PE_PanelLineEdit: case QStyle::PE_FrameLineEdit:
        // QSpinBox and editable QComboBox own the surrounding frame.
        // Their frameless child editors must not paint another inset border.
        if (const auto *f=qstyleoption_cast<const QStyleOptionFrame *>(option); f && f->lineWidth==0) {
            if (element==QStyle::PE_PanelLineEdit)
                painter->fillRect(option->rect,option->state.testFlag(QStyle::State_Enabled) ? profile.base : profile.disabledBase);
            return true;
        }
        A::drawEntry(painter,option->rect,profile,option->state); return true;
    case QStyle::PE_IndicatorCheckBox: case QStyle::PE_IndicatorItemViewItemCheck: case QStyle::PE_IndicatorRadioButton: {
        auto indicatorProfile=profile;
        // KDE's CheckIndicator deliberately supplies the Button colour set.
        // Kirigami flattens Window/Base/Button to that set's background.
        // Recover the actual entry and parent roles only when this is a
        // recognizable desktop-bridge indicator with the native button palette.
        if (option->styleObject && option->styleObject->inherits("KQuickStyleItem") &&
            element!=QStyle::PE_IndicatorItemViewItemCheck && QCoreApplication::instance()) {
            const auto group=option->palette.currentColorGroup();
            const KColorScheme button(group,KColorScheme::Button);
            const QColor bg=button.background().color();
            const QColor fg=button.foreground().color();
            if (profile.base==bg && profile.window==bg && profile.button==bg && profile.foreground==fg) {
                const KColorScheme view(group,KColorScheme::View);
                const KColorScheme window(group,KColorScheme::Window);
                const KColorScheme disabledView(QPalette::Disabled,KColorScheme::View);
                indicatorProfile.base=view.background().color();
                indicatorProfile.window=window.background().color();
                indicatorProfile.foreground=window.foreground().color();
                indicatorProfile.disabledBase=disabledView.background().color();
                const bool dark=indicatorProfile.window.lightnessF()<indicatorProfile.foreground.lightnessF();
                indicatorProfile.appearance=dark ? A::Appearance::Dark : A::Appearance::Light;
                indicatorProfile.neutralControlBorder=dark ? A::mix(indicatorProfile.window,indicatorProfile.foreground,0.35) : QColor();
            }
        }
        A::drawIndicator(painter,option->rect,indicatorProfile,option->state,element==QStyle::PE_IndicatorRadioButton);
        return true;
    }
    default: return false;
    }
}

bool AmbianceRenderer::drawControl(QStyle::ControlElement element, const QStyleOption *option,
                             QPainter *painter, bool embeddedProgress) const
{
    if (!option || !painter) return false;
    const auto profile=A::profileFromPalette(option->palette);
    const bool horizontal=option->state.testFlag(QStyle::State_Horizontal);
    switch(element) {
    case QStyle::CE_ScrollBarSlider:
        A::drawScrollHandle(painter,option->rect,profile,option->state,horizontal); return true;
    case QStyle::CE_ProgressBarGroove:
        A::drawProgress(painter,option->rect,profile,0,horizontal,false); return true;
    case QStyle::CE_ProgressBarContents: {
        const auto *progress=qstyleoption_cast<const QStyleOptionProgressBar *>(option);
        if (!progress || (progress->minimum==0 && progress->maximum==0)) return false;
        A::drawProgressContents(painter,option->rect,profile,horizontal); return true;
    }
    default: return false;
    }
}

void AmbianceRenderer::drawBar(QPainter *painter, const QStyleOption *option, const QWidget *widget,
                         bool toolbar, bool horizontal) const
{
    const auto profile=menuProfile(option->palette);
    if (toolbar) painter->fillRect(option->rect,profile.window);
    else A::drawMenuBar(painter,option->rect,profile);
}

void AmbianceRenderer::drawMenuSelection(QPainter *painter, const QStyleOption *option, bool menuBar) const
{
    const auto profile=A::profileFromPalette(option->palette);
    A::drawMenuSelection(painter,option->rect,profile,menuBar);
}

void AmbianceRenderer::drawMenuMark(QPainter *painter, const QRect &rect, const QPalette &palette, bool exclusive, bool enabled, bool selected) const
{
    auto profile=A::profileFromPalette(palette);
    profile.chromeText=palette.color(palette.currentColorGroup(),QPalette::WindowText);
    profile.menuDisabledText=palette.color(QPalette::Disabled,QPalette::WindowText);
    auto state=flags(enabled,false,false,false);
    state.setFlag(QStyle::State_On);
    state.setFlag(QStyle::State_Selected,selected);
    A::drawIndicator(painter,rect,profile,state,exclusive,true);
}

void AmbianceRenderer::drawEntry(QPainter *painter, const QRect &rect, const QPalette &palette, bool enabled, bool focused) const
{
    const auto profile=A::profileFromPalette(palette);
    A::drawEntry(painter,rect,profile,flags(enabled,focused,false,false));
}

void AmbianceRenderer::drawInputButton(QPainter *painter, const QRect &rect, const QPalette &palette, bool enabled, bool focused, bool pressed, bool hovered) const
{
    const auto profile=A::profileFromPalette(palette);
    A::drawButton(painter,rect,profile,flags(enabled,focused,pressed,hovered),false,A::ButtonKind::Notebook);
}

void AmbianceRenderer::drawArrow(QPainter *painter, const QPointF &center, const QColor &color, bool up, qreal size) const
{
    painter->save();
    painter->setRenderHint(QPainter::Antialiasing);
    painter->translate(center);
    const qreal half=qMin(size,qreal(6))/2, sign=up ? -1 : 1;
    painter->setPen(Qt::NoPen);
    painter->setBrush(color);
    painter->drawPolygon(QPolygonF{QPointF(-half,-sign*half/2),QPointF(half,-sign*half/2),QPointF(0,sign*half/2)});
    painter->restore();
}

void AmbianceRenderer::drawTableHeader(QPainter *painter, const QStyleOption *option, bool vertical) const
{
    const auto profile=A::profileFromPalette(option->palette);
    const auto *header=qstyleoption_cast<const QStyleOptionHeader *>(option);
    // Qt does not expose resizability in QStyleOptionHeader. Retain the
    // resize separator for actual sections, not the unused header area.
    A::drawListHeader(painter,option->rect,profile,option->state,vertical,
                      option->direction==Qt::RightToLeft,header!=nullptr);
}

bool AmbianceRenderer::drawCommandButton(QPainter *painter, const QStyleOption *option, const QWidget *widget, bool flat, bool roundButton, bool defaultButton, bool visualFocus) const
{
    const auto profile=A::profileFromPalette(option->palette);
    if (!flat || option->state.testFlag(QStyle::State_MouseOver) || option->state.testFlag(QStyle::State_Sunken) || option->state.testFlag(QStyle::State_On) || visualFocus || defaultButton)
        A::drawButton(painter,option->rect,profile,option->state,defaultButton);
    if (visualFocus && option->state.testFlag(QStyle::State_Enabled))
        focusBorder(painter,option->rect,profile.accent,true,defaultButton);
    return true;
}

void AmbianceRenderer::drawButtonFrame(QPainter *painter, const QRectF &rect, const QPalette &palette, const QHash<QByteArray, bool> &stateProperties, qreal bgAnimation, qreal penAnimation, const QColor &neutralHighlight) const
{
    const auto profile=A::profileFromPalette(palette);
    const auto state=flags(stateProperties.value("enabled",true),stateProperties.value("visualFocus"),stateProperties.value("down")||stateProperties.value("checked"),stateProperties.value("hovered"));
    const bool def=stateProperties.value("defaultButton")&&stateProperties.value("isActiveWindow",true);
    if (!stateProperties.value("flat") || state.testFlag(QStyle::State_MouseOver) || state.testFlag(QStyle::State_Sunken) || state.testFlag(QStyle::State_HasFocus) || def)
        A::drawButton(painter,rect,profile,state,def);
}

bool AmbianceRenderer::drawTabShape(QPainter *painter, const QStyleOptionTab *tabOption, const QWidget *widget, bool dialogNotebook) const
{
    const auto profile=A::profileFromPalette(tabOption->palette);
    Qt::Edge edge=Qt::BottomEdge;
    switch(tabOption->shape) {
    case QTabBar::RoundedSouth: case QTabBar::TriangularSouth: edge=Qt::TopEdge; break;
    case QTabBar::RoundedWest: case QTabBar::TriangularWest: edge=Qt::RightEdge; break;
    case QTabBar::RoundedEast: case QTabBar::TriangularEast: edge=Qt::LeftEdge; break;
    default: break;
    }
    A::drawNotebookTab(painter,tabOption->rect,profile,tabOption->state.testFlag(QStyle::State_Selected),edge);
    return true;
}

void AmbianceRenderer::inactiveTabLabelPalette(QPalette &palette, QPalette::ColorRole role) const
{
    // Screenshot-derived approximation of the GTK2 inactive label tone.
    // Preserve live colour roles and do not alter disabled or selected text.
    for (const auto group : {QPalette::Active, QPalette::Inactive}) {
        const auto foreground=palette.color(group,role);
        const auto background=palette.color(group,QPalette::Window);
        palette.setColor(group,role,A::mix(foreground,background,0.22));
    }
}

void AmbianceRenderer::drawTabBarBase(QPainter *painter, const QStyleOptionTabBarBase *tab) const
{
    frame(painter,tab->rect,QColor(),tabPaneOutline(tab->palette));
}

void AmbianceRenderer::drawDialogNotebookFrame(QPainter *painter, const QPalette &palette, const QRect &rect, const QRect &gap) const
{
    painter->save();
    painter->setClipRegion(QRegion(rect).subtracted(QRegion(gap)),Qt::IntersectClip);
    frame(painter,rect,tabPaneBackground(palette),tabPaneOutline(palette));
    painter->restore();
    if (!gap.isEmpty()) painter->fillRect(gap,tabPaneBackground(palette));
}

QColor AmbianceRenderer::tabPaneBackground(const QPalette &palette) const
{
    const auto profile=A::profileFromPalette(palette);
    return A::shade(profile.window,1.02);
}

QColor AmbianceRenderer::tabPaneOutline(const QPalette &palette) const
{
    return A::shade(tabPaneBackground(palette),A::contrast(0.665,0.8));
}

void AmbianceRenderer::drawGroupBoxFrame(QPainter *painter, const QStyleOption *option) const
{
    frame(painter,option->rect,QColor(),frameOutline(option->palette));
}

void AmbianceRenderer::drawTooltipFrame(QPainter *painter, const QStyleOption *option) const
{
    const auto profile=A::profileFromPalette(option->palette);
    frame(painter,option->rect,profile.tooltip,A::shade(profile.chrome,0.7));
}

void AmbianceRenderer::drawTabClose(QPainter *painter, const QStyleOption *option) const
{
    const auto profile=A::profileFromPalette(option->palette);
    painter->save();
    painter->setRenderHint(QPainter::Antialiasing);
    painter->setPen(QPen(profile.foreground,1.5,Qt::SolidLine,Qt::RoundCap));
    const QPointF c=QRectF(option->rect).center();
    painter->drawLine(c-QPointF(3,3),c+QPointF(3,3));
    painter->drawLine(c+QPointF(-3,3),c+QPointF(3,-3));
    painter->restore();
}

bool AmbianceRenderer::itemViewOwnsFrameFocus(const QWidget *widget) const
{
    const auto *view=qobject_cast<const QAbstractItemView *>(widget);
    // A populated item view already communicates focus through its
    // current item. Empty views retain the existing frame indication.
    return view && view->currentIndex().isValid() &&
        view->window()->windowType()!=Qt::Popup;
}

bool AmbianceRenderer::itemSelectionPalette(QStyleOptionViewItem &option, const QWidget *widget) const
{
    if (!option.state.testFlag(QStyle::State_Selected) ||
        !option.state.testFlag(QStyle::State_Enabled))
        return false;
    const auto *view=qobject_cast<const QAbstractItemView *>(widget ? widget : option.widget);
    if (!view || view->window()->windowType()==Qt::Popup)
        return false;
    // Focus belongs to the entire view, not merely its current item.
    // Preserve accent selection while that view owns keyboard focus.
    const auto *focus=QApplication::focusWidget();
    const bool viewFocused=option.state.testFlag(QStyle::State_HasFocus) ||
        view->hasFocus() || (focus && view->isAncestorOf(focus));
    if (option.state.testFlag(QStyle::State_Active) && viewFocused)
        return false;

    // Maverick base[ACTIVE] = shade(0.94, bg_color). Use the live
    // window and view text roles rather than hard-coded light colours.
    // Keep both highlight roles paired in the complete item delegate.
    for (auto group : {QPalette::Active,QPalette::Inactive}) {
        const QColor window=option.palette.color(group,QPalette::Window);
        const QColor base=option.palette.color(group,QPalette::Base);
        const QColor text=option.palette.color(group,QPalette::Text);
        const QColor alternate=option.palette.color(group,QPalette::AlternateBase);
        QColor neutral=A::shade(window,0.94);
        // Dark is a native adaptation, not a historical GTK2 scheme.
        // The original light formula can nearly disappear on a dark
        // canvas. Derive a lighter neutral from the brighter view
        // surface and its normal text, without using the accent.
        if (base.lightnessF()<text.lightnessF()) {
            const QColor surface=base.lightnessF()>alternate.lightnessF() ? base : alternate;
            neutral=A::mix(surface,text,0.20);
        }
        option.palette.setColor(group,QPalette::Highlight,neutral);
        option.palette.setColor(group,QPalette::HighlightedText,text);
    }
    return true;
}

bool AmbianceRenderer::drawItemSelection(QPainter *painter, const QStyleOptionViewItem *option, const QWidget *widget) const
{
    const auto group=!option->state.testFlag(QStyle::State_Enabled) ? QPalette::Disabled
        : option->state.testFlag(QStyle::State_Active) ? QPalette::Active : QPalette::Inactive;
    const auto *list=qobject_cast<const QListView *>(widget);
    const bool icons=list && list->viewMode()==QListView::IconMode;
    // Complete native delegates may supply a paired neutral selection
    // palette. Standalone primitive callers retain their original roles.
    A::drawItemSelection(painter,option->rect,option->palette.color(group,QPalette::Highlight),icons);
    return true;
}

bool AmbianceRenderer::drawItemFocus(QPainter *painter, const QStyleOption *option, const QWidget *widget) const
{
    // Use the same generic item-view contexts as the shared focus path.
    // A graphics widget can expose a focus primitive without a QWidget.
    const auto *view=qobject_cast<const QAbstractItemView *>(widget);
    if (!view) view=qobject_cast<const QAbstractItemView *>(option->styleObject);
    if (!view && !qobject_cast<const QGraphicsWidget *>(option->styleObject))
        return false;
    const QRectF rect(option->rect);
    if (rect.isEmpty() || !option->state.testFlag(QStyle::State_HasFocus) ||
        !option->state.testFlag(QStyle::State_Enabled)) return true;
    const bool selected=option->state.testFlag(QStyle::State_Selected);
    const auto group=option->state.testFlag(QStyle::State_Active) ? QPalette::Active : QPalette::Inactive;
    const auto *list=qobject_cast<const QListView *>(view);
    // GtkIconView omits its separate focus painter; keep keyboard focus
    // visible when Qt permits a focused but unselected icon.
    if (selected && list && list->viewMode()==QListView::IconMode)
        return true;
    painter->save();
    painter->setClipRect(rect,Qt::IntersectClip);
    if (selected) {
        // Murrine focusstyle 3 falls back to classic focus on selected
        // tree rows: one foreground colour, 70% alpha, 1px on/off.
        QColor color=option->palette.color(group,QPalette::HighlightedText);
        color.setAlphaF(0.7);
        QPen pen(color,1,Qt::CustomDashLine,Qt::FlatCap,Qt::MiterJoin);
        pen.setDashPattern({1.0,1.0});
        pen.setDashOffset(1.5);
        painter->setRenderHint(QPainter::Antialiasing,false);
        painter->setBrush(Qt::NoBrush);
        painter->setPen(pen);
        painter->drawRect(rect.adjusted(0.5,0.5,-0.5,-0.5));
    } else if (rect.width()>3 && rect.height()>3) {
        // Original treeview radius 2, inset 1, fill .18, border .72.
        QColor color=option->palette.color(group,QPalette::Highlight);
        painter->setRenderHint(QPainter::Antialiasing,true);
        color.setAlphaF(0.18);
        painter->setBrush(color);
        painter->setPen(Qt::NoPen);
        painter->drawRoundedRect(rect.adjusted(1,1,-1,-1),2,2);
        color.setAlphaF(0.72);
        painter->setBrush(Qt::NoBrush);
        painter->setPen(QPen(color,1));
        painter->drawRoundedRect(rect.adjusted(1.5,1.5,-1.5,-1.5),2,2);
    }
    painter->restore();
    return true;
}

void AmbianceRenderer::drawStatusBar(QPainter *painter, const QStyleOption *option) const
{
    const QRect r=option->rect;
    if (r.isEmpty()) return;
    const auto profile=A::profileFromPalette(option->palette);
    // Murrine statusbar: shade[3] followed by shade[0].
    // Maverick overrides contrast to 1.2 in the statusbar style.
    painter->save();
    painter->setClipRect(r,Qt::IntersectClip);
    painter->setRenderHint(QPainter::Antialiasing,false);
    painter->fillRect(QRect(r.x(),r.y(),r.width(),1),
                      A::shade(profile.window,A::contrast(0.82,1.2)));
    if (r.height()>1)
        painter->fillRect(QRect(r.x(),r.y()+1,r.width(),1),
                          A::shade(profile.window,A::contrast(1.065,1.2)));
    painter->restore();
}

void AmbianceRenderer::drawRubberBand(QPainter *painter, const QStyleOption *option) const
{
    const auto profile=A::profileFromPalette(option->palette);
    QColor fill=profile.accent; fill.setAlphaF(0.20);
    frame(painter,option->rect,fill,focusedFrameOutline(option->palette));
}

void AmbianceRenderer::drawSplitter(QPainter *painter, const QStyleOption *option) const
{
    const QRect r=option->rect;
    if (r.isEmpty()) return;
    const auto profile=A::profileFromPalette(option->palette);
    // Murrine handlestyle 1: three 4px bars at 3px spacing, each
    // followed by a one-pixel highlight. Keep Qt's native handle extent.
    const bool horizontal=option->state.testFlag(QStyle::State_Horizontal);
    const QColor dark=A::shade(profile.window,A::contrast(0.75,0.6));
    const QColor light=A::shade(profile.window,A::contrast(1.065,0.6));
    const int x=r.x()+r.width()/2;
    const int y=r.y()+r.height()/2;
    painter->save();
    painter->setClipRect(r,Qt::IntersectClip);
    painter->setRenderHint(QPainter::Antialiasing,false);
    painter->fillRect(r,profile.window);
    for (int offset : {-3,0,3}) {
        const QRect mark=horizontal ? QRect(x-2,y+offset,4,1) : QRect(x+offset,y-2,1,4);
        const QRect highlight=mark.translated(horizontal ? 0 : -1,horizontal ? 1 : 0);
        painter->fillRect(mark,dark);
        painter->fillRect(highlight,light);
    }
    painter->restore();
}

void AmbianceRenderer::drawPopupFrame(QPainter *painter, const QStyleOption *option) const
{
    const auto profile=menuProfile(option->palette);
    A::drawMenuPanel(painter,option->rect,profile);
}

void AmbianceRenderer::drawMenuPanel(QPainter *painter, const QStyleOption *option) const
{
    const auto profile=menuProfile(option->palette);
    A::drawMenuPanel(painter,option->rect,profile);
}

QColor AmbianceRenderer::popupBackground(const QPalette &palette) const
{
    const auto profile=menuProfile(palette);
    return profile.menu;
}

QColor AmbianceRenderer::popupOutline(const QPalette &palette) const
{
    const auto profile=menuProfile(palette);
    return A::shade(profile.menu,A::contrast(0.896,0.6));
}

void AmbianceRenderer::drawSliderFocus(QPainter *painter, const QRect &rect, const QPalette &palette) const
{
    const auto profile=A::profileFromPalette(palette);
    Q_UNUSED(palette);
    focusBorder(painter,rect,profile.accent,false);
}

void AmbianceRenderer::drawSlider(QPainter *painter, const QStyleOptionSlider *sliderOption, const QRect &grooveRect, const QRect &handleRect) const
{
    const auto profile=A::profileFromPalette(sliderOption->palette);
    const bool horizontal=sliderOption->orientation==Qt::Horizontal;
    const qreal span=qreal(sliderOption->maximum)-sliderOption->minimum;
    const qreal fraction=span>0 ? (qreal(sliderOption->sliderPosition)-sliderOption->minimum)/span : 0;
    const bool reverse=sliderOption->upsideDown != (horizontal && sliderOption->direction==Qt::RightToLeft);
    if (sliderOption->subControls & QStyle::SC_SliderGroove)
        A::drawScaleTrough(painter,grooveRect,profile,sliderOption->state,fraction,horizontal,reverse);
    if (sliderOption->subControls & QStyle::SC_SliderHandle)
        A::drawScaleHandle(painter,handleRect,profile,sliderOption->state,horizontal);
}

QColor AmbianceRenderer::verticalSliderTickColor(const QPalette &palette) const
{
    return frameOutline(palette);
}

void AmbianceRenderer::drawDialGroove(QPainter *painter, const QRectF &groove, const QPalette &palette, qreal thickness, qreal first, qreal last, qreal current, bool enabled) const
{
    const auto profile=A::profileFromPalette(palette);
    painter->save();
    painter->setBrush(Qt::NoBrush);
    painter->setPen(QPen(frameOutline(palette),thickness,Qt::SolidLine,Qt::FlatCap));
    constexpr qreal degrees16=2880.0/3.14159265358979323846;
    painter->drawArc(groove,qRound(first*degrees16),qRound((last-first)*degrees16));
    if (enabled) {
        painter->setPen(QPen(profile.accent,thickness,Qt::SolidLine,Qt::FlatCap));
        painter->drawArc(groove,qRound(first*degrees16),qRound((current-first)*degrees16));
    }
    painter->restore();
}

void AmbianceRenderer::drawScrollBarTrough(QPainter *painter, const QStyleOption *option) const
{
    const auto profile=A::profileFromPalette(option->palette);
    A::drawScrollTrough(painter,option->rect,profile,option->state.testFlag(QStyle::State_Horizontal));
}

void AmbianceRenderer::drawToolBoxTab(QPainter *painter, const QRect &rect, const QPalette &palette, bool selected) const
{
    const auto profile=A::profileFromPalette(palette);
    A::drawNotebookTab(painter,rect,profile,selected,Qt::BottomEdge);
}

void AmbianceRenderer::drawSizeGrip(QPainter *painter, const QStyleOption *option) const
{
    painter->save();
    painter->setPen(frameOutline(option->palette));
    const auto *grip=qstyleoption_cast<const QStyleOptionSizeGrip *>(option);
    const Qt::Corner corner=grip ? grip->corner : option->direction==Qt::RightToLeft ? Qt::BottomLeftCorner : Qt::BottomRightCorner;
    const bool left=corner==Qt::BottomLeftCorner || corner==Qt::TopLeftCorner;
    const bool top=corner==Qt::TopLeftCorner || corner==Qt::TopRightCorner;
    for(int y=0;y<3;++y) for(int x=0;x<3-y;++x)
        painter->drawPoint(left ? option->rect.left()+3+x*3 : option->rect.right()-3-x*3,
                           top ? option->rect.top()+3+y*3 : option->rect.bottom()-3-y*3);
    painter->restore();
}

namespace {
void drawEtchedSeparator(QPainter *painter, const QRect &r, const QColor &background, bool vertical)
{
    if (r.isEmpty()) return;
    // Maverick separatorstyle 0: two adjacent strokes, each at 50%
    // opacity, using the original contrast-adjusted shade factors.
    QColor dark=A::shade(background,A::contrast(0.7,0.6));
    QColor light=A::shade(background,A::contrast(1.3,0.6));
    dark.setAlphaF(0.5);
    light.setAlphaF(0.5);
    const int x=r.x()+qMax(0,(r.width()-2)/2);
    const int y=r.y()+qMax(0,(r.height()-2)/2);
    painter->save();
    painter->setClipRect(r,Qt::IntersectClip);
    painter->setRenderHint(QPainter::Antialiasing,false);
    if (vertical) {
        painter->fillRect(QRect(x,r.y(),1,r.height()),dark);
        if (r.width()>1) painter->fillRect(QRect(x+1,r.y(),1,r.height()),light);
    } else {
        painter->fillRect(QRect(r.x(),y,r.width(),1),dark);
        if (r.height()>1) painter->fillRect(QRect(r.x(),y+1,r.width(),1),light);
    }
    painter->restore();
}
}

void AmbianceRenderer::drawToolbarSeparator(QPainter *painter, const QStyleOption *option, bool humanToolbar) const
{
    Q_UNUSED(humanToolbar);
    // Preserve the supplied native extent; no application-name checks.
    const bool vertical=option->state.testFlag(QStyle::State_Horizontal);
    const auto profile=A::profileFromPalette(option->palette);
    drawEtchedSeparator(painter,option->rect,profile.window,vertical);
}

void AmbianceRenderer::drawMenuSeparator(QPainter *painter, const QRect &contentsRect, const QPalette &palette) const
{
    drawEtchedSeparator(painter,contentsRect,menuProfile(palette).menu,false);
}

void AmbianceRenderer::drawStyledPanelFrame(QPainter *painter, const QStyleOption *option, bool focused) const
{
    // Murrine scrolled_window/viewport: one square stroke in shade[5].
    // A Qt styled panel reserves exactly this one logical pixel. Its
    // viewport/content owns the interior; do not fill it or overlay a shadow.
    const QRect r=option->rect;
    if (r.isEmpty()) return;
    const QColor outline=focused ? focusedFrameOutline(option->palette) : frameOutline(option->palette);
    if (r.width()==1 || r.height()==1) {
        painter->fillRect(r,outline);
        return;
    }
    frame(painter,r,QColor(),outline);
}

void AmbianceRenderer::drawShapedFrame(QPainter *painter, const QStyleOptionFrame *option) const
{
    frame(painter,option->rect,QColor(),frameOutline(option->palette));
}

bool AmbianceRenderer::drawJoinedToolButton(QPainter *painter, const QStyleOptionToolButton *option,
                                            const QRect &button, const QRect &menu, bool toolbar) const
{
    if (button.isEmpty() || menu.isEmpty()) return false;
    const auto profile=A::profileFromPalette(option->palette);
    const bool enabled=option->state.testFlag(QStyle::State_Enabled);
    const bool hovered=enabled && option->state.testFlag(QStyle::State_MouseOver);
    const bool pressed=enabled && option->state.testFlag(QStyle::State_Sunken);
    const bool checked=option->state.testFlag(QStyle::State_On);
    const bool focused=enabled && option->state.testFlag(QStyle::State_HasFocus)
        && option->state.testFlag(QStyle::State_KeyboardFocusChange);
    const bool flat=option->state.testFlag(QStyle::State_AutoRaise);
    if (flat && !hovered && !pressed && !checked && !focused) return true;
    const QRect whole=button.united(menu).intersected(option->rect);
    const auto kind=toolbar ? A::ButtonKind::Notebook : A::ButtonKind::Command;
    const auto paintPart=[&](const QRect &part,QStyle::SubControl control) {
        if (!option->subControls.testFlag(control)) return;
        auto state=option->state;
        const bool active=option->activeSubControls.testFlag(control);
        state.setFlag(QStyle::State_Sunken,pressed && (active || option->activeSubControls==QStyle::SC_None));
        state.setFlag(QStyle::State_MouseOver,hovered && (active || option->activeSubControls==QStyle::SC_None));
        state.setFlag(QStyle::State_On,checked && control==QStyle::SC_ToolButton);
        painter->save();
        painter->setClipRect(part.intersected(whole),Qt::IntersectClip);
        A::drawButton(painter,whole,profile,state,false,kind);
        if (focused) focusBorder(painter,whole,profile.accent,true);
        painter->restore();
    };
    paintPart(button,QStyle::SC_ToolButton);
    paintPart(menu,QStyle::SC_ToolButtonMenu);
    // Native rectangles are already in visual coordinates.
    if (option->subControls.testFlag(QStyle::SC_ToolButtonMenu) && whole.height()>6) {
        const int x=menu.left()<button.left() ? menu.right() : menu.left();
        painter->save();
        painter->setClipRect(menu.intersected(whole),Qt::IntersectClip);
        painter->setRenderHint(QPainter::Antialiasing,false);
        painter->fillRect(QRect(x,whole.top()+3,1,whole.height()-6),splitButtonSeparator(option->palette));
        painter->restore();
    }
    return true;
}

void AmbianceRenderer::drawToolbarButton(QPainter *painter, const QStyleOption *option) const
{
    const auto profile=A::profileFromPalette(option->palette);
    // Maverick GtkToolbar buttons inherit notebook_button, not button.
    if (option->state.testFlag(QStyle::State_MouseOver) || option->state.testFlag(QStyle::State_Sunken) || option->state.testFlag(QStyle::State_On) || option->state.testFlag(QStyle::State_HasFocus))
        A::drawButton(painter,option->rect,profile,option->state,false,A::ButtonKind::Notebook);
}

void AmbianceRenderer::drawSpinStepper(QPainter *painter, const QRect &panel, const QPalette &palette, bool hover, Qt::LayoutDirection direction) const
{
    const auto profile=A::profileFromPalette(palette);
    A::drawButton(painter,panel,profile,flags(true,false,false,hover),false,A::ButtonKind::Notebook);
}

QColor AmbianceRenderer::frameOutline(const QPalette &palette) const
{
    const auto profile=A::profileFromPalette(palette);
    return A::shade(profile.window,A::contrast(0.665,0.6));
}

QColor AmbianceRenderer::focusedFrameOutline(const QPalette &palette) const
{
    const auto profile=A::profileFromPalette(palette);
    return profile.accent;
}

QColor AmbianceRenderer::sidePanelOutline(const QPalette &palette) const
{
    return frameOutline(palette);
}

QColor AmbianceRenderer::entryOutline(const QPalette &palette) const
{
    const auto profile=A::profileFromPalette(palette);
    return A::shade(profile.window,A::contrast(0.5,0.6));
}

QColor AmbianceRenderer::itemColumnSeparator(const QPalette &palette) const
{
    const auto profile=A::profileFromPalette(palette);
    // Subtle GTK2-style vertical grid line, derived from the view roles.
    return A::mix(profile.base,profile.text,0.17);
}

QColor AmbianceRenderer::splitButtonSeparator(const QPalette &palette) const
{
    return frameOutline(palette);
}

QColor AmbianceRenderer::entryOutline(const QPalette &palette, bool enabled) const
{
    const auto profile=A::profileFromPalette(palette);
    return A::shade(profile.window,A::contrast(enabled ? 0.5 : 0.75,0.6));
}

bool AmbianceRenderer::drawSpinPanel(QPainter *painter, const QStyleOptionSpinBox *option, const QRect &up, const QRect &down) const
{
    const auto profile=A::profileFromPalette(option->palette);
    const QRect panel=up.united(down);
    if (panel.isEmpty()) return false;
    // Murrine spinbuttonstyle 0: one button surface, with pressed
    // half rendered only when active. Preserve Qt's subcontrol geometry.
    const bool enabled=option->state.testFlag(QStyle::State_Enabled);
    const bool pressed=enabled && option->state.testFlag(QStyle::State_Sunken);
    const auto baseState=flags(enabled,false,false,false);
    QRegion clip;
    if (option->subControls.testFlag(QStyle::SC_SpinBoxUp)) clip+=up;
    if (option->subControls.testFlag(QStyle::SC_SpinBoxDown)) clip+=down;
    if (clip.isEmpty()) return true;
    painter->save();
    painter->setClipRegion(clip,Qt::IntersectClip);
    A::drawButton(painter,panel,profile,baseState,false,A::ButtonKind::Notebook);
    if (pressed) {
        const bool upper=option->activeSubControls.testFlag(QStyle::SC_SpinBoxUp) && option->stepEnabled.testFlag(QAbstractSpinBox::StepUpEnabled);
        const bool lower=option->activeSubControls.testFlag(QStyle::SC_SpinBoxDown) && option->stepEnabled.testFlag(QAbstractSpinBox::StepDownEnabled);
        if (upper || lower) {
            painter->save();
            painter->setClipRegion(upper && lower ? QRegion(panel) : QRegion(upper ? up : down),Qt::IntersectClip);
            A::drawButton(painter,panel,profile,baseState|QStyle::State_Sunken,false,A::ButtonKind::Notebook);
            painter->restore();
        }
    }
    painter->restore();
    return true;
}

bool AmbianceRenderer::drawDeterminateProgress(QPainter *painter, const QStyleOptionProgressBar *option, const QRect &groove) const
{
    const auto profile=A::profileFromPalette(option->palette);
    if (option->minimum==0 && option->maximum==0) return false;
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
    const bool horizontal=option->state.testFlag(QStyle::State_Horizontal);
#else
    const bool horizontal=option->orientation==Qt::Horizontal;
#endif
    const qreal span=qreal(option->maximum)-option->minimum;
    const qreal fraction=span>0 ? (qreal(option->progress)-option->minimum)/span : (option->progress>=option->maximum ? 1 : 0);
    const bool reverse=((horizontal && option->direction==Qt::RightToLeft) || !horizontal) != option->invertedAppearance;
    A::drawProgress(painter,groove,profile,fraction,horizontal,reverse);
    return true;
}

bool AmbianceRenderer::drawComboSurface(QPainter *p, const QStyleOptionComboBox *option, const QRect &arrow) const
{
    const auto profile=A::profileFromPalette(option->palette);
    const bool enabled=option->state.testFlag(QStyle::State_Enabled);
    auto state=option->state;
    if (state.testFlag(QStyle::State_On)) state.setFlag(QStyle::State_Sunken);
    if (!option->editable || arrow.isEmpty()) {
        if (option->subControls.testFlag(QStyle::SC_ComboBoxFrame))
            A::drawButton(p,option->rect,profile,state);
        return true;
    }
    // One outer entry border and one contiguous button segment. Extend the
    // button into the field before clipping so the shared seam is square.
    if (option->subControls.testFlag(QStyle::SC_ComboBoxFrame))
        A::drawEntry(p,option->rect,profile,state);
    if (option->subControls.testFlag(QStyle::SC_ComboBoxArrow)) {
        const bool rtl=option->direction==Qt::RightToLeft;
        QRect extended=arrow;
        if (rtl) extended.adjust(0,0,6,0);
        else extended.adjust(-6,0,0,0);
        p->save();
        p->setClipRect(arrow,Qt::IntersectClip);
        A::drawButton(p,extended,profile,state,false,A::ButtonKind::Notebook);
        p->restore();
        const qreal x=rtl ? arrow.right()+0.5 : arrow.left()+0.5;
        p->save();
        p->setPen(QPen(enabled ? entryOutline(option->palette) : entryOutline(option->palette,false),1));
        p->drawLine(QPointF(x,option->rect.top()+2),QPointF(x,option->rect.bottom()-1));
        p->restore();
    }
    return true;
}

bool AmbianceRenderer::drawComboArrow(QPainter *p, const QStyleOptionComboBox *option, const QRect &rect) const
{
    const auto profile=A::profileFromPalette(option->palette);
    const bool enabled=option->state.testFlag(QStyle::State_Enabled);
    const QColor color=enabled ? A::mix(profile.foreground,profile.button,0.28) : profile.disabledButtonText;
    drawArrow(p,QRectF(rect).center(),color,false,7);
    return true;
}

bool AmbianceRenderer::drawScrollStepper(QPainter *p, const QRect &rect, const QStyleOptionSlider *option, bool add) const
{
    const auto profile=A::profileFromPalette(option->palette);
    if (rect.isEmpty()) return true;
    const bool horizontal=option->state.testFlag(QStyle::State_Horizontal);
    const bool reverse=horizontal && option->direction==Qt::RightToLeft;
    const bool enabled=option->state.testFlag(QStyle::State_Enabled) &&
        (add ? option->sliderValue<option->maximum : option->sliderValue>option->minimum);
    const auto control=add ? QStyle::SC_ScrollBarAddLine : QStyle::SC_ScrollBarSubLine;
    const bool active=enabled && option->activeSubControls.testFlag(control);
    const QRectF panel=QRectF(rect).adjusted(0.5,0.5,-0.5,-0.5);
    p->save();
    p->setClipRect(rect,Qt::IntersectClip);
    p->setRenderHint(QPainter::Antialiasing);
    const QColor fill=A::shade(profile.window,active && option->state.testFlag(QStyle::State_Sunken) ? 0.92 : 1.02);
    p->setPen(QPen(A::shade(profile.window,0.85),1));
    p->setBrush(fill);
    p->drawRoundedRect(panel,4,4);
    p->translate(QRectF(rect).center());
    if (horizontal) p->rotate(90);
    drawArrow(p,QPointF(),enabled ? profile.foreground : profile.disabledButtonText,horizontal ? add!=reverse : !add,5);
    p->restore();
    return true;
}
}
