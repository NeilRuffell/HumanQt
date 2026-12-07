// SPDX-License-Identifier: GPL-3.0-or-later
#include "../kstyle/ambiancesurfaces.h"

#include <QApplication>
#include <QImage>
#include <QPainter>
#include <QWidget>
#include <QDebug>

namespace A = Breeze::Ambiance;
using S = QStyle;

class SurfaceLab final : public QWidget
{
public:
    SurfaceLab()
    {
        setWindowTitle(QStringLiteral("Ambiance 10.10 — source-derived surface preview"));
        resize(840, 660);
        setMinimumSize(840, 660);
    }

protected:
    void paintEvent(QPaintEvent *) override
    {
        QPainter p(this);
        p.fillRect(rect(), QColor("#808080"));
        paintProfile(p, QRect(10,10,400,640), A::profile(A::Appearance::Light), QStringLiteral("Maverick light"));
        paintProfile(p, QRect(430,10,400,640), A::profile(A::Appearance::Dark), QStringLiteral("Dark adaptation"));
    }

private:
    static void paintProfile(QPainter &p, const QRect &rect, const A::Profile &profile, const QString &title)
    {
        p.save();
        p.translate(rect.topLeft());
        p.fillRect(QRect(0,0,rect.width(),rect.height()), profile.window);
        A::drawMenuBar(&p, QRectF(0,0,rect.width(),30), profile);
        p.setPen(profile.chromeText);
        p.drawText(QRect(10,0,110,30), Qt::AlignVCenter, title);
        A::drawMenuSelection(&p, QRectF(120,1,58,28), profile, true);
        p.setPen(profile.selectedText);
        p.drawText(QRect(120,1,58,28), Qt::AlignCenter, QStringLiteral("Edit"));
        p.setPen(profile.chromeText);
        p.drawText(QRect(188,0,80,30), Qt::AlignVCenter, QStringLiteral("View"));

        const auto label = [&](const QRectF &r, const QString &text, const QColor &color) {
            p.setPen(color);
            p.drawText(r, Qt::AlignCenter, text);
        };
        const auto button = [&](int y, const QString &text, S::State state, bool def = false,
                                A::ButtonKind kind = A::ButtonKind::Command) {
            const QRectF r(18,y,170,32);
            A::drawButton(&p,r,profile,state,def,kind);
            label(r,text,state.testFlag(S::State_Enabled) ? (def ? profile.selectedText : profile.foreground) : profile.disabledButtonText);
        };
        button(50, QStringLiteral("Normal"), S::State_Enabled);
        button(90, QStringLiteral("Hover"), S::State_Enabled|S::State_MouseOver);
        button(130, QStringLiteral("Pressed"), S::State_Enabled|S::State_Sunken);
        button(170, QStringLiteral("Disabled"), S::State_None);
        button(210, QStringLiteral("Default"), S::State_Enabled, true);
        button(250, QStringLiteral("Notebook button"), S::State_Enabled, false,A::ButtonKind::Notebook);
        for (int i=0;i<3;++i) {
            QRectF r(18,310+i*42,364,32);
            const auto state = i==0 ? S::State(S::State_Enabled) : i==1 ? S::State(S::State_Enabled|S::State_HasFocus) : S::State(S::State_None);
            A::drawEntry(&p,r,profile,state);
            p.setPen(i==2 ? profile.disabledText : profile.text);
            p.drawText(r.adjusted(8,0,-8,0),Qt::AlignVCenter, i==0 ? QStringLiteral("Normal entry") : i==1 ? QStringLiteral("Focused entry") : QStringLiteral("Disabled entry"));
        }
        A::drawMenuPanel(&p,QRectF(202,50,180,220),profile);
        A::drawMenuSelection(&p,QRectF(203,84,178,29),profile,false);
        for (int i=0;i<5;++i) {
            p.setPen(i==1 ? profile.selectedText : i==3 ? profile.menuDisabledText : profile.chromeText);
            p.drawText(QRectF(214,55+i*29,150,29),Qt::AlignVCenter,
                       QStringList{QStringLiteral("Open"),QStringLiteral("Preferences"),QStringLiteral("Save as"),QStringLiteral("Unavailable"),QStringLiteral("Close")}.at(i));
        }
        A::Profile custom = profile;
        custom.accent = QColor("#3584e4");
        A::drawButton(&p,QRectF(18,455,364,32),custom,S::State_Enabled,true);
        label(QRectF(18,455,364,32),QStringLiteral("Custom accent: default button"),custom.selectedText);
        A::drawEntry(&p,QRectF(18,495,364,32),custom,S::State_Enabled|S::State_HasFocus);
        label(QRectF(18,495,364,32),QStringLiteral("Custom accent: focused entry"),custom.text);
        p.setPen(profile.foreground);
        p.drawText(QRect(18,548,364,75),Qt::AlignLeft|Qt::TextWordWrap,
                   QStringLiteral("Initial QPainter port. Colour profiles are fixed; blur and GTK2 pixel comparison are pending."));
        p.restore();
    }
};

