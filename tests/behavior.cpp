// Behavioural / regression tests driven by synthetic input events.
// Run: QT_QPA_PLATFORM=offscreen ./behavior
#include <QtWidgets>
#include <QtTest>
#include "win10style.h"

static int g_fail = 0, g_pass = 0;
#define CHECK(cond, msg) do { if (cond) { ++g_pass; } else { ++g_fail; fprintf(stderr, "FAIL: %s  [%s:%d]\n", msg, __FILE__, __LINE__); } } while (0)

static QString hex(QRgb c) { return QStringLiteral("#%1").arg(c & 0xFFFFFF, 6, 16, QLatin1Char('0')); }
static QRgb px(const QImage &img, QPoint p, qreal dpr = 1.0)
{
    return img.pixel(int(p.x() * dpr), int(p.y() * dpr)) & 0xFFFFFF;
}
#define CHECK_PX(img, pt, expect, msg) do { QRgb got = px(img, pt); if (got == QColor(expect).rgb() % 0x1000000) { ++g_pass; } else { ++g_fail; fprintf(stderr, "FAIL: %s: expected %s got %s at (%d,%d)  [%s:%d]\n", msg, expect, qPrintable(hex(got)), pt.x(), pt.y(), __FILE__, __LINE__); } } while (0)

// mouse move with the left button held (QTest::mouseMove on Qt5 carries no buttons)
static void dragTo(QWidget *w, QPoint pos)
{
    QMouseEvent ev(QEvent::MouseMove, QPointF(pos), QPointF(w->mapToGlobal(pos)), Qt::NoButton, Qt::LeftButton, Qt::NoModifier);
    QApplication::sendEvent(w, &ev);
}

static QImage shot(QWidget *w) { return w->grab().toImage().convertToFormat(QImage::Format_RGB32); }

static void settle(QWidget *w) { w->update(); QApplication::processEvents(); QTest::qWait(10); QApplication::processEvents(); }

static void testButtonStates()
{
    QWidget host; host.setAttribute(Qt::WA_KeyboardFocusChange);
    auto *lay = new QVBoxLayout(&host);
    auto *btn = new QPushButton(QStringLiteral("Button"));
    auto *other = new QPushButton(QStringLiteral("Other"));
    lay->addWidget(btn); lay->addWidget(other);
    host.show(); QApplication::setActiveWindow(&host); settle(&host);

    // geometry per the Win32 spec: 75x23 minimum
    CHECK(btn->sizeHint().width() >= 75 && btn->sizeHint().height() == 23, "push button sizeHint is at least 75x23");
    CHECK(btn->sizeHint().height() == 23, "push button height is 23");

    QImage n = shot(btn);
    CHECK_PX(n, QPoint(0, 0), "#adadad", "normal border top-left");
    CHECK_PX(n, QPoint(btn->width() / 2, 0), "#adadad", "normal border top");
    CHECK_PX(n, QPoint(5, 5), "#e1e1e1", "normal fill");

    QTest::mouseMove(btn, QPoint(btn->width() / 2, btn->height() / 2)); settle(btn);
    QImage h = shot(btn);
    CHECK_PX(h, QPoint(0, 0), "#0078d7", "hover border");
    CHECK_PX(h, QPoint(5, 5), "#e5f1fb", "hover fill");

    QTest::mousePress(btn, Qt::LeftButton, {}, QPoint(btn->width() / 2, btn->height() / 2)); settle(btn);
    QImage d = shot(btn);
    CHECK_PX(d, QPoint(0, 0), "#005499", "pressed border");
    CHECK_PX(d, QPoint(5, 5), "#cce4f7", "pressed fill");
    QTest::mouseRelease(btn, Qt::LeftButton, {}, QPoint(btn->width() / 2, btn->height() / 2));

    QTest::mouseMove(&host, QPoint(1, 1)); settle(btn);
    QImage back = shot(btn);
    CHECK_PX(back, QPoint(0, 0), "#adadad", "border returns to normal after leaving");

    btn->setEnabled(false); settle(btn);
    QImage dis = shot(btn);
    CHECK_PX(dis, QPoint(0, 0), "#bfbfbf", "disabled border");
    CHECK_PX(dis, QPoint(5, 5), "#cccccc", "disabled fill");
    btn->setEnabled(true);

    // default button gets a 2px accent border
    btn->setDefault(true); settle(btn);
    QImage df = shot(btn);
    CHECK_PX(df, QPoint(0, 0), "#0078d7", "default outer border");
    CHECK_PX(df, QPoint(1, 1), "#0078d7", "default inner border");
    btn->setDefault(false);

    // keyboard focus: dotted rectangle only after Tab
    btn->setFocus(Qt::MouseFocusReason); settle(btn);
    QImage nf = shot(btn);
    int dark = 0;
    for (int x = 3; x < btn->width() - 3; ++x) if (px(nf, QPoint(x, 3)) == 0) ++dark;
    CHECK(dark == 0, "no focus rectangle after mouse focus");
    other->setFocus(); settle(btn);
    QTest::keyClick(other, Qt::Key_Tab, Qt::ShiftModifier); settle(btn);
    CHECK(btn->hasFocus(), "shift+tab moves focus back to first button");
    QImage kf = shot(btn);
    dark = 0;
    for (int x = 3; x < btn->width() - 3; ++x) if (px(kf, QPoint(x, 3)) == 0) ++dark;
    CHECK(dark > 10 && dark < btn->width() - 6, "dotted (alternating) focus rectangle after keyboard focus");
}

