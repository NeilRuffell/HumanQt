// SPDX-License-Identifier: GPL-3.0-or-later
#include <QApplication>
#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQuickStyle>
#include <QQuickWindow>
#include <QStyle>
#include <QTimer>
#include <QDebug>
#include <QFileInfo>
#include <QProcess>
#include <QProcessEnvironment>
#include <QElapsedTimer>
#include <QDir>
#include <QColor>
#include <memory>

int main(int argc,char **argv)
{
    bool widgets=false,verify=false,liveAccent=false;
    QString file;
    int out=1;
    for (int i=1;i<argc;++i) {
        const QByteArray arg(argv[i]);
        if (arg=="--widgets") widgets=true;
        else if (arg=="--verify") verify=true;
        else if (arg=="--live-accent") { verify=true; liveAccent=true; }
        else if (arg=="--qml" && i+1<argc) file=QString::fromLocal8Bit(argv[++i]);
        else argv[out++]=argv[i];
    }
    argc=out;
    argv[out]=nullptr;
    if (file.isEmpty()) return 2;
    std::unique_ptr<QGuiApplication> app;
    if (widgets) app=std::make_unique<QApplication>(argc,argv);
    else app=std::make_unique<QGuiApplication>(argc,argv);
    QQuickStyle::setStyle(QStringLiteral("org.kde.desktop"));
    if (widgets && QApplication::style()->objectName().compare(QStringLiteral("AmbianceQt"),Qt::CaseInsensitive)!=0) {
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
    engine.load(QUrl::fromLocalFile(QFileInfo(file).absoluteFilePath()));
    if (engine.rootObjects().isEmpty()) return 4;
    auto *window=qobject_cast<QQuickWindow *>(engine.rootObjects().constFirst());
    if (!window) return 5;
    qInfo() << "Application:" << app->metaObject()->className()
        << "| Quick style:" << QQuickStyle::name()
        << "| platform:" << QGuiApplication::platformName();
    QProcess accentProcess;
    QTimer poll;
    QElapsedTimer elapsed;
    auto *application=app.get();
    if (liveAccent) {
        QTimer::singleShot(20000,application,[application] {
            qCritical("Live accent test watchdog expired");
            application->exit(13);
        });
    }
    QTimer::singleShot(1200,window,[&,window,application] {
        const QVariant result=window->property("ambianceBridgeVerified");
        if (!result.toBool()) {
            qCritical() << "Qt Quick bridge did not report Ambiance geometry";
            app->exit(6);
            return;
        }
        qInfo() << "PASS: KDE Qt Quick bridge metrics | DPR:" << window->effectiveDevicePixelRatio()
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
            QObject::connect(&poll,&QTimer::timeout,window,[application,window,&poll,&accentProcess,&elapsed,oldAccent,oldWindow,oldBase,oldButton] {
                const auto palette=application->palette();
                const auto highlight=palette.color(QPalette::Highlight);
                const auto kirigamiAccent=window->property("ambianceKirigamiAccent").value<QColor>();
                if (palette.color(QPalette::Window)!=oldWindow || palette.color(QPalette::Base)!=oldBase || palette.color(QPalette::Button)!=oldButton) {
                    poll.stop(); qCritical("Live accent changed neutral palette roles"); application->exit(11); return;
                }
                if (accentProcess.state()==QProcess::NotRunning && accentProcess.exitStatus()==QProcess::NormalExit && accentProcess.exitCode()==0 &&
                    highlight!=oldAccent && kirigamiAccent==highlight) {
                    poll.stop();
                    if (window->grabWindow().isNull()) { application->exit(7); return; }
                    qInfo() << "PASS: native live accent notification | before" << oldAccent.name() << "| after" << highlight.name();
                    application->exit(0);
                } else if (elapsed.elapsed()>10000) {
                    poll.stop();
                    qCritical() << "Live update not observed | Qt" << highlight.name() << "| Kirigami" << kirigamiAccent.name();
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
