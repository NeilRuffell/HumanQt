// SPDX-License-Identifier: GPL-2.0-or-later
#include <QApplication>
#include <QCryptographicHash>
#include <QFile>
#include <QImage>
#include <QMenuBar>
#include <QMenu>
#include <QComboBox>
#include <QSpinBox>
#include <QSlider>
#include <QTabBar>
#include <QTabWidget>
#include <QDialog>
#include <QPainter>
#include <QPluginLoader>
#include <QStyleOption>
#include <QStylePlugin>
#include <QTextStream>
#include <QToolBar>
#include <QTreeWidget>
#include <array>

int main(int argc, char **argv)
{
    QApplication app(argc, argv);
    if (argc != 3 && argc != 4) {
        qCritical("Usage: humanqt-render-probe /absolute/path/to/plugin.so output.txt [style-key]");
        return 1;
    }

    // Load the requested binary directly; never fall back to an installed style.
    QPluginLoader loader(QString::fromLocal8Bit(argv[1]));
    auto *plugin = qobject_cast<QStylePlugin *>(loader.instance());
    if (!plugin) {
        qCritical() << loader.errorString();
        return 2;
    }
    const QString key = argc == 4 ? QString::fromLocal8Bit(argv[3]) : QStringLiteral("HumanQt");
    auto *style = plugin->create(key);
    if (!style) {
        qCritical() << "Plugin did not create" << key;
        return 3;
    }
    app.setStyle(style);

    QFile output(QString::fromLocal8Bit(argv[2]));
    if (!output.open(QIODevice::WriteOnly | QIODevice::Text))
        return 4;
    QTextStream report(&output);

    QMenuBar menu;
    menu.resize(96, 24);
    QToolBar toolbar;
    toolbar.resize(96, 24);
    QMenu popup;
    QComboBox comboWidget;
    QSpinBox spinWidget;
    QDialog dialog;
    QTabWidget notebook(&dialog);
    notebook.addTab(new QWidget, QStringLiteral("First"));
    notebook.addTab(new QWidget, QStringLiteral("Second"));
    QSlider sliderWidget(Qt::Horizontal);
    QTreeWidget tree;
    auto *viewport = tree.viewport();

    using S = QStyle;
    const std::array<S::State, 7> states = {
        S::State_Enabled, S::State_Enabled | S::State_MouseOver,
        S::State_Enabled | S::State_HasFocus, S::State_Enabled | S::State_Sunken,
        S::State_Enabled | S::State_On, S::State_Enabled | S::State_NoChange,
        S::State_None
    };

    for (const bool dark : {false, true}) {
        QPalette palette = app.palette();
        for (const auto group : {QPalette::Active, QPalette::Inactive, QPalette::Disabled}) {
            const QColor window(dark ? "#333333" : "#EDECEB");
            const QColor text(group == QPalette::Disabled ? "#999999" : dark ? "#eeeeee" : "#252525");
            palette.setColor(group, QPalette::Window, window);
            palette.setColor(group, QPalette::Button, window);
            palette.setColor(group, QPalette::Base, QColor(dark ? "#282828" : "#ffffff"));
            palette.setColor(group, QPalette::Text, text);
            palette.setColor(group, QPalette::WindowText, text);
            palette.setColor(group, QPalette::ButtonText, text);
            palette.setColor(group, QPalette::Highlight, QColor("#86ABD9"));
            palette.setColor(group, QPalette::HighlightedText, QColor("#ffffff"));
        }
        for (const qreal dpr : {1.0, 1.25, 1.5, 1.75, 2.0, 2.25, 2.5, 3.0}) {
            for (const auto state : states) {
                auto render = [&](const QString &name, QStyleOption &option, const QSize &size, auto draw) {
                    option.rect = QRect(QPoint(0, 0), size);
                    option.palette = palette;
                    option.state = state;
                    option.direction = Qt::LeftToRight;
                    option.fontMetrics = QFontMetrics(app.font());
                    QImage image(size * dpr, QImage::Format_ARGB32_Premultiplied);
                    image.setDevicePixelRatio(dpr);
                    image.fill(palette.color(QPalette::Window));
                    QPainter painter(&image);
                    draw(&painter);
                    painter.end();
                    const QByteArrayView pixels(reinterpret_cast<const char *>(image.constBits()), image.sizeInBytes());
                    report << (dark ? "dark" : "light") << ' ' << dpr << ' ' << state.toInt()
                           << ' ' << name << ' ' << QCryptographicHash::hash(pixels, QCryptographicHash::Sha256).toHex() << '\n';
                };

                for (const auto element : {S::PE_PanelLineEdit, S::PE_FrameLineEdit}) {
                    QStyleOptionFrame option;
                    option.lineWidth = 1;
                    render(QString::number(element), option, QSize(96, 24), [&](QPainter *p) {
                        style->drawPrimitive(element, &option, p, nullptr);
                    });
                }
                for (const auto element : {S::PE_IndicatorCheckBox, S::PE_IndicatorItemViewItemCheck, S::PE_IndicatorRadioButton}) {
                    QStyleOptionButton option;
                    render(QString::number(element), option, QSize(18, 18), [&](QPainter *p) {
                        style->drawPrimitive(element, &option, p, nullptr);
                    });
                    render(QString::number(element) + "-itemview", option, QSize(18, 18), [&](QPainter *p) {
                        style->drawPrimitive(element, &option, p, viewport);
                    });
                }
                for (const auto element : {S::CE_ProgressBarGroove, S::CE_ProgressBarContents}) {
                    for (const bool horizontal : {false, true}) {
                        QStyleOptionProgressBar option;
                        option.minimum = 0;
                        option.maximum = 100;
                        option.progress = 45;
                        const QSize size = horizontal ? QSize(96, 18) : QSize(18, 96);
                        render(QString::number(element) + (horizontal ? "-horizontal" : "-vertical"), option, size, [&](QPainter *p) {
                            option.state.setFlag(S::State_Horizontal, horizontal);
                            style->drawControl(element, &option, p, nullptr);
                        });
                        if (horizontal) {
                            render(QString::number(element) + "-itemview", option, size, [&](QPainter *p) {
                                option.state.setFlag(S::State_Horizontal);
                                style->drawControl(element, &option, p, viewport);
                            });
                        }
                    }
                }
                for (const auto element : {S::CE_ScrollBarSlider, S::CE_ScrollBarAddLine, S::CE_ScrollBarSubLine, S::CE_ScrollBarAddPage, S::CE_ScrollBarSubPage}) {
                    QStyleOptionSlider option;
                    option.orientation = Qt::Horizontal;
                    render(QString::number(element), option, QSize(32, 16), [&](QPainter *p) {
                        option.state.setFlag(S::State_Horizontal);
                        style->drawControl(element, &option, p, nullptr);
                    });
                }
                for (const auto features : {QStyleOptionButton::None, QStyleOptionButton::Flat, QStyleOptionButton::DefaultButton, QStyleOptionButton::HasMenu}) {
                    QStyleOptionButton button;
                    button.features = features;
                    render(QStringLiteral("button-%1").arg(int(features)), button, QSize(100, 28), [&](QPainter *p) {
                        button.state.setFlag(S::State_Active);
                        button.state.setFlag(S::State_KeyboardFocusChange, state.testFlag(S::State_HasFocus));
                        style->drawPrimitive(S::PE_PanelButtonCommand, &button, p, nullptr);
                    });
                }
                for (const bool flat : {false, true}) {
                    QStyleOptionToolButton tool;
                    render(flat ? "tool-flat" : "tool-button", tool, QSize(28, 28), [&](QPainter *p) {
                        tool.state.setFlag(S::State_AutoRaise, flat);
                        style->drawPrimitive(S::PE_PanelButtonTool, &tool, p, nullptr);
                    });
                }
                for (const auto element : {S::PE_IndicatorArrowUp, S::PE_IndicatorArrowDown, S::PE_IndicatorArrowLeft, S::PE_IndicatorArrowRight}) {
                    QStyleOption arrow;
                    render(QStringLiteral("arrow-%1").arg(int(element)), arrow, QSize(18, 18), [&](QPainter *p) {
                        style->drawPrimitive(element, &arrow, p, nullptr);
                    });
                }
                for (const auto shape : {QTabBar::RoundedNorth, QTabBar::RoundedSouth, QTabBar::RoundedWest, QTabBar::RoundedEast}) {
                    const bool vertical = shape == QTabBar::RoundedWest || shape == QTabBar::RoundedEast;
                    const QSize size = vertical ? QSize(28, 96) : QSize(96, 28);
                    for (const bool selected : {false, true}) {
                        QStyleOptionTab tab;
                        tab.shape = shape;
                        tab.position = QStyleOptionTab::Beginning;
                        const QString name = QStringLiteral("tab-%1-%2").arg(int(shape)).arg(int(selected));
                        render(name, tab, size, [&](QPainter *p) {
                            tab.state.setFlag(S::State_Selected, selected);
                            style->drawControl(S::CE_TabBarTabShape, &tab, p, nullptr);
                        });
                        render(name + "-dialog", tab, size, [&](QPainter *p) {
                            tab.state.setFlag(S::State_Selected, selected);
                            style->drawControl(S::CE_TabBarTabShape, &tab, p, notebook.tabBar());
                        });
                    }
                    QStyleOptionTabBarBase base;
                    base.shape = shape;
                    base.documentMode = true;
                    base.selectedTabRect = vertical ? QRect(0, 5, 28, 40) : QRect(5, 0, 40, 28);
                    render(QStringLiteral("tab-base-%1").arg(int(shape)), base, size, [&](QPainter *p) {
                        style->drawPrimitive(S::PE_FrameTabBarBase, &base, p, nullptr);
                    });
                    QStyleOptionTabWidgetFrame frame;
                    frame.shape = shape;
                    frame.tabBarSize = size;
                    frame.tabBarRect = QRect(QPoint(5, 5), size);
                    render(QStringLiteral("tab-frame-%1").arg(int(shape)), frame, QSize(160, 120), [&](QPainter *p) {
                        style->drawPrimitive(S::PE_FrameTabWidget, &frame, p, nullptr);
                    });
                    render(QStringLiteral("tab-dialog-frame-%1").arg(int(shape)), frame, QSize(160, 120), [&](QPainter *p) {
                        style->drawPrimitive(S::PE_FrameTabWidget, &frame, p, &notebook);
                    });
                }
                for (const auto element : {S::PE_FrameGroupBox, S::PE_FrameMenu, S::PE_PanelMenu, S::PE_PanelTipLabel, S::PE_IndicatorTabClose, S::PE_PanelStatusBar}) {
                    QStyleOptionFrame frame;
                    frame.lineWidth = 1;
                    render(QStringLiteral("surface-%1").arg(int(element)), frame, QSize(96, 32), [&](QPainter *p) {
                        const QWidget *context = element == S::PE_PanelMenu ? static_cast<const QWidget *>(&popup)
                            : element == S::PE_FrameMenu ? static_cast<const QWidget *>(&toolbar) : nullptr;
                        style->drawPrimitive(element, &frame, p, context);
                    });
                }
                for (const auto element : {S::CE_RubberBand, S::CE_Splitter}) {
                    QStyleOption option;
                    render(QStringLiteral("surface-control-%1").arg(int(element)), option, QSize(96, 32), [&](QPainter *p) {
                        option.state.setFlag(S::State_Horizontal);
                        style->drawControl(element, &option, p, nullptr);
                    });
                }
                for (const auto orientation : {Qt::Horizontal, Qt::Vertical}) {
                    const bool horizontal = orientation == Qt::Horizontal;
                    for (const bool inverted : {false, true}) {
                        QStyleOptionSlider slider;
                        slider.orientation = orientation;
                        slider.minimum = 0;
                        slider.maximum = 100;
                        slider.sliderPosition = 45;
                        slider.sliderValue = 45;
                        slider.pageStep = 10;
                        slider.tickInterval = 10;
                        slider.tickPosition = QSlider::TicksBothSides;
                        slider.upsideDown = inverted;
                        slider.subControls = S::SC_SliderGroove | S::SC_SliderHandle | S::SC_SliderTickmarks;
                        slider.activeSubControls = S::SC_SliderHandle;
                        render(QStringLiteral("slider-%1-%2").arg(int(orientation)).arg(int(inverted)), slider,
                               horizontal ? QSize(120, 32) : QSize(32, 120), [&](QPainter *p) {
                            slider.state.setFlag(S::State_Horizontal, horizontal);
                            style->drawComplexControl(S::CC_Slider, &slider, p, horizontal ? &sliderWidget : nullptr);
                        });
                    }
                    QStyleOptionSlider scroll;
                    scroll.orientation = orientation;
                    scroll.minimum = 0;
                    scroll.maximum = 100;
                    scroll.sliderPosition = 45;
                    scroll.sliderValue = 45;
                    scroll.pageStep = 10;
                    scroll.subControls = S::SC_All;
                    scroll.activeSubControls = S::SC_ScrollBarSlider;
                    render(QStringLiteral("scrollbar-%1").arg(int(orientation)), scroll,
                           horizontal ? QSize(120, 20) : QSize(20, 120), [&](QPainter *p) {
                        scroll.state.setFlag(S::State_Horizontal, horizontal);
                        style->drawComplexControl(S::CC_ScrollBar, &scroll, p, nullptr);
                    });
                }
                QStyleOptionSlider dial;
                dial.minimum = 0;
                dial.maximum = 100;
                dial.sliderPosition = 45;
                dial.sliderValue = 45;
                dial.subControls = S::SC_DialGroove | S::SC_DialHandle;
                dial.activeSubControls = S::SC_DialHandle;
                render("dial", dial, QSize(96, 96), [&](QPainter *p) {
                    style->drawComplexControl(S::CC_Dial, &dial, p, nullptr);
                });
                QStyleOptionToolBox toolbox;
                render("toolbox", toolbox, QSize(96, 28), [&](QPainter *p) {
                    toolbox.state.setFlag(S::State_Selected, state.testFlag(S::State_On));
                    style->drawControl(S::CE_ToolBoxTabShape, &toolbox, p, nullptr);
                });
                for (const auto corner : {Qt::BottomRightCorner, Qt::BottomLeftCorner, Qt::TopRightCorner, Qt::TopLeftCorner}) {
                    QStyleOptionSizeGrip grip;
                    grip.corner = corner;
                    render(QStringLiteral("grip-%1").arg(int(corner)), grip, QSize(20, 20), [&](QPainter *p) {
                        style->drawControl(S::CE_SizeGrip, &grip, p, nullptr);
                    });
                }
                for (const bool vertical : {false, true}) {
                    QStyleOption separator;
                    render(vertical ? "toolbar-separator-v" : "toolbar-separator-h", separator, vertical ? QSize(12, 32) : QSize(32, 12), [&](QPainter *p) {
                        separator.state.setFlag(S::State_Horizontal, vertical);
                        style->drawPrimitive(S::PE_IndicatorToolBarSeparator, &separator, p, &toolbar);
                    });
                }
                QStyleOptionMenuItem menuSeparator;
                menuSeparator.menuItemType = QStyleOptionMenuItem::Separator;
                render("menu-separator", menuSeparator, QSize(160, 12), [&](QPainter *p) {
                    style->drawControl(S::CE_MenuItem, &menuSeparator, p, &popup);
                });
                for (const auto shape : {QFrame::Panel, QFrame::Box}) {
                    QFrame frameWidget;
                    QStyleOptionFrame frame;
                    frame.frameShape = shape;
                    frame.lineWidth = 1;
                    frame.midLineWidth = 0;
                    render(QStringLiteral("frame-%1").arg(int(shape)), frame, QSize(96, 40), [&](QPainter *p) {
                        frame.state.setFlag(S::State_Raised, !state.testFlag(S::State_Sunken));
                        style->drawControl(S::CE_ShapedFrame, &frame, p, &frameWidget);
                    });
                }
                QStyleOptionToolButton tool;
                tool.subControls = S::SC_ToolButton;
                tool.features = QStyleOptionToolButton::None;
                render("toolbar-flat-complex", tool, QSize(32, 32), [&](QPainter *p) {
                    tool.state.setFlag(S::State_AutoRaise);
                    tool.state.setFlag(S::State_KeyboardFocusChange, state.testFlag(S::State_HasFocus));
                    style->drawComplexControl(S::CC_ToolButton, &tool, p, nullptr);
                });
                QStyleOption menuOption;
                render("menubar-empty", menuOption, QSize(96, 24), [&](QPainter *p) {
                    style->drawControl(S::CE_MenuBarEmptyArea, &menuOption, p, &menu);
                });
                QStyleOptionToolBar toolbarOption;
                render("toolbar", toolbarOption, QSize(96, 24), [&](QPainter *p) {
                    style->drawControl(S::CE_ToolBar, &toolbarOption, p, &toolbar);
                });
                QStyleOptionMenuItem item;
                item.text = QStringLiteral("File");
                item.font = app.font();
                item.menuItemType = QStyleOptionMenuItem::Normal;
                render("menubar-item", item, QSize(96, 24), [&](QPainter *p) {
                    style->drawControl(S::CE_MenuBarItem, &item, p, &menu);
                });
                for (const auto checkType : {QStyleOptionMenuItem::NonExclusive, QStyleOptionMenuItem::Exclusive}) {
                    QStyleOptionMenuItem menuItem;
                    menuItem.text = QStringLiteral("Selected item");
                    menuItem.font = app.font();
                    menuItem.menuItemType = QStyleOptionMenuItem::Normal;
                    menuItem.menuHasCheckableItems = true;
                    menuItem.checkType = checkType;
                    menuItem.checked = true;
                    render(QStringLiteral("popup-%1").arg(int(checkType)), menuItem, QSize(160, 28), [&](QPainter *p) {
                        menuItem.state.setFlag(S::State_Selected, state.testFlag(S::State_MouseOver));
                        style->drawControl(S::CE_MenuItem, &menuItem, p, &popup);
                    });
                }
                for (const auto orientation : {Qt::Horizontal, Qt::Vertical}) {
                    QStyleOptionHeader header;
                    header.orientation = orientation;
                    render(QStringLiteral("header-%1").arg(int(orientation)), header, QSize(96, 24), [&](QPainter *p) {
                        header.state.setFlag(S::State_Horizontal, orientation == Qt::Horizontal);
                        style->drawControl(S::CE_HeaderSection, &header, p, nullptr);
                    });
                }
                for (const bool editable : {false, true}) {
                    QStyleOptionComboBox combo;
                    combo.frame = true;
                    combo.editable = editable;
                    combo.subControls = S::SC_ComboBoxFrame | S::SC_ComboBoxArrow;
                    combo.activeSubControls = S::SC_ComboBoxArrow;
                    render(editable ? "editable-combo" : "combo", combo, QSize(120, 28), [&](QPainter *p) {
                        style->drawComplexControl(S::CC_ComboBox, &combo, p, &comboWidget);
                    });
                }
                QStyleOptionSpinBox spin;
                spin.frame = true;
                spin.buttonSymbols = QAbstractSpinBox::UpDownArrows;
                spin.stepEnabled = QAbstractSpinBox::StepUpEnabled | QAbstractSpinBox::StepDownEnabled;
                spin.subControls = S::SC_SpinBoxFrame | S::SC_SpinBoxUp | S::SC_SpinBoxDown;
                spin.activeSubControls = S::SC_SpinBoxUp;
                render("spinbox", spin, QSize(96, 28), [&](QPainter *p) {
                    style->drawComplexControl(S::CC_SpinBox, &spin, p, &spinWidget);
                });
            }
        }
    }
    // Geometry is tested independently of the raster output. These are logical
    // coordinates, so changing the image DPR must not change their values.
    for (const auto direction : {Qt::LeftToRight, Qt::RightToLeft}) {
        QStyleOptionButton button;
        button.direction = direction;
        button.rect = QRect(0, 0, 120, 32);
        button.text = QStringLiteral("Sample");
        button.features = QStyleOptionButton::HasMenu;
        button.state = S::State_Enabled;
        button.fontMetrics = QFontMetrics(app.font());
        const auto prefix = QStringLiteral("geometry-%1 ").arg(int(direction));
        for (const auto metric : {S::PM_ButtonMargin, S::PM_MenuHMargin, S::PM_MenuVMargin,
                                  S::PM_MenuButtonIndicator, S::PM_IndicatorWidth, S::PM_IndicatorHeight,
                                  S::PM_CheckBoxLabelSpacing, S::PM_LayoutHorizontalSpacing,
                                  S::PM_LayoutVerticalSpacing, S::PM_SpinBoxFrameWidth,
                                  S::PM_ComboBoxFrameWidth}) {
            report << prefix << "metric-" << int(metric) << ' ' << style->pixelMetric(metric, &button, nullptr) << '\n';
        }
        for (const auto type : {S::CT_PushButton, S::CT_CheckBox, S::CT_RadioButton}) {
            const QSize size = style->sizeFromContents(type, &button, QSize(60, 18), nullptr);
            report << prefix << "size-" << int(type) << ' ' << size.width() << ' ' << size.height() << '\n';
        }
        for (const auto metric : {S::PM_ScrollBarExtent, S::PM_ScrollBarSliderMin,
                                  S::PM_SliderThickness, S::PM_SliderControlThickness,
                                  S::PM_TabBarTabHSpace, S::PM_TabBarTabVSpace,
                                  S::PM_ToolBarItemMargin, S::PM_ToolBarItemSpacing}) {
            report << prefix << "metric-" << int(metric) << ' ' << style->pixelMetric(metric, &button, nullptr) << '\n';
        }
        for (const auto orientation : {Qt::Horizontal, Qt::Vertical}) {
            const bool horizontal = orientation == Qt::Horizontal;
            const QString key = prefix + QString::number(int(orientation)) + ' ';
            QStyleOptionSlider range;
            range.direction = direction;
            range.orientation = orientation;
            range.rect = QRect(QPoint(0, 0), horizontal ? QSize(160, 32) : QSize(32, 160));
            range.minimum = 0;
            range.maximum = 100;
            range.sliderPosition = 45;
            range.sliderValue = 45;
            range.pageStep = 10;
            range.tickPosition = QSlider::TicksBothSides;
            range.tickInterval = 10;
            range.state = S::State_Enabled;
            range.state.setFlag(S::State_Horizontal, horizontal);
            range.fontMetrics = button.fontMetrics;
            range.subControls = S::SC_All;
            const auto recordRect = [&](const QString &name, const QRect &rect) {
                report << key << name << ' ' << rect.x() << ' ' << rect.y()
                       << ' ' << rect.width() << ' ' << rect.height() << '\n';
            };
            for (const auto control : {S::SC_SliderGroove, S::SC_SliderHandle}) {
                recordRect(QStringLiteral("slider-%1").arg(int(control)),
                           style->subControlRect(S::CC_Slider, &range, control, nullptr));
            }
            for (const auto control : {S::SC_ScrollBarGroove, S::SC_ScrollBarSlider, S::SC_ScrollBarAddLine,
                                       S::SC_ScrollBarSubLine, S::SC_ScrollBarAddPage}) {
                recordRect(QStringLiteral("scroll-%1").arg(int(control)),
                           style->subControlRect(S::CC_ScrollBar, &range, control, nullptr));
            }
            const auto sliderSize = style->sizeFromContents(S::CT_Slider, &range, range.rect.size(), nullptr);
            report << key << "slider-size " << sliderSize.width() << ' ' << sliderSize.height() << '\n';
            QStyleOptionProgressBar progress;
            progress.state = range.state;
            progress.direction = direction;
            progress.fontMetrics = range.fontMetrics;
            progress.minimum = 0;
            progress.maximum = 100;
            progress.progress = 45;
            const auto progressSize = style->sizeFromContents(S::CT_ProgressBar, &progress, range.rect.size(), nullptr);
            report << key << "progress-size " << progressSize.width() << ' ' << progressSize.height() << '\n';
        }
        QStyleOptionComboBox combo;
        combo.direction = direction;
        combo.rect = button.rect;
        combo.frame = true;
        combo.editable = true;
        combo.state = S::State_Enabled;
        combo.fontMetrics = button.fontMetrics;
        for (const auto control : {S::SC_ComboBoxFrame, S::SC_ComboBoxArrow, S::SC_ComboBoxEditField}) {
            const QRect rect = style->subControlRect(S::CC_ComboBox, &combo, control, nullptr);
            report << prefix << "combo-" << int(control) << ' ' << rect.x() << ' ' << rect.y()
                   << ' ' << rect.width() << ' ' << rect.height() << '\n';
        }
        QStyleOptionSpinBox spin;
        spin.direction = direction;
        spin.rect = button.rect;
        spin.frame = true;
        spin.state = S::State_Enabled;
        spin.buttonSymbols = QAbstractSpinBox::UpDownArrows;
        spin.fontMetrics = button.fontMetrics;
        for (const auto control : {S::SC_SpinBoxFrame, S::SC_SpinBoxUp, S::SC_SpinBoxDown, S::SC_SpinBoxEditField}) {
            const QRect rect = style->subControlRect(S::CC_SpinBox, &spin, control, nullptr);
            report << prefix << "spin-" << int(control) << ' ' << rect.x() << ' ' << rect.y()
                   << ' ' << rect.width() << ' ' << rect.height() << '\n';
        }
    }
    QPalette custom = app.palette();
    custom.setColor(QPalette::Active, QPalette::Window, QColor("#a3b5c7"));
    custom.setColor(QPalette::Active, QPalette::Highlight, QColor("#147ace"));
    style->polish(custom);
    const auto standard = style->standardPalette();
    for (const auto group : {QPalette::Active, QPalette::Inactive, QPalette::Disabled}) {
        for (const auto role : {QPalette::Window, QPalette::WindowText, QPalette::Base,
                                QPalette::Text, QPalette::Button, QPalette::ButtonText,
                                QPalette::Highlight, QPalette::HighlightedText,
                                QPalette::ToolTipBase, QPalette::ToolTipText}) {
            report << "palette-" << int(group) << '-' << int(role) << ' '
                   << custom.color(group, role).name(QColor::HexArgb) << ' '
                   << standard.color(group, role).name(QColor::HexArgb) << '\n';
        }
    }
    report.flush();
    return report.status() == QTextStream::Ok && output.error() == QFileDevice::NoError ? 0 : 5;
}
