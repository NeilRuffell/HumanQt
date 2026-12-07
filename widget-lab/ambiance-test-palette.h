// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once
#include <QApplication>
#include <QFileInfo>
#include <KColorScheme>
#include <KSharedConfig>

// Test-only scheme loading. The style itself never changes the application palette.
inline bool applyAmbianceTestScheme(QApplication &app)
{
    const auto path=QString::fromLocal8Bit(qgetenv("AMBIANCE_TEST_SCHEME"));
    if (path.isEmpty()) return true;
    if (!QFileInfo::exists(path)) return false;
    app.setProperty("KDE_COLOR_SCHEME_PATH",path);
    auto palette=KColorScheme::createApplicationPalette(KSharedConfig::openConfig(path,KConfig::SimpleConfig));
    const QColor accent(QString::fromUtf8(qgetenv("AMBIANCE_PREVIEW_ACCENT")));
    if (accent.isValid()) {
        for (auto group : {QPalette::Active,QPalette::Inactive,QPalette::Disabled}) {
            palette.setColor(group,QPalette::Highlight,accent);
#if QT_VERSION >= QT_VERSION_CHECK(6,6,0)
            palette.setColor(group,QPalette::Accent,accent);
#endif
        }
    }
    app.setPalette(palette);
    return true;
}
