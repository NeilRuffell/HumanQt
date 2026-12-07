// SPDX-License-Identifier: GPL-3.0-or-later
#include "ambiance-quick-surface.h"
#include "../kstyle/ambiancesurfaces.h"
#include <QGuiApplication>
#include <QPainter>

namespace A = Breeze::Ambiance;

AmbianceQuickSurface::AmbianceQuickSurface(QQuickItem *parent)
    : QQuickPaintedItem(parent), m_palette(QGuiApplication::palette())
{
    setAntialiasing(true);
    connect(this,&AmbianceQuickSurface::surfaceChanged,this,[this] { update(); });
    connect(this,&QQuickItem::enabledChanged,this,[this] { update(); });
    connect(qGuiApp,&QGuiApplication::paletteChanged,this,[this](const QPalette &palette) {
        m_palette=palette;
        update();
    });
}

int AmbianceQuickSurface::handleLength() const { return A::metrics().Slider_HandleLength; }
int AmbianceQuickSurface::handleThickness() const { return A::metrics().Slider_HandleThickness; }
int AmbianceQuickSurface::grooveThickness() const { return A::metrics().Slider_GrooveThickness; }

void AmbianceQuickSurface::paint(QPainter *painter)
{
    QPalette palette=m_palette;
    palette.setCurrentColorGroup(isEnabled() ? QPalette::Active : QPalette::Disabled);
    const auto profile=A::profileFromPalette(palette);
    QStyle::State state=QStyle::State_None;
    if (isEnabled()) state|=QStyle::State_Enabled;
    if (m_pressed) state|=QStyle::State_Sunken;
    if (m_hovered) state|=QStyle::State_MouseOver;
    const QRectF rect(0,0,width(),height());
    if (m_handle)
        A::drawScaleHandle(painter,rect,profile,state,m_horizontal);
    else
        A::drawScaleRangeTrough(painter,rect,profile,state,m_start,m_end,m_horizontal);
}