int selfTest()
{
    const auto light = A::profile(A::Appearance::Light);
    const auto dark = A::profile(A::Appearance::Dark);
    const auto custom = A::profile(A::Appearance::Light,QColor("#3584e4"));
    const auto m = A::metrics();
    if (light.window != QColor("#f2f1f0") || light.button != QColor("#cdcdcd") ||
        light.accent != QColor("#f07746") || light.menu != QColor("#43423f") ||
        dark.chrome != light.chrome || dark.menu != light.menu || dark.base == light.base ||
        custom.window != light.window || custom.accent != QColor("#3584e4") ||
        A::palette(custom).color(QPalette::Highlight) != custom.accent ||
        m.CheckBox_Size != 16 || m.ScrollBar_MinSliderHeight != 31 || m.ProgressBar_Thickness != 14 ||
        A::shade(light.window,1.0) != light.window || qAbs(A::contrast(0.475,0.6)-0.685)>0.000001)
        return 1;

    int count = 0;
    for (const auto &profile : {light,dark,custom}) {
        for (qreal dpr : {1.0,1.25,1.5,1.75,2.0,2.25,2.5,3.0}) {
            for (auto state : {S::State(S::State_Enabled),S::State(S::State_Enabled|S::State_MouseOver),
                               S::State(S::State_Enabled|S::State_Sunken),S::State(S::State_Enabled|S::State_HasFocus),
                               S::State(S::State_None)}) {
                for (int surface=0;surface<7;++surface) {
                    QImage image(QSize(160,40)*dpr,QImage::Format_ARGB32_Premultiplied);
                    image.setDevicePixelRatio(dpr);
                    image.fill(profile.window);
                    const QImage original = image.copy();
                    QPainter p(&image);
                    const QRectF r(4,4,152,32);
                    switch(surface) {
                    case 0: A::drawButton(&p,r,profile,state); break;
                    case 1: A::drawButton(&p,r,profile,state,true); break;
                    case 2: A::drawEntry(&p,r,profile,state); break;
                    case 3: A::drawMenuBar(&p,r,profile); break;
                    case 4: A::drawMenuPanel(&p,r,profile); break;
                    case 5: A::drawMenuSelection(&p,r,profile,false); break;
                    case 6: A::drawMenuSelection(&p,r,profile,true); break;
                    }
                    p.end();
                    if (image == original || image.pixel(0,0) != original.pixel(0,0)) {
                        qCritical() << "Failed surface" << surface << "DPR" << dpr << "state" << int(state);
                        return 2;
                    }
                    ++count;
                }
            }
        }
    }
    qInfo() << "PASS:" << count << "Ambiance surface smoke tests (not GTK2 pixel equivalence)";
    return 0;
}

int main(int argc, char **argv)
{
    QApplication app(argc,argv);
    if (app.arguments().contains(QStringLiteral("--self-test")))
        return selfTest();
    SurfaceLab lab;
    lab.show();
    return app.exec();
}
