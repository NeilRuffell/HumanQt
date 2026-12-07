// SPDX-License-Identifier: GPL-3.0-or-later
#include <QApplication>
#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQuickStyle>
#include <QFile>
#include <QQuickWindow>
#include <QScreen>
#include <QStandardPaths>
#include <QStringList>
#include <QStyle>
#include <QTimer>
#include <QDebug>
#include <QFileInfo>
#include <QProcess>
#include <QProcessEnvironment>
#include <QElapsedTimer>
#include <QDir>
#include <QColor>
#include <QDBusConnection>
#include <QDBusMessage>
#include <KColorScheme>
#include <KSharedConfig>
#include <memory>

class PaletteNotificationMonitor : public QObject
{
    Q_OBJECT
public:
    int count=0;
public Q_SLOTS:
    void notified(int type,int arg)
    {
        if (type==0) ++count;
        qInfo() << "D-Bus notifyChange:" << type << arg << "| palette notifications:" << count;
    }
};

int main(int argc,char **argv)
{
    bool widgets=false,verify=false,liveAccent=false,fusionControl=false,extension=false,environmentStyle=false;
    bool observeDesktop=false;
    QString file;
    QString expectedQuickStyle=QStringLiteral("AmbianceQtQuick");
    int out=1;
    for (int i=1;i<argc;++i) {
        const QByteArray arg(argv[i]);
        if (arg=="--widgets") widgets=true;
        else if (arg=="--extension") extension=true;
        else if (arg=="--environment-style") environmentStyle=true;
        else if (arg=="--expect-quick-style" && i+1<argc) expectedQuickStyle=QString::fromLocal8Bit(argv[++i]);
        else if (arg=="--verify") verify=true;
        else if (arg=="--observe-desktop") observeDesktop=true;
        else if (arg=="--live-accent") { verify=true; liveAccent=true; }
        else if (arg=="--control-fusion") fusionControl=true;
        else if (arg=="--qml" && i+1<argc) file=QString::fromLocal8Bit(argv[++i]);
        else argv[out++]=argv[i];
    }
    argc=out;
    argv[out]=nullptr;
    if (file.isEmpty() || (observeDesktop && (verify || liveAccent || fusionControl))) return 2;
    std::unique_ptr<QGuiApplication> app;
    if (widgets) app=std::make_unique<QApplication>(argc,argv);
    else app=std::make_unique<QGuiApplication>(argc,argv);
    if (!environmentStyle)
        QQuickStyle::setStyle(extension ? QStringLiteral("AmbianceQtQuick") : QStringLiteral("org.kde.desktop"));
    const QString expectedStyle=fusionControl ? QStringLiteral("Fusion") : QStringLiteral("AmbianceQt");
    if (widgets && QApplication::style()->objectName().compare(expectedStyle,Qt::CaseInsensitive)!=0) {
        qCritical() << "Widget style not active:" << QApplication::style()->objectName();
        return 3;
    }
    if (liveAccent) {
        app->setQuitOnLastWindowClosed(false);
        // This mode deliberately invokes the native Plasma settings utility.
        // Require the launcher-provided private configuration and a bus
        // different from the original desktop session.
        const auto config=QString::fromLocal8Bit(qgetenv("XDG_CONFIG_HOME"));
        const auto originalBus=qgetenv("AMBIANCE_ORIGINAL_DBUS_ADDRESS");
        const auto currentBus=qgetenv("DBUS_SESSION_BUS_ADDRESS");
        if (config.isEmpty() || !config.contains("/build/ambiance-app-test/") ||
            currentBus.isEmpty() || originalBus.isEmpty() || currentBus==originalBus ||
            qgetenv("AMBIANCE_PRIVATE_BUS")!="1") {
            qCritical("Refusing live accent test outside a private test session");
            return 8;
        }
    }
    QQmlApplicationEngine engine;
    if (extension)
        engine.addImportPath(QCoreApplication::applicationDirPath()+QStringLiteral("/qml"));
    engine.load(QUrl::fromLocalFile(QFileInfo(file).absoluteFilePath()));
    if (engine.rootObjects().isEmpty()) return 4;
    if ((extension || environmentStyle) && QQuickStyle::name()!=expectedQuickStyle) {
        qCritical() << "Quick style selection failed: expected" << expectedQuickStyle << "actual" << QQuickStyle::name();
        return 18;
    }
    const auto expectedPlatform=qgetenv("AMBIANCE_EXPECTED_PLATFORM_MODULE");
    if (!expectedPlatform.isEmpty()) {
        QFile maps(QStringLiteral("/proc/self/maps"));
        if (!maps.open(QIODevice::ReadOnly) || !maps.readAll().contains(expectedPlatform)) {
            qCritical() << "Expected isolated platform plugin not mapped:" << expectedPlatform;
            return 21;
        }
        qInfo() << "PASS: isolated platform plugin mapped:" << expectedPlatform;
    }
    const auto expectedWidget=qgetenv("AMBIANCE_EXPECTED_WIDGET_MODULE");
    if (!expectedWidget.isEmpty()) {
        QFile maps(QStringLiteral("/proc/self/maps"));
        if (!maps.open(QIODevice::ReadOnly) || !maps.readAll().contains(expectedWidget)) {
            qCritical() << "Expected candidate widget plugin not mapped:" << expectedWidget;
            return 20;
        }
        qInfo() << "PASS: candidate widget plugin mapped:" << expectedWidget;
    }
    const auto expectedModule=qgetenv("AMBIANCE_EXPECTED_QUICK_MODULE");
    if (!expectedModule.isEmpty()) {
        QFile maps(QStringLiteral("/proc/self/maps"));
        if (!maps.open(QIODevice::ReadOnly) || !maps.readAll().contains(expectedModule)) {
            qCritical() << "Expected staged QML plugin not mapped:" << expectedModule;
            return 19;
        }
        qInfo() << "PASS: staged QML plugin mapped:" << expectedModule;
    }
    auto *window=qobject_cast<QQuickWindow *>(engine.rootObjects().constFirst());
    if (!window) return 5;
    qInfo() << "Application:" << app->metaObject()->className()
        << "| Quick style:" << QQuickStyle::name()
        << "| platform:" << QGuiApplication::platformName();
    QProcess accentProcess;
    QTimer poll;
    QElapsedTimer elapsed, afterWrite;
    PaletteNotificationMonitor monitor;
    QColor diskAccent;
    bool replayed=false;
    auto *application=app.get();
    if (observeDesktop) {
        window->setTitle(widgets ? QStringLiteral("AmbianceQt desktop monitor — QApplication")
                                 : QStringLiteral("AmbianceQt desktop monitor — QGuiApplication"));
        auto bus=QDBusConnection::sessionBus();
        if (!bus.isConnected() || !bus.connect(QString(),QStringLiteral("/KGlobalSettings"),
                QStringLiteral("org.kde.KGlobalSettings"),QStringLiteral("notifyChange"),
                &monitor,SLOT(notified(int,int)))) {
            qWarning("Desktop palette notification subscription unavailable; polling remains active");
        }
        for (const auto *screen : QGuiApplication::screens())
            qInfo() << "Desktop output:" << screen->name() << screen->geometry()
                    << "| screen DPR:" << screen->devicePixelRatio();
        for (const char *name : {"QT_SCALE_FACTOR","QT_SCREEN_SCALE_FACTORS",
                                  "QT_SCALE_FACTOR_ROUNDING_POLICY","QT_WAYLAND_DISABLE_FRACTIONAL_SCALE"})
            if (qEnvironmentVariableIsSet(name)) qInfo() << "Inherited scale override:" << name << qgetenv(name);
        qInfo("Desktop monitor is read-only; close the window to finish.");
    }
    if (liveAccent) {
        auto bus=QDBusConnection::sessionBus();
        if (!bus.isConnected() || !bus.connect(QString(),QStringLiteral("/KGlobalSettings"),
                QStringLiteral("org.kde.KGlobalSettings"),QStringLiteral("notifyChange"),
                &monitor,SLOT(notified(int,int)))) {
            qCritical("Cannot subscribe to private KDE palette notification");
            return 14;
        }
        qInfo() << "Private notification subscription active"
                << "| application scheme override:" << app->property("KDE_COLOR_SCHEME_PATH")
                << "| style:" << expectedStyle;
        QTimer::singleShot(25000,application,[application] {
            qCritical("Live accent test watchdog expired");
            application->exit(13);
        });
    }
    QTimer::singleShot(1200,window,[&,window,application] {
        const QVariant result=window->property("ambianceBridgeVerified");
        if (!fusionControl && !result.toBool()) {
            qCritical() << "Qt Quick bridge did not report Ambiance geometry";
            app->exit(6);
            return;
        }
        qInfo() << (fusionControl ? "Fusion control | DPR:" : "PASS: KDE Qt Quick bridge metrics | DPR:") << window->effectiveDevicePixelRatio()
            << "| palette:" << app->palette().color(QPalette::Window).name()
            << "| highlight:" << app->palette().color(QPalette::Highlight).name();
        const auto initial=app->palette();
        const auto quickAccent=window->property("ambianceKirigamiAccent").value<QColor>();
        const auto quickWindow=window->property("ambianceKirigamiWindow").value<QColor>();
        if (quickAccent!=initial.color(QPalette::Highlight) || quickWindow!=initial.color(QPalette::Window)) {
            qCritical() << "Kirigami palette mismatch" << quickAccent << quickWindow << initial.color(QPalette::Highlight) << initial.color(QPalette::Window);
            app->exit(9);
            return;
        }
        const auto controlFixture=window->property("ambianceControlFixtureVerified");
        if (controlFixture.isValid()) {
            if (!controlFixture.toBool()) {
                qCritical("Quick control comparison fixture failed basic state checks");
                application->exit(17);
                return;
            }
            qInfo().noquote() << "PASS: Quick control fixture |" << window->property("ambianceControlFixtureSummary").toString();
            if (widgets)
                qInfo().noquote() << "QStyle password glyph U+" + QString::number(
                    QApplication::style()->styleHint(QStyle::SH_LineEdit_PasswordCharacter),16).toUpper();
        }
        if (observeDesktop) {
            // Poll settled states instead of assuming screen DPR equals the
            // Wayland surface DPR. A palette notification may precede the write.
            auto *timer=new QTimer(window);
            timer->setInterval(500);
            const auto configPath=QDir(QStandardPaths::writableLocation(QStandardPaths::GenericConfigLocation))
                .filePath(QStringLiteral("kdeglobals"));
            auto diskConfig=KSharedConfig::openConfig(configPath,KConfig::SimpleConfig);
            QObject::connect(timer,&QTimer::timeout,window,
                [application,window,diskConfig,configPath,&monitor,widgets,
                 pending=QString(),last=QString(),stable=0]() mutable {
                    if (!window->isExposed() || !window->screen()) return;
                    const auto palette=application->palette();
                    const auto qtAccent=palette.color(QPalette::Highlight);
                    const auto qtWindow=palette.color(QPalette::Window);
                    const auto quickAccent=window->property("ambianceKirigamiAccent").value<QColor>();
                    const auto quickWindow=window->property("ambianceKirigamiWindow").value<QColor>();
                    QColor diskAccent,diskWindow;
                    if (QFileInfo::exists(configPath)) {
                        diskConfig->reparseConfiguration();
                        const auto disk=KColorScheme::createApplicationPalette(diskConfig);
                        diskAccent=disk.color(QPalette::Highlight);
                        diskWindow=disk.color(QPalette::Window);
                    }
                    const auto dpr=window->effectiveDevicePixelRatio();
                    const auto failures=window->property("ambianceLiveFailures");
                    const auto liveGeometry=window->property("ambianceLiveGeometryVerified");
                    const bool geometry=liveGeometry.isValid() && liveGeometry.toBool();
                    const auto failureText=failures.isValid() ? failures.toString()
                        : QStringLiteral("missing-live-diagnostics");
                    const bool match=qtAccent==quickAccent && qtWindow==quickWindow;
                    const bool diskMatch=diskAccent.isValid() && diskWindow.isValid()
                        && diskAccent==qtAccent && diskWindow==qtWindow;
                    const auto summary=window->property("ambianceControlFixtureSummary").toString();
                    const QString state=QStringList{window->screen()->name(),QString::number(dpr),
                        QString::number(window->screen()->devicePixelRatio()),
                        qtWindow.name(),qtAccent.name(),quickWindow.name(),quickAccent.name(),
                        diskWindow.name(),diskAccent.name(),QString::number(geometry),
                        QString::number(match),QString::number(diskMatch),QString::number(monitor.count),failureText,summary}.join('|');
                    if (state!=pending) { pending=state; stable=1; return; }
                    if (++stable<3 || state==last) return;
                    last=state;
                    const auto image=window->grabWindow();
                    qInfo().noquote() << (widgets ? "QApplication" : "QGuiApplication")
                        << "| output" << window->screen()->name()
                        << "| effective DPR" << dpr << "| screen DPR" << window->screen()->devicePixelRatio()
                        << "| disk" << diskWindow.name() << diskAccent.name()
                        << "| Qt" << qtWindow.name() << qtAccent.name()
                        << "| Kirigami" << quickWindow.name() << quickAccent.name()
                        << "| notifications" << monitor.count
                        << "| geometry" << geometry << "| Qt/Kirigami agreement" << match
                        << "| disk agreement" << diskMatch
                        << "| capture" << image.size();
                    qInfo().noquote() << summary;
                    qInfo().noquote() << "Live control checks:" << (failureText.isEmpty() ? QStringLiteral("PASS") : failureText);
                    if (!geometry || !failureText.isEmpty() || !match || image.isNull())
                        qWarning("Desktop monitor observed a settled control, rendering or palette discrepancy");
                    if (!diskMatch)
                        qWarning("Committed configuration and live palette differ (diagnostic)");
                });
            timer->start();
            return;
        }
        if (liveAccent) {
            const auto oldAccent=initial.color(QPalette::Highlight);
            const auto oldWindow=initial.color(QPalette::Window);
            const auto oldBase=initial.color(QPalette::Base);
            const auto oldButton=initial.color(QPalette::Button);
            const auto newAccent=oldAccent==QColor("#3584e4") ? QStringLiteral("#9564bf") : QStringLiteral("#3584e4");
            auto env=QProcessEnvironment::systemEnvironment();
            env.insert(QStringLiteral("QT_QPA_PLATFORM"),QStringLiteral("offscreen"));
            env.insert(QStringLiteral("QT_STYLE_OVERRIDE"),QStringLiteral("Fusion"));
            accentProcess.setProcessEnvironment(env);
            accentProcess.setProcessChannelMode(QProcess::ForwardedChannels);
            QObject::connect(&accentProcess,&QProcess::errorOccurred,window,[application](QProcess::ProcessError error) {
                qCritical() << "Native accent command error" << error;
                application->exit(10);
            });
            QObject::connect(&accentProcess,qOverload<int,QProcess::ExitStatus>(&QProcess::finished),window,[application](int code,QProcess::ExitStatus status) {
                qInfo() << "Native accent command finished:" << code << status;
                if (code!=0 || status!=QProcess::NormalExit) { qCritical() << "Native accent command failed" << code; application->exit(10); }
            });
            QObject::connect(&poll,&QTimer::timeout,window,[application,window,&poll,&accentProcess,&elapsed,&afterWrite,&monitor,&diskAccent,&replayed,oldAccent,oldWindow,oldBase,oldButton] {
                const auto palette=application->palette();
                const auto highlight=palette.color(QPalette::Highlight);
                const auto kirigamiAccent=window->property("ambianceKirigamiAccent").value<QColor>();
                const bool finished=accentProcess.state()==QProcess::NotRunning &&
                    accentProcess.exitStatus()==QProcess::NormalExit && accentProcess.exitCode()==0;
                if (palette.color(QPalette::Window)!=oldWindow || palette.color(QPalette::Base)!=oldBase || palette.color(QPalette::Button)!=oldButton) {
                    poll.stop(); qCritical("Live accent changed neutral palette roles"); application->exit(11); return;
                }
                if (finished && !afterWrite.isValid()) {
                    // Inspect the committed file, not the platform theme's cached palette.
                    const auto path=QDir(QString::fromLocal8Bit(qgetenv("XDG_CONFIG_HOME"))).filePath(QStringLiteral("kdeglobals"));
                    const auto config=KSharedConfig::openConfig(path,KConfig::SimpleConfig);
                    config->reparseConfiguration();
                    const auto diskPalette=KColorScheme::createApplicationPalette(config);
                    diskAccent=diskPalette.color(QPalette::Highlight);
                    qInfo() << "Committed file palette:" << diskAccent.name()
                            << "| native notifications observed:" << monitor.count
                            << "| Qt:" << highlight.name() << "| Kirigami:" << kirigamiAccent.name();
                    if (diskAccent==oldAccent || diskPalette.color(QPalette::Window)!=oldWindow ||
                        diskPalette.color(QPalette::Base)!=oldBase || diskPalette.color(QPalette::Button)!=oldButton) {
                        poll.stop(); qCritical("Native command did not commit the expected palette"); application->exit(15); return;
                    }
                    afterWrite.start();
                }
                if (finished && afterWrite.isValid() && highlight==diskAccent && kirigamiAccent==highlight) {
                    poll.stop();
                    if (window->grabWindow().isNull()) { application->exit(7); return; }
                    if (replayed)
                        qInfo() << "PASS: live reload after explicit post-write notification (original CLI notification not sufficient)";
                    else
                        qInfo() << "PASS: native live accent notification";
                    qInfo() << "Accent before:" << oldAccent.name() << "| after:" << highlight.name()
                            << "| observed notifications:" << monitor.count;
                    application->exit(0);
                } else if (finished && afterWrite.isValid() && !replayed && afterWrite.elapsed()>1500) {
                    // Diagnostic only: repeat the exact KDE signal after confirmed
                    // disk persistence. Never set the application palette ourselves.
                    auto message=QDBusMessage::createSignal(QStringLiteral("/KGlobalSettings"),
                        QStringLiteral("org.kde.KGlobalSettings"),QStringLiteral("notifyChange"));
                    message << 0 << 0;
                    replayed=true;
                    qInfo() << "Replaying native PaletteChanged after disk commit; prior notifications:" << monitor.count;
                    if (!QDBusConnection::sessionBus().send(message)) {
                        poll.stop(); qCritical("Private notification replay could not be sent"); application->exit(16); return;
                    }
                } else if (elapsed.elapsed()>12000) {
                    poll.stop();
                    qCritical() << "Live update not observed | disk" << diskAccent.name()
                                << "| Qt" << highlight.name() << "| Kirigami" << kirigamiAccent.name()
                                << "| observed notifications" << monitor.count << "| replayed" << replayed;
                    application->exit(12);
                }
            });
            elapsed.start();
            accentProcess.start(QStringLiteral("plasma-apply-colorscheme"),{QStringLiteral("--accent-color"),newAccent});
            poll.start(100);
            return;
        }
        if (verify) {
            if (window->grabWindow().isNull()) {
                qCritical("Quick window capture failed");
                app->exit(7);
            } else {
                qInfo("PASS: rendered Qt Quick window");
                app->exit(0);
            }
        }
    });
    const int result=app->exec();
    qInfo() << "Quick probe exit status:" << result;
    return result;
}

#include "ambiance-quick-probe.moc"
