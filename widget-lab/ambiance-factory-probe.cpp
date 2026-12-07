// SPDX-License-Identifier: GPL-3.0-or-later
#include <QApplication>
#include <QDebug>
#include <QStyle>
#include <QStyleFactory>
#include <QPalette>

int main(int argc, char **argv)
{
    QApplication app(argc, argv);
    if (argc != 2) return 2;
    const QString key = QString::fromLocal8Bit(argv[1]);
    const bool dark = key.compare(QStringLiteral("AmbianceQtDark"), Qt::CaseInsensitive) == 0;
    if (!QStyleFactory::keys().contains(key, Qt::CaseInsensitive) ||
        app.style()->objectName().compare(key, Qt::CaseInsensitive) != 0 ||
        app.style()->pixelMetric(QStyle::PM_SliderLength) != 14 ||
        app.style()->styleHint(QStyle::SH_LineEdit_PasswordCharacter) != 0x2022) {
        qCritical() << "Factory activation failed:" << key << app.style()->objectName()
                    << QStyleFactory::keys();
        return 3;
    }
    const QColor expected(dark ? "#3c3b37" : "#f2f1f0");
    QColor accent(QString::fromUtf8(qgetenv("AMBIANCE_PREVIEW_ACCENT")));
    if (!accent.isValid()) accent=QColor("#f07746");
    accent.setAlpha(255);
    const QPalette palette=app.palette();
    if (palette.color(QPalette::Active,QPalette::Window)!=expected ||
        palette.color(QPalette::Active,QPalette::Highlight)!=accent) {
        qCritical() << "Startup palette mismatch:" << palette.color(QPalette::Window)
                    << palette.color(QPalette::Highlight);
        return 4;
    }
    qInfo().noquote() << "PASS: Qt factory startup" << key << "| palette" << expected.name()
                     << "| accent" << accent.name() << "| platform" << QGuiApplication::platformName();
    return 0;
}
