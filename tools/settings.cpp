// win10style-settings: edit ~/.config/win10style/win10style.conf with a live preview.
#include <QtWidgets>
#include "win10style.h"

namespace {
struct Field { const char *group; const char *label; int Win10::Config::*member; int lo, hi; const char *tip; };
const Field kFields[] = {
    {"All controls", "Extra padding (px per side)", &Win10::Config::all, -4, 20, "Added to every padding value below"},
    {"Buttons", "Minimum height", &Win10::Config::controlMinHeight, 0, 80, "Also the minimum height of edits, combos and spin boxes"},
    {"Buttons", "Minimum width", &Win10::Config::buttonMinWidth, 0, 300, "Win32 default is 75"},
    {"Buttons", "Horizontal padding", &Win10::Config::buttonH, -4, 40, nullptr},
    {"Buttons", "Vertical padding", &Win10::Config::buttonV, -4, 40, nullptr},
    {"Check boxes / radios", "Vertical padding", &Win10::Config::checkV, -4, 30, nullptr},
    {"Check boxes / radios", "Gap to label", &Win10::Config::checkSpacing, 0, 30, nullptr},
    {"Edits, combos, spin boxes", "Edit text inset", &Win10::Config::editH, -4, 30, nullptr},
    {"Edits, combos, spin boxes", "Edit vertical padding", &Win10::Config::editV, -4, 30, nullptr},
    {"Edits, combos, spin boxes", "Combo text inset", &Win10::Config::comboH, 0, 30, nullptr},
    {"Edits, combos, spin boxes", "Combo vertical padding", &Win10::Config::comboV, -4, 30, nullptr},
    {"Edits, combos, spin boxes", "Spin box vertical padding", &Win10::Config::spinV, -4, 30, nullptr},
    {"Tabs", "Horizontal padding", &Win10::Config::tabH, 0, 40, nullptr},
    {"Tabs", "Vertical padding", &Win10::Config::tabV, 0, 40, nullptr},
    {"Menus", "Item vertical padding", &Win10::Config::menuV, 0, 30, nullptr},
    {"Menus", "Icon column width", &Win10::Config::menuGutter, 16, 80, nullptr},
    {"Menus", "Right padding", &Win10::Config::menuRight, 0, 60, nullptr},
    {"Menus", "Menu bar horizontal padding", &Win10::Config::menuBarH, 0, 30, nullptr},
    {"Menus", "Menu bar vertical padding", &Win10::Config::menuBarV, 0, 30, nullptr},
    {"Lists and headers", "Header horizontal padding", &Win10::Config::headerH, 0, 30, nullptr},
    {"Lists and headers", "Header vertical padding", &Win10::Config::headerV, 0, 30, nullptr},
    {"Lists and headers", "Row vertical padding", &Win10::Config::itemV, -2, 40, "Extra height added to every list / tree / table row"},
    {"Tool buttons", "Padding", &Win10::Config::toolButton, 0, 30, nullptr},
    {"Layout", "Window margin", &Win10::Config::layoutMargin, 0, 60, nullptr},
    {"Layout", "Horizontal spacing", &Win10::Config::layoutSpacingH, 0, 60, nullptr},
    {"Layout", "Vertical spacing", &Win10::Config::layoutSpacingV, 0, 60, nullptr},
};

struct Preset { QString name; Win10::Config cfg; };

QList<Preset> builtinPresets()
{
    // "Windows 10" is the stock Win10::Config() (also used by Reset to defaults).
    Win10::Config comfortable;
    comfortable.all = 5;
    comfortable.controlMinHeight = 30;
    comfortable.buttonMinWidth = 50;
    comfortable.buttonH = 15;
    comfortable.buttonV = 1;
    comfortable.checkV = 2;
    comfortable.checkSpacing = 8;
    comfortable.editH = 1;
    comfortable.editV = 1;
    comfortable.comboH = 4;
    comfortable.comboV = 1;
    comfortable.spinV = -4;
    comfortable.tabH = 8;
    comfortable.tabV = 3;
    comfortable.menuV = 2;
    comfortable.menuGutter = 28;
    comfortable.menuRight = 8;
    comfortable.menuBarH = 9;
    comfortable.menuBarV = 1;
    comfortable.headerH = 6;
    comfortable.headerV = 2;
    comfortable.itemV = 4;
    comfortable.toolButton = 5;
    comfortable.layoutMargin = 11;
    comfortable.layoutSpacingH = 6;
    comfortable.layoutSpacingV = 7;
    return {
        {QStringLiteral("Windows 10"), Win10::Config()},
        {QStringLiteral("Comfortable"), comfortable},
    };
}

bool configEquals(const Win10::Config &a, const Win10::Config &b)
{
    if (a.fontMode != b.fontMode || a.fontFamily != b.fontFamily
        || !qFuzzyCompare(a.fontSize, b.fontSize))
        return false;
    const int Win10::Config::*ints[] = {
        &Win10::Config::all, &Win10::Config::controlMinHeight, &Win10::Config::buttonMinWidth,
        &Win10::Config::buttonH, &Win10::Config::buttonV, &Win10::Config::checkV,
        &Win10::Config::checkSpacing, &Win10::Config::editH, &Win10::Config::editV,
        &Win10::Config::comboH, &Win10::Config::comboV, &Win10::Config::spinV,
        &Win10::Config::tabH, &Win10::Config::tabV, &Win10::Config::menuV,
        &Win10::Config::menuGutter, &Win10::Config::menuRight, &Win10::Config::menuBarH,
        &Win10::Config::menuBarV, &Win10::Config::headerH, &Win10::Config::headerV,
        &Win10::Config::itemV, &Win10::Config::toolButton, &Win10::Config::layoutMargin,
        &Win10::Config::layoutSpacingH, &Win10::Config::layoutSpacingV,
    };
    for (auto m : ints)
        if (a.*m != b.*m)
            return false;
    return true;
}

class Window : public QDialog
{
public:
    Window()
    {
        setWindowTitle(QStringLiteral("Windows 10 style settings"));
        m_cfg = Win10::Config::load();
        m_presets = builtinPresets();
        auto *root = new QHBoxLayout(this);

        // ---- left: options ----------------------------------------------------
        auto *left = new QVBoxLayout;
        auto *presetRow = new QHBoxLayout;
        presetRow->addWidget(new QLabel(QStringLiteral("Preset:")));
        m_preset = new QComboBox;
        m_preset->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
        m_preset->setToolTip(QStringLiteral("Built-in settings presets; choose one, then Save to apply"));
        for (const Preset &p : m_presets)
            m_preset->addItem(p.name);
        presetRow->addWidget(m_preset, 1);
        left->addLayout(presetRow);
        auto *fontBox = new QGroupBox(QStringLiteral("Font"));
        auto *ff = new QFormLayout(fontBox);
        m_mode = new QComboBox;
        m_mode->addItem(QStringLiteral("Use the system font (recommended)"), QStringLiteral("system"));
        m_mode->addItem(QStringLiteral("Windows 10 font (Segoe UI)"), QStringLiteral("win10"));
        m_family = new QLineEdit; m_family->setPlaceholderText(QStringLiteral("automatic: Segoe UI, Selawik, Open Sans, Noto Sans"));
        m_size = new QDoubleSpinBox; m_size->setRange(4, 72); m_size->setDecimals(1); m_size->setSuffix(QStringLiteral(" pt"));
        ff->addRow(QStringLiteral("Font:"), m_mode);
        ff->addRow(QStringLiteral("Family:"), m_family);
        ff->addRow(QStringLiteral("Size:"), m_size);
        left->addWidget(fontBox);

        auto *scroll = new QScrollArea; scroll->setWidgetResizable(true); scroll->setMinimumWidth(330);
        auto *inner = new QWidget; auto *il = new QVBoxLayout(inner);
        QString lastGroup; QFormLayout *form = nullptr;
        for (const Field &f : kFields) {
            if (lastGroup != QLatin1String(f.group)) {
                lastGroup = QLatin1String(f.group);
                auto *gb = new QGroupBox(lastGroup); form = new QFormLayout(gb); il->addWidget(gb);
            }
            auto *sp = new QSpinBox; sp->setRange(f.lo, f.hi); sp->setSuffix(QStringLiteral(" px"));
            if (f.tip) sp->setToolTip(QString::fromUtf8(f.tip));
            form->addRow(QString::fromUtf8(f.label) + QLatin1Char(':'), sp);
            m_spins.append({sp, f.member});
            connect(sp, QOverload<int>::of(&QSpinBox::valueChanged), this, [this] { readFields(); rebuildPreview(); });
        }
        il->addStretch(1);
        scroll->setWidget(inner);
        left->addWidget(scroll, 1);

        auto *btns = new QHBoxLayout;
        auto *save = new QPushButton(QStringLiteral("Save"));
        auto *reset = new QPushButton(QStringLiteral("Reset to defaults"));
        auto *close = new QPushButton(QStringLiteral("Close"));
        btns->addWidget(reset); btns->addStretch(1); btns->addWidget(save); btns->addWidget(close);
        left->addLayout(btns);
        m_status = new QLabel(QStringLiteral("File: %1\nRestart applications for changes to take effect.").arg(Win10::Config::path()));
        m_status->setWordWrap(true); m_status->setTextInteractionFlags(Qt::TextSelectableByMouse);
        left->addWidget(m_status);
        root->addLayout(left, 0);

        // ---- right: live preview ------------------------------------------------
        m_previewHost = new QGroupBox(QStringLiteral("Preview (uses the Windows 10 style)"));
        auto *pv = new QVBoxLayout(m_previewHost); pv->setContentsMargins(0, 0, 0, 0);
        m_previewArea = new QWidget; pv->addWidget(m_previewArea);
        root->addWidget(m_previewHost, 1);

        connect(m_mode, QOverload<int>::of(&QComboBox::currentIndexChanged), this, [this] { readFields(); });
        connect(m_family, &QLineEdit::textChanged, this, [this] { readFields(); });
        connect(m_size, QOverload<double>::of(&QDoubleSpinBox::valueChanged), this, [this] { readFields(); });
        connect(m_preset, QOverload<int>::of(&QComboBox::activated), this, [this](int index) {
            if (index < 0 || index >= m_presets.size())
                return; // "Custom" indicator: keep the current values
            m_cfg = m_presets.at(index).cfg;
            writeFields();
            rebuildPreview();
            m_status->setText(QStringLiteral("Loaded preset \"%1\" (click Save to apply)").arg(m_presets.at(index).name));
        });
        connect(save, &QPushButton::clicked, this, [this] {
            readFields(); m_cfg.save();
            m_status->setText(QStringLiteral("Saved to %1\nRestart applications for changes to take effect.").arg(Win10::Config::path()));
        });
        connect(reset, &QPushButton::clicked, this, [this] {
            m_cfg = Win10::Config();
            writeFields();
            rebuildPreview();
            m_status->setText(QStringLiteral("Reset to Windows 10 defaults (click Save to apply)"));
        });
        connect(close, &QPushButton::clicked, this, &QDialog::accept);

        writeFields();
        rebuildPreview();
    }

private:
    void readFields()
    {
        if (m_loading) return;
        for (auto &s : m_spins) m_cfg.*(s.second) = s.first->value();
        m_cfg.fontMode = m_mode->currentData().toString();
        m_cfg.fontFamily = m_family->text().trimmed();
        m_cfg.fontSize = m_size->value();
        updatePresetSelection();
    }
    void writeFields()
    {
        m_loading = true;
        for (auto &s : m_spins) s.first->setValue(m_cfg.*(s.second));
        m_mode->setCurrentIndex(qMax(0, m_mode->findData(m_cfg.fontMode)));
        m_family->setText(m_cfg.fontFamily);
        m_size->setValue(m_cfg.fontSize);
        m_loading = false;
        updatePresetSelection();
    }
    void updatePresetSelection()
    {
        if (!m_preset) return;
        int match = -1;
        for (int i = 0; i < m_presets.size(); ++i) {
            if (configEquals(m_cfg, m_presets.at(i).cfg)) { match = i; break; }
        }
        const QString customKey = QStringLiteral("custom");
        int customIndex = m_preset->findData(customKey);
        if (match >= 0) {
            if (customIndex >= 0) m_preset->removeItem(customIndex);
            m_preset->setCurrentIndex(match);
        } else {
            if (customIndex < 0) {
                m_preset->addItem(QStringLiteral("Custom"), customKey);
                customIndex = m_preset->count() - 1;
                m_preset->setItemData(customIndex, QStringLiteral("Current settings do not match a built-in preset"), Qt::ToolTipRole);
            }
            m_preset->setCurrentIndex(customIndex);
        }
    }

