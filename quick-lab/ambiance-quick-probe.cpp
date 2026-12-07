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
#include <memory>

int main(int argc,char **argv)
{
    bool widgets=false,verify=false;
    QString file;
    int out=1;
    for (int i=1;i<argc;++i) {
        const QByteArray arg(argv[i]);
        if (arg=="--widgets") widgets=true;
        else if (arg=="--verify") verify=true;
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
    QQmlApplicationEngine engine;
    engine.load(QUrl::fromLocalFile(QFileInfo(file).absoluteFilePath()));
    if (engine.rootObjects().isEmpty()) return 4;
    auto *window=qobject_cast<QQuickWindow *>(engine.rootObjects().constFirst());
    if (!window) return 5;
    qInfo() << "Application:" << app->metaObject()->className()
        << "| Quick style:" << QQuickStyle::name()
        << "| platform:" << QGuiApplication::platformName();
    QTimer::singleShot(1200,window,[&,window] {
        const QVariant result=window->property("ambianceBridgeVerified");
        if (!result.toBool()) {
            qCritical() << "Qt Quick bridge did not report Ambiance geometry";
            app->exit(6);
            return;
        }
        qInfo() << "PASS: KDE Qt Quick bridge metrics | DPR:" << window->effectiveDevicePixelRatio()
            << "| palette:" << app->palette().color(QPalette::Window).name()
            << "| highlight:" << app->palette().color(QPalette::Highlight).name();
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
    return app->exec();
}
