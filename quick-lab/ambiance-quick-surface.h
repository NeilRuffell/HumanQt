// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once

#include <QQuickPaintedItem>
#include <QPalette>
#include <QColor>

// Build-tree prototype. The renderer is compiled from the exact shared
// surface source, not reimplemented as QML gradients.
class AmbianceQuickSurface : public QQuickPaintedItem
{
    Q_OBJECT
    Q_PROPERTY(bool handle MEMBER m_handle NOTIFY surfaceChanged)
    Q_PROPERTY(bool switchIndicator MEMBER m_switchIndicator NOTIFY surfaceChanged)
    Q_PROPERTY(bool checked MEMBER m_checked NOTIFY surfaceChanged)
    Q_PROPERTY(bool focused MEMBER m_focused NOTIFY surfaceChanged)
    Q_PROPERTY(qreal visualPosition MEMBER m_visualPosition NOTIFY surfaceChanged)
    Q_PROPERTY(QColor themeBackground MEMBER m_themeBackground NOTIFY surfaceChanged)
    Q_PROPERTY(QColor themeForeground MEMBER m_themeForeground NOTIFY surfaceChanged)
    Q_PROPERTY(QColor themeHighlight MEMBER m_themeHighlight NOTIFY surfaceChanged)
    Q_PROPERTY(QColor themeHighlightedText MEMBER m_themeHighlightedText NOTIFY surfaceChanged)
    Q_PROPERTY(bool horizontal MEMBER m_horizontal NOTIFY surfaceChanged)
    Q_PROPERTY(bool pressed MEMBER m_pressed NOTIFY surfaceChanged)
    Q_PROPERTY(bool hovered MEMBER m_hovered NOTIFY surfaceChanged)
    Q_PROPERTY(qreal start MEMBER m_start NOTIFY surfaceChanged)
    Q_PROPERTY(qreal end MEMBER m_end NOTIFY surfaceChanged)
    Q_PROPERTY(int handleLength READ handleLength CONSTANT)
    Q_PROPERTY(int handleThickness READ handleThickness CONSTANT)
    Q_PROPERTY(int grooveThickness READ grooveThickness CONSTANT)
public:
    explicit AmbianceQuickSurface(QQuickItem *parent=nullptr);
    int handleLength() const;
    int handleThickness() const;
    int grooveThickness() const;
    void paint(QPainter *painter) override;

protected:
    bool eventFilter(QObject *watched,QEvent *event) override;

Q_SIGNALS:
    void surfaceChanged();

private:
    bool m_handle=false;
    bool m_switchIndicator=false;
    bool m_checked=false;
    bool m_focused=false;
    qreal m_visualPosition=0;
    QColor m_themeBackground;
    QColor m_themeForeground;
    QColor m_themeHighlight;
    QColor m_themeHighlightedText;
    bool m_horizontal=true;
    bool m_pressed=false;
    bool m_hovered=false;
    qreal m_start=0;
    qreal m_end=0;
    QPalette m_palette;
};
