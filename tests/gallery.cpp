// Renders a gallery of every supported widget (and forced hover/pressed/disabled
// states) to PNG files so the style can be inspected without a display.
//   gallery <outdir>     (run with QT_QPA_PLATFORM=offscreen, optionally QT_SCALE_FACTOR=2)
#include <QtWidgets>
#include "win10style.h"

static void keyboardMode(QWidget *w) { w->setAttribute(Qt::WA_KeyboardFocusChange, true); }

static QWidget *buildGallery()
{
    auto *root = new QWidget;
    auto *grid = new QGridLayout(root);

    // --- buttons -----------------------------------------------------------
    auto *g1 = new QGroupBox(QStringLiteral("Buttons"));
    auto *l1 = new QVBoxLayout(g1);
    auto *row = new QHBoxLayout;
    auto *b1 = new QPushButton(QStringLiteral("OK")); b1->setDefault(true);
    auto *b2 = new QPushButton(QStringLiteral("Cancel"));
    auto *b3 = new QPushButton(QStringLiteral("Disabled")); b3->setEnabled(false);
    auto *b4 = new QPushButton(QStringLiteral("Menu")); auto *m = new QMenu(b4); m->addAction(QStringLiteral("One")); b4->setMenu(m);
    row->addWidget(b1); row->addWidget(b2); row->addWidget(b3); row->addWidget(b4);
    l1->addLayout(row);
    auto *c1 = new QCheckBox(QStringLiteral("Check box"));
    auto *c2 = new QCheckBox(QStringLiteral("Checked")); c2->setChecked(true);
    auto *c3 = new QCheckBox(QStringLiteral("Tri-state")); c3->setTristate(true); c3->setCheckState(Qt::PartiallyChecked);
    auto *c4 = new QCheckBox(QStringLiteral("Disabled checked")); c4->setChecked(true); c4->setEnabled(false);
    auto *r1 = new QRadioButton(QStringLiteral("Radio button"));
    auto *r2 = new QRadioButton(QStringLiteral("Selected")); r2->setChecked(true);
    auto *r3 = new QRadioButton(QStringLiteral("Disabled")); r3->setEnabled(false);
    for (QWidget *w : {(QWidget *)c1, (QWidget *)c2, (QWidget *)c3, (QWidget *)c4, (QWidget *)r1, (QWidget *)r2, (QWidget *)r3})
        l1->addWidget(w);
    b2->setFocus();
    grid->addWidget(g1, 0, 0);

    // --- inputs ------------------------------------------------------------
    auto *g2 = new QGroupBox(QStringLiteral("Inputs"));
    auto *l2 = new QFormLayout(g2);
    l2->addRow(QStringLiteral("Line edit:"), new QLineEdit(QStringLiteral("Some text")));
    auto *dis = new QLineEdit(QStringLiteral("Disabled")); dis->setEnabled(false);
    l2->addRow(QStringLiteral("Disabled:"), dis);
    auto *cb = new QComboBox; cb->addItems({QStringLiteral("First item"), QStringLiteral("Second"), QStringLiteral("Third")});
    l2->addRow(QStringLiteral("Combo box:"), cb);
    auto *cbe = new QComboBox; cbe->setEditable(true); cbe->addItems({QStringLiteral("Editable"), QStringLiteral("Other")});
    l2->addRow(QStringLiteral("Editable:"), cbe);
    auto *sp = new QSpinBox; sp->setValue(42);
    l2->addRow(QStringLiteral("Spin box:"), sp);
    auto *dsp = new QDoubleSpinBox; dsp->setValue(3.5);
    l2->addRow(QStringLiteral("Double:"), dsp);
    auto *sl = new QSlider(Qt::Horizontal); sl->setValue(40);
    l2->addRow(QStringLiteral("Slider:"), sl);
    auto *sl2 = new QSlider(Qt::Horizontal); sl2->setValue(60); sl2->setTickPosition(QSlider::TicksBelow); sl2->setTickInterval(10);
    l2->addRow(QStringLiteral("Ticks:"), sl2);
    auto *pb = new QProgressBar; pb->setValue(60);
    l2->addRow(QStringLiteral("Progress:"), pb);
    auto *pb2 = new QProgressBar; pb2->setValue(35); pb2->setTextVisible(false);
    l2->addRow(QStringLiteral("No text:"), pb2);
    auto *te = new QTextEdit; te->setPlainText(QStringLiteral("Text edit\nwith a few lines\nof content")); te->setFixedHeight(60);
    l2->addRow(QStringLiteral("Text edit:"), te);
    grid->addWidget(g2, 0, 1);

    // --- views -------------------------------------------------------------
    auto *g3 = new QGroupBox(QStringLiteral("Views"));
    auto *l3 = new QVBoxLayout(g3);
    auto *tree = new QTreeWidget; tree->setHeaderLabels({QStringLiteral("Name"), QStringLiteral("Size"), QStringLiteral("Type")});
    tree->setRootIsDecorated(true);
    for (int i = 0; i < 4; ++i) {
        auto *it = new QTreeWidgetItem(tree, {QStringLiteral("Folder %1").arg(i), QStringLiteral("%1 KB").arg(i * 12), QStringLiteral("File folder")});
        new QTreeWidgetItem(it, {QStringLiteral("Child"), QStringLiteral("1 KB"), QStringLiteral("File")});
        if (i == 0) it->setExpanded(true);
    }
    tree->setCurrentItem(tree->topLevelItem(1));
    tree->header()->setSortIndicator(0, Qt::AscendingOrder);
    tree->header()->setSortIndicatorShown(true);
    tree->setFixedHeight(130);
    l3->addWidget(tree);
    auto *list = new QListWidget; list->addItems({QStringLiteral("List item 1"), QStringLiteral("List item 2 (selected)"), QStringLiteral("List item 3")});
    list->setCurrentRow(1); list->setFixedHeight(70);
    l3->addWidget(list);
    auto *table = new QTableWidget(3, 3);
    table->setHorizontalHeaderLabels({QStringLiteral("A"), QStringLiteral("B"), QStringLiteral("C")});
    for (int r = 0; r < 3; ++r) for (int c = 0; c < 3; ++c) table->setItem(r, c, new QTableWidgetItem(QStringLiteral("%1,%2").arg(r).arg(c)));
    table->setFixedHeight(110);
    l3->addWidget(table);
    grid->addWidget(g3, 1, 0);

    // --- tabs ----------------------------------------------------------------
    auto *tabs = new QTabWidget; tabs->setMinimumWidth(300);
    auto *t1 = new QWidget; auto *t1l = new QVBoxLayout(t1); t1l->addWidget(new QLabel(QStringLiteral("Tab page one"))); t1l->addWidget(new QPushButton(QStringLiteral("Button on tab")));
    tabs->addTab(t1, QStringLiteral("General"));
    tabs->addTab(new QWidget, QStringLiteral("Advanced"));
    tabs->addTab(new QWidget, QStringLiteral("Disabled")); tabs->setTabEnabled(2, false);
    auto *tabsS = new QTabWidget; tabsS->setTabPosition(QTabWidget::South);
    tabsS->addTab(new QWidget, QStringLiteral("South A")); tabsS->addTab(new QWidget, QStringLiteral("South B"));
    auto *g4 = new QWidget; auto *l4 = new QVBoxLayout(g4); l4->setContentsMargins(0, 0, 0, 0);
    l4->addWidget(tabs); l4->addWidget(tabsS);
    auto *hs = new QScrollBar(Qt::Horizontal); hs->setRange(0, 100); hs->setPageStep(30); hs->setValue(20);
    l4->addWidget(hs);
    auto *hs2 = new QScrollBar(Qt::Horizontal); hs2->setRange(0, 100); hs2->setPageStep(30); hs2->setEnabled(false);
    l4->addWidget(hs2);
    grid->addWidget(g4, 1, 1);

    keyboardMode(root);
    return root;
}

