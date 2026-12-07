// SPDX-License-Identifier: GPL-3.0-or-later
#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQuickStyle>
#include <QQuickWindow>
#include <QTimer>
#include <QDebug>
#include <QFile>

int main(int argc,char **argv)
{
    QGuiApplication app(argc,argv);
    const auto platformModule=qgetenv("AMBIANCE_EXPECTED_PLATFORM_MODULE");
    if (!platformModule.isEmpty()) {
        QFile maps(QStringLiteral("/proc/self/maps"));
        if (!maps.open(QIODevice::ReadOnly) || !maps.readAll().contains(platformModule)) {
            qCritical() << "Expected isolated platform plugin not mapped:" << platformModule;
            return 8;
        }
        qInfo() << "PASS: isolated platform plugin mapped:" << platformModule;
    }
    const auto expected=qEnvironmentVariable("AMBIANCE_EXPECT_NATIVE_QUICK");
    qInfo() << "Initial native Quick style:" << QQuickStyle::name()
            << "| application:" << app.metaObject()->className()
            << "| platform:" << app.platformName();
    // No setStyle(), QStyle factory access, QApplication or manual type
    // registration: the platform theme alone chooses the default.
    QQmlApplicationEngine engine;
    engine.loadData(R"QML(
import QtQuick
import QtQuick.Controls as C
import QtQuick.Layouts
C.ApplicationWindow {
    visible: true
    width: 400
    height: 220
    readonly property bool ambianceActive:
        typeof range.ambianceRangeCandidate !== "undefined" &&
        range.ambianceRangeCandidate &&
        typeof toggle.ambianceSwitchCandidate !== "undefined" &&
        toggle.ambianceSwitchCandidate &&
        field.passwordCharacter === "\u2022"
    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 12
        C.RangeSlider { id: range; first.value: 0.25; second.value: 0.75; Layout.fillWidth: true }
        C.Switch { id: toggle; text: "Switch"; checked: true }
        C.TextField { id: field; echoMode: TextInput.Password; text: "password"; Layout.fillWidth: true }
    }
}
)QML");
    if (engine.rootObjects().isEmpty()) return 2;
    auto *window=qobject_cast<QQuickWindow *>(engine.rootObjects().constFirst());
    if (!window) return 3;
    QTimer::singleShot(1200,&app,[&] {
        const auto style=QQuickStyle::name();
        const bool active=window->property("ambianceActive").toBool();
        qInfo() << "Loaded native Quick style:" << style
                << "| Ambiance overrides active:" << active;
        if (!expected.isEmpty() && style!=expected) {
            qCritical() << "Unexpected Quick style; expected" << expected;
            app.exit(4); return;
        }
        if (style==QStringLiteral("AmbianceQtQuick") && !active) {
            qCritical("Ambiance module selected but controls not refined");
            app.exit(5); return;
        }
        const auto expectedModule=qgetenv("AMBIANCE_EXPECTED_QUICK_MODULE");
        if (active && !expectedModule.isEmpty()) {
            QFile maps(QStringLiteral("/proc/self/maps"));
            if (!maps.open(QIODevice::ReadOnly) || !maps.readAll().contains(expectedModule)) {
                qCritical("Expected staged Quick module not mapped");
                app.exit(6); return;
            }
            qInfo("PASS: staged Quick module mapped");
        }
        if (window->grabWindow().isNull()) { app.exit(7); return; }
        qInfo("PASS: pure QGuiApplication rendered");
        app.exit(0);
    });
    return app.exec();
}