static void testCheckAndRadio()
{
    QWidget host;
    auto *lay = new QVBoxLayout(&host);
    auto *cb = new QCheckBox(QStringLiteral("Check"));
    auto *rb1 = new QRadioButton(QStringLiteral("A"));
    auto *rb2 = new QRadioButton(QStringLiteral("B"));
    lay->addWidget(cb); lay->addWidget(rb1); lay->addWidget(rb2);
    host.show(); settle(&host);

    CHECK(cb->sizeHint().height() >= 17, "checkbox row at least 17px");
    QImage a = shot(cb);
    // the 13x13 box is vertically centred at x=0
    const int by = (cb->height() - 13) / 2;
    CHECK_PX(a, QPoint(0, by), "#333333", "checkbox box border");
    CHECK_PX(a, QPoint(6, by + 6), "#ffffff", "checkbox unchecked interior white");
    QTest::mouseClick(cb, Qt::LeftButton, {}, QPoint(5, cb->height() / 2)); settle(cb);
    CHECK(cb->isChecked(), "click toggles check box");
    QImage b = shot(cb);
    int black = 0;
    for (int y = by + 1; y < by + 12; ++y) for (int x = 1; x < 12; ++x) if (px(b, QPoint(x, y)) == 0) ++black;
    CHECK(black >= 8, "checkmark pixels drawn");

    QTest::mouseClick(rb2, Qt::LeftButton, {}, QPoint(5, rb2->height() / 2)); settle(rb2);
    CHECK(rb2->isChecked() && !rb1->isChecked(), "radio group exclusive");
}

