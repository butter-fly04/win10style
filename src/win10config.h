// User configuration for the Windows 10 style.
// File: $WIN10STYLE_CONFIG, or ~/.config/win10style/win10style.conf  (INI format)
// Edit it by hand or with the win10style-settings tool. Read when an application starts.
#pragma once

#include <QDir>
#include <QSettings>
#include <QStandardPaths>
#include <QString>

namespace Win10 {

struct Config
{
    QString accent;                                    // "#RRGGBB" overrides the accent
    QString colorSource = QStringLiteral("auto");      // auto (follow KDE) | desktop | windows
    // ---- font ------------------------------------------------------------
    // "system" (default): leave the desktop's font and size alone.
    // "win10": use Segoe UI (or Selawik/Open Sans/Noto Sans if missing) at fontSize points.
    QString fontMode = QStringLiteral("system");
    QString fontFamily;         // empty = pick automatically
    double fontSize = 9.0;

    // ---- padding (logical px, per side unless noted) -----------------------
    int all = 0;                // extra px added to every control padding below
    int controlMinHeight = 23;  // minimum height of buttons / edits / combos / spin boxes
    int buttonMinWidth = 75;
    int buttonH = 8, buttonV = 2;
    int checkV = 1, checkSpacing = 5;
    int editH = 0, editV = 1;
    int comboH = 4, comboV = 1;
    int spinV = 1;
    int tabH = 8, tabV = 4;
    int menuV = 2, menuGutter = 28, menuRight = 8;
    int menuBarH = 8, menuBarV = 2;
    int headerH = 6, headerV = 2;
    int itemV = 0;              // extra vertical padding of list/tree/table rows
    int toolButton = 3;

    // ---- layout ----------------------------------------------------------
    int layoutMargin = 11, layoutSpacingH = 6, layoutSpacingV = 7;

    static QString path()
    {
        const QString env = qEnvironmentVariable("WIN10STYLE_CONFIG");
        if (!env.isEmpty())
            return env;
        return QStandardPaths::writableLocation(QStandardPaths::GenericConfigLocation)
               + QStringLiteral("/win10style/win10style.conf");
    }

    static Config load(const QString &file = path())
    {
        Config c;
        QSettings s(file, QSettings::IniFormat);
        auto i = [&](const char *key, int &v, int lo = -20, int hi = 100) {
            bool ok = false;
            const int x = s.value(QString::fromLatin1(key)).toString().toInt(&ok);
            if (ok)
                v = qBound(lo, x, hi);
        };
        c.fontMode = s.value(QStringLiteral("Font/mode"), c.fontMode).toString().toLower();
        c.fontFamily = s.value(QStringLiteral("Font/family"), c.fontFamily).toString();
        c.accent = s.value(QStringLiteral("Colors/accent")).toString();
        c.colorSource = s.value(QStringLiteral("Colors/source"), c.colorSource).toString().toLower();
        bool ok = false;
        const double fs = s.value(QStringLiteral("Font/size")).toString().toDouble(&ok);
        if (ok && fs >= 4 && fs <= 72)
            c.fontSize = fs;
        i("Padding/all", c.all, -4, 20);
        i("Padding/controlMinHeight", c.controlMinHeight, 0, 200);
        i("Padding/buttonMinWidth", c.buttonMinWidth, 0, 400);
        i("Padding/buttonH", c.buttonH); i("Padding/buttonV", c.buttonV);
        i("Padding/checkV", c.checkV); i("Padding/checkSpacing", c.checkSpacing, 0, 40);
        i("Padding/editH", c.editH); i("Padding/editV", c.editV);
        i("Padding/comboH", c.comboH); i("Padding/comboV", c.comboV);
        i("Padding/spinV", c.spinV);
        i("Padding/tabH", c.tabH); i("Padding/tabV", c.tabV);
        i("Padding/menuV", c.menuV); i("Padding/menuGutter", c.menuGutter, 16, 80); i("Padding/menuRight", c.menuRight, 0, 60);
        i("Padding/menuBarH", c.menuBarH); i("Padding/menuBarV", c.menuBarV);
        i("Padding/headerH", c.headerH); i("Padding/headerV", c.headerV);
        i("Padding/itemV", c.itemV, -2, 40);
        i("Padding/toolButton", c.toolButton, 0, 40);
        i("Layout/margin", c.layoutMargin, 0, 60);
        i("Layout/spacingH", c.layoutSpacingH, 0, 60);
        i("Layout/spacingV", c.layoutSpacingV, 0, 60);
        return c;
    }

    void save(const QString &file = path()) const
    {
        QDir().mkpath(QFileInfo(file).absolutePath());
        QSettings s(file, QSettings::IniFormat);
        s.setValue(QStringLiteral("Font/mode"), fontMode);
        s.setValue(QStringLiteral("Font/family"), fontFamily);
        s.setValue(QStringLiteral("Font/size"), fontSize);
        s.setValue(QStringLiteral("Colors/accent"), accent);
        s.setValue(QStringLiteral("Colors/source"), colorSource);
        auto w = [&](const char *k, int v) { s.setValue(QString::fromLatin1(k), v); };
        w("Padding/all", all); w("Padding/controlMinHeight", controlMinHeight); w("Padding/buttonMinWidth", buttonMinWidth);
        w("Padding/buttonH", buttonH); w("Padding/buttonV", buttonV);
        w("Padding/checkV", checkV); w("Padding/checkSpacing", checkSpacing);
        w("Padding/editH", editH); w("Padding/editV", editV);
        w("Padding/comboH", comboH); w("Padding/comboV", comboV); w("Padding/spinV", spinV);
        w("Padding/tabH", tabH); w("Padding/tabV", tabV);
        w("Padding/menuV", menuV); w("Padding/menuGutter", menuGutter); w("Padding/menuRight", menuRight);
        w("Padding/menuBarH", menuBarH); w("Padding/menuBarV", menuBarV);
        w("Padding/headerH", headerH); w("Padding/headerV", headerV);
        w("Padding/itemV", itemV); w("Padding/toolButton", toolButton);
        w("Layout/margin", layoutMargin); w("Layout/spacingH", layoutSpacingH); w("Layout/spacingV", layoutSpacingV);
        s.sync();
    }

    // the values the style actually uses: `all` folded into the per-control paddings
    Config effective() const
    {
        Config e = *this;
        for (int *v : {&e.buttonH, &e.buttonV, &e.checkV, &e.editH, &e.editV, &e.comboH, &e.comboV, &e.spinV, &e.tabH,
                       &e.tabV, &e.menuV, &e.menuBarH, &e.menuBarV, &e.headerH, &e.headerV})
            *v = qMax(0, *v + all);
        e.all = 0;
        return e;
    }
};

} // namespace Win10