static QMainWindow *buildWindow()
{
    auto *mw = new QMainWindow;
    mw->setWindowTitle(QStringLiteral("Windows 10 style"));
    auto *mb = mw->menuBar();
    auto *file = mb->addMenu(QStringLiteral("&File"));
    file->addAction(QStringLiteral("&New\tCtrl+N"));
    auto *chk = file->addAction(QStringLiteral("Checked item")); chk->setCheckable(true); chk->setChecked(true);
    auto *dis = file->addAction(QStringLiteral("Disabled item")); dis->setEnabled(false);
    file->addSeparator();
    auto *sub = file->addMenu(QStringLiteral("Sub menu")); sub->addAction(QStringLiteral("Child"));
    file->addAction(QStringLiteral("E&xit"));
    mb->addMenu(QStringLiteral("&Edit"))->addAction(QStringLiteral("Undo"));
    mb->addMenu(QStringLiteral("&Help"))->addAction(QStringLiteral("About"));
    auto *tb = mw->addToolBar(QStringLiteral("Main"));
    tb->addAction(mw->style()->standardIcon(QStyle::SP_FileIcon), QStringLiteral("New"));
    tb->addAction(mw->style()->standardIcon(QStyle::SP_DirIcon), QStringLiteral("Open"));
    tb->addSeparator();
    tb->addAction(mw->style()->standardIcon(QStyle::SP_DialogSaveButton), QStringLiteral("Save"));
    mw->statusBar()->showMessage(QStringLiteral("Ready"));
    mw->setCentralWidget(buildGallery());
    keyboardMode(mw);
    return mw;
}


