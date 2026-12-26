// Windows 10 (Win32 / comctl32 v6) widget style for Qt - shared helpers.
// All metrics are in logical pixels at 96 DPI; Qt scales them.
#pragma once

#include <QtWidgets>
#include <cmath>

namespace Win10 {

// Qt5/Qt6 compatible icon -> pixmap helpers (device-pixel-ratio aware)
inline QPixmap iconPx(const QIcon &ic, const QSize &sz, qreal dpr, QIcon::Mode m = QIcon::Normal, QIcon::State s = QIcon::Off)
{
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
    return ic.pixmap(sz, dpr, m, s);
#else
    QPixmap pm = ic.pixmap(QSize(qRound(sz.width() * dpr), qRound(sz.height() * dpr)), m, s);
    pm.setDevicePixelRatio(dpr);
    return pm;
#endif
}
inline QSizeF pxLogicalSize(const QPixmap &pm) { return QSizeF(pm.size()) / pm.devicePixelRatio(); }

// ---------------------------------------------------------------- colours --
// One table, two themes: X(name, light 0xRRGGBB, dark 0xRRGGBB).
// The light column is the Windows 10 look; the dark column is a Win10-"dark app mode"
// style variant chosen by eye (no reference available), tweak freely.
#define W10_COLORS(X) \
  X(Accent,        0x0078D7, 0x0078D7) \
  X(Text,          0x000000, 0xFFFFFF) \
  X(TextOff,       0x6D6D6D, 0x7A7A7A) \
  X(BtnTextOff,    0x838383, 0x7A7A7A) \
  X(Base,          0xFFFFFF, 0x191919) \
  X(AltBase,       0xF7F7F7, 0x232323) \
  X(Face,          0xF0F0F0, 0x202020) \
  X(BtnFill,       0xE1E1E1, 0x333333) \
  X(BtnBorder,     0xADADAD, 0x6B6B6B) \
  X(BtnHotFill,    0xE5F1FB, 0x404040) \
  X(BtnHotBorder,  0x0078D7, 0x0078D7) \
  X(BtnDownFill,   0xCCE4F7, 0x264F78) \
  X(BtnDownBorder, 0x005499, 0x4CA6F0) \
  X(BtnOffFill,    0xCCCCCC, 0x2A2A2A) \
  X(BtnOffBorder,  0xBFBFBF, 0x3A3A3A) \
  X(EditBorder,    0x7A7A7A, 0x6B6B6B) \
  X(EditHot,       0x171717, 0xBFBFBF) \
  X(EditFocus,     0x0078D7, 0x0078D7) \
  X(EditOffBorder, 0xCCCCCC, 0x3A3A3A) \
  X(EditOffFill,   0xF0F0F0, 0x262626) \
  X(ListBorder,    0x828790, 0x5A5A5A) \
  X(ChkBorder,     0x333333, 0xCCCCCC) \
  X(ChkHot,        0x0078D7, 0x4CA6F0) \
  X(ChkDown,       0x005499, 0x4CA6F0) \
  X(ChkDownFill,   0xCCE4F7, 0x264F78) \
  X(ChkOffBorder,  0xCCCCCC, 0x4A4A4A) \
  X(ChkOffMark,    0x838383, 0x7A7A7A) \
  X(ChkDot,        0x333333, 0xE6E6E6) \
  X(SbTrack,       0xF0F0F0, 0x171717) \
  X(SbThumb,       0xCDCDCD, 0x4D4D4D) \
  X(SbThumbHot,    0xA6A6A6, 0x7A7A7A) \
  X(SbThumbDown,   0x606060, 0x9E9E9E) \
  X(SbArrow,       0x606060, 0xA0A0A0) \
  X(SbBtnHot,      0xDADADA, 0x3A3A3A) \
  X(SbArrowHot,    0x000000, 0xFFFFFF) \
  X(SbBtnDown,     0x606060, 0x9E9E9E) \
  X(SbArrowDown,   0xFFFFFF, 0x000000) \
  X(SbArrowOff,    0xBFBFBF, 0x505050) \
  X(SlTrackFill,   0xE7EAEA, 0x3A3A3A) \
  X(SlTrackBorder, 0xD6D6D6, 0x4D4D4D) \
  X(SlThumb,       0x0078D7, 0x0078D7) \
  X(SlThumbHot,    0x171717, 0xFFFFFF) \
  X(SlThumbDown,   0xCCCCCC, 0x9E9E9E) \
  X(SlThumbOff,    0xCCCCCC, 0x4D4D4D) \
  X(SlTick,        0x808080, 0x8A8A8A) \
  X(TabFill,       0xF0F0F0, 0x1A1A1A) \
  X(TabBorder,     0xD9D9D9, 0x4A4A4A) \
  X(TabHotFill,    0xD9EBF9, 0x3A3A3A) \
  X(TabHotBorder,  0x0078D7, 0x0078D7) \
  X(TabSelFill,    0xFFFFFF, 0x2B2B2B) \
  X(TabClose,      0x404040, 0xBFBFBF) \
  X(MenuFill,      0xF2F2F2, 0x2B2B2B) \
  X(MenuBorder,    0xCCCCCC, 0x454545) \
  X(MenuHot,       0x91C9F7, 0x414141) \
  X(MenuHotOff,    0xE6E6E6, 0x333333) \
  X(MenuSep,       0xD7D7D7, 0x484848) \
  X(MenuIconBox,   0xC4E1F9, 0x4A5A6A) \
  X(MenuBarFill,   0xFFFFFF, 0x202020) \
  X(MenuBarHot,    0xE5F3FF, 0x3D3D3D) \
  X(MenuBarDown,   0x91C9F7, 0x545454) \
  X(TipFill,       0xFFFFFF, 0x2B2B2B) \
  X(TipBorder,     0x767676, 0x767676) \
  X(TipText,       0x575757, 0xF0F0F0) \
  X(PbFill,        0x06B025, 0x06B025) \
  X(PbBack,        0xE6E6E6, 0x2B2B2B) \
  X(PbBorder,      0xBCBCBC, 0x4A4A4A) \
  X(GroupBorder,   0xDCDCDC, 0x4A4A4A) \
  X(HdrFill,       0xFFFFFF, 0x191919) \
  X(HdrHot,        0xD9EBF9, 0x2D2D2D) \
  X(HdrDown,       0xBCDCF4, 0x404040) \
  X(HdrDivider,    0xE5E5E5, 0x3A3A3A) \
  X(HdrArrow,      0x808080, 0xB0B0B0) \
  X(TbHotFill,     0xE5F3FF, 0x3D3D3D) \
  X(TbHotBorder,   0x99D1FF, 0x5A5A5A) \
  X(TbDownFill,    0xCCE8FF, 0x4A4A4A) \
  X(TbDownBorder,  0x66B5FF, 0x6A6A6A) \
  X(TbSeparator,   0xA0A0A0, 0x5A5A5A) \
  X(Grip,          0xA0A0A0, 0x6A6A6A) \
  X(TreeClosed,    0x8C8C8C, 0x9A9A9A) \
  X(TreeOpen,      0x404040, 0xE0E0E0) \
  X(CloseHot,      0xE81123, 0xE81123) \
  X(ItemSel,       0xCCE8FF, 0x264F78) \
  X(ItemSelBorder, 0x99D1FF, 0x3A86C9) \
  X(ItemSelHot,    0xBDE0FF, 0x2F5F8F) \
  X(ItemSelHotBorder, 0x99D1FF, 0x4A96D9) \
  X(ItemInactive,  0xD9D9D9, 0x3A3A3A) \
  X(ItemHot,       0xE5F3FF, 0x2D2D2D) \
  X(MsgBody,       0xFFFFFF, 0x2B2B2B) \
  X(MsgStrip,      0xF0F0F0, 0x202020) \
  X(TitleInactive, 0xEBEBEB, 0x2B2B2B) \
  X(TitleTextOff,  0x999999, 0x777777) \
  X(GridLine,      0xF0F0F0, 0x2D2D2D) \
  X(Link,          0x0066CC, 0x4CA6F0) \
  X(LinkVisited,   0x660099, 0xB48CE0)

namespace Col {
#define X(n, l, d) inline QColor n{QRgb(l)};
W10_COLORS(X)
#undef X
inline bool dark = false;
inline void setDark(bool d)
{
    dark = d;
#define X(n, l, dk) n = QColor(QRgb(d ? dk : l));
    W10_COLORS(X)
#undef X
}
}

// ----------------------------------------------- following a desktop palette --
// The table above stays the reference. A colour scheme or accent only shifts it, so with the
// stock Windows 10 colours every value is unchanged.
namespace Col {
inline const QRgb stockAccent = 0xFF0078D7;

// Re-colour one of the Windows blues for the current accent (same lightness; greys stay grey).
inline QColor tint(const QColor &c)
{
    const QColor stock(stockAccent);
    if (Accent.rgb() == stockAccent || c.hslSaturation() == 0)
        return c;
    if (c.rgb() == stockAccent)
        return Accent;
    const int hue = Accent.hslHue() < 0 ? 0 : (c.hslHue() + Accent.hslHue() - stock.hslHue() + 360) % 360;
    const qreal sat = qBound(0.0, double(c.hslSaturationF() * Accent.hslSaturationF() / stock.hslSaturationF()), 1.0);
    return QColor::fromHslF(hue / 360.0, sat, c.lightnessF());
}

// Text on an accent fill: white as in Windows, black only where white would be hard to read.
inline QColor onAccent()
{
    auto lin = [](double v) { return v <= 0.04045 ? v / 12.92 : std::pow((v + 0.055) / 1.055, 2.4); };
    const double l = 0.2126 * lin(Accent.redF()) + 0.7152 * lin(Accent.greenF()) + 0.0722 * lin(Accent.blueF());
    return l > 0.30 ? QColor(Qt::black) : QColor(Qt::white);
}

// c moved by the difference between a scheme colour and the stock colour it replaces
inline QColor shift(const QColor &c, const QColor &now, const QColor &stock)
{
    auto ch = [](int v, int n, int s) { return qBound(0, v + n - s, 255); };
    return QColor(ch(c.red(), now.red(), stock.red()), ch(c.green(), now.green(), stock.green()),
                  ch(c.blue(), now.blue(), stock.blue()));
}

// desktop: palette to follow, or nullptr for the built-in colours (then `d` picks light/dark)
inline void apply(bool d, const QPalette *desktop, const QColor &accentOverride)
{
    auto get = [desktop](QPalette::ColorRole r) { return desktop->color(QPalette::Active, r); };
    setDark(desktop ? get(QPalette::Window).lightness() < 128 : d);
    if (desktop) {
        const QColor face = Face, base = Base;
        for (QColor *c : {&BtnBorder, &BtnOffFill, &BtnOffBorder, &EditOffBorder, &EditOffFill, &SbTrack, &TabFill,
                          &TabBorder, &MenuFill, &MenuBorder, &MenuSep, &PbBack, &PbBorder, &GroupBorder, &MsgStrip,
                          &TitleInactive})
            *c = shift(*c, get(QPalette::Window), face);
        for (QColor *c : {&TabSelFill, &MenuBarFill, &HdrFill, &HdrDivider, &MsgBody, &GridLine})
            *c = shift(*c, get(QPalette::Base), base);
        Face = get(QPalette::Window);
        Base = get(QPalette::Base);
        AltBase = get(QPalette::AlternateBase);
        BtnFill = get(QPalette::Button);
        Text = get(QPalette::WindowText);
        Link = get(QPalette::Link);
        LinkVisited = get(QPalette::LinkVisited);
        TipFill = get(QPalette::ToolTipBase);
        Accent = get(QPalette::Highlight);
    }
    if (accentOverride.isValid())
        Accent = accentOverride;
    for (QColor *c : {&BtnHotFill, &BtnHotBorder, &BtnDownFill, &BtnDownBorder, &EditFocus, &ChkHot, &ChkDown,
                      &ChkDownFill, &SlThumb, &TabHotFill, &TabHotBorder, &MenuHot, &MenuIconBox, &MenuBarHot,
                      &MenuBarDown, &HdrHot, &HdrDown, &TbHotFill, &TbHotBorder, &TbDownFill, &TbDownBorder,
                      &ItemSel, &ItemSelBorder, &ItemSelHot, &ItemSelHotBorder, &ItemHot})
        *c = tint(*c);
}
}

// ------------------------------------------------------- pixel snapping ----
inline qreal deviceScale(const QPainter *p)
{
    const QTransform t = p->deviceTransform();
    return std::hypot(t.m11(), t.m12());
}

// Fill a rectangle so that every edge lies exactly on a device pixel.
inline void fillSnapped(QPainter *p, const QRectF &r, const QColor &c)
{
    if (r.isEmpty() || !c.alpha())
        return;
    const QTransform dt = p->deviceTransform();
    if (dt.type() > QTransform::TxScale && dt.type() != QTransform::TxRotate) {
        p->fillRect(r, c);
        return;
    }
    const QRectF d = dt.mapRect(r);
    qreal l = std::round(d.left()), t = std::round(d.top());
    qreal rr = std::round(d.right()), b = std::round(d.bottom());
    if (rr <= l) rr = l + 1;
    if (b <= t) b = t + 1;
    bool ok = false;
    const QTransform inv = dt.inverted(&ok);
    if (!ok) {
        p->fillRect(r, c);
        return;
    }
    p->save();
    p->setRenderHint(QPainter::Antialiasing, false);
    p->setPen(Qt::NoPen);
    p->fillRect(inv.mapRect(QRectF(QPointF(l, t), QPointF(rr, b))), c);
    p->restore();
}

// 1px (logical) rectangular border drawn inside r.
inline void drawFrame(QPainter *p, const QRect &r, const QColor &c, int w = 1)
{
    if (r.width() < 2 * w || r.height() < 2 * w) {
        fillSnapped(p, r, c);
        return;
    }
    fillSnapped(p, QRect(r.left(), r.top(), r.width(), w), c);
    fillSnapped(p, QRect(r.left(), r.bottom() + 1 - w, r.width(), w), c);
    fillSnapped(p, QRect(r.left(), r.top() + w, w, r.height() - 2 * w), c);
    fillSnapped(p, QRect(r.right() + 1 - w, r.top() + w, w, r.height() - 2 * w), c);
}

inline void drawBox(QPainter *p, const QRect &r, const QColor &fill, const QColor &border, int w = 1)
{
    fillSnapped(p, r, border);
    if (r.width() > 2 * w && r.height() > 2 * w)
        fillSnapped(p, r.adjusted(w, w, -w, -w), fill);
}

// ----------------------------------------------------------------- glyphs --
// Pixel-art glyphs, '#' = ink.  Drawn run-by-run on the device pixel grid so
// they stay crisp at 100%/200% and scaled smoothly at fractional factors.
struct Glyph { int w, h; const char *const *rows; };

namespace Gl {
inline const char *const checkRows[]   = {"........#", ".......##", "......##.", "#....##..", "##..##...", ".####....", "..##....."};
inline const Glyph check               = {9, 7, checkRows};

inline const char *const chevDownRows[] = {"#.....#", ".#...#.", "..#.#..", "...#..."};
inline const Glyph chevDown             = {7, 4, chevDownRows};
inline const char *const chevUpRows[]   = {"...#...", "..#.#..", ".#...#.", "#.....#"};
inline const Glyph chevUp               = {7, 4, chevUpRows};
inline const char *const chevRightRows[] = {"#...", ".#..", "..#.", "...#", "..#.", ".#..", "#..."};
inline const Glyph chevRight             = {4, 7, chevRightRows};
inline const char *const chevLeftRows[]  = {"...#", "..#.", ".#..", "#...", ".#..", "..#.", "...#"};
inline const Glyph chevLeft              = {4, 7, chevLeftRows};

inline const char *const sChevDownRows[] = {"#...#", ".#.#.", "..#.."};
inline const Glyph sChevDown             = {5, 3, sChevDownRows};
inline const char *const sChevUpRows[]   = {"..#..", ".#.#.", "#...#"};
inline const Glyph sChevUp               = {5, 3, sChevUpRows};

inline const char *const triUpRows[]    = {"...#...", "..###..", ".#####.", "#######"};
inline const Glyph triUp                = {7, 4, triUpRows};
inline const char *const triDownRows[]  = {"#######", ".#####.", "..###..", "...#..."};
inline const Glyph triDown              = {7, 4, triDownRows};
inline const char *const triLeftRows[]  = {"...#", "..##", ".###", "####", ".###", "..##", "...#"};
inline const Glyph triLeft              = {4, 7, triLeftRows};
inline const char *const triRightRows[] = {"#...", "##..", "###.", "####", "###.", "##..", "#..."};
inline const Glyph triRight             = {4, 7, triRightRows};

inline const char *const sTriUpRows[]    = {"..#..", ".###.", "#####"};
inline const Glyph sTriUp                = {5, 3, sTriUpRows};
inline const char *const sTriDownRows[]  = {"#####", ".###.", "..#.."};
inline const Glyph sTriDown              = {5, 3, sTriDownRows};
inline const char *const sTriLeftRows[]  = {"..#", ".##", "###", ".##", "..#"};
inline const Glyph sTriLeft              = {3, 5, sTriLeftRows};
inline const char *const sTriRightRows[] = {"#..", "##.", "###", "##.", "#.."};
inline const Glyph sTriRight             = {3, 5, sTriRightRows};

inline const char *const treeClosedRows[] = {"#....", "##...", "#.#..", "#..#.", "#...#", "#..#.", "#.#..", "##...", "#...."};
inline const Glyph treeClosed             = {5, 9, treeClosedRows};
inline const char *const treeOpenRows[]   = {"....#", "...##", "..###", ".####", "#####"};
inline const Glyph treeOpen               = {5, 5, treeOpenRows};
}

inline void drawGlyph(QPainter *p, const QPoint &topLeft, const Glyph &g, const QColor &c)
{
    const qreal s = deviceScale(p);
    const bool integral = s >= 1.0 && std::abs(s - std::round(s)) < 0.01;
    if (integral || s < 1.0) {
        for (int y = 0; y < g.h; ++y) {
            const char *row = g.rows[y];
            int x = 0;
            while (x < g.w) {
                if (row[x] != '#') { ++x; continue; }
                int e = x;
                while (e < g.w && row[e] == '#') ++e;
                fillSnapped(p, QRect(topLeft.x() + x, topLeft.y() + y, e - x, 1), c);
                x = e;
            }
        }
        return;
    }
    // fractional scale: render at device size with smooth filtering, cached
    const int dw = std::max(1, int(std::lround(g.w * s)));
    const int dh = std::max(1, int(std::lround(g.h * s)));
    const QString key = QStringLiteral("w10g%1:%2:%3x%4").arg(quintptr(g.rows)).arg(c.rgba(), 0, 16).arg(dw).arg(dh);
    QPixmap pm;
    if (!QPixmapCache::find(key, &pm)) {
        QImage src(g.w, g.h, QImage::Format_ARGB32_Premultiplied);
        src.fill(Qt::transparent);
        for (int y = 0; y < g.h; ++y)
            for (int x = 0; x < g.w; ++x)
                if (g.rows[y][x] == '#')
                    src.setPixelColor(x, y, c);
        QImage big = src.scaled(dw, dh, Qt::IgnoreAspectRatio, Qt::SmoothTransformation);
        pm = QPixmap::fromImage(big);
        QPixmapCache::insert(key, pm);
    }
    // place the pixmap on the device pixel grid
    const QTransform dt = p->deviceTransform();
    bool ok = false;
    const QTransform inv = dt.inverted(&ok);
    QPointF at(topLeft);
    if (ok) {
        const QPointF dev = dt.map(QPointF(topLeft));
        at = inv.map(QPointF(std::round(dev.x()), std::round(dev.y())));
    }
    pm.setDevicePixelRatio(s);
    p->drawPixmap(at, pm);
}

inline QSize glyphSize(const Glyph &g) { return QSize(g.w, g.h); }

// Glyph centred in a rect.
inline void drawGlyphCentered(QPainter *p, const QRect &r, const Glyph &g, const QColor &c)
{
    drawGlyph(p, QPoint(r.left() + (r.width() - g.w) / 2, r.top() + (r.height() - g.h) / 2), g, c);
}

// ---------------------------------------------------------- state helpers --
enum class St { Normal, Hot, Down, Off };

inline St stateOf(const QStyleOption *o)
{
    if (!(o->state & QStyle::State_Enabled)) return St::Off;
    if (o->state & QStyle::State_Sunken)     return St::Down;
    if (o->state & QStyle::State_MouseOver)  return St::Hot;
    return St::Normal;
}

inline void buttonColors(St s, QColor &fill, QColor &border)
{
    switch (s) {
    case St::Hot:  fill = Col::BtnHotFill;  border = Col::BtnHotBorder;  break;
    case St::Down: fill = Col::BtnDownFill; border = Col::BtnDownBorder; break;
    case St::Off:  fill = Col::BtnOffFill;  border = Col::BtnOffBorder;  break;
    default:       fill = Col::BtnFill;     border = Col::BtnBorder;     break;
    }
}

} // namespace Win10
