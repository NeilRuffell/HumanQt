#include <QtWidgets>

#include <QPainter>
#include <QPluginLoader>
#include <QStylePlugin>
#include "ambiance-test-palette.h"

class HumanQtMenuProbe : public QWidget
{
public:
    HumanQtMenuProbe() { setMinimumHeight(200); }

protected:
    void paintEvent(QPaintEvent *) override
    {
        QPainter painter(this);
        QStyleOptionMenuItem opt;
        opt.initFrom(this);
        opt.font = font();
        opt.fontMetrics = fontMetrics();
        opt.menuHasCheckableItems = true;
        opt.menuRect = QRect(0, 32, width(), 160);
        opt.rect = QRect(0, 0, width(), 30);
        opt.state = QStyle::State_Enabled | QStyle::State_Selected;
        opt.text = "Non-QMenuBar selected item";

        style()->drawControl(
            QStyle::CE_MenuBarItem, &opt, &painter, this);

        for (int i = 0; i < 4; ++i) {
            opt.rect = QRect(0, 36 + i * 36, width(), 34);

            opt.menuItemType = i == 3
                ? QStyleOptionMenuItem::SubMenu
                : QStyleOptionMenuItem::Normal;

            opt.checkType = i == 0
                ? QStyleOptionMenuItem::NonExclusive
                : i == 1
                    ? QStyleOptionMenuItem::Exclusive
                    : QStyleOptionMenuItem::NotCheckable;

            opt.checked = i < 2;
            opt.state = QStyle::State_Enabled;

            if (i == 0 || i == 3)
                opt.state |= QStyle::State_Selected;

            if (i == 2)
                opt.state = QStyle::State_None;

            const QStringList labels = {
                "Selected checked item",
                "Checked radio item",
                "Disabled item",
                "Selected submenu"
            };

            opt.text = labels[i];

            style()->drawControl(
                QStyle::CE_MenuItem, &opt, &painter, this);
        }
    }
};