static void testEdits()
{
    QWidget host;
    auto *lay = new QVBoxLayout(&host);
    auto *le = new QLineEdit(QStringLiteral("text"));
    auto *sp = new QSpinBox; sp->setRange(0, 10);
    auto *cb = new QComboBox; cb->addItems({QStringLiteral("a"), QStringLiteral("b"), QStringLiteral("c")});
    lay->addWidget(le); lay->addWidget(sp); lay->addWidget(cb);
    host.show(); QApplication::setActiveWindow(&host); cb->setFocus(); settle(&host);

    CHECK(le->sizeHint().height() >= 23, "line edit height >= 23");
    CHECK(cb->sizeHint().height() >= 23, "combo height >= 23");
    CHECK(sp->sizeHint().height() >= 23, "spin height >= 23");

    QImage n = shot(le);
    CHECK_PX(n, QPoint(0, 0), "#7a7a7a", "edit normal border");
    QTest::mouseMove(le, QPoint(10, 10)); settle(le);
    CHECK_PX(shot(le), QPoint(0, 0), "#171717", "edit hover border");
    le->setFocus(); QTest::mouseMove(&host, QPoint(1, 1)); settle(le);
    CHECK_PX(shot(le), QPoint(0, 0), "#0078d7", "edit focus border");
    le->setEnabled(false); settle(le);
    CHECK_PX(shot(le), QPoint(0, 0), "#cccccc", "edit disabled border");
    le->setEnabled(true);

    // spin box: click on the up arrow area increments
    const QRect up = sp->style()->subControlRect(QStyle::CC_SpinBox, [&] { static QStyleOptionSpinBox o; o = QStyleOptionSpinBox(); o.initFrom(sp); o.frame = true; return &o; }(), QStyle::SC_SpinBoxUp, sp);
    CHECK(!up.isEmpty() && up.width() == 16, "spin up button 16px wide");
    QTest::mouseClick(sp, Qt::LeftButton, {}, up.center()); settle(sp);
    CHECK(sp->value() == 1, "spin up click increments");
    const QRect dn = sp->style()->subControlRect(QStyle::CC_SpinBox, [&] { static QStyleOptionSpinBox o; o = QStyleOptionSpinBox(); o.initFrom(sp); o.frame = true; return &o; }(), QStyle::SC_SpinBoxDown, sp);
    QTest::mouseClick(sp, Qt::LeftButton, {}, dn.center()); settle(sp);
    CHECK(sp->value() == 0, "spin down click decrements");
    CHECK(up.height() + dn.height() == sp->height() - 2, "spin buttons fill the interior exactly");

    // combo popup
    cb->showPopup(); QApplication::processEvents();
    CHECK(cb->view()->isVisible(), "combo popup opens");
    cb->hidePopup();
    QTest::keyClick(cb, Qt::Key_Down); settle(cb);
    CHECK(cb->currentIndex() == 1, "arrow key changes combo item");
}

