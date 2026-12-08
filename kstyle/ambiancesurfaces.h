// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once

#include "thememetrics.h"

#include <QColor>
#include <QPalette>
#include <QRectF>
#include <QStyle>

class QPainter;

namespace Breeze::Ambiance
{
enum class Appearance { Light, Dark };
enum class ButtonKind { Command, Notebook };

// Semantic rendering roles. The live style derives these from QPalette;
// the historical reference lab also has explicit reference profiles.
struct Profile {
    Appearance appearance = Appearance::Light;
    QColor window;
    QColor foreground;
    QColor base;
    QColor text;
    QColor button;
    QColor disabledButton;
    QColor disabledButtonText;
    QColor chrome;
    QColor chromeText;
    QColor menu;
    QColor menuDisabledText;
    QColor tooltip;
    QColor tooltipText;
    QColor accent;
    QColor selectedText;
    QColor link;
    QColor disabledText;
    QColor disabledBase;
    QColor neutralControlBorder;
    QColor rangeHandle;
};

Profile profile(Appearance appearance, const QColor &accent = {});
Profile profileFromPalette(const QPalette &palette);
ThemeMetrics metrics();
QPalette palette(const Profile &profile);

// Murrine 0.98.1.1 shade semantics: scale HSL lightness AND saturation.
QColor shade(const QColor &color, qreal factor);
QColor mix(const QColor &first, const QColor &second, qreal amount);
qreal contrast(qreal value, qreal factor);

void drawButton(QPainter *painter, const QRectF &rect, const Profile &profile,
                QStyle::State state, bool defaultButton = false,
                ButtonKind kind = ButtonKind::Command);
void drawListHeader(QPainter *painter, const QRectF &rect, const Profile &profile,
                    QStyle::State state, bool vertical, bool rtl, bool separator);
void drawEntry(QPainter *painter, const QRectF &rect, const Profile &profile,
               QStyle::State state);
void drawMenuBar(QPainter *painter, const QRectF &rect, const Profile &profile);
void drawMenuPanel(QPainter *painter, const QRectF &rect, const Profile &profile);
void drawMenuSelection(QPainter *painter, const QRectF &rect, const Profile &profile,
                       bool menuBar);

void drawIndicator(QPainter *painter, const QRectF &rect, const Profile &profile,
                   QStyle::State state, bool radio, bool inMenu = false);
void drawScaleTrough(QPainter *painter, const QRectF &rect, const Profile &profile,
                     QStyle::State state, qreal fraction, bool horizontal, bool reverse);
// Normalized visual positions, measured from left/top regardless of layout.
void drawScaleRangeTrough(QPainter *painter, const QRectF &rect, const Profile &profile,
                          QStyle::State state, qreal start, qreal end, bool horizontal);
void drawScaleHandle(QPainter *painter, const QRectF &rect, const Profile &profile,
                     QStyle::State state, bool horizontal);
void drawScrollTrough(QPainter *painter, const QRectF &rect, const Profile &profile, bool horizontal);
void drawScrollHandle(QPainter *painter, const QRectF &rect, const Profile &profile,
                      QStyle::State state, bool horizontal);
void drawProgress(QPainter *painter, const QRectF &rect, const Profile &profile,
                   qreal fraction, bool horizontal, bool reverse);
void drawProgressContents(QPainter *painter, const QRectF &rect, const Profile &profile, bool horizontal);
void drawItemSelection(QPainter *painter, const QRectF &rect, const QColor &fill, bool icons);
void drawNotebookTab(QPainter *painter, const QRectF &rect, const Profile &profile,
                     bool selected, Qt::Edge paneEdge);
}
