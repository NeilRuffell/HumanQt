// SPDX-License-Identifier: GPL-2.0-or-later
#include <QObject>
#include <QQmlExtensionPlugin>
#include <QtQml/qqml.h>
#include <QDBusConnection>
#include <KConfigGroup>
#include <KSharedConfig>

class HumanQuickSettings final : public QObject
{
    Q_OBJECT
    Q_PROPERTY(bool toolbarSeparators READ toolbarSeparators NOTIFY changed)
    Q_PROPERTY(bool extendedResize READ extendedResize NOTIFY changed)
    Q_PROPERTY(int resizeWidth READ resizeWidth NOTIFY changed)
    Q_PROPERTY(bool sliderTicks READ sliderTicks NOTIFY changed)
    Q_PROPERTY(bool centerTabs READ centerTabs NOTIFY changed)
    Q_PROPERTY(bool viewFocus READ viewFocus NOTIFY changed)

public:
    HumanQuickSettings()
        : config(KSharedConfig::openConfig(QStringLiteral("humanqtrc")))
    {
        QDBusConnection::sessionBus().connect(
            QString(),
            QStringLiteral("/HumanQtStyle"),
            QStringLiteral("org.kde.HumanQt.Style"),
            QStringLiteral("reparseConfiguration"),
            this, SLOT(reload()));
        reload();
    }

    bool toolbarSeparators() const { return separators; }
    bool extendedResize() const { return resize; }
    int resizeWidth() const { return extent; }
    bool sliderTicks() const { return ticks; }
    bool centerTabs() const { return centered; }
    bool viewFocus() const { return focusIndicator; }

public Q_SLOTS:
    void reload()
    {
        config->reparseConfiguration();

        const KConfigGroup group(
            config, QStringLiteral("Style"));

        separators = group.readEntry(
            "ToolBarDrawItemSeparator", true);

        resize = group.readEntry(
            "SplitterProxyEnabled", true);

        extent = qMax(0, group.readEntry(
            "SplitterProxyWidth", 12));

        ticks = group.readEntry(
            "SliderDrawTickMarks", true);

        centered = group.readEntry("TabBarDrawCenteredTabs", false);
        focusIndicator = group.readEntry("ViewDrawFocusIndicator", true);
        Q_EMIT changed();
    }

Q_SIGNALS:
    void changed();

private:
    KSharedConfig::Ptr config;
    bool separators = true;
    bool resize = true;
    int extent = 12;
    bool ticks = true;
    bool centered = false;
    bool focusIndicator = true;
};

class HumanQuickConfigPlugin final : public QQmlExtensionPlugin
{
    Q_OBJECT
    Q_PLUGIN_METADATA(IID QQmlExtensionInterface_iid)

public:
    void registerTypes(const char *uri) override
    {
        qmlRegisterSingletonType<HumanQuickSettings>(
            uri, 1, 0, "Settings",
            [](QQmlEngine *, QJSEngine *) -> QObject * {
                return new HumanQuickSettings;
            });
    }
};

#include "settingsplugin.moc"
