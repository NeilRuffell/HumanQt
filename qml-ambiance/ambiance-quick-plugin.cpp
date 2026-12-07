// SPDX-License-Identifier: GPL-3.0-or-later
#include "ambiance-quick-surface.h"
#include <QQmlExtensionPlugin>
#include <QtQml/qqml.h>

class AmbianceQuickPlugin final : public QQmlExtensionPlugin
{
    Q_OBJECT
    Q_PLUGIN_METADATA(IID QQmlExtensionInterface_iid)
public:
    void registerTypes(const char *uri) override
    {
        qmlRegisterType<AmbianceQuickSurface>(uri,1,0,"AmbianceQuickSurface");
    }
};

#include "ambiance-quick-plugin.moc"
