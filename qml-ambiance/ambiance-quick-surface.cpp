// SPDX-License-Identifier: GPL-3.0-or-later
#include "ambiance-quick-surface.h"
#include "../kstyle/ambiancesurfaces.h"
#include <QGuiApplication>
#include <QEvent>
#include <QPainter>

namespace A = Breeze::Ambiance;

AmbianceQuickSurface::AmbianceQuickSurface(QQuickItem *parent)
    : QQuickPaintedItem(parent), m_palette(QGuiApplication::palette())
{
    setAntialiasing(true);
    connect(this,&AmbianceQuickSurface::surfaceChanged,this,[this] { update(); });
    connect(this,&QQuickItem::enabledChanged,this,[this] { update(); });
    qGuiApp->installEventFilter(this);
}

bool AmbianceQuickSurface::eventFilter(QObject *watched,QEvent *event)
{
    if (watched==qGuiApp && event->type()==QEvent::ApplicationPaletteChange) {
        m_palette=QGuiApplication::palette();
        update();
    }
    return QQuickPaintedItem::eventFilter(watched,event);
}

int AmbianceQuickSurface::handleLength() const { return A::metrics().Slider_HandleLength; }
int AmbianceQuickSurface::handleThickness() const { return A::metrics().Slider_HandleThickness; }
int AmbianceQuickSurface::grooveThickness() const { return A::metrics().Slider_GrooveThickness; }

void AmbianceQuickSurface::paint(QPainter *painter)
{
    QPalette palette=m_palette;
    palette.setCurrentColorGroup(isEnabled() ? QPalette::Active : QPalette::Disabled);
    // Match the role remapping used by KDE's StyleItem for sliders.
    // QML supplies the live Kirigami Button set, including its active,
    // inactive or disabled colours, rather than using the global Window.
    if (m_themeBackground.isValid() && m_themeForeground.isValid()) {
        for (auto group : {QPalette::Active,QPalette::Inactive,QPalette::Disabled}) {
            for (auto role : {QPalette::Window,QPalette::Base,QPalette::Button})
                palette.setColor(group,role,m_themeBackground);
            for (auto role : {QPalette::WindowText,QPalette::Text,QPalette::ButtonText})
                palette.setColor(group,role,m_themeForeground);
            if (m_themeHighlight.isValid()) {
                palette.setColor(group,QPalette::Highlight,m_themeHighlight);
#if QT_VERSION >= QT_VERSION_CHECK(6, 6, 0)
                palette.setColor(group,QPalette::Accent,m_themeHighlight);
#endif
            }
            if (m_themeHighlightedText.isValid())
                palette.setColor(group,QPalette::HighlightedText,m_themeHighlightedText);
        }
    }
    const auto profile=A::profileFromPalette(palette);
    QStyle::State state=QStyle::State_None;
    if (isEnabled()) state|=QStyle::State_Enabled;
    if (m_pressed) state|=QStyle::State_Sunken;
    if (m_hovered) state|=QStyle::State_MouseOver;
    const QRectF rect(0,0,width(),height());
    if (m_switchIndicator) {
        // No historical GTK2 switch fixture exists. Compose an adaptation
        // from the native glazed command button surfaces instead.
        const qreal thumbWidth=qMin(height(),width()/2);
        const QRectF track=rect.adjusted(0,2,0,-2);
        auto trackProfile=profile;
        if (m_checked) {
            trackProfile.button=A::mix(profile.window,profile.accent,0.85);
            trackProfile.disabledButton=A::mix(profile.window,profile.accent,0.25);
        }
        QStyle::State trackState=state;
        trackState|=QStyle::State_Sunken;
        A::drawButton(painter,track,trackProfile,trackState);
        const qreal pos=qBound(qreal(0),m_visualPosition,qreal(1));
        A::drawButton(painter,QRectF(pos*qMax(qreal(0),width()-thumbWidth),0,thumbWidth,height()),
                      profile,state);
        if (m_focused && isEnabled()) {
            painter->save();
            painter->setRenderHint(QPainter::Antialiasing,true);
            painter->setPen(QPen(profile.accent,1));
            painter->setBrush(Qt::NoBrush);
            painter->drawRoundedRect(rect.adjusted(0.5,0.5,-0.5,-0.5),4,4);
            painter->restore();
        }
    } else if (m_handle)
        A::drawScaleHandle(painter,rect,profile,state,m_horizontal);
    else
        A::drawScaleRangeTrough(painter,rect,profile,state,m_start,m_end,m_horizontal);
}