static void testScrollAndSlider()
{
    QWidget host; host.resize(300, 120);
    auto *hs = new QScrollBar(Qt::Horizontal, &host); hs->setGeometry(10, 10, 200, 17); hs->setRange(0, 100); hs->setPageStep(25);
    auto *vs = new QScrollBar(Qt::Vertical, &host);   vs->setGeometry(250, 10, 17, 100); vs->setRange(0, 100); vs->setPageStep(25);
    auto *sl = new QSlider(Qt::Horizontal, &host);    sl->setGeometry(10, 60, 200, 21); sl->setRange(0, 100);
    host.show(); settle(&host);

    CHECK(hs->sizeHint().height() == 17, "scrollbar thickness 17");
    CHECK(vs->sizeHint().width() == 17, "vertical scrollbar thickness 17");

    QStyleOptionSlider o; o.initFrom(hs); o.orientation = Qt::Horizontal; o.minimum = 0; o.maximum = 100; o.pageStep = 25;
    o.sliderPosition = o.sliderValue = hs->value(); o.subControls = QStyle::SC_All;
    const QRect thumb = hs->style()->subControlRect(QStyle::CC_ScrollBar, &o, QStyle::SC_ScrollBarSlider, hs);
    const QRect sub = hs->style()->subControlRect(QStyle::CC_ScrollBar, &o, QStyle::SC_ScrollBarSubLine, hs);
    const QRect add = hs->style()->subControlRect(QStyle::CC_ScrollBar, &o, QStyle::SC_ScrollBarAddLine, hs);
    CHECK(sub.width() == 17 && add.width() == 17, "arrow buttons are 17px");
    CHECK(thumb.width() >= 17, "thumb at least 17px long");
    CHECK(thumb.left() == sub.right() + 1, "thumb starts right after the arrow button");

    QImage img = shot(hs);
    const QPoint tc(thumb.center().x(), thumb.center().y());
    CHECK_PX(img, tc, "#cdcdcd", "thumb normal colour");
    CHECK_PX(img, QPoint(thumb.center().x(), 0), "#f0f0f0", "thumb has cross-axis inset");
    QTest::mouseMove(hs, tc); settle(hs);
    CHECK_PX(shot(hs), tc, "#a6a6a6", "thumb hover colour");
    QTest::mousePress(hs, Qt::LeftButton, {}, tc); settle(hs);
    CHECK_PX(shot(hs), tc, "#606060", "thumb pressed colour");
    dragTo(hs, tc + QPoint(30, 0)); settle(hs);
    CHECK(hs->value() > 0, "dragging thumb changes value");
    QTest::mouseRelease(hs, Qt::LeftButton, {}, tc + QPoint(30, 0));

    // arrow buttons
    const int v0 = hs->value();
    QTest::mouseClick(hs, Qt::LeftButton, {}, add.center()); settle(hs);
    CHECK(hs->value() == v0 + hs->singleStep(), "arrow click steps by one");
    // page click in the track
    hs->setValue(0); settle(hs);
    QTest::mouseClick(hs, Qt::LeftButton, {}, QPoint(hs->width() - 20, 8)); settle(hs);
    CHECK(hs->value() == hs->pageStep(), "track click pages");

    // vertical scrollbar geometry mirrors horizontal
    QStyleOptionSlider ov; ov.initFrom(vs); ov.orientation = Qt::Vertical; ov.minimum = 0; ov.maximum = 100; ov.pageStep = 25;
    ov.sliderPosition = ov.sliderValue = 0; ov.subControls = QStyle::SC_All; ov.state &= ~QStyle::State_Horizontal;
    const QRect vt = vs->style()->subControlRect(QStyle::CC_ScrollBar, &ov, QStyle::SC_ScrollBarSlider, vs);
    CHECK(vt.top() == 17 && vt.width() == 17, "vertical thumb starts below the up arrow");

    // slider
    QTest::mousePress(sl, Qt::LeftButton, {}, QPoint(100, 10)); QTest::mouseMove(sl, QPoint(150, 10)); QTest::mouseRelease(sl, Qt::LeftButton, {}, QPoint(150, 10));
    CHECK(sl->value() > 0, "slider responds to mouse");
    sl->setValue(50); settle(sl);
    QImage si = shot(sl);
    // groove 4px tall at the centre line, outside the handle
    CHECK_PX(si, QPoint(20, sl->height() / 2 - 1), "#d6d6d6", "slider groove border");
    CHECK_PX(si, QPoint(20, sl->height() / 2), "#e7eaea", "slider groove fill");
    QStyleOptionSlider so; so.initFrom(sl); so.orientation = Qt::Horizontal; so.minimum = 0; so.maximum = 100; so.sliderPosition = so.sliderValue = 50;
    so.subControls = QStyle::SC_All;
    const QRect hnd = sl->style()->subControlRect(QStyle::CC_Slider, &so, QStyle::SC_SliderHandle, sl);
    CHECK_PX(si, QPoint(hnd.center().x(), hnd.center().y()), "#0078d7", "slider handle accent colour");
    CHECK(hnd.width() == 11, "slider handle 11px wide");
}

