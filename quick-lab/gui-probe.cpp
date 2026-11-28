#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQuickStyle>
#include <QTimer>
#include <QDebug>

int main(int argc, char **argv)
{
    QGuiApplication app(argc, argv);

    qInfo() << "Application type:"
            << app.metaObject()->className();

    qInfo() << "Initial Quick style:"
            << QQuickStyle::name();

    QQmlApplicationEngine engine;

    engine.loadData(R"QML(
import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

ApplicationWindow {
    visible: true
    width: 420
    height: 240
    title: "HumanQt pure QML compatibility probe"

    ColumnLayout {
        anchors.centerIn: parent

        Button { text: "Button" }
        CheckBox { text: "Checkbox"; checked: true }
        Slider { value: 0.5 }
        TextField { text: "Text entry" }
        ProgressBar { value: 0.6 }
    }
}
)QML");

    if (engine.rootObjects().isEmpty())
        return 1;

    qInfo() << "Loaded Quick style:"
            << QQuickStyle::name();

    QTimer::singleShot(3000, &app, &QCoreApplication::quit);

    return app.exec();
}