static QWidget *buildExtra()
{
    auto *mw = new QMainWindow;
    mw->setWindowTitle(QStringLiteral("Extra"));
    auto *central = new QWidget; auto *grid = new QGridLayout(central);

    // tool buttons
    auto *tbRow = new QHBoxLayout;
    for (int i = 0; i < 4; ++i) {
        auto *tb = new QToolButton; tb->setIcon(mw->style()->standardIcon(QStyle::SP_DirIcon)); tb->setText(QStringLiteral("Tool %1").arg(i));
        if (i == 1) tb->setCheckable(true), tb->setChecked(true);
        if (i == 2) { tb->setPopupMode(QToolButton::MenuButtonPopup); auto *m = new QMenu(tb); m->addAction(QStringLiteral("A")); tb->setMenu(m); }
        if (i == 3) tb->setEnabled(false);
        tb->setAutoRaise(i != 0);
        tbRow->addWidget(tb);
    }
    grid->addLayout(tbRow, 0, 0, 1, 2);

    // vertical slider / scrollbar / progress
    auto *vs = new QSlider(Qt::Vertical); vs->setValue(30); vs->setFixedHeight(90);
    auto *vs2 = new QSlider(Qt::Vertical); vs2->setValue(60); vs2->setFixedHeight(90); vs2->setTickPosition(QSlider::TicksRight); vs2->setTickInterval(10);
    auto *vsb = new QScrollBar(Qt::Vertical); vsb->setRange(0, 100); vsb->setPageStep(30); vsb->setValue(40); vsb->setFixedHeight(90);
    auto *vpb = new QProgressBar; vpb->setOrientation(Qt::Vertical); vpb->setValue(55); vpb->setFixedHeight(90); vpb->setTextVisible(false);
    auto *dial = new QDial; dial->setFixedSize(60, 60);
    auto *vrow = new QHBoxLayout; vrow->addWidget(vs); vrow->addWidget(vs2); vrow->addWidget(vsb); vrow->addWidget(vpb); vrow->addWidget(dial); vrow->addStretch();
    grid->addLayout(vrow, 1, 0, 1, 2);

    // west tabs
    auto *wt = new QTabWidget; wt->setTabPosition(QTabWidget::West); wt->addTab(new QLabel(QStringLiteral("West")), QStringLiteral("Left A")); wt->addTab(new QWidget, QStringLiteral("Left B"));
    wt->setFixedHeight(110);
    auto *et = new QTabWidget; et->setTabPosition(QTabWidget::East); et->addTab(new QLabel(QStringLiteral("East")), QStringLiteral("Right A")); et->addTab(new QWidget, QStringLiteral("Right B"));
    et->setFixedHeight(110);
    grid->addWidget(wt, 2, 0); grid->addWidget(et, 2, 1);

    // toolbox, calendar, splitter-ish
    auto *tbx = new QToolBox; tbx->addItem(new QLabel(QStringLiteral("Page 1")), QStringLiteral("First")); tbx->addItem(new QLabel(QStringLiteral("Page 2")), QStringLiteral("Second"));
    tbx->setFixedHeight(110);
    grid->addWidget(tbx, 3, 0);
    auto *cal = new QCalendarWidget; cal->setGridVisible(false); cal->setFixedHeight(190);
    grid->addWidget(cal, 3, 1);

    // checkable group box, line, labels, list in icon mode
    auto *gb = new QGroupBox(QStringLiteral("Checkable group")); gb->setCheckable(true); gb->setChecked(true);
    auto *gbl = new QVBoxLayout(gb); gbl->addWidget(new QRadioButton(QStringLiteral("Inside the group")));
    auto *ln = new QFrame; ln->setFrameShape(QFrame::HLine); gbl->addWidget(ln);
    grid->addWidget(gb, 4, 0);
    auto *dbb = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel | QDialogButtonBox::Apply);
    grid->addWidget(dbb, 4, 1);
    mw->setCentralWidget(central);

    auto *dock = new QDockWidget(QStringLiteral("Dock widget"), mw);
    dock->setWidget(new QTextEdit(QStringLiteral("dock content")));
    mw->addDockWidget(Qt::RightDockWidgetArea, dock);
    mw->statusBar()->addPermanentWidget(new QLabel(QStringLiteral("Permanent")));
    mw->statusBar()->showMessage(QStringLiteral("Status"));
    keyboardMode(mw);
    return mw;
}