static void testMenu()
{
    QMainWindow mw;
    auto *m = mw.menuBar()->addMenu(QStringLiteral("&File"));
    auto *a1 = m->addAction(QStringLiteral("&New"));
    m->addSeparator();
    auto *a2 = m->addAction(QStringLiteral("E&xit"));
    mw.resize(300, 200); mw.show(); QApplication::setActiveWindow(&mw); settle(&mw);

    m->popup(mw.mapToGlobal(QPoint(10, 30))); settle(m);
    const QSize sz = m->sizeHint();
    QStyleOptionMenuItem io; io.initFrom(m);
    const QRect r1 = m->actionGeometry(a1), r2 = m->actionGeometry(a2);
    CHECK(r1.height() == 22, "menu item height is 22");
    CHECK(r2.top() - r1.bottom() - 1 == 7, "separator height is 7");
    Q_UNUSED(sz)
    m->setActiveAction(a1); settle(m);
    QImage img = shot(m);
    CHECK_PX(img, QPoint(r1.center().x(), r1.center().y() + 8), "#91c9f7", "menu hover colour");
    CHECK_PX(img, QPoint(r2.center().x(), r2.center().y() + 8), "#f2f2f2", "menu background colour");
    CHECK_PX(img, QPoint(0, 10), "#cccccc", "menu frame colour");
    m->hide();
}

// Dolphin-style tabs: icon + long (elided) text + close button. The label must never paint over the
// close button area, and it must still show the start of the text.
struct FixedTabBar : QTabBar {
    QSize tabSizeHint(int) const override { return QSize(140, 30); }
};

static void testTabLabels()
{
    QPixmap magenta(16, 16); magenta.fill(QColor(255, 0, 255));
    FixedTabBar bar; bar.setTabsClosable(true); bar.setExpanding(false);
    bar.addTab(QIcon(magenta), QStringLiteral("A very long folder name that cannot fit"));
    bar.addTab(QIcon(magenta), QStringLiteral("x"));
    bar.resize(300, 40); bar.show(); settle(&bar);
    const QRect tab = bar.tabRect(0);
    QWidget *cb = bar.tabButton(0, QTabBar::RightSide);
    CHECK(cb != nullptr, "tab has a close button");
    const QRect close = cb ? cb->geometry() : QRect();
    const QImage img = shot(&bar);

    int iconMin = 9999, iconMax = -1, textMin = 9999, textMax = -1;
    for (int y = tab.top() + 1; y < tab.bottom(); ++y)
        for (int x = tab.left() + 1; x < tab.right(); ++x) {
            const QRgb c = img.pixel(x, y) & 0xFFFFFF;
            if (c == 0xFF00FF) { iconMin = qMin(iconMin, x); iconMax = qMax(iconMax, x); }
            else if (c < 0x606060 && !close.adjusted(-1, 0, 1, 0).contains(x, y)) { textMin = qMin(textMin, x); textMax = qMax(textMax, x); }
        }
    CHECK(iconMax - iconMin == 15, "tab icon is drawn completely (16px wide)");
    CHECK(iconMin - tab.left() <= 10, "tab icon sits at the tab's left padding");
    CHECK(textMin > iconMax && textMin - iconMax <= 8, "tab text starts right after the icon");
    CHECK(textMax < close.left(), "tab text ends before the close button");
    CHECK(textMax - textMin > 50, "tab text is mostly visible");
}

static void testScalingAndDpi()
{
    for (qreal s : {1.0, 1.25, 1.5, 2.0, 3.0}) {
        QWidget host; host.setAttribute(Qt::WA_KeyboardFocusChange);
        auto *lay = new QGridLayout(&host);
        lay->addWidget(new QPushButton(QStringLiteral("Button")), 0, 0);
        auto *cb = new QCheckBox(QStringLiteral("Check")); cb->setChecked(true);
        lay->addWidget(cb, 1, 0);
        auto *rb = new QRadioButton(QStringLiteral("Radio")); rb->setChecked(true);
        lay->addWidget(rb, 2, 0);
        auto *le = new QLineEdit(QStringLiteral("edit"));
        lay->addWidget(le, 3, 0);
        host.show(); settle(&host);
        QPixmap pm(QSize(int(host.width() * s), int(host.height() * s)));
        pm.setDevicePixelRatio(s);
        pm.fill(Qt::white);
        host.render(&pm);
        CHECK(!pm.isNull(), "render at fractional scale works");
        // crisp 1-device-pixel borders: line edit top-left pixel must be exactly the border colour
        QImage im = pm.toImage().convertToFormat(QImage::Format_RGB32);
        const QPoint tl = le->mapTo(&host, QPoint(0, 0));
        const int x = int(std::lround(tl.x() * s)), y = int(std::lround(tl.y() * s));
        CHECK((im.pixel(x + 3, y) & 0xFFFFFF) == 0x7a7a7a || (im.pixel(x + 3, y) & 0xFFFFFF) == 0x171717 || (im.pixel(x + 3, y) & 0xFFFFFF) == 0x0078d7, qPrintable(QStringLiteral("edit border is one crisp device pixel at scale %1").arg(s)));
    }
}

