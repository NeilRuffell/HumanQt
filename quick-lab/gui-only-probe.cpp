#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QUrl>

int main(int argc, char **argv)
{
    QGuiApplication app(argc, argv);
    if (argc < 2)
        return 1;

    QQmlApplicationEngine engine;
    engine.load(QUrl::fromLocalFile(
        QString::fromLocal8Bit(argv[1])));

    if (engine.rootObjects().isEmpty())
        return 1;

    return app.exec();
}