// Paint a primitive/control with forced states into an image
static void statesSheet(const QString &path, qreal scale)
{
    QStyle *st = QApplication::style();
    const QSize logical(640, 420);
    QImage img(QSize(logical.width() * scale, logical.height() * scale).expandedTo(QSize(1, 1)), QImage::Format_ARGB32_Premultiplied);
    img.setDevicePixelRatio(scale);
    img.fill(QApplication::palette().color(QPalette::Window));
    QPainter p(&img);
    p.setFont(QApplication::font());

    using S = QStyle::State;
    struct St { const char *name; S s; };
    const St states[] = {
        {"normal", QStyle::State_Enabled | QStyle::State_Raised},
        {"hot", QStyle::State_Enabled | QStyle::State_Raised | QStyle::State_MouseOver},
        {"pressed", QStyle::State_Enabled | QStyle::State_Sunken | QStyle::State_MouseOver},
        {"disabled", QStyle::State_Raised},
        {"focus", QStyle::State_Enabled | QStyle::State_Raised | QStyle::State_HasFocus | QStyle::State_KeyboardFocusChange},
    };
    int y = 6;
    p.setPen(QApplication::palette().color(QPalette::WindowText));
    for (int i = 0; i < 5; ++i)
        p.drawText(QRect(100 + i * 100, y, 100, 16), Qt::AlignLeft, QString::fromLatin1(states[i].name));
    y += 20;

    auto label = [&](const QString &t) { p.setPen(QApplication::palette().color(QPalette::WindowText)); p.drawText(QRect(4, y, 92, 24), Qt::AlignVCenter, t); };

    // push buttons
    label(QStringLiteral("Push button"));
    for (int i = 0; i < 5; ++i) {
        QStyleOptionButton o; o.rect = QRect(100 + i * 100, y, 75, 23); o.state = states[i].s; o.text = QStringLiteral("Button");
        o.palette = QApplication::palette(); o.fontMetrics = p.fontMetrics();
        st->drawControl(QStyle::CE_PushButton, &o, &p, nullptr);
    }
    y += 30;
    label(QStringLiteral("Default btn"));
    for (int i = 0; i < 5; ++i) {
        QStyleOptionButton o; o.rect = QRect(100 + i * 100, y, 75, 23); o.state = states[i].s; o.text = QStringLiteral("Button");
        o.features |= QStyleOptionButton::DefaultButton;
        o.palette = QApplication::palette(); o.fontMetrics = p.fontMetrics();
        st->drawControl(QStyle::CE_PushButton, &o, &p, nullptr);
    }
    y += 30;
    // check/radio (unchecked, checked)
    for (int kind = 0; kind < 4; ++kind) {
        const bool radio = kind >= 2, on = kind & 1;
        label(QString::fromLatin1(radio ? (on ? "Radio on" : "Radio off") : (on ? "Check on" : "Check off")));
        for (int i = 0; i < 5; ++i) {
            QStyleOptionButton o; o.rect = QRect(100 + i * 100, y, 90, 17); o.state = states[i].s | (on ? QStyle::State_On : QStyle::State_Off);
            o.text = QStringLiteral("Label");
            o.palette = QApplication::palette(); o.fontMetrics = p.fontMetrics();
            st->drawControl(radio ? QStyle::CE_RadioButton : QStyle::CE_CheckBox, &o, &p, nullptr);
        }
        y += 22;
    }
    y += 4;
    // scrollbar thumb states (horizontal)
    label(QStringLiteral("Scrollbar"));
    const QStyle::SubControl subs[] = {QStyle::SC_None, QStyle::SC_ScrollBarSlider, QStyle::SC_ScrollBarSlider, QStyle::SC_None, QStyle::SC_ScrollBarAddLine};
    for (int i = 0; i < 5; ++i) {
        QStyleOptionSlider o; o.rect = QRect(100 + i * 100, y, 90, 17); o.orientation = Qt::Horizontal; o.minimum = 0; o.maximum = 100;
        o.pageStep = 30; o.sliderPosition = o.sliderValue = 30; o.state = (states[i].s & ~QStyle::State_HasFocus) | QStyle::State_Horizontal;
        o.activeSubControls = subs[i]; o.subControls = QStyle::SC_All; o.palette = QApplication::palette();
        st->drawComplexControl(QStyle::CC_ScrollBar, &o, &p, nullptr);
    }
    y += 24;
    // slider
    label(QStringLiteral("Slider"));
    for (int i = 0; i < 5; ++i) {
        QStyleOptionSlider o; o.rect = QRect(100 + i * 100, y, 90, 21); o.orientation = Qt::Horizontal; o.minimum = 0; o.maximum = 100;
        o.sliderPosition = o.sliderValue = 50; o.state = (states[i].s & ~QStyle::State_HasFocus) | QStyle::State_Horizontal;
        o.activeSubControls = (i == 1 || i == 2) ? QStyle::SC_SliderHandle : QStyle::SC_None;
        o.subControls = QStyle::SC_SliderGroove | QStyle::SC_SliderHandle; o.palette = QApplication::palette();
        st->drawComplexControl(QStyle::CC_Slider, &o, &p, nullptr);
    }
    y += 28;
    // combo (non-editable)
    label(QStringLiteral("Combo"));
    for (int i = 0; i < 5; ++i) {
        QStyleOptionComboBox o; o.rect = QRect(100 + i * 100, y, 90, 23); o.state = states[i].s; o.currentText = QStringLiteral("Item");
        o.subControls = QStyle::SC_All; o.palette = QApplication::palette(); o.fontMetrics = p.fontMetrics();
        o.activeSubControls = (i == 2) ? QStyle::SC_ComboBoxArrow : QStyle::SC_None;
        st->drawComplexControl(QStyle::CC_ComboBox, &o, &p, nullptr);
        QStyleOptionComboBox lo = o; lo.rect = st->subControlRect(QStyle::CC_ComboBox, &o, QStyle::SC_ComboBoxEditField, nullptr);
        st->drawControl(QStyle::CE_ComboBoxLabel, &lo, &p, nullptr);
    }
    y += 30;
    // spin box
    label(QStringLiteral("Spin box"));
    for (int i = 0; i < 5; ++i) {
        QStyleOptionSpinBox o; o.rect = QRect(100 + i * 100, y, 90, 23); o.state = states[i].s; o.frame = true;
        o.stepEnabled = QAbstractSpinBox::StepUpEnabled | QAbstractSpinBox::StepDownEnabled; o.subControls = QStyle::SC_All;
        o.activeSubControls = (i == 1) ? QStyle::SC_SpinBoxUp : (i == 2 ? QStyle::SC_SpinBoxDown : QStyle::SC_None);
        o.palette = QApplication::palette();
        st->drawComplexControl(QStyle::CC_SpinBox, &o, &p, nullptr);
    }
    y += 30;
    // progress
    label(QStringLiteral("Progress"));
    {
        QStyleOptionProgressBar o; o.rect = QRect(100, y, 200, 15); o.minimum = 0; o.maximum = 100; o.progress = 60;
        o.state = QStyle::State_Enabled | QStyle::State_Horizontal; o.palette = QApplication::palette(); o.textVisible = false;
        st->drawControl(QStyle::CE_ProgressBar, &o, &p, nullptr);
    }
    y += 24;
    p.end();
    img.save(path);
}