static void testMessageBoxAndIcons()
{
    QStyle *st = QApplication::style();
    for (auto sp : {QStyle::SP_MessageBoxInformation, QStyle::SP_MessageBoxWarning, QStyle::SP_MessageBoxCritical, QStyle::SP_MessageBoxQuestion}) {
        const QPixmap pm = st->standardIcon(sp).pixmap(32, 32);
        CHECK(!pm.isNull() && !pm.toImage().isNull(), "message box icon renders");
    }
    QMessageBox mb(QMessageBox::Warning, QStringLiteral("Title"), QStringLiteral("Text"), QMessageBox::Ok | QMessageBox::Cancel);
    mb.show(); settle(&mb);
    CHECK(mb.button(QMessageBox::Ok)->width() >= 75, "message box buttons are at least 75px");
    // Win layout puts OK before Cancel
    CHECK(mb.button(QMessageBox::Ok)->x() < mb.button(QMessageBox::Cancel)->x(), "Windows button order (OK left of Cancel)");
}

static void testViews()
{
    QTreeWidget t; t.setHeaderLabels({QStringLiteral("A"), QStringLiteral("B")});
    for (int i = 0; i < 5; ++i) new QTreeWidgetItem(&t, {QStringLiteral("row %1").arg(i), QStringLiteral("x")});
    t.resize(300, 200); t.show(); QApplication::setActiveWindow(&t); t.setFocus(); settle(&t);
    CHECK(t.header()->height() == 25, "list header height is 25");
    t.setCurrentItem(t.topLevelItem(1)); settle(&t);
    const QRect rr = t.visualItemRect(t.topLevelItem(1));
    QImage img = shot(t.viewport());
    // focused list: selection fill #cce8ff with #99d1ff border
    CHECK_PX(img, QPoint(rr.left() + 3, rr.top() + 3), "#cce8ff", "focused selection fill");
    CHECK_PX(img, QPoint(rr.left() + 3, rr.top()), "#99d1ff", "focused selection border");
    // the branch column of a selected row must use the same colour as the item (no desktop-palette blue)
    t.setRootIsDecorated(true);
    new QTreeWidgetItem(t.topLevelItem(1), {QStringLiteral("child"), QStringLiteral("y")});
    t.setCurrentItem(t.topLevelItem(1)); settle(&t);
    QImage img2 = shot(t.viewport());
    const QRect r2 = t.visualItemRect(t.topLevelItem(1));
    CHECK_PX(img2, QPoint(qMax(1, r2.left() - 12), r2.top() + 8), "#cce8ff", "selected row: branch column uses the selection colour");
    QLineEdit other; other.show(); QApplication::setActiveWindow(&other); other.setFocus(); settle(&t);
}

