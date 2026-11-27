#include <QtWidgets>

int main(int argc, char **argv)
{
    QApplication app(argc, argv);

    QMainWindow window;
    window.setWindowTitle("HumanQt Widget Lab");
    window.resize(680, 600);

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

    auto *editor = new QTextEdit;
    editor->setPlainText(
        QString("HumanQt text area and scrollbar test.\n\n")
        .repeated(30)
    );
    tabs->addTab(editor, "Text Editor");

    window.statusBar()->showMessage(
        "Active style: " + app.style()->objectName()
    );

    window.show();
    return app.exec();
}