int main(int argc, char **argv)
{
    QApplication app(argc, argv);
    const QString out = argc > 1 ? QString::fromLocal8Bit(argv[1]) : QStringLiteral(".");
    QDir().mkpath(out);
    const bool dark = argc > 2 && QString::fromLocal8Bit(argv[2]) == QLatin1String("dark");
    app.setStyle(new Win10::Style(dark));
    const qreal sc = qgetenv("QT_SCALE_FACTOR").isEmpty() ? 1.0 : qgetenv("QT_SCALE_FACTOR").toDouble();
    const QString tag = QStringLiteral("@%1x").arg(sc) + (dark ? QStringLiteral("-dark") : QString());

    QMainWindow *mw = buildWindow();
    mw->show();
    QApplication::setActiveWindow(mw);
    mw->activateWindow();
    app.processEvents();
    mw->grab().save(out + QStringLiteral("/gallery") + tag + QStringLiteral(".png"));

    // menus
    QMenu *file = mw->menuBar()->actions().first()->menu();
    file->popup(QPoint(40, 40));
    app.processEvents();
    file->setActiveAction(file->actions().at(1));
    app.processEvents();
    file->grab().save(out + QStringLiteral("/menu") + tag + QStringLiteral(".png"));
    file->hide();

    {
        QWidget *ex = buildExtra();
        ex->resize(620, 760);
        ex->show(); QApplication::setActiveWindow(ex); app.processEvents();
        ex->grab().save(out + QStringLiteral("/extra") + tag + QStringLiteral(".png"));
        QToolTip::showText(QPoint(100, 100), QStringLiteral("A tooltip with text"), ex);
        app.processEvents();
        for (QWidget *tw : QApplication::topLevelWidgets())
            if (tw->inherits("QTipLabel") && tw->isVisible())
                tw->grab().save(out + QStringLiteral("/tooltip") + tag + QStringLiteral(".png"));
        QMessageBox mb(QMessageBox::Warning, QStringLiteral("Windows 10 style"), QStringLiteral("Do you want to save changes?"), QMessageBox::Yes | QMessageBox::No | QMessageBox::Cancel);
        mb.setInformativeText(QStringLiteral("Your changes will be lost."));
        mb.show(); app.processEvents();
        mb.grab().save(out + QStringLiteral("/msgbox") + tag + QStringLiteral(".png"));
    }
    {
        QWidget host; auto *l = new QVBoxLayout(&host);
        auto *cb = new QComboBox; cb->addItems({QStringLiteral("First item"), QStringLiteral("Second item"), QStringLiteral("Third item")}); cb->setCurrentIndex(1);
        l->addWidget(cb); host.resize(220, 200); host.show(); QApplication::setActiveWindow(&host); app.processEvents();
        cb->showPopup(); app.processEvents();
        cb->view()->setCurrentIndex(cb->model()->index(2, 0)); app.processEvents();
        QWidget *popup = cb->view()->window();
        popup->grab().save(out + QStringLiteral("/combopopup") + tag + QStringLiteral(".png"));
        cb->hidePopup();

        QMenu m; 
        auto *a = m.addAction(mw->style()->standardIcon(QStyle::SP_FileIcon), QStringLiteral("With icon\tCtrl+I"));
        auto *b = m.addAction(mw->style()->standardIcon(QStyle::SP_DirIcon), QStringLiteral("Checked icon")); b->setCheckable(true); b->setChecked(true);
        auto *c = m.addAction(QStringLiteral("Radio")); c->setCheckable(true); c->setChecked(true);
        auto *grp = new QActionGroup(&m); grp->addAction(c);
        m.addSeparator();
        m.addAction(QStringLiteral("Plain"));
        m.popup(QPoint(50, 50)); app.processEvents(); m.setActiveAction(b); app.processEvents();
        m.grab().save(out + QStringLiteral("/menu2") + tag + QStringLiteral(".png"));
    }
    statesSheet(out + QStringLiteral("/states") + tag + QStringLiteral(".png"), sc);
    return 0;
}