static void testConfig()
{
    const QString file = QDir::temp().filePath(QStringLiteral("w10style-test.conf"));
    QFile::remove(file);
    Win10::Config def = Win10::Config::load(file);
    CHECK(def.fontMode == QLatin1String("system"), "font mode defaults to the system font");
    Win10::Config c; c.buttonH = 14; c.buttonV = 6; c.all = 1; c.itemV = 3; c.fontMode = QStringLiteral("win10"); c.fontSize = 10.5;
    c.save(file);
    Win10::Config r = Win10::Config::load(file);
    CHECK(r.buttonH == 14 && r.buttonV == 6 && r.all == 1 && r.itemV == 3, "config round-trips");
    CHECK(r.fontMode == QLatin1String("win10") && qFuzzyCompare(r.fontSize, 10.5), "font config round-trips");
    CHECK(r.effective().buttonH == 15 && r.effective().buttonV == 7, "'all' is folded into per-control padding");
    // the padding really changes sizes
    qputenv("WIN10STYLE_CONFIG", file.toUtf8());
    Win10::Style custom(false);
    QPushButton b(QStringLiteral("Button")); b.setStyle(&custom);
    Win10::Config d2; d2.save(file);   // restore defaults for the others
    qunsetenv("WIN10STYLE_CONFIG");
    CHECK(b.sizeHint().height() >= 23 + 2 * 3 - 2 || b.sizeHint().height() >= 29, "custom button padding makes the button taller");
    QFile::remove(file);
}

static void testPluginLoads()
{
    const QStringList keys = QStyleFactory::keys();
    CHECK(keys.contains(QStringLiteral("windows10"), Qt::CaseInsensitive), "plugin 'windows10' is discoverable via QStyleFactory (set QT_PLUGIN_PATH to build/)");
    QStyle *s = QStyleFactory::create(QStringLiteral("windows10"));
    CHECK(s != nullptr, "QStyleFactory creates the style");
    delete s;
}

int main(int argc, char **argv)
{
    qputenv("WIN10STYLE_CONFIG", QByteArrayLiteral("/nonexistent/win10style-test.conf"));
    QApplication app(argc, argv);
    testConfig();
    testPluginLoads();
    {
        // default: the desktop's font (family AND size) must be left alone
        QFont sysFont(QStringLiteral("DejaVu Sans")); sysFont.setPointSizeF(13.5);
        QApplication::setFont(sysFont);
        app.setStyle(new Win10::Style(false));
        CHECK(QApplication::font().family() == sysFont.family() && qFuzzyCompare(QApplication::font().pointSizeF(), 13.5),
              "default config keeps the system font and size");
        // opt-in: Font/mode=win10 applies the configured point size
        Win10::Config c; c.fontMode = QStringLiteral("win10"); c.fontSize = 11.0;
        app.setStyle(new Win10::Style(false, c));
        CHECK(qFuzzyCompare(QApplication::font().pointSizeF(), 11.0), "Font/mode=win10 applies the configured size");
        // pin a known font so the exact-size assertions below don't depend on the machine's default
        QFont known(QStringLiteral("DejaVu Sans")); known.setPixelSize(12);
        QApplication::setFont(known);
    }
    app.setStyle(new Win10::Style);
    testButtonStates();
    testCheckAndRadio();
    testEdits();
    testScrollAndSlider();
    testMenu();
    testTabLabels();
    testScalingAndDpi();
    testMessageBoxAndIcons();
    testViews();
    // dark variant (global colour table, so keep this last)
    {
        app.setStyle(new Win10::Style(true));
        QWidget host; host.resize(300, 120);
        QPushButton btn(QStringLiteral("Button"), &host); btn.move(100, 50);
        host.show(); settle(&host);
        QTest::mouseMove(&host, QPoint(1, 1)); settle(&btn);
        QImage n = shot(&btn);
        CHECK_PX(n, QPoint(0, 0), "#6b6b6b", "dark: button border");
        CHECK_PX(n, QPoint(5, 5), "#333333", "dark: button fill");
        CHECK(QApplication::palette().color(QPalette::Window) == QColor(0x20, 0x20, 0x20), "dark: window colour is #202020");
        QLineEdit le(QStringLiteral("x")); le.show(); settle(&le);
        CHECK_PX(shot(&le), QPoint(5, 5), "#191919", "dark: edit background");
    }
    printf("\n%d passed, %d failed\n", g_pass, g_fail);
    return g_fail ? 1 : 0;
}