    void rebuildPreview()
    {
        // Match the host palette: a dark desktop gets the dark Windows 10 variant.
        const bool dark = palette().color(QPalette::Window).lightness() < 128;
        auto newStyle = std::make_unique<Win10::Style>(dark, m_cfg);
        QWidget *oldArea = m_previewArea;
        auto *area = new QWidget;
        auto *g = new QGridLayout(area);
        g->setContentsMargins(m_cfg.effective().layoutMargin, m_cfg.effective().layoutMargin, m_cfg.effective().layoutMargin, m_cfg.effective().layoutMargin);
        auto *bar = new QMenuBar; auto *menu = bar->addMenu(QStringLiteral("&File"));
        menu->addAction(QStringLiteral("&New\tCtrl+N")); menu->addAction(QStringLiteral("&Open")); menu->addSeparator(); menu->addAction(QStringLiteral("E&xit"));
        bar->addMenu(QStringLiteral("&Edit"))->addAction(QStringLiteral("Undo"));
        g->addWidget(bar, 0, 0, 1, 2);
        auto *row = new QHBoxLayout; auto *ok = new QPushButton(QStringLiteral("OK")); ok->setDefault(true);
        row->addWidget(ok); row->addWidget(new QPushButton(QStringLiteral("Cancel"))); row->addStretch(1);
        g->addLayout(row, 1, 0, 1, 2);
        g->addWidget(new QCheckBox(QStringLiteral("Check box")), 2, 0);
        g->addWidget(new QRadioButton(QStringLiteral("Radio button")), 2, 1);
        g->addWidget(new QLineEdit(QStringLiteral("Line edit")), 3, 0);
        auto *cb = new QComboBox; cb->addItems({QStringLiteral("Combo box"), QStringLiteral("Second")}); g->addWidget(cb, 3, 1);
        auto *sp = new QSpinBox; sp->setValue(42); g->addWidget(sp, 4, 0);
        auto *tb = new QToolButton; tb->setText(QStringLiteral("Tool")); tb->setIcon(style()->standardIcon(QStyle::SP_DirIcon)); g->addWidget(tb, 4, 1);
        auto *tabs = new QTabWidget; tabs->setTabsClosable(true);
        tabs->addTab(new QLabel(QStringLiteral("Tab page")), style()->standardIcon(QStyle::SP_DirIcon), QStringLiteral("Documents"));
        tabs->addTab(new QWidget, style()->standardIcon(QStyle::SP_DriveHDIcon), QStringLiteral("A longer tab title"));
        g->addWidget(tabs, 5, 0, 1, 2);
        auto *tree = new QTreeWidget; tree->setHeaderLabels({QStringLiteral("Name"), QStringLiteral("Size")});
        for (int i = 0; i < 3; ++i) new QTreeWidgetItem(tree, {QStringLiteral("Item %1").arg(i + 1), QStringLiteral("%1 KB").arg(i * 8)});
        tree->setCurrentItem(tree->topLevelItem(1));
        g->addWidget(tree, 6, 0, 1, 2);
        area->setStyle(newStyle.get());
        const auto kids = area->findChildren<QWidget *>();
        for (QWidget *k : kids) k->setStyle(newStyle.get());
        for (QMenu *m : area->findChildren<QMenu *>()) m->setStyle(newStyle.get());
        // A QStyle does not apply its own palette to widgets that use it, so set it explicitly
        // (including popup menus, which are top-level windows).
        QPalette pal = QApplication::palette();
        newStyle->polish(pal);
        area->setPalette(pal);
        for (QWidget *k : kids) k->setPalette(pal);
        for (QMenu *m : area->findChildren<QMenu *>()) m->setPalette(pal);
        if (m_cfg.fontMode == QLatin1String("win10")) {
            QFont f = font(); if (!m_cfg.fontFamily.isEmpty()) f.setFamily(m_cfg.fontFamily); f.setPointSizeF(m_cfg.fontSize);
            area->setFont(f);
        }
        m_previewHost->layout()->replaceWidget(oldArea, area);
        oldArea->deleteLater();
        m_previewArea = area;
        m_style = std::move(newStyle);     // old style is released after the old widgets are queued for deletion
    }

    Win10::Config m_cfg;
    QList<Preset> m_presets;
    bool m_loading = false;
    QList<QPair<QSpinBox *, int Win10::Config::*>> m_spins;
    QComboBox *m_preset;
    QComboBox *m_mode; QLineEdit *m_family; QDoubleSpinBox *m_size; QLabel *m_status;
    QGroupBox *m_previewHost; QWidget *m_previewArea;
    std::unique_ptr<Win10::Style> m_style;
};
}

int main(int argc, char **argv)
{
    QApplication app(argc, argv);
    app.setApplicationName(QStringLiteral("win10style-settings"));
    Window w;
    w.resize(980, 760);
    w.show();
    const QStringList args = app.arguments();
    const int i = args.indexOf(QStringLiteral("--screenshot"));
    if (i >= 0 && i + 1 < args.size()) {      // used by the test suite / docs
        app.processEvents();
        QTimer::singleShot(50, &app, &QCoreApplication::quit); app.exec();
        w.grab().save(args.at(i + 1));
        return 0;
    }
    return app.exec();
}