int main(int argc, char **argv)
{
    // Consume lab-specific arguments before Qt's own command-line parser.
    // Qt reserves -plugin/--plugin for generic plugins, not QStyle plugins.
    QString libraryPath;
    QString styleKey;
    QString initialPage;
    bool verifyOnly = false;
    int write = 1;
    for (int read = 1; read < argc; ++read) {
        const QByteArray arg(argv[read]);
        if (arg == "--style-library" || arg == "--plugin") {
            if (!libraryPath.isEmpty() || read + 2 >= argc) {
                qCritical("Usage: humanqt-widget-lab --style-library PATH KEY [--page TITLE] [--verify-style]");
                return 2;
            }
            libraryPath = QString::fromLocal8Bit(argv[++read]);
            styleKey = QString::fromLocal8Bit(argv[++read]);
            if (libraryPath.isEmpty() || styleKey.isEmpty()) return 2;
        } else if (arg == "--page") {
            if (!initialPage.isEmpty() || read + 1 >= argc) {
                qCritical("--page requires one exact tab title");
                return 2;
            }
            initialPage = QString::fromLocal8Bit(argv[++read]);
            if (initialPage.isEmpty()) return 2;
        } else if (arg == "--verify-style") {
            verifyOnly = true;
        } else {
            argv[write++] = argv[read];
        }
    }
    argc = write;
    argv[argc] = nullptr;

    QApplication app(argc, argv);
    QPluginLoader loader;
    QPointer<QStyle> requested;
    if (!libraryPath.isEmpty()) {
        loader.setFileName(QFileInfo(libraryPath).absoluteFilePath());
        auto *plugin = qobject_cast<QStylePlugin *>(loader.instance());
        if (!plugin) {
            qCritical() << "Cannot load style library:" << loader.fileName() << loader.errorString();
            return 3;
        }
        requested = plugin->create(styleKey);
        if (!requested) {
            qCritical() << "Style factory rejected:" << styleKey;
            return 4;
        }
        requested->setObjectName(styleKey);
        app.setStyle(requested.data());
        if (!requested || app.style() != requested.data()) {
            qCritical("Requested style was not activated");
            return 5;
        }
        if (!applyAmbianceTestScheme(app)) { qCritical("Cannot load test scheme"); return 7; }
    } else if (verifyOnly) {
        qCritical("--verify-style requires --style-library PATH KEY");
        return 2;
    }

    const auto verifyStyle = [&]() {
        if (libraryPath.isEmpty()) return true;
        if (!requested || app.style() != requested.data()) {
            qCritical("Requested style was replaced");
            return false;
        }
        const QColor background = app.palette().color(QPalette::Active, QPalette::Window);
        const bool light = styleKey.compare(QStringLiteral("AmbianceQt"), Qt::CaseInsensitive) == 0;
        const bool dark = styleKey.compare(QStringLiteral("AmbianceQtDark"), Qt::CaseInsensitive) == 0;
        if ((light || dark) && (app.style()->pixelMetric(QStyle::PM_SliderLength) != 14
                || app.style()->styleHint(QStyle::SH_LineEdit_PasswordCharacter) != 0x2022)) {
            qCritical() << "Unexpected Ambiance palette or geometry:" << background
                        << app.style()->pixelMetric(QStyle::PM_SliderLength);
            return false;
        }
        return true;
    };
    if (!verifyStyle()) return 5;
    if (!libraryPath.isEmpty()) {
        qInfo().noquote() << "PASS: active style" << styleKey
                          << "| window" << app.palette().color(QPalette::Window).name()
                          << "| platform" << QGuiApplication::platformName()
                          << "| library" << loader.fileName();
    }
    QMainWindow window;
    window.setWindowTitle(QStringLiteral("Widget Lab — ") + app.style()->objectName());
    window.resize(680, 600);

    // Force a local menu bar in the lab only, even with a desktop global menu.
    if (!libraryPath.isEmpty()) window.menuBar()->setNativeMenuBar(false);
    auto *fileMenu = window.menuBar()->addMenu("&File");
    fileMenu->addAction("New");
    fileMenu->addAction("Open");
    fileMenu->addAction("Save");
    fileMenu->addSeparator();
    fileMenu->addAction("Quit", &app, &QApplication::quit);

    auto *editMenu = window.menuBar()->addMenu("&Edit");
    editMenu->addAction("Copy");
    editMenu->addAction("Paste");

    auto *toolbar = window.addToolBar("Main Toolbar");
    toolbar->addAction(QIcon::fromTheme("document-new"), "New");
    toolbar->addAction(QIcon::fromTheme("document-open"), "Open");
    toolbar->addAction(QIcon::fromTheme("document-save"), "Save");
    toolbar->addSeparator();
    toolbar->addAction(QIcon::fromTheme("edit-copy"), "Copy");

    auto *tabs = new QTabWidget;
    window.setCentralWidget(tabs);

    auto *controls = new QWidget;
    auto *layout = new QVBoxLayout(controls);

    auto *buttons = new QGroupBox("Buttons");
    auto *buttonLayout = new QHBoxLayout(buttons);

    auto *normal = new QPushButton("Normal");
    auto *checked = new QPushButton("Toggle");
    checked->setCheckable(true);
    checked->setChecked(true);

    auto *disabled = new QPushButton("Disabled");
    disabled->setEnabled(false);

    auto *defaultButton = new QPushButton("Default");
    defaultButton->setDefault(true);

    buttonLayout->addWidget(normal);
    buttonLayout->addWidget(checked);
    buttonLayout->addWidget(disabled);
    buttonLayout->addWidget(defaultButton);
    layout->addWidget(buttons);

    auto *inputs = new QGroupBox("Input controls");
    auto *form = new QFormLayout(inputs);

    auto *entry = new QLineEdit("Editable text");
    form->addRow("Text field:", entry);

    auto *password = new QLineEdit("password");
    password->setEchoMode(QLineEdit::Password);
    form->addRow("Password:", password);

    auto *combo = new QComboBox;
    combo->addItems({"First option", "Second option", "Third option"});
    form->addRow("Combo box:", combo);

    auto *editable = new QComboBox;
    editable->setEditable(true);
    editable->addItems({"Editable option", "Another option"});
    form->addRow("Editable combo:", editable);

    auto *spin = new QSpinBox;
    spin->setRange(0, 100);
    spin->setValue(42);
    form->addRow("Spin box:", spin);

    layout->addWidget(inputs);

    auto *indicators = new QGroupBox("Selection controls");
    auto *indicatorLayout = new QHBoxLayout(indicators);

    auto *checkLayout = new QVBoxLayout;
    auto *unchecked = new QCheckBox("Unchecked");
    auto *on = new QCheckBox("Checked");
    on->setChecked(true);

    auto *partial = new QCheckBox("Indeterminate");
    partial->setTristate(true);
    partial->setCheckState(Qt::PartiallyChecked);

    checkLayout->addWidget(unchecked);
    checkLayout->addWidget(on);
    checkLayout->addWidget(partial);

    auto *radioLayout = new QVBoxLayout;
    auto *radio1 = new QRadioButton("Selected");
    auto *radio2 = new QRadioButton("Unselected");
    auto *radio3 = new QRadioButton("Disabled");

    radio1->setChecked(true);
    radio3->setEnabled(false);

    radioLayout->addWidget(radio1);
    radioLayout->addWidget(radio2);
    radioLayout->addWidget(radio3);

    indicatorLayout->addLayout(checkLayout);
    indicatorLayout->addLayout(radioLayout);
    layout->addWidget(indicators);

    auto *range = new QGroupBox("Range controls");
    auto *rangeLayout = new QVBoxLayout(range);

    auto *slider = new QSlider(Qt::Horizontal);
    slider->setRange(0, 100);
    slider->setValue(45);

    auto *progress = new QProgressBar;
    progress->setValue(45);

    QObject::connect(
        slider, &QSlider::valueChanged,
        progress, &QProgressBar::setValue
    );

    auto *scrollbar = new QScrollBar(Qt::Horizontal);
    scrollbar->setRange(0, 100);
    scrollbar->setPageStep(20);
    scrollbar->setValue(40);

    rangeLayout->addWidget(slider);
    rangeLayout->addWidget(progress);
    rangeLayout->addWidget(scrollbar);
    layout->addWidget(range);

    layout->addStretch();
    tabs->addTab(controls, "Controls");

    auto *tree = new QTreeWidget;
    tree->setHeaderLabels({"Name", "Description"});

    for (int i = 1; i <= 40; ++i) {
        new QTreeWidgetItem(tree, {
            QString("Item %1").arg(i),
            "Widget rendering example"
        });
    }

    tabs->addTab(tree, "List View");

    // Match the original GTK2 reference notebook's list data. Retain the
    // existing long scrolling fixture independently.
    auto *referenceTree = new QTreeWidget;
    referenceTree->setHeaderLabels({"Name", "Size / type", "Modified"});
    referenceTree->setRootIsDecorated(false);
    referenceTree->setAlternatingRowColors(true);
    referenceTree->setSelectionBehavior(QAbstractItemView::SelectRows);
    for (const QStringList &row : {
            QStringList{"Documents", "Folder", "Today"},
            QStringList{"Downloads", "Folder", "Yesterday"},
            QStringList{"Example.txt", "4 KiB", "Today"},
            QStringList{"Pictures", "Folder", "Yesterday"}}) {
        new QTreeWidgetItem(referenceTree, row);
    }
    referenceTree->header()->setSectionResizeMode(QHeaderView::Stretch);
    referenceTree->setSortingEnabled(true);
    referenceTree->sortItems(0, Qt::AscendingOrder);
    tabs->addTab(referenceTree, "GTK2 List");

    // Native generic controls only; no file-manager-specific styling.
    auto *surfacePage = new QWidget;
    auto *surfaceLayout = new QVBoxLayout(surfacePage);
    auto *surfaceToolbar = new QToolBar;
    surfaceToolbar->setToolButtonStyle(Qt::ToolButtonTextOnly);
    surfaceToolbar->addAction("New");
    surfaceToolbar->addAction("Open");
    surfaceToolbar->addSeparator();
    auto *surfaceToggle = surfaceToolbar->addAction("Toggle");
    surfaceToggle->setCheckable(true);
    surfaceToggle->setChecked(true);
    surfaceToolbar->addAction("Disabled")->setEnabled(false);
    auto *surfaceMenuButton=new QToolButton;
    surfaceMenuButton->setText("Navigate");
    surfaceMenuButton->setToolButtonStyle(Qt::ToolButtonTextOnly);
    surfaceMenuButton->setPopupMode(QToolButton::MenuButtonPopup);
    surfaceMenuButton->setAutoRaise(true);
    auto *surfaceMenu=new QMenu(surfaceMenuButton);
    surfaceMenu->addAction("Parent");
    surfaceMenu->addAction("Home");
    surfaceMenuButton->setMenu(surfaceMenu);
    surfaceToolbar->addWidget(surfaceMenuButton);
    surfaceLayout->addWidget(surfaceToolbar);
    auto *surfaceNavigation=new QHBoxLayout;
    auto *surfacePath=new QLineEdit("Example / Documents");
    auto *surfaceStandalone=new QToolButton;
    surfaceStandalone->setText("Location");
    surfaceStandalone->setToolButtonStyle(Qt::ToolButtonTextOnly);
    surfaceStandalone->setPopupMode(QToolButton::MenuButtonPopup);
    auto *locationMenu=new QMenu(surfaceStandalone);
    locationMenu->addAction("Choose location");
    surfaceStandalone->setMenu(locationMenu);
    surfaceNavigation->addWidget(surfaceStandalone);
    surfaceNavigation->addWidget(surfacePath,1);
    surfaceLayout->addLayout(surfaceNavigation);
    auto *surfaceSplit = new QSplitter(Qt::Horizontal);
    auto *surfaceList = new QListWidget;
    surfaceList->addItems({"General", "Documents", "Pictures", "Music"});
    surfaceList->setCurrentRow(1);
    surfaceSplit->addWidget(surfaceList);
    auto *surfaceRight = new QWidget;
    auto *surfaceRightLayout = new QVBoxLayout(surfaceRight);
    auto *surfaceTree = new QTreeWidget;
    surfaceTree->setHeaderLabels({"Name", "Description"});
    surfaceTree->setRootIsDecorated(false);
    surfaceTree->setAlternatingRowColors(true);
    surfaceTree->setSelectionBehavior(QAbstractItemView::SelectRows);
    surfaceTree->header()->setSectionResizeMode(QHeaderView::Stretch);
    for (const auto &name : {"Alpha", "Beta", "Gamma", "Delta"})
        new QTreeWidgetItem(surfaceTree, {QString::fromLatin1(name), "Example"});
    surfaceTree->setCurrentItem(surfaceTree->topLevelItem(1));
    surfaceTree->setMinimumHeight(130);
    surfaceRightLayout->addWidget(surfaceTree, 1);
    auto *surfaceIcons = new QListWidget;
    surfaceIcons->setViewMode(QListView::IconMode);
    surfaceIcons->setWrapping(true);
    surfaceIcons->setResizeMode(QListView::Adjust);
    for (const auto &name : {"Alpha", "Beta", "Gamma"})
        new QListWidgetItem(styleKey.isEmpty() ? app.style()->standardIcon(QStyle::SP_DirIcon)
                                              : requested->standardIcon(QStyle::SP_DirIcon),
                            QString::fromLatin1(name), surfaceIcons);
    surfaceIcons->setCurrentRow(1);
    surfaceIcons->setMinimumHeight(90);
    surfaceRightLayout->addWidget(surfaceIcons);
    surfaceSplit->addWidget(surfaceRight);
    surfaceSplit->setStretchFactor(0, 0);
    surfaceSplit->setStretchFactor(1, 1);
    surfaceSplit->setSizes({160, 480});
    surfaceLayout->addWidget(surfaceSplit, 1);
    auto *surfaceStatus = new QStatusBar;
    surfaceStatus->setSizeGripEnabled(false);
    surfaceStatus->addWidget(new QLabel("Selected item"));
    auto *surfaceScale = new QSlider(Qt::Horizontal);
    surfaceScale->setRange(0, 100);
    surfaceScale->setValue(45);
    auto *surfaceProgress = new QProgressBar;
    surfaceProgress->setRange(0, 100);
    surfaceProgress->setValue(45);
    surfaceProgress->setTextVisible(false);
    surfaceStatus->addPermanentWidget(surfaceScale, 1);
    surfaceStatus->addPermanentWidget(surfaceProgress, 1);
    surfaceLayout->addWidget(surfaceStatus);
    tabs->addTab(surfacePage, "GTK2 Surfaces");

    auto *editor = new QTextEdit;
    editor->setPlainText(
        QString("HumanQt text area and scrollbar test.\n\n")
        .repeated(30)
    );
    tabs->addTab(editor, "Text Editor");


    auto *verticalSplit = new QSplitter(Qt::Vertical);
    auto *horizontalSplit = new QSplitter(Qt::Horizontal);

    auto *branches = new QTreeWidget;
    branches->setHeaderLabel("Expandable items");

    for (int i = 1; i <= 4; ++i) {
        auto *parent = new QTreeWidgetItem(
            branches, {QString("Group %1").arg(i)}
        );

        for (int j = 1; j <= 3; ++j) {
            new QTreeWidgetItem(
                parent, {QString("Child %1").arg(j)}
            );
        }
    }

    branches->topLevelItem(0)->setExpanded(true);

    horizontalSplit->addWidget(branches);
    horizontalSplit->addWidget(
        new QTextEdit("Horizontal splitter test")
    );

    verticalSplit->addWidget(horizontalSplit);
    verticalSplit->addWidget(
        new QTextEdit("Vertical splitter test")
    );

    tabs->addTab(verticalSplit, "Splitters");

    auto *notebooks = new QWidget;
    auto *notebookLayout = new QGridLayout(notebooks);

    const auto addNotebook = [&](QTabWidget::TabPosition position,
                                 int row, int column) {
        auto *book = new QTabWidget;
        book->setTabPosition(position);
        book->setTabsClosable(true);

        for (int i = 0; i < 4; ++i) {
            book->addTab(new QWidget, QString("T%1").arg(i + 1));
        }

        for (int i = 0; i < 2; ++i) {
            book->tabBar()->setTabButton(i, QTabBar::LeftSide, nullptr);
            book->tabBar()->setTabButton(i, QTabBar::RightSide, nullptr);
        }

        QObject::connect(book, &QTabWidget::tabCloseRequested,
                         book, [book](int index) {
            QWidget *page = book->widget(index);
            book->removeTab(index);
            page->deleteLater();
        });

        notebookLayout->addWidget(book, row, column);
    };

    addNotebook(QTabWidget::North, 0, 0);
    addNotebook(QTabWidget::South, 0, 1);
    addNotebook(QTabWidget::West, 1, 0);
    addNotebook(QTabWidget::East, 1, 1);

    auto *dialogTabs = new QPushButton("Open tabbed dialog");
    QObject::connect(dialogTabs, &QPushButton::clicked, notebooks, [notebooks] {
        QDialog dialog(notebooks);
        dialog.setWindowTitle("Tabbed dialog");
        auto *layout = new QVBoxLayout(&dialog);
        layout->setContentsMargins(0, 0, 0, 0);

        auto *book = new QTabWidget;
        book->setDocumentMode(true);
        book->tabBar()->setExpanding(true);
        for (const auto &label : {"General", "Permissions", "Details"}) {
            auto *page = new QWidget;
            auto *form = new QFormLayout(page);
            form->addRow("Name:", new QLineEdit(label));
            book->addTab(page, label);
        }
        layout->addWidget(book);

        auto *buttons = new QDialogButtonBox(QDialogButtonBox::Close);
        layout->addWidget(buttons);
        QObject::connect(buttons, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);
        dialog.resize(440, 280);
        dialog.exec();
    });
    notebookLayout->addWidget(dialogTabs, 2, 0, 1, 2);

    tabs->addTab(notebooks, "Notebooks");

    // Matched native GTK2 comparison: ordinary, non-closable tabs, equal
    // notebook areas and identical labels/selected pages in four positions.
    auto *referenceNotebooks = new QWidget;
    auto *referenceNotebookLayout = new QGridLayout(referenceNotebooks);
    const QTabWidget::TabPosition referencePositions[] = {
        QTabWidget::North, QTabWidget::South, QTabWidget::West, QTabWidget::East
    };
    const QStringList referenceNames = {"Top", "Bottom", "Left", "Right"};
    for (int i = 0; i < 4; ++i) {
        auto *group = new QWidget;
        auto *groupLayout = new QVBoxLayout(group);
        groupLayout->addWidget(new QLabel(referenceNames[i]));
        auto *book = new QTabWidget;
        book->setTabPosition(referencePositions[i]);
        book->setDocumentMode(false);
        book->setTabsClosable(false);
        book->tabBar()->setExpanding(false);
        for (const auto &label : {"General", "Advanced"}) {
            auto *page = new QWidget;
            auto *pageLayout = new QVBoxLayout(page);
            pageLayout->addWidget(new QLabel(QString::fromLatin1(label) + " content"), 0, Qt::AlignCenter);
            book->addTab(page, QString::fromLatin1(label));
        }
        book->setCurrentIndex(0);
        groupLayout->addWidget(book, 1);
        referenceNotebookLayout->addWidget(group, i / 2, i % 2);
    }
    referenceNotebookLayout->setRowStretch(0, 1);
    referenceNotebookLayout->setRowStretch(1, 1);
    referenceNotebookLayout->setColumnStretch(0, 1);
    referenceNotebookLayout->setColumnStretch(1, 1);
    tabs->addTab(referenceNotebooks, "GTK2 Notebooks");


    // Human item-view and embedded-control test coverage.
    auto *tableTests = new QTabWidget;

    const QStringList headings = {
        "ID", "Check", "Radio", "Text", "Progress"
    };

    const auto makeRadio = [](int row) {
        auto *container = new QWidget;
        auto *layout = new QHBoxLayout(container);
        layout->setContentsMargins(0, 0, 0, 0);

        auto *radio = new QRadioButton;
        radio->setAutoExclusive(false);
        radio->setChecked(row % 2 != 0);

        layout->addWidget(radio, 0, Qt::AlignCenter);
        return container;
    };

    const auto makeProgress = [](int row) {
        auto *progress = new QProgressBar;
        progress->setRange(0, 100);
        progress->setValue(row * 10);
        progress->setTextVisible(true);
        return progress;
    };

    // GtkTreeView equivalent.
    auto *indicatorTree = new QTreeWidget;
    indicatorTree->setHeaderLabels(headings);
    indicatorTree->setRootIsDecorated(false);
    indicatorTree->setAlternatingRowColors(true);
    indicatorTree->setSelectionBehavior(
        QAbstractItemView::SelectRows
    );

    for (int row = 0; row < 11; ++row) {
        auto *item = new QTreeWidgetItem(indicatorTree);

        item->setData(0, Qt::DisplayRole, row + 1);
        item->setCheckState(1,
            row % 2 ? Qt::Checked : Qt::Unchecked);
        item->setText(3,
            QString("Text %1").arg(row + 1));

        indicatorTree->setItemWidget(
            item, 2, makeRadio(row));
        indicatorTree->setItemWidget(
            item, 4, makeProgress(row));
    }

    for (int column = 0; column < 3; ++column) {
        indicatorTree->header()->setSectionResizeMode(
            column, QHeaderView::ResizeToContents);
    }

    indicatorTree->header()->setSectionResizeMode(
        3, QHeaderView::Stretch);
    indicatorTree->header()->setSectionResizeMode(
        4, QHeaderView::Stretch);

    indicatorTree->setSortingEnabled(true);
    indicatorTree->sortItems(0, Qt::AscendingOrder);

    tableTests->addTab(indicatorTree, "Tree View");

    // Native Qt table-view comparison.
    auto *indicatorTable = new QTableWidget(11, 5);
    indicatorTable->setHorizontalHeaderLabels(headings);
    indicatorTable->setAlternatingRowColors(true);
    indicatorTable->setSelectionBehavior(
        QAbstractItemView::SelectRows
    );

    for (int row = 0; row < 11; ++row) {
        auto *number = new QTableWidgetItem;
        number->setData(Qt::DisplayRole, row + 1);
        indicatorTable->setItem(row, 0, number);

        auto *check = new QTableWidgetItem;
        check->setCheckState(
            row % 2 ? Qt::Checked : Qt::Unchecked);
        indicatorTable->setItem(row, 1, check);

        indicatorTable->setCellWidget(
            row, 2, makeRadio(row));

        indicatorTable->setItem(row, 3,
            new QTableWidgetItem(
                QString("Text %1").arg(row + 1)));

        indicatorTable->setCellWidget(
            row, 4, makeProgress(row));
    }

    for (int column = 0; column < 3; ++column) {
        indicatorTable->horizontalHeader()->setSectionResizeMode(
            column, QHeaderView::ResizeToContents);
    }

    indicatorTable->horizontalHeader()->setSectionResizeMode(
        3, QHeaderView::Stretch);
    indicatorTable->horizontalHeader()->setSectionResizeMode(
        4, QHeaderView::Stretch);

    indicatorTable->setSortingEnabled(true);
    indicatorTable->sortItems(0, Qt::AscendingOrder);

    tableTests->addTab(indicatorTable, "Table View");
    tabs->addTab(tableTests, "Tables");

    // Comprehensive native range-control test coverage.
    auto *rangeTests = new QWidget;
    auto *rangeGrid = new QGridLayout(rangeTests);

    auto *horizontalRanges = new QGroupBox("Horizontal");
    auto *horizontalForm = new QFormLayout(horizontalRanges);
    horizontalForm->setFieldGrowthPolicy(
        QFormLayout::AllNonFixedFieldsGrow);

    const auto makeRangeSlider = [](
        Qt::Orientation orientation,
        QSlider::TickPosition ticks,
        bool inverted, bool enabled) {

        auto *slider = new QSlider(orientation);
        slider->setRange(0, 100);
        slider->setValue(40);
        slider->setTickInterval(10);
        slider->setTickPosition(ticks);
        slider->setInvertedAppearance(inverted);
        slider->setEnabled(enabled);

        return slider;
    };

    const auto makeRangeProgress = [](
        Qt::Orientation orientation,
        bool inverted, bool busy, bool enabled) {

        auto *bar = new QProgressBar;
        bar->setOrientation(orientation);
        bar->setInvertedAppearance(inverted);
        bar->setEnabled(enabled);

        if (busy) {
            bar->setRange(0, 0);
        } else {
            bar->setRange(0, 100);
            bar->setValue(40);
        }

        return bar;
    };

    const auto makeRangeScroll = [](
        Qt::Orientation orientation, bool inverted) {

        auto *scroll = new QScrollBar(orientation);

        if (orientation == Qt::Horizontal) {
            scroll->setSizePolicy(
                QSizePolicy::Expanding, QSizePolicy::Fixed);
        }

        scroll->setRange(0, 100);
        scroll->setPageStep(20);
        scroll->setValue(40);
        scroll->setInvertedAppearance(inverted);

        return scroll;
    };

    horizontalForm->addRow("Ticks above:",
        makeRangeSlider(Qt::Horizontal,
            QSlider::TicksAbove, false, true));

    horizontalForm->addRow("Ticks below:",
        makeRangeSlider(Qt::Horizontal,
            QSlider::TicksBelow, false, true));

    horizontalForm->addRow("Inverted:",
        makeRangeSlider(Qt::Horizontal,
            QSlider::TicksBothSides, true, true));

    horizontalForm->addRow("Disabled:",
        makeRangeSlider(Qt::Horizontal,
            QSlider::TicksBelow, false, false));

    horizontalForm->addRow("Progress:",
        makeRangeProgress(Qt::Horizontal,
            false, false, true));

    horizontalForm->addRow("Inverted:",
        makeRangeProgress(Qt::Horizontal,
            true, false, true));

    horizontalForm->addRow("Busy:",
        makeRangeProgress(Qt::Horizontal,
            false, true, true));

    horizontalForm->addRow("Disabled:",
        makeRangeProgress(Qt::Horizontal,
            false, false, false));

    horizontalForm->addRow("Scrollbar:",
        makeRangeScroll(Qt::Horizontal, false));

    horizontalForm->addRow("Inverted:",
        makeRangeScroll(Qt::Horizontal, true));

    const auto makeVerticalGroup = [](
        const QString &title) {

        auto *group = new QGroupBox(title);
        new QGridLayout(group);
        return group;
    };

    const auto addVerticalControl = [](
        QGroupBox *group, int column,
        QWidget *control, const QString &label) {

        auto *grid = qobject_cast<QGridLayout *>(
            group->layout());

        control->setMinimumHeight(150);

        auto *caption = new QLabel(label);
        caption->setAlignment(Qt::AlignCenter);
        caption->setWordWrap(true);

        grid->addWidget(control, 0, column,
                        Qt::AlignHCenter);
        grid->addWidget(caption, 1, column);
        grid->setRowStretch(0, 1);
    };

    auto *verticalSliders = makeVerticalGroup("Vertical sliders");

    addVerticalControl(verticalSliders, 0,
        makeRangeSlider(Qt::Vertical,
            QSlider::TicksLeft, false, true),
        "Left");

    addVerticalControl(verticalSliders, 1,
        makeRangeSlider(Qt::Vertical,
            QSlider::TicksRight, false, true),
        "Right");

    addVerticalControl(verticalSliders, 2,
        makeRangeSlider(Qt::Vertical,
            QSlider::TicksBothSides, true, true),
        "Inverted");

    addVerticalControl(verticalSliders, 3,
        makeRangeSlider(Qt::Vertical,
            QSlider::TicksBothSides, false, false),
        "Disabled");

    auto *verticalProgress =
        makeVerticalGroup("Vertical progress");

    for (int i = 0; i < 4; ++i) {
        auto *bar = makeRangeProgress(
            Qt::Vertical, i == 1, i == 2, i != 3);

        bar->setTextVisible(false);

        const QStringList labels = {
            "Normal", "Inverted", "Busy", "Disabled"
        };

        addVerticalControl(
            verticalProgress, i, bar, labels.at(i));
    }

    auto *verticalScroll =
        makeVerticalGroup("Vertical scrollbars");

    addVerticalControl(verticalScroll, 0,
        makeRangeScroll(Qt::Vertical, false),
        "Normal");

    addVerticalControl(verticalScroll, 1,
        makeRangeScroll(Qt::Vertical, true),
        "Inverted");

    rangeGrid->addWidget(horizontalRanges, 0, 0, 1, 3);
    rangeGrid->addWidget(verticalSliders, 1, 0);
    rangeGrid->addWidget(verticalProgress, 1, 1);
    rangeGrid->addWidget(verticalScroll, 1, 2);
    rangeGrid->setRowStretch(1, 1);

    tabs->addTab(rangeTests, "Ranges");

    // Miscellaneous Human widget coverage.
    auto *misc = new QWidget;
    auto *miscLayout = new QVBoxLayout(misc);

    // Frame variants.
    auto *frames = new QGroupBox("Frame variants");
    auto *frameGrid = new QGridLayout(frames);

    const auto addFrame = [&](
        int column, const QString &name,
        QFrame::Shape shape, QFrame::Shadow shadow) {

        auto *frame = new QFrame;
        frame->setFrameShape(shape);
        frame->setFrameShadow(shadow);
        frame->setLineWidth(1);
        frame->setMinimumHeight(60);

        frameGrid->addWidget(new QLabel(name), 0, column);
        frameGrid->addWidget(frame, 1, column);
    };

    addFrame(0, "Sunken", QFrame::Panel, QFrame::Sunken);
    addFrame(1, "Raised", QFrame::Panel, QFrame::Raised);
    addFrame(2, "Etched in", QFrame::Box, QFrame::Sunken);
    addFrame(3, "Etched out", QFrame::Box, QFrame::Raised);

    miscLayout->addWidget(frames);

    // Checkable and disabled group boxes.
    auto *groups = new QHBoxLayout;

    for (int i = 0; i < 3; ++i) {

        const QStringList names = {
            "Checked group",
            "Unchecked group",
            "Disabled group"
        };

        auto *group = new QGroupBox(names.at(i));
        group->setCheckable(true);
        group->setChecked(i != 1);
        group->setEnabled(i != 2);

        auto *groupLayout = new QVBoxLayout(group);
        groupLayout->addWidget(new QLineEdit("Text entry"));
        groupLayout->addWidget(new QPushButton("Button"));

        groups->addWidget(group);
    }

    miscLayout->addLayout(groups);

    // Menu states using genuine native actions.
    auto *stateMenu = window.menuBar()->addMenu("&States");

    auto *openAction = stateMenu->addAction(
        QIcon::fromTheme("document-open"), "Open example");

    openAction->setShortcut(QKeySequence("Ctrl+O"));

    auto *disabledAction = stateMenu->addAction(
        QIcon::fromTheme("document-save"), "Disabled action");

    disabledAction->setEnabled(false);

    stateMenu->addSeparator();

    auto *menuCheck = stateMenu->addAction("Checked option");
    menuCheck->setCheckable(true);
    menuCheck->setChecked(true);

    auto *menuUnchecked = stateMenu->addAction("Unchecked option");
    menuUnchecked->setCheckable(true);

    stateMenu->addSeparator();

    auto *radioActions = new QActionGroup(stateMenu);
    radioActions->setExclusive(true);

    for (int i = 0; i < 2; ++i) {
        auto *action = stateMenu->addAction(
            QString("Radio option %1").arg(i + 1));

        action->setCheckable(true);
        radioActions->addAction(action);
        action->setChecked(i == 0);
    }

    stateMenu->addSeparator();

    auto *submenu = stateMenu->addMenu("Submenu");
    submenu->addAction("First item");
    submenu->addAction("Second item");

    // Toolbar states.
    auto *toolGroup = new QGroupBox("Toolbar states");
    auto *toolLayout = new QVBoxLayout(toolGroup);
    auto *testToolbar = new QToolBar;

    testToolbar->addAction(
        QIcon::fromTheme("document-new"), "Normal");

    auto *toolToggle = testToolbar->addAction(
        QIcon::fromTheme("list-add"), "Checked");

    toolToggle->setCheckable(true);
    toolToggle->setChecked(true);

    auto *toolDisabled = testToolbar->addAction(
        QIcon::fromTheme("list-remove"), "Disabled");

    toolDisabled->setEnabled(false);

    testToolbar->addSeparator();

    auto *splitButton = new QToolButton;
    splitButton->setDefaultAction(openAction);
    splitButton->setMenu(stateMenu);
    splitButton->setPopupMode(QToolButton::MenuButtonPopup);
    testToolbar->addWidget(splitButton);

    toolLayout->addWidget(testToolbar);
    miscLayout->addWidget(toolGroup);

    // Link and label states.
    auto *links = new QGroupBox("Links and labels");
    auto *linkLayout = new QHBoxLayout(links);

    for (int i = 0; i < 2; ++i) {
        auto *link = new QLabel(
            "<a href='example'>Link button</a>");

        link->setTextInteractionFlags(
            Qt::LinksAccessibleByMouse |
            Qt::LinksAccessibleByKeyboard);

        link->setEnabled(i == 0);

        if (!link->isEnabled()) {
            const QColor disabledColor = link->palette().color(
                QPalette::Disabled, QPalette::WindowText);

            link->setText(
                QString("<a href='example' style='color:%1'>"
                        "Link button</a>")
                    .arg(disabledColor.name()));
        }

        linkLayout->addWidget(link);
    }

    miscLayout->addWidget(links);
    miscLayout->addStretch();

    tabs->addTab(misc, "Miscellaneous");

    // Native dock-widget interaction tests.
    auto *dockTests = new QMainWindow(tabs);
    dockTests->setWindowFlags(Qt::Widget);
    dockTests->setDockNestingEnabled(true);

    dockTests->setCentralWidget(
        new QTextEdit("Central workspace"));

    auto *leftDock = new QDockWidget(
        "Side panel", dockTests);

    leftDock->setObjectName("HumanQtTestSideDock");
    leftDock->setWidget(new QTextEdit("Side panel content"));
    leftDock->setMinimumWidth(120);

    auto *bottomDock = new QDockWidget(
        "Bottom panel", dockTests);

    bottomDock->setObjectName("HumanQtTestBottomDock");
    bottomDock->setWidget(new QTextEdit("Bottom panel content"));
    bottomDock->setMinimumHeight(100);

    dockTests->addDockWidget(
        Qt::LeftDockWidgetArea, leftDock);

    dockTests->addDockWidget(
        Qt::BottomDockWidgetArea, bottomDock);

    auto *dockToolbar = dockTests->addToolBar("Dock controls");

    dockToolbar->addAction(leftDock->toggleViewAction());
    dockToolbar->addAction(bottomDock->toggleViewAction());

    tabs->addTab(dockTests, "Dock Panels");

    auto *advanced = new QWidget;
    advanced->setObjectName("HumanQtAdvancedTests");
    auto *advancedLayout = new QVBoxLayout(advanced);

    auto *dialGroup = new QGroupBox("Dial controls");
    auto *dialLayout = new QHBoxLayout(dialGroup);

    const QStringList labels = {
        "Normal", "Wrapping", "Inverted", "Disabled"
    };

    for (int i = 0; i < 4; ++i) {
        auto *column = new QVBoxLayout;
        auto *dial = new QDial;

        dial->setRange(0, 100);
        dial->setValue(40);
        dial->setFixedSize(100, 100);
        dial->setWrapping(i == 1);
        dial->setInvertedAppearance(i == 2);
        dial->setEnabled(i != 3);

        column->addWidget(dial, 0, Qt::AlignCenter);

        auto *label = new QLabel(labels[i]);
        label->setAlignment(Qt::AlignCenter);
        column->addWidget(label);

        dialLayout->addLayout(column);
    }

    advancedLayout->addWidget(dialGroup);

    auto *toolbox = new QToolBox;

    for (int i = 1; i <= 3; ++i) {
        auto *page = new QWidget;
        auto *layout = new QVBoxLayout(page);

        layout->addWidget(new QLabel(
            QString("Toolbox page %1").arg(i)));

        layout->addWidget(new QLineEdit);
        layout->addWidget(new QPushButton("Test button"));
        layout->addStretch();

        toolbox->addItem(
            page, QString("Section %1").arg(i));
    }

    toolbox->setItemEnabled(2, false);
    advancedLayout->addWidget(toolbox);

    tabs->addTab(advanced, "Advanced");

    auto *fallback = new QWidget;
    fallback->setObjectName("HumanQtFallbackTests");
    auto *fallbackLayout = new QVBoxLayout(fallback);

    auto *tools = new QGroupBox("Standalone tool buttons");
    auto *toolsLayout = new QHBoxLayout(tools);

    for (int i = 0; i < 5; ++i) {
        auto *tool = new QToolButton;

        const QStringList names = {
            "Normal", "Checked", "Disabled",
            "Split menu", "Auto raise"
        };

        tool->setText(names[i]);
        tool->setCheckable(i == 1);
        tool->setChecked(i == 1);
        tool->setEnabled(i != 2);
        tool->setAutoRaise(i == 4);

        if (i == 3) {
            auto *menu = new QMenu(tool);
            menu->addAction("First option");
            menu->addAction("Second option");
            tool->setMenu(menu);
            tool->setPopupMode(QToolButton::MenuButtonPopup);
        }

        toolsLayout->addWidget(tool);
    }

    fallbackLayout->addWidget(tools);

    auto *popups = new QGroupBox("Native popup controls");
    auto *popupLayout = new QFormLayout(popups);

    for (bool editable : {false, true}) {
        auto *combo = new QComboBox;
        combo->setEditable(editable);
        combo->addItems({
            "First option", "Second option",
            "Third option", "Fourth option"
        });

        popupLayout->addRow(
            editable ? "Editable" : "Normal", combo);
    }

    fallbackLayout->addWidget(popups);
    fallbackLayout->addStretch();

    auto *menuProbeGroup =
        new QGroupBox("Nonstandard menu rendering");

    auto *menuProbeLayout =
        new QVBoxLayout(menuProbeGroup);

    menuProbeLayout->addWidget(new HumanQtMenuProbe);

    fallbackLayout->insertWidget(
        fallbackLayout->count() - 1, menuProbeGroup);

    tabs->addTab(fallback, "Fallbacks");

    auto *mdi = new QMdiArea;
    mdi->setObjectName("HumanQtMdiTests");

    for (int i = 0; i < 2; ++i) {
        auto *editor = new QTextEdit(
            QString("Internal window %1").arg(i + 1));

        auto *sub = mdi->addSubWindow(editor);

        sub->setWindowTitle(
            QString("Document %1").arg(i + 1));

        sub->resize(300, 220);
        sub->move(20 + i * 100, 20 + i * 100);
        sub->show();
    }

    tabs->addTab(mdi, "Internal Windows");

    auto *edgeTests = new QWidget;
    auto *edgeLayout = new QGridLayout(edgeTests);

    const Qt::Edges edgeMasks[] = {
        Qt::LeftEdge, Qt::RightEdge,
        Qt::TopEdge, Qt::BottomEdge,
        Qt::LeftEdge | Qt::RightEdge,
        Qt::LeftEdge | Qt::RightEdge | Qt::TopEdge | Qt::BottomEdge
    };

    const QStringList edgeNames = {
        "Left", "Right", "Top", "Bottom",
        "Left + right", "All edges"
    };

    for (int i = 0; i < 6; ++i) {
        auto *frame = new QFrame;

        frame->setFrameStyle(
            QFrame::StyledPanel | QFrame::Sunken);

        frame->setProperty(
            "_breeze_borders_sides",
            QVariant::fromValue(edgeMasks[i]));

        frame->setMinimumHeight(80);

        auto *layout = new QVBoxLayout(frame);

        layout->addWidget(
            new QLabel(edgeNames[i]), 0, Qt::AlignCenter);

        edgeLayout->addWidget(frame, i / 2, i % 2);
    }

    tabs->addTab(edgeTests, "Edges");

    // Native frame comparison, deliberately independent of any application.
    auto *framePage=new QWidget;
    auto *frameLayout=new QVBoxLayout(framePage);
    auto *variants=new QGridLayout;
    struct FrameExample { const char *name; QFrame::Shape shape; QFrame::Shadow shadow; };
    const FrameExample examples[]={
        {"Styled plain",QFrame::StyledPanel,QFrame::Plain},
        {"Styled sunken",QFrame::StyledPanel,QFrame::Sunken},
        {"Styled raised",QFrame::StyledPanel,QFrame::Raised},
        {"Panel sunken",QFrame::Panel,QFrame::Sunken},
        {"Box sunken",QFrame::Box,QFrame::Sunken},
        {"Box raised",QFrame::Box,QFrame::Raised},
    };
    for (int i=0;i<6;++i) {
        auto *sample=new QFrame;
        sample->setFrameStyle(examples[i].shape|examples[i].shadow);
        sample->setLineWidth(1);
        auto *sampleLayout=new QVBoxLayout(sample);
        sampleLayout->setContentsMargins(6,6,6,6);
        sampleLayout->addWidget(new QLabel(examples[i].name),0,Qt::AlignCenter);
        variants->addWidget(sample,i/3,i%3);
    }
    frameLayout->addLayout(variants);
    frameLayout->addWidget(new QLabel("Framed native list / graphics viewport / explicitly frameless list"));
    auto *frameSplit=new QSplitter(Qt::Horizontal);
    auto *framedList=new QListWidget;
    framedList->addItems({"Alpha","Beta","Gamma"});
    framedList->setCurrentRow(1);
    frameSplit->addWidget(framedList);
    auto *stacked=new QStackedWidget;
    auto *graphicsView=new QGraphicsView;
    auto *scene=new QGraphicsScene(graphicsView);
    scene->addText("Graphics viewport")->setDefaultTextColor(app.palette().color(QPalette::Text));
    graphicsView->setScene(scene);
    stacked->addWidget(graphicsView);
    frameSplit->addWidget(stacked);
    auto *flatList=new QListWidget;
    flatList->addItems({"Alpha","Beta","Gamma"});
    flatList->setFrameStyle(QFrame::NoFrame);
    frameSplit->addWidget(flatList);
    framedList->setFrameStyle(QFrame::StyledPanel|QFrame::Sunken);
    graphicsView->setFrameStyle(QFrame::StyledPanel|QFrame::Sunken);
    frameSplit->setSizes({180,240,160});
    frameLayout->addWidget(frameSplit,1);
    auto *frameScroll=new QScrollArea;
    frameScroll->setWidgetResizable(true);
    auto *embedded=new QWidget;
    auto *embeddedLayout=new QVBoxLayout(embedded);
    embeddedLayout->addWidget(new QLabel("Embedded viewport with both scrollbars"));
    embeddedLayout->addWidget(new QLineEdit("Input focus remains native"));
    embedded->setMinimumSize(750,130);
    frameScroll->setWidget(embedded);
    frameScroll->setFrameStyle(QFrame::StyledPanel|QFrame::Sunken);
    frameScroll->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOn);
    frameScroll->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOn);
    frameLayout->addWidget(frameScroll,1);
    tabs->addTab(framePage,"GTK2 Frames");







    window.statusBar()->showMessage(
        "Active style: " + app.style()->objectName()
    );

    if (!initialPage.isEmpty()) {
        int index = -1;
        for (int i = 0; i < tabs->count(); ++i) {
            if (tabs->tabText(i) == initialPage) {
                index = i;
                break;
            }
        }
        if (index < 0) {
            qCritical() << "Unknown widget lab page:" << initialPage;
            return 2;
        }
        tabs->setCurrentIndex(index);
        qInfo() << "Selected initial widget lab page:" << tabs->tabText(index);
    }
    window.show();
    if (!libraryPath.isEmpty()) {
        QTimer::singleShot(0, &window, [&] {
            if (!verifyStyle() || window.style() != requested.data()) {
                qCritical("Style verification failed after showing the window");
                app.exit(5);
                return;
            }
            qInfo() << "Widget DPR:" << window.devicePixelRatioF();
            if (!verifyOnly) {
                // Fractional-scale events can arrive after the first surface commit.
                QTimer::singleShot(1000, &window, [&window] {
                    auto *handle=window.windowHandle();
                    if (!handle) return;
                    qInfo() << "Settled window DPR:" << handle->devicePixelRatio()
                            << "| widget DPR:" << window.devicePixelRatioF()
                            << "| screen DPR:" << (handle->screen() ? handle->screen()->devicePixelRatio() : 0)
                            << "| platform:" << QGuiApplication::platformName();
                    for (const char *name : {"QT_SCALE_FACTOR","QT_SCREEN_SCALE_FACTORS","QT_SCALE_FACTOR_ROUNDING_POLICY","QT_WAYLAND_DISABLE_FRACTIONAL_SCALE"})
                        if (qEnvironmentVariableIsSet(name)) qInfo() << name << qgetenv(name);
                });
            }
            if (verifyOnly) {
                int rendered=0;
                for (const auto direction : {Qt::LeftToRight,Qt::RightToLeft}) {
                    window.setLayoutDirection(direction);
                    for (int page=0;page<tabs->count();++page) {
                        tabs->setCurrentIndex(page);
                        QCoreApplication::processEvents(QEventLoop::ExcludeUserInputEvents);
                        if (!verifyStyle() || tabs->currentWidget()->style()!=requested.data()
                            || window.grab().isNull()) {
                            qCritical() << "Widget rendering failed on page" << tabs->tabText(page) << direction;
                            app.exit(6);
                            return;
                        }
                        ++rendered;
                    }
                }
                qInfo() << "PASS:" << rendered << "live widget page renders (LTR and RTL)";
                app.exit(0);
            }
        });
    }
    return app.exec();
}
