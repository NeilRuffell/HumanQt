// SPDX-License-Identifier: GPL-3.0-or-later
#include "ambiance-test-palette.h"
#include <QDebug>
#include <QStyle>
#include <QStyleFactory>
#include <QStyleOption>
#include <QPainter>
#include <QImage>
#include <QFile>
#include <QFileInfo>
#include <QTreeWidget>
#include <QListWidget>
#include <QHeaderView>
#include <QFrame>
#include <QGraphicsView>
#include <QStackedWidget>
#include <QVBoxLayout>

int main(int argc,char **argv)
{
    QApplication app(argc,argv);
    if (argc!=2) return 2;
    const QString key=QString::fromLocal8Bit(argv[1]);
    if (!QStyleFactory::keys().contains(key,Qt::CaseInsensitive) ||
        app.style()->objectName().compare(key,Qt::CaseInsensitive)!=0 ||
        app.style()->pixelMetric(QStyle::PM_SliderLength)!=14 ||
        app.style()->styleHint(QStyle::SH_LineEdit_PasswordCharacter)!=0x2022) {
        qCritical() << "Factory activation failed:" << key << app.style()->objectName();
        return 3;
    }
    // Staged-install tests must prove that the installed binary, not a
    // previously installed copy or a build-tree symlink, was loaded.
    const auto expectedLibrary=QString::fromLocal8Bit(qgetenv("AMBIANCE_EXPECTED_LIBRARY"));
    if (!expectedLibrary.isEmpty()) {
#ifdef Q_OS_LINUX
        QFile maps(QStringLiteral("/proc/self/maps"));
        const auto path=QFileInfo(expectedLibrary).canonicalFilePath();
        if (path.isEmpty() || !maps.open(QIODevice::ReadOnly) ||
            !maps.readAll().contains(QByteArray(" ")+path.toUtf8()+QByteArray("\n"))) {
            qCritical() << "Expected installed plugin not mapped:" << path;
            return 11;
        }
        qInfo().noquote() << "PASS: installed plugin mapped:" << path;
#else
        qCritical("Installed plugin mapping verification requires Linux");
        return 11;
#endif
    }
    if (!applyAmbianceTestScheme(app)) return 4;
    const auto original=app.palette();
    if (qEnvironmentVariableIsSet("AMBIANCE_TEST_SCHEME")) {
        const bool dark=QString::fromLocal8Bit(qgetenv("AMBIANCE_TEST_SCHEME")).endsWith("AmbianceDark.colors");
        const QColor window(dark ? "#3c3b37" : "#f2f1f0");
        const QColor base(dark ? "#333230" : "#ffffff");
        if (original.color(QPalette::Window)!=window ||
            original.color(QPalette::Base)!=base ||
            KColorScheme(QPalette::Active,KColorScheme::View).background().color()!=base) {
            qCritical() << "KDE/Qt scheme mismatch" << original.color(QPalette::Window) << original.color(QPalette::Base);
            return 5;
        }
    }
    const QString nativeScheme=QString::fromLocal8Bit(qgetenv("AMBIANCE_NATIVE_TEST_SCHEME"));
    if (!nativeScheme.isEmpty()) {
        const bool dark=nativeScheme==QStringLiteral("AmbianceDark");
        const QColor window(dark ? "#3c3b37" : "#f2f1f0");
        const QColor base(dark ? "#333230" : "#ffffff");
        const QColor button(dark ? "#4d4c48" : "#cdcdcd");
        const auto selection=KColorScheme(QPalette::Active,KColorScheme::Selection).background().color();
        const auto focus=KColorScheme(QPalette::Active,KColorScheme::View).decoration(KColorScheme::FocusColor).color();
        const QColor requested(QString::fromLocal8Bit(qgetenv("AMBIANCE_NATIVE_TEST_ACCENT")));
        if (original.color(QPalette::Window)!=window ||
            original.color(QPalette::Base)!=base ||
            original.color(QPalette::Button)!=button ||
            KColorScheme(QPalette::Active,KColorScheme::View).background().color()!=base ||
            original.color(QPalette::Highlight)!=selection ||
            original.color(QPalette::Accent)!=selection ||
            (requested.isValid() && (focus!=requested || selection==QColor("#f07746")))) {
            qCritical() << "Native palette mismatch:" << original.color(QPalette::Window)
                << original.color(QPalette::Base) << original.color(QPalette::Button)
                << original.color(QPalette::Accent) << selection << focus << requested;
            return 10;
        }
        qInfo() << "PASS: native KDE scheme" << nativeScheme
            << "| effective selection" << selection.name() << "| focus" << focus.name();
    }
    const QString testScheme=QString::fromLocal8Bit(qgetenv("AMBIANCE_TEST_SCHEME"));
    if (!nativeScheme.isEmpty() || !testScheme.isEmpty()) {
        const bool dark=nativeScheme==QStringLiteral("AmbianceDark") || testScheme.endsWith("AmbianceDark.colors");
        const QColor alternate(dark ? "#3c3b37" : "#efefef");
        if (original.color(QPalette::Active,QPalette::AlternateBase)!=alternate ||
            KColorScheme(QPalette::Active,KColorScheme::View).background(KColorScheme::AlternateBackground).color()!=alternate) {
            qCritical() << "Alternating row role mismatch:" << original.color(QPalette::AlternateBase);
            return 14;
        }
        qInfo() << "PASS: Qt/KDE alternating row colour" << alternate.name();
    }
    auto render=[&](const QPalette &palette,bool checked) {
        QImage image(120,36,QImage::Format_ARGB32_Premultiplied);
        image.fill(Qt::transparent);
        QPainter p(&image);
        QStyleOptionButton option;
        option.rect=checked ? QRect(4,4,16,16) : QRect(4,4,112,28);
        option.palette=palette;
        option.state=QStyle::State_Enabled;
        if (checked) option.state|=QStyle::State_On;
        app.style()->drawPrimitive(checked ? QStyle::PE_IndicatorCheckBox : QStyle::PE_PanelButtonCommand,&option,&p);
        p.end();
        return image;
    };
    QPalette custom=original;
    for (auto group : {QPalette::Active,QPalette::Inactive,QPalette::Disabled}) {
        custom.setColor(group,QPalette::Window,QColor("#a3b5c7"));
        custom.setColor(group,QPalette::Button,QColor("#95aabb"));
        custom.setColor(group,QPalette::Base,QColor("#e0e8ef"));
    }
    QPalette polished=custom;
    app.style()->polish(polished);
    if (polished.color(QPalette::Window)!=custom.color(QPalette::Window) ||
        polished.color(QPalette::Base)!=custom.color(QPalette::Base) ||
        polished.color(QPalette::Button)!=custom.color(QPalette::Button)) return 6;
    if (render(original,false)==render(custom,false)) return 7;
    auto accent=original;
    const QColor alternateAccent=original.color(QPalette::Accent)==QColor("#3584e4") ? QColor("#9564bf") : QColor("#3584e4");
    for (auto group : {QPalette::Active,QPalette::Inactive,QPalette::Disabled}) {
        accent.setColor(group,QPalette::Highlight,alternateAccent);
        accent.setColor(group,QPalette::Accent,alternateAccent);
    }
    if (render(original,false)!=render(accent,false) || render(original,true)==render(accent,true)) {
        qCritical("Accent isolation check failed"); return 8;
    }
    // Verify a multi-section header remains fully covered at fractional DPR
    // and that neutral header painting is independent of the accent role.
    auto renderHeader=[&](const QPalette &palette,qreal dpr,Qt::LayoutDirection direction,bool vertical) {
        QImage image(qRound(120*dpr),qRound(60*dpr),QImage::Format_ARGB32_Premultiplied);
        image.setDevicePixelRatio(dpr);
        image.fill(Qt::transparent);
        QPainter painter(&image);
        for (int i=0;i<3;++i) {
            QStyleOptionHeader option;
            option.rect=vertical ? QRect(0,i*20,120,20) : QRect(i*40,0,40,60);
            option.palette=palette;
            option.state=QStyle::State_Enabled;
            if (!vertical) option.state|=QStyle::State_Horizontal;
            option.orientation=vertical ? Qt::Vertical : Qt::Horizontal;
            option.direction=direction;
            option.position=i==0 ? QStyleOptionHeader::Beginning : i==2 ? QStyleOptionHeader::End : QStyleOptionHeader::Middle;
            app.style()->drawControl(QStyle::CE_HeaderSection,&option,&painter);
        }
        painter.end();
        return image;
    };
    int headerCases=0;
    for (qreal dpr : {1.0,1.25,1.5,1.75,2.0,2.5,3.0})
        for (auto direction : {Qt::LeftToRight,Qt::RightToLeft})
            for (bool vertical : {false,true}) {
                const auto image=renderHeader(original,dpr,direction,vertical);
                if (image!=renderHeader(accent,dpr,direction,vertical) ||
                    image==renderHeader(custom,dpr,direction,vertical)) {
                    qCritical("Header palette-role regression"); return 12;
                }
                for (int y=1;y<image.height()-1;++y)
                    for (int x=1;x<image.width()-1;++x)
                        if (qAlpha(image.pixel(x,y))!=255) {
                            qCritical() << "Header coverage gap" << dpr << direction << vertical << x << y;
                            return 13;
                        }
                ++headerCases;
            }
    qInfo() << "PASS:" << headerCases << "header coverage and palette cases";
    QTreeWidget tree;
    tree.setColumnCount(3);
    tree.setRootIsDecorated(false);
    tree.setAlternatingRowColors(true);
    auto *item=new QTreeWidgetItem(&tree,QStringList{"Name","Size","Modified"});
    int separatorCases=0;
    for (auto direction : {Qt::LeftToRight,Qt::RightToLeft}) {
        tree.setLayoutDirection(direction);
        for (bool selected : {false,true})
            for (bool last : {false,true}) {
                QImage image(60,24,QImage::Format_ARGB32_Premultiplied);
                const QColor base=original.color(QPalette::Active,QPalette::AlternateBase);
                image.fill(base);
                QPainter painter(&image);
                QStyleOptionViewItem option;
                option.rect=image.rect();
                option.palette=original;
                option.direction=direction;
                option.widget=&tree;
                option.index=tree.indexFromItem(item,last ? 2 : 0);
                option.state=QStyle::State_Enabled|QStyle::State_Active;
                if (selected) option.state|=QStyle::State_Selected;
                option.features=QStyleOptionViewItem::Alternate;
                app.style()->drawPrimitive(QStyle::PE_PanelItemViewItem,&option,&painter,&tree);
                painter.end();
                const int x=direction==Qt::RightToLeft ? 0 : image.width()-1;
                for (int y=0;y<image.height();++y) {
                    const QColor interior=image.pixelColor(image.width()/2,y);
                    const QColor edge=image.pixelColor(x,y);
                    if ((selected || last) ? edge!=interior
                        : (edge==interior || edge!=image.pixelColor(x,0))) {
                        qCritical() << "List separator regression" << direction << selected << last << y;
                        return 15;
                    }
                }
                if (selected && (image.pixelColor(30,0)!=image.pixelColor(30,23) ||
                    image.pixelColor(30,0)==image.pixelColor(30,12) ||
                    image.pixelColor(30,2)==image.pixelColor(30,21))) {
                    qCritical() << "Selected cell gradient or horizontal border missing";
                    return 16;
                }
                ++separatorCases;
            }
    }
    qInfo() << "PASS:" << separatorCases << "solid item separator and selected cell cases";
    // Real QListView icon mode is the generic Qt analogue of GtkIconView.
    QListWidget icons;
    icons.setViewMode(QListView::IconMode);
    int iconCases=0;
    for (auto group : {QPalette::Active,QPalette::Inactive}) {
        QImage image(80,48,QImage::Format_ARGB32_Premultiplied);
        image.fill(Qt::transparent);
        QPainter painter(&image);
        QStyleOptionViewItem option;
        option.rect=image.rect();
        option.palette=original;
        option.widget=&icons;
        option.state=QStyle::State_Enabled|QStyle::State_Selected;
        if (group==QPalette::Active) option.state|=QStyle::State_Active;
        app.style()->drawPrimitive(QStyle::PE_PanelItemViewItem,&option,&painter,&icons);
        painter.end();
        if (image.pixelColor(0,0).alpha()>32 || image.pixelColor(40,24).alpha()!=255 ||
            image.pixelColor(40,4)==image.pixelColor(40,43)) {
            qCritical() << "Icon selection radius or gradient missing" << group;
            return 17;
        }
        ++iconCases;
    }
    qInfo() << "PASS:" << iconCases << "rounded icon selection cases";
    // Test the two-line status boundary and etched splitter marks with
    // native QStyle calls, including both splitter orientations.
    {
        QImage image(64,12,QImage::Format_ARGB32_Premultiplied);
        image.fill(Qt::transparent);
        QPainter painter(&image);
        QStyleOption option;
        option.rect=image.rect();
        option.palette=original;
        option.state=QStyle::State_Enabled|QStyle::State_Active;
        app.style()->drawPrimitive(QStyle::PE_PanelStatusBar,&option,&painter);
        painter.end();
        const auto dark=image.pixelColor(32,0), light=image.pixelColor(32,1);
        if (dark.alpha()!=255 || light.alpha()!=255 || dark==light ||
            image.pixelColor(32,2).alpha()!=0 ||
            image.pixelColor(0,0)!=dark || image.pixelColor(63,1)!=light) {
            qCritical() << "Statusbar bevel missing";
            return 18;
        }
    }
    for (bool horizontal : {false,true}) {
        QImage image(horizontal ? QSize(6,40) : QSize(40,6),QImage::Format_ARGB32_Premultiplied);
        image.fill(Qt::transparent);
        QPainter painter(&image);
        QStyleOption option;
        option.rect=image.rect();
        option.palette=original;
        option.state=QStyle::State_Enabled|QStyle::State_Active;
        if (horizontal) option.state|=QStyle::State_Horizontal;
        app.style()->drawControl(QStyle::CE_Splitter,&option,&painter);
        painter.end();
        const auto bg=image.pixelColor(0,0);
        for (int offset : {-3,0,3}) {
            const QPoint mark=horizontal ? QPoint(3,20+offset) : QPoint(20+offset,3);
            const QPoint highlight=mark+QPoint(horizontal ? 0 : -1,horizontal ? 1 : 0);
            if (image.pixelColor(mark)==bg || image.pixelColor(mark)==image.pixelColor(highlight)) {
                qCritical() << "Etched splitter grip missing" << horizontal << offset;
                return 19;
            }
        }
    }
    qInfo() << "PASS: statusbar bevel and both etched splitter orientations";
    for (bool vertical : {false,true}) {
        QImage image(vertical ? QSize(8,40) : QSize(40,8),QImage::Format_ARGB32_Premultiplied);
        image.fill(original.color(QPalette::Window));
        QPainter painter(&image);
        QStyleOption option;
        option.rect=image.rect();
        option.palette=original;
        option.state=QStyle::State_Enabled|QStyle::State_Active;
        if (vertical) option.state|=QStyle::State_Horizontal;
        app.style()->drawPrimitive(QStyle::PE_IndicatorToolBarSeparator,&option,&painter);
        painter.end();
        const QPoint dark=vertical ? QPoint(3,20) : QPoint(20,3);
        const QPoint light=dark+QPoint(vertical ? 1 : 0,vertical ? 0 : 1);
        const auto background=image.pixelColor(0,0);
        // The user's toolbar-separator configuration may suppress this
        // primitive entirely. Validate the pair when painting is enabled.
        if (image.pixelColor(dark)==background && image.pixelColor(light)==background) {
            qInfo() << "SKIP: toolbar separator not painted (configuration)" << vertical;
        } else if (image.pixelColor(dark)==image.pixelColor(light) ||
                   image.pixelColor(dark)==background) {
            qCritical() << "Etched toolbar separator pair missing" << vertical;
            return 20;
        } else {
            qInfo() << "PASS: etched toolbar separator" << vertical;
        }
    }
    int focusCases=0;
    for (auto group : {QPalette::Active,QPalette::Inactive})
        for (bool selected : {false,true})
            for (bool icon : {false,true})
                for (bool focused : {false,true}) {
                    QImage image(64,24,QImage::Format_ARGB32_Premultiplied);
                    image.fill(Qt::transparent);
                    QPainter painter(&image);
                    QStyleOptionFocusRect option;
                    option.rect=image.rect();
                    option.palette=original;
                    option.state=QStyle::State_Enabled;
                    if (focused) option.state|=QStyle::State_HasFocus;
                    if (selected) option.state|=QStyle::State_Selected;
                    if (group==QPalette::Active) option.state|=QStyle::State_Active;
                    const QWidget *view=icon ? static_cast<const QWidget *>(&icons) : static_cast<const QWidget *>(&tree);
                    app.style()->drawPrimitive(QStyle::PE_FrameFocusRect,&option,&painter,view);
                    painter.end();
                    int painted=0;
                    for (int y=0;y<image.height();++y)
                        for (int x=0;x<image.width();++x)
                            if (image.pixelColor(x,y).alpha()) ++painted;
                    bool valid=true;
                    if (!focused || (icon && selected)) {
                        valid=painted==0;
                    } else if (selected) {
                        int dots=0,gaps=0;
                        for (int x=8;x<56;++x) {
                            const int alpha=image.pixelColor(x,0).alpha();
                            if (alpha>=175 && alpha<=180) ++dots;
                            else if (alpha==0) ++gaps;
                        }
                        valid=dots>0 && gaps>0 && dots+gaps==48 &&
                            image.pixelColor(32,12).alpha()==0;
                    } else {
                        const int center=image.pixelColor(32,12).alpha();
                        valid=center>=44 && center<=48 &&
                            image.pixelColor(32,1).alpha()>center &&
                            image.pixelColor(0,0).alpha()==0;
                    }
                    if (!valid) {
                        qCritical() << "Item focus rendering failed" << group << selected << icon << focused;
                        return 21;
                    }
                    ++focusCases;
                }
    qInfo() << "PASS:" << focusCases << "native item focus cases";
    int progressCases=0;
    for (bool horizontal : {false,true})
        for (auto direction : {Qt::LeftToRight,Qt::RightToLeft})
            for (bool inverted : {false,true})
                for (int thickness : {2,6,14}) {
                    QStyleOptionProgressBar option;
                    option.rect=horizontal ? QRect(10,10,100,thickness) : QRect(10,10,thickness,100);
                    option.palette=original;
                    option.direction=direction;
                    option.state=QStyle::State_Enabled|QStyle::State_Active;
                    if (horizontal) option.state|=QStyle::State_Horizontal;
                    option.minimum=0;
                    option.maximum=100;
                    option.textVisible=false;
                    option.invertedAppearance=inverted;
                    for (int value : {-1,0,2,45,100,101}) {
                        option.progress=value;
                        const auto groove=app.style()->subElementRect(QStyle::SE_ProgressBarGroove,&option);
                        const auto contents=app.style()->subElementRect(QStyle::SE_ProgressBarContents,&option);
                        if (groove.isEmpty() || !option.rect.contains(groove) ||
                            (!contents.isEmpty() && !groove.contains(contents))) {
                            qCritical() << "Progress geometry exceeds supplied extent" << groove << contents << option.rect;
                            return 22;
                        }
                        QImage image(120,120,QImage::Format_ARGB32_Premultiplied);
                        image.fill(Qt::transparent);
                        QPainter painter(&image);
                        app.style()->drawControl(QStyle::CE_ProgressBar,&option,&painter);
                        painter.end();
                        for (int y=0;y<image.height();++y)
                            for (int x=0;x<image.width();++x)
                                if (!option.rect.contains(x,y) && image.pixelColor(x,y).alpha()) {
                                    qCritical() << "Progress painting escaped caller rectangle";
                                    return 23;
                                }
                        if (!image.pixelColor(groove.center()).alpha()) {
                            qCritical() << "Compact progress trough missing" << thickness;
                            return 24;
                        }
                        ++progressCases;
                    }
                }
    // The independent contents element must not repaint a trough.
    {
        QImage image(60,14,QImage::Format_ARGB32_Premultiplied);
        image.fill(Qt::transparent);
        QPainter painter(&image);
        QStyleOptionProgressBar option;
        option.rect=image.rect();
        option.palette=original;
        option.state=QStyle::State_Enabled|QStyle::State_Active|QStyle::State_Horizontal;
        option.minimum=0;
        option.maximum=100;
        option.progress=50;
        app.style()->drawControl(QStyle::CE_ProgressBarContents,&option,&painter);
        painter.end();
        if (image.pixelColor(30,0).alpha()!=0 || image.pixelColor(30,7).alpha()!=255) {
            qCritical() << "Independent progress contents repainted trough or missing fill";
            return 25;
        }
    }
    qInfo() << "PASS:" << progressCases << "bounded progress cases and independent contents";
    int joinedCases=0;
    for (auto direction : {Qt::LeftToRight,Qt::RightToLeft}) {
        QStyleOptionToolButton option;
        option.rect=QRect(10,10,112,30);
        option.palette=original;
        option.direction=direction;
        option.toolButtonStyle=Qt::ToolButtonTextOnly;
        option.features=QStyleOptionToolButton::HasMenu|QStyleOptionToolButton::MenuButtonPopup;
        option.subControls=QStyle::SC_ToolButton|QStyle::SC_ToolButtonMenu;
        option.state=QStyle::State_Enabled|QStyle::State_Active;
        const auto button=app.style()->subControlRect(QStyle::CC_ToolButton,&option,QStyle::SC_ToolButton);
        const auto menu=app.style()->subControlRect(QStyle::CC_ToolButton,&option,QStyle::SC_ToolButtonMenu);
        if (button.isEmpty() || menu.isEmpty() || button.intersects(menu) ||
            button.united(menu)!=option.rect) {
            qCritical() << "Invalid split toolbutton rectangles";
            return 26;
        }
        const auto render=[&](QStyle::State state,QStyle::SubControls active,QStyle::SubControls parts) {
            auto copy=option;
            copy.state=state;
            copy.activeSubControls=active;
            copy.subControls=parts;
            QImage image(140,50,QImage::Format_ARGB32_Premultiplied);
            image.fill(Qt::transparent);
            QPainter painter(&image);
            painter.setClipRect(option.rect);
            app.style()->drawComplexControl(QStyle::CC_ToolButton,&copy,&painter);
            painter.end();
            return image;
        };
        const auto normal=render(option.state,QStyle::SC_None,option.subControls);
        const auto mainDown=render(option.state|QStyle::State_Sunken,QStyle::SC_ToolButton,option.subControls);
        const auto menuDown=render(option.state|QStyle::State_Sunken,QStyle::SC_ToolButtonMenu,option.subControls);
        const auto menuOnly=render(option.state,QStyle::SC_None,QStyle::SC_ToolButtonMenu);
        const auto mainOnly=render(option.state,QStyle::SC_None,QStyle::SC_ToolButton);
        const auto flat=render(option.state|QStyle::State_AutoRaise,QStyle::SC_None,option.subControls);
        const auto flatHover=render(option.state|QStyle::State_AutoRaise|QStyle::State_MouseOver,QStyle::SC_ToolButton,option.subControls);
        const QPoint b=button.center()+QPoint(0,-5);
        const QPoint m=menu.center()+QPoint(0,-8);
        if (normal.pixelColor(b).alpha()!=255 || normal.pixelColor(m).alpha()!=255 ||
            normal.pixelColor(b)==mainDown.pixelColor(b) || normal.pixelColor(m)!=mainDown.pixelColor(m) ||
            normal.pixelColor(m)==menuDown.pixelColor(m) || normal.pixelColor(b)!=menuDown.pixelColor(b) ||
            menuOnly.pixelColor(b).alpha()!=0 || mainOnly.pixelColor(m).alpha()!=0 ||
            flat.pixelColor(b).alpha()!=0 || flatHover.pixelColor(b).alpha()!=255) {
            qCritical() << "Split toolbutton state or subcontrol rendering failed" << direction;
            return 27;
        }
        for (const auto &image : {normal,mainDown,menuDown,menuOnly,mainOnly,flat,flatHover})
            for (int y=0;y<image.height();++y)
                for (int x=0;x<image.width();++x)
                    if (!option.rect.contains(x,y) && image.pixelColor(x,y).alpha()) {
                        qCritical() << "Split toolbutton escaped supplied clip";
                        return 28;
                    }
        joinedCases+=7;
    }
    qInfo() << "PASS:" << joinedCases << "joined toolbutton render cases";
    // Match the native header's bright inner edge without using a
    // rounded button frame. Check normal, hover and pressed states.
    for (auto state : {QStyle::State(QStyle::State_Enabled|QStyle::State_Active),
                       QStyle::State(QStyle::State_Enabled|QStyle::State_Active|QStyle::State_MouseOver),
                       QStyle::State(QStyle::State_Enabled|QStyle::State_Active|QStyle::State_Sunken)}) {
        QImage image(96,30,QImage::Format_ARGB32_Premultiplied);
        image.fill(Qt::transparent);
        QPainter painter(&image);
        QStyleOptionHeader option;
        option.rect=image.rect();
        option.palette=original;
        option.orientation=Qt::Horizontal;
        option.direction=Qt::LeftToRight;
        option.state=state;
        app.style()->drawControl(QStyle::CE_HeaderSection,&option,&painter);
        painter.end();
        const auto top=image.pixelColor(48,3);
        const auto lower=image.pixelColor(48,26);
        const auto bevel=image.pixelColor(48,28);
        const auto border=image.pixelColor(48,29);
        if (top.lightnessF()<lower.lightnessF() || bevel.lightnessF()<=lower.lightnessF() ||
            border.lightnessF()>=bevel.lightnessF() ||
            top.alpha()!=255 || lower.alpha()!=255 || bevel.alpha()!=255 || border.alpha()!=255) {
            qCritical() << "Header gradient or lower bevel missing" << state << top << lower << bevel << border;
            return 29;
        }
    }
    qInfo() << "PASS: native header gradient and lower bevel states";
    int pairedSelectionCases=0;
    for (const QWidget *view : {static_cast<const QWidget *>(&tree),static_cast<const QWidget *>(&icons)}) {
        const auto renderItem=[&](const QPalette &palette,QStyle::State state) {
            QImage image(140,48,QImage::Format_ARGB32_Premultiplied);
            image.fill(Qt::transparent);
            QPainter painter(&image);
            QStyleOptionViewItem option;
            option.initFrom(view);
            option.rect=image.rect();
            option.palette=palette;
            option.widget=view;
            option.state=state;
            option.features=QStyleOptionViewItem::HasDisplay;
            option.showDecorationSelected=true;
            option.text=QStringLiteral("Selection");
            option.displayAlignment=Qt::AlignLeft|Qt::AlignVCenter;
            app.style()->drawControl(QStyle::CE_ItemViewItem,&option,&painter,view);
            painter.end();
            return image;
        };
        auto different=accent;
        for (auto group : {QPalette::Active,QPalette::Inactive})
            different.setColor(group,QPalette::HighlightedText,QColor("#ed12b2"));
        const auto enabled=QStyle::State(QStyle::State_Enabled|QStyle::State_Selected);
        for (auto state : {enabled,enabled|QStyle::State_Active}) {
            if (renderItem(original,state)!=renderItem(different,state)) {
                qCritical() << "Unfocused selection still uses accent or highlighted text";
                return 30;
            }
            ++pairedSelectionCases;
        }
        if (original.color(QPalette::Base).lightnessF()<original.color(QPalette::Text).lightnessF()) {
            const auto neutralImage=renderItem(original,enabled|QStyle::State_Active);
            const auto center=neutralImage.pixelColor(120,24);
            const auto baseColor=original.color(QPalette::Base);
            const auto alternateColor=original.color(QPalette::AlternateBase);
            if (center.alpha()!=255 ||
                center.lightnessF()-qMax(baseColor.lightnessF(),alternateColor.lightnessF())<0.08) {
                qCritical() << "Dark inactive selection insufficiently distinct" << center << baseColor << alternateColor;
                return 32;
            }
        }
        const auto focused=enabled|QStyle::State_Active|QStyle::State_HasFocus;
        if (renderItem(original,focused)==renderItem(different,focused) ||
            renderItem(original,focused)==renderItem(original,enabled|QStyle::State_Active)) {
            qCritical() << "Focused item lost native selection roles";
            return 31;
        }
        ++pairedSelectionCases;
    }
    qInfo() << "PASS:" << pairedSelectionCases << "paired native item selection cases";
    tree.setCurrentItem(item);
    tree.setAttribute(Qt::WA_Hover,true);
    QTreeWidget emptyTree;
    emptyTree.setAttribute(Qt::WA_Hover,true);
    const auto renderFrame=[&](const QWidget *view,bool focused) {
        QImage image(80,48,QImage::Format_ARGB32_Premultiplied);
        image.fill(Qt::transparent);
        QPainter painter(&image);
        QStyleOptionFrame option;
        option.initFrom(view);
        option.rect=image.rect();
        option.palette=original;
        option.state=QStyle::State_Enabled|QStyle::State_Active|QStyle::State_Sunken;
        if (focused) option.state|=QStyle::State_HasFocus;
        app.style()->drawPrimitive(QStyle::PE_Frame,&option,&painter,view);
        painter.end();
        return image;
    };
    if (!tree.currentItem() ||
        renderFrame(&tree,false)!=renderFrame(&tree,true) ||
        renderFrame(&emptyTree,false)==renderFrame(&emptyTree,true)) {
        qCritical() << "Item frame focus policy regression";
        return 33;
    }
    qInfo() << "PASS: populated item frame neutral, empty view focus retained";

    // Real Qt layout geometry, including the layouts that previously
    // suppressed StyledPanel widths and a deliberately frameless view.
    QWidget host;
    auto *layout=new QVBoxLayout(&host);
    layout->setSpacing(0);
    auto *list=new QListWidget;
    layout->addWidget(list);
    auto *stack=new QStackedWidget;
    auto *graphics=new QGraphicsView;
    stack->addWidget(graphics);
    layout->addWidget(stack);
    auto *unframed=new QListWidget;
    layout->addWidget(unframed);
    list->setFrameStyle(QFrame::StyledPanel|QFrame::Sunken);
    graphics->setFrameStyle(QFrame::StyledPanel|QFrame::Sunken);
    unframed->setFrameStyle(QFrame::NoFrame|QFrame::Plain);
    QFrame plain;
    plain.setFrameStyle(QFrame::StyledPanel|QFrame::Plain);
    plain.resize(80,48);
    host.ensurePolished();
    plain.ensurePolished();
    if (list->frameWidth()!=1 || graphics->frameWidth()!=1 || unframed->frameWidth()!=0
        || plain.frameWidth()!=1 || plain.contentsRect()!=plain.rect().adjusted(1,1,-1,-1)) {
        qCritical() << "Native styled-panel geometry mismatch"
                    << list->frameWidth() << graphics->frameWidth() << unframed->frameWidth()
                    << plain.frameWidth() << plain.contentsRect();
        return 34;
    }

    // Use CE_ShapedFrame, not only a synthetic PE_Frame call: the real
    // control must reach the renderer, preserve content and respect clipping.
    for (const auto shadow : {QFrame::Plain,QFrame::Sunken,QFrame::Raised}) {
        plain.setFrameStyle(QFrame::StyledPanel|shadow);
        QImage image(32,24,QImage::Format_ARGB32_Premultiplied);
        image.fill(Qt::transparent);
        QStyleOptionFrame opt;
        opt.initFrom(&plain);
        opt.frameShape=QFrame::StyledPanel;
        opt.lineWidth=1;
        opt.rect=QRect(4,4,24,16);
        opt.palette=original;
        opt.state=QStyle::State_Enabled|QStyle::State_Active;
        opt.state.setFlag(QStyle::State_Sunken,shadow==QFrame::Sunken);
        opt.state.setFlag(QStyle::State_Raised,shadow==QFrame::Raised);
        QPainter painter(&image);
        app.style()->drawControl(QStyle::CE_ShapedFrame,&opt,&painter,&plain);
        painter.end();
        if (!image.pixelColor(4,11).alpha() || !image.pixelColor(27,11).alpha()
            || !image.pixelColor(15,4).alpha() || !image.pixelColor(15,19).alpha()
            || image.pixelColor(15,11).alpha() || image.pixelColor(3,11).alpha()) {
            qCritical() << "Styled-panel coverage or interior regression" << shadow;
            return 35;
        }
        image.fill(Qt::transparent);
        painter.begin(&image);
        painter.setClipRect(QRect(0,0,16,24));
        app.style()->drawControl(QStyle::CE_ShapedFrame,&opt,&painter,&plain);
        painter.end();
        if (!image.pixelColor(4,11).alpha() || image.pixelColor(27,11).alpha()) {
            qCritical() << "Styled-panel clip regression" << shadow;
            return 36;
        }
    }
    QImage noFrame(32,24,QImage::Format_ARGB32_Premultiplied);
    noFrame.fill(Qt::transparent);
    const QImage untouched=noFrame;
    QStyleOptionFrame noFrameOpt;
    noFrameOpt.initFrom(unframed);
    noFrameOpt.frameShape=QFrame::NoFrame;
    noFrameOpt.rect=noFrame.rect();
    QPainter noFramePainter(&noFrame);
    app.style()->drawControl(QStyle::CE_ShapedFrame,&noFrameOpt,&noFramePainter,unframed);
    noFramePainter.end();
    if (noFrame!=untouched) {
        qCritical() << "Explicit NoFrame painted unexpectedly";
        return 37;
    }
    plain.setProperty("_breeze_force_frame",false);
    if (app.style()->pixelMetric(QStyle::PM_DefaultFrameWidth,nullptr,&plain)!=0) {
        qCritical() << "Explicit frame suppression ignored";
        return 38;
    }
    qInfo() << "PASS: native styled-panel geometry, plain/raised/sunken strokes, clipping and NoFrame";

    app.setPalette(custom);
    if (app.palette().color(QPalette::Window)!=custom.color(QPalette::Window)) return 9;
    qInfo().noquote() << "PASS: Qt factory, scheme roles, palette updates and accent isolation" << key
        << "| window" << original.color(QPalette::Window).name()
        << "| accent" << original.color(QPalette::Accent).name();
    return 0;
}
