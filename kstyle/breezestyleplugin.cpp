/*
 * SPDX-FileCopyrightText: 2014 Hugo Pereira Da Costa <hugo.pereira@free.fr>
 *
 * SPDX-License-Identifier: GPL-2.0-or-later
 */

#include "breezestyleplugin.h"
#include "breezestyle.h"
#include "humanrenderer.h"
#include "ambiancerenderer.h"

#include <QApplication>
#include <QDebug>

namespace Breeze
{
//_________________________________________________
QStyle *StylePlugin::create(const QString &key)
{
    if (key.compare(QLatin1String("humanqt"), Qt::CaseInsensitive) == 0) {
        return new Style(std::make_shared<HumanRenderer>());
    }
    // Experimental keys are discoverable for isolated application testing.
    if (key.compare(QLatin1String("AmbianceQt"),Qt::CaseInsensitive)==0 || key.compare(QLatin1String("AmbianceQtDark"),Qt::CaseInsensitive)==0) {
        const bool dark=key.compare(QLatin1String("AmbianceQtDark"),Qt::CaseInsensitive)==0;
        if (qEnvironmentVariableIsSet("AMBIANCE_PREVIEW_TRACE"))
            qInfo().noquote() << "Ambiance factory creating" << key;
        return new Style(std::make_shared<AmbianceRenderer>(dark ? Ambiance::Appearance::Dark : Ambiance::Appearance::Light, QColor(QString::fromUtf8(qgetenv("AMBIANCE_PREVIEW_ACCENT")))));
    }
    return nullptr;
}

//_________________________________________________
QStringList StylePlugin::keys() const
{
    return {QStringLiteral("HumanQt"), QStringLiteral("AmbianceQt"), QStringLiteral("AmbianceQtDark")};
}

}
