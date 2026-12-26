#include "win10style.h"
#include "win10common.h"

namespace Win10 {

// ----------------------------------------------------------- shared bits --
void Style::drawFocusRect(const QStyleOption *o, QPainter *p) const
{
    if (!(o->state & State_KeyboardFocusChange))
        return;
    QRect r = o->rect;
    if (r.width() < 2 || r.height() < 2)
        return;
    p->save();
    p->setBrush(Qt::NoBrush);
    QPen pen(o->state & State_Selected && o->palette.color(QPalette::HighlightedText) == Qt::white
                 ? QColor(Qt::white) : QColor(Col::Text), 1, Qt::CustomDashLine);
    pen.setDashPattern({1, 1});
    pen.setCapStyle(Qt::FlatCap);
    p->setPen(pen);
    p->setRenderHint(QPainter::Antialiasing, false);
    p->drawRect(QRectF(r).adjusted(0.5, 0.5, -0.5, -0.5));
    p->restore();
}

void Style::drawPushButtonBevel(const QStyleOptionButton *o, QPainter *p, const QWidget *) const
{
    const bool isDefault = (o->features & QStyleOptionButton::DefaultButton) && (o->state & State_Enabled);
    const bool checked = o->state & State_On;
    St s = stateOf(o);
    QColor fill, border;
    buttonColors(s, fill, border);
    if (checked && s != St::Down && s != St::Off) {
        fill = Col::BtnDownFill;
        border = Col::BtnDownBorder;
    }
    if (isDefault && s == St::Normal)
        border = Col::Accent;
    if (o->features & QStyleOptionButton::Flat) {
        if (s == St::Normal && !checked)
            return;
    }
    drawBox(p, o->rect, fill, border);
    if (isDefault && s == St::Normal && o->rect.width() > 4 && o->rect.height() > 4)
        drawFrame(p, o->rect.adjusted(1, 1, -1, -1), Col::Accent);
}

void Style::drawToolButtonBevel(const QStyleOption *o, QPainter *p, const QWidget *) const
{
    const bool on = o->state & (State_On | State_Sunken);
    if (!(o->state & State_Enabled))
        return;
    if (o->state & State_Sunken)
        drawBox(p, o->rect, Col::TbDownFill, Col::TbDownBorder);
    else if (o->state & State_MouseOver)
        drawBox(p, o->rect, Col::TbHotFill, Col::TbHotBorder);
    else if (on)
        drawBox(p, o->rect, Col::TbDownFill, Col::TbDownBorder);
}

void Style::drawCheckIndicator(const QStyleOption *o, QPainter *p, bool radio) const
{
    const St s = stateOf(o);
    QColor border = Col::ChkBorder, fill = Col::Base;
    switch (s) {
    case St::Hot:  border = Col::ChkHot; break;
    case St::Down: border = Col::ChkDown; fill = Col::ChkDownFill; break;
    case St::Off:  border = Col::ChkOffBorder; fill = Col::Base; break;
    default: break;
    }
    const QColor mark = s == St::Off ? Col::ChkOffMark : Col::Text;
    const QRect r(o->rect.left() + (o->rect.width() - 13) / 2, o->rect.top() + (o->rect.height() - 13) / 2, 13, 13);

    if (!radio) {
        drawBox(p, r, fill, border);
        if (o->state & State_NoChange)
            fillSnapped(p, QRect(r.left() + 3, r.top() + 3, 7, 7), s == St::Off ? Col::ChkOffMark : Col::ChkDot);
        else if (o->state & State_On)
            drawGlyphCentered(p, r, Gl::check, mark);
        return;
    }

    p->save();
    p->setRenderHint(QPainter::Antialiasing, true);
    const qreal sc = deviceScale(p);
    // outline circle: device-aligned 13px diameter, 1px ring
    const QTransform dt = p->deviceTransform();
    QRectF dr = dt.mapRect(QRectF(r));
    dr = QRectF(std::round(dr.x()), std::round(dr.y()), std::round(dr.width()), std::round(dr.height()));
    bool ok = false;
    const QTransform inv = dt.inverted(&ok);
    QRectF lr = ok ? inv.mapRect(dr) : QRectF(r);
    const qreal bw = 1.0;
    p->setPen(QPen(border, bw));
    p->setBrush(fill);
    p->drawEllipse(lr.adjusted(bw / 2, bw / 2, -bw / 2, -bw / 2));
    if (o->state & State_On) {
        p->setPen(Qt::NoPen);
        p->setBrush(mark == Col::Text ? Col::ChkDot : mark);
        const qreal d = 7.0;
        p->drawEllipse(QRectF(lr.center().x() - d / 2, lr.center().y() - d / 2, d, d));
    }
    Q_UNUSED(sc)
    p->restore();
}

void Style::drawEditFrame(const QStyleOption *o, QPainter *p, const QWidget *w, bool fill) const
{
    QColor border = Col::EditBorder;
    QColor bg = o->palette.color(QPalette::Base);
    if (!(o->state & State_Enabled)) {
        border = Col::EditOffBorder;
        bg = Col::EditOffFill;
    } else if (o->state & State_HasFocus) {
        border = Col::EditFocus;
    } else if (o->state & State_MouseOver) {
        border = Col::EditHot;
    }
    if (fill)
        drawBox(p, o->rect, bg, border);
    else
        drawFrame(p, o->rect, border);
}

// ------------------------------------------------------------- primitives --
void Style::drawPrimitive(PrimitiveElement pe, const QStyleOption *o, QPainter *p, const QWidget *w) const
{
    switch (pe) {
    case PE_PanelButtonCommand:
        drawPushButtonBevel(qstyleoption_cast<const QStyleOptionButton *>(o) ? qstyleoption_cast<const QStyleOptionButton *>(o) : [&] {
            static thread_local QStyleOptionButton tmp;
            tmp = QStyleOptionButton();
            tmp.QStyleOption::operator=(*o);
            return &tmp;
        }(), p, w);
        return;
    case PE_PanelButtonTool:
    case PE_PanelButtonBevel:
        if (pe == PE_PanelButtonBevel) {
            QStyleOptionButton b;
            b.QStyleOption::operator=(*o);
            drawPushButtonBevel(&b, p, w);
        } else {
            drawToolButtonBevel(o, p, w);
        }
        return;
    case PE_FrameDefaultButton:
        return;
    case PE_FrameFocusRect:
        if (w && w->inherits("QComboBoxListView"))
            return;
        drawFocusRect(o, p);
        return;
    case PE_IndicatorCheckBox:
        drawCheckIndicator(o, p, false);
        return;
    case PE_IndicatorRadioButton:
        drawCheckIndicator(o, p, true);
        return;
    case PE_IndicatorItemViewItemCheck:
        drawCheckIndicator(o, p, false);
        return;

    case PE_PanelLineEdit: {
        if (w && w->parentWidget() && (qobject_cast<QAbstractSpinBox *>(w->parentWidget())
                                        || qobject_cast<QComboBox *>(w->parentWidget()))) {
            // embedded editor: the parent draws the frame, only fill
            fillSnapped(p, o->rect, o->palette.color(QPalette::Base));
            return;
        }
        const auto *f = qstyleoption_cast<const QStyleOptionFrame *>(o);
        if (f && f->lineWidth == 0) {
            fillSnapped(p, o->rect, o->palette.color(QPalette::Base));
            return;
        }
        drawEditFrame(o, p, w, true);
        return;
    }
    case PE_FrameLineEdit:
        drawEditFrame(o, p, w, false);
        return;

    case PE_Frame:
    case PE_FrameWindow: {
        if (pe == PE_FrameWindow) {
            drawFrame(p, o->rect, Col::Accent);
            return;
        }
        const auto *f = qstyleoption_cast<const QStyleOptionFrame *>(o);
        if (f && f->state & State_Sunken && !(w && qobject_cast<const QTextEdit *>(w)) && !isEditLike(w)) {
            drawFrame(p, o->rect, Col::ListBorder);
            return;
        }
        QColor c = (o->state & State_Enabled) ? Col::ListBorder : Col::EditOffBorder;
        if (w && w->inherits("QAbstractScrollArea"))
            drawFrame(p, o->rect, c);
        else
            drawFrame(p, o->rect, c);
        return;
    }
    case PE_FrameStatusBarItem:
        return;
    case PE_FrameMenu:
        drawFrame(p, o->rect, Col::MenuBorder);
        return;
    case PE_FrameGroupBox:
        drawFrame(p, o->rect, Col::GroupBorder);
        return;
    case PE_FrameTabWidget:
        drawBox(p, o->rect, Col::TabSelFill, Col::TabBorder);
        return;
    case PE_FrameTabBarBase:
        return;
    case PE_FrameDockWidget:
        drawFrame(p, o->rect, Col::TabBorder);
        return;
    case PE_FrameButtonTool:
    case PE_FrameButtonBevel:
    case PE_FrameLineEdit + 1000:
        return;

    case PE_PanelMenu:
        fillSnapped(p, o->rect, Col::MenuFill);
        return;
    case PE_PanelMenuBar:
        fillSnapped(p, o->rect, Col::MenuBarFill);
        return;
    case PE_PanelToolBar:
        fillSnapped(p, o->rect, o->palette.color(QPalette::Window));
        return;
    case PE_IndicatorToolBarHandle: {
        const QRect r = o->rect;
        const bool horiz = o->state & State_Horizontal;
        const QColor c(0xA0, 0xA0, 0xA0);
        if (horiz) {
            const int x = r.left() + (r.width() - 2) / 2;
            for (int y = r.top() + 4; y + 2 <= r.bottom() - 3; y += 4)
                fillSnapped(p, QRect(x, y, 2, 2), c);
        } else {
            const int y = r.top() + (r.height() - 2) / 2;
            for (int x = r.left() + 4; x + 2 <= r.right() - 3; x += 4)
                fillSnapped(p, QRect(x, y, 2, 2), c);
        }
        return;
    }
    case PE_IndicatorToolBarSeparator: {
        const QRect r = o->rect;
        if (o->state & State_Horizontal)
            fillSnapped(p, QRect(r.center().x(), r.top() + 3, 1, r.height() - 6), Col::TbSeparator);
        else
            fillSnapped(p, QRect(r.left() + 3, r.center().y(), r.width() - 6, 1), Col::TbSeparator);
        return;
    }
    case PE_PanelStatusBar:
        fillSnapped(p, o->rect, o->palette.color(QPalette::Window));
        return;
    case PE_PanelTipLabel:
        drawBox(p, o->rect, Col::TipFill, Col::TipBorder);
        return;
    case PE_PanelScrollAreaCorner:
        fillSnapped(p, o->rect, Col::SbTrack);
        return;

    case PE_IndicatorArrowUp:
    case PE_IndicatorArrowDown:
    case PE_IndicatorArrowLeft:
    case PE_IndicatorArrowRight: {
        const Glyph *g = pe == PE_IndicatorArrowUp ? &Gl::triUp : pe == PE_IndicatorArrowDown ? &Gl::triDown
                       : pe == PE_IndicatorArrowLeft ? &Gl::triLeft : &Gl::triRight;
        QColor c = o->palette.color((o->state & State_Enabled) ? QPalette::Active : QPalette::Disabled, QPalette::ButtonText);
        if (o->state & State_Selected && w && qobject_cast<const QMenu *>(w))
            c = o->palette.color(QPalette::Text);
        drawGlyphCentered(p, o->rect, *g, c);
        return;
    }
    case PE_IndicatorSpinUp:
    case PE_IndicatorSpinPlus:
        drawGlyphCentered(p, o->rect, Gl::sChevUp, (o->state & State_Enabled) ? Col::Text : Col::ChkOffMark);
        return;
    case PE_IndicatorSpinDown:
    case PE_IndicatorSpinMinus:
        drawGlyphCentered(p, o->rect, Gl::sChevDown, (o->state & State_Enabled) ? Col::Text : Col::ChkOffMark);
        return;
    case PE_IndicatorButtonDropDown:
        return;
    case PE_IndicatorHeaderArrow: {
        const auto *h = qstyleoption_cast<const QStyleOptionHeader *>(o);
        if (!h)
            return;
        if (h->sortIndicator == QStyleOptionHeader::SortUp)
            drawGlyphCentered(p, o->rect, Gl::sChevUp, Col::HdrArrow);
        else if (h->sortIndicator == QStyleOptionHeader::SortDown)
            drawGlyphCentered(p, o->rect, Gl::sChevDown, Col::HdrArrow);
        return;
    }
    case PE_IndicatorBranch: {
        const QRect r = o->rect;
        if (o->state & State_Children) {
            const bool open = o->state & State_Open;
            const bool hot = o->state & State_MouseOver;
            const Glyph &g = open ? Gl::treeOpen : Gl::treeClosed;
            QColor c = open ? Col::TreeOpen : Col::TreeClosed;
            if (hot) c = Col::Accent;
            // Explorer style: hollow triangle when closed, solid when open
            if (open) {
                drawGlyphCentered(p, r, g, c);
            } else {
                const QPoint tl(r.left() + (r.width() - g.w) / 2, r.top() + (r.height() - g.h) / 2);
                drawGlyph(p, tl, g, c);
            }
        }
        return;
    }
    case PE_IndicatorDockWidgetResizeHandle:
    case PE_IndicatorTabClose:
        if (pe == PE_IndicatorTabClose) {
            const QRect r = o->rect;
            const bool hot = o->state & State_MouseOver;
            if (hot) {
                fillSnapped(p, r, (o->state & State_Sunken) ? QColor(0xF1, 0x70, 0x7A) : Col::CloseHot);
            }
            p->save();
            p->setRenderHint(QPainter::Antialiasing, false);
            const QColor c = hot ? QColor(Qt::white) : Col::TabClose;
            const QRect g(r.center().x() - 4, r.center().y() - 4, 8, 8);
            for (int i = 0; i < 8; ++i) {
                fillSnapped(p, QRect(g.left() + i, g.top() + i, 1, 1), c);
                fillSnapped(p, QRect(g.right() - i, g.top() + i, 1, 1), c);
            }
            p->restore();
        }
        return;
    case PE_IndicatorMenuCheckMark:
        drawGlyphCentered(p, o->rect, Gl::check, (o->state & State_Enabled) ? Col::Text : Col::ChkOffMark);
        return;
    case PE_IndicatorColumnViewArrow:
        drawGlyphCentered(p, o->rect, Gl::chevRight, o->palette.color(QPalette::Text));
        return;

    case PE_PanelItemViewRow:    // full-row background (tree branch column etc.): same colours, no border
    case PE_PanelItemViewItem: {
        const bool rowOnly = pe == PE_PanelItemViewRow;
        const auto *v = qstyleoption_cast<const QStyleOptionViewItem *>(o);
        if (!v)
            break;
        const bool active = v->state & State_Active;
        const bool enabled = v->state & State_Enabled;
        if (v->backgroundBrush.style() != Qt::NoBrush) {
            p->save();
            p->setBrushOrigin(v->rect.topLeft());
            p->fillRect(v->rect, v->backgroundBrush);
            p->restore();
        } else if (v->features & QStyleOptionViewItem::Alternate) {
            fillSnapped(p, v->rect, v->palette.color(QPalette::AlternateBase));
        }
        if (!enabled) {
            return;
        }
        const bool sel = v->state & State_Selected;
        const bool hot = v->state & State_MouseOver;
        if (w && w->inherits("QComboBoxListView")) {
            // Win10 drop-down lists use the accent colour with white text
            if (sel || hot)
                fillSnapped(p, v->rect, Col::Accent);
            return;
        }
        if (sel || hot) {
            // Win32 lists: blue only while the list has focus in the active window, grey otherwise
            const QWidget *view = w;
            const bool live = (v->state & State_Active) && view
                              && (view->hasFocus() || (view->focusProxy() && view->focusProxy()->hasFocus()));
            QColor fill, border;
            if (sel && live) {
                fill = hot ? Col::ItemSelHot : Col::ItemSel;
                border = hot ? Col::ItemSelHotBorder : Col::ItemSelBorder;
            } else if (sel) {
                fill = border = Col::ItemInactive;
                if (hot) { fill = Col::ItemSelHot; border = Col::ItemSelHotBorder; }
            } else {
                fill = border = Col::ItemHot;
            }
            if (rowOnly)
                fillSnapped(p, v->rect, fill);
            else
                drawBox(p, v->rect, fill, border);
        }
        return;
    }
    case PE_Widget:
        return;
    default:
        break;
    }
    QCommonStyle::drawPrimitive(pe, o, p, w);
}

// --------------------------------------------------------------- controls --
void Style::drawMenuItem(const QStyleOptionMenuItem *o, QPainter *p, const QWidget *w) const
{
    const QRect r = o->rect;
    const bool enabled = o->state & State_Enabled;
    const bool sel = (o->state & State_Selected);
    const int gutter = m_cfg.menuGutter;
    Q_UNUSED(w)

    if (o->menuItemType == QStyleOptionMenuItem::Separator) {
        fillSnapped(p, r, Col::MenuFill);
        const int y = r.top() + r.height() / 2;
        fillSnapped(p, QRect(r.left() + gutter + 4, y, r.width() - gutter - 4 - 1, 1), Col::MenuSep);
        return;
    }
    fillSnapped(p, r, Col::MenuFill);
    if (sel)
        fillSnapped(p, r.adjusted(2, 0, -2, 0), enabled ? Col::MenuHot : Col::MenuHotOff);

    const QColor text = enabled ? Col::Text : Col::TextOff;

    // check / icon
    const QRect iconBox(r.left() + 2, r.top(), gutter - 2, r.height());
    if (o->checked) {
        if (!o->icon.isNull() && o->menuHasCheckableItems) {
            fillSnapped(p, QRect(iconBox.center().x() - 11, r.center().y() - 11, 22, 22), Col::MenuIconBox);
        }
        if (o->checkType == QStyleOptionMenuItem::Exclusive && o->icon.isNull()) {
            p->save();
            p->setRenderHint(QPainter::Antialiasing, true);
            p->setPen(Qt::NoPen);
            p->setBrush(text);
            p->drawEllipse(QRectF(iconBox.center().x() - 2.5, r.center().y() - 2.5, 6, 6));
            p->restore();
        } else if (o->icon.isNull()) {
            drawGlyphCentered(p, iconBox, Gl::check, text);
        }
    }
    if (!o->icon.isNull()) {
        const QIcon::Mode mode = !enabled ? QIcon::Disabled : (sel ? QIcon::Active : QIcon::Normal);
        const QPixmap pm = iconPx(o->icon, QSize(16, 16), p->device()->devicePixelRatioF(), mode,
                                          o->checked ? QIcon::On : QIcon::Off);
        const QSizeF ps = pxLogicalSize(pm);
        p->drawPixmap(QPointF(iconBox.center().x() - ps.width() / 2 + 0.5, r.center().y() - ps.height() / 2 + 0.5), pm);
    }

    // text + shortcut
    int tabIdx = o->text.indexOf(QLatin1Char('\t'));
    QString label = o->text, shortcut;
    if (tabIdx >= 0) {
        label = o->text.left(tabIdx);
        shortcut = o->text.mid(tabIdx + 1);
    }
    p->setPen(text);
    p->setFont(o->font);
    const int arrowW = 20;
    const int tx = r.left() + gutter + 4;
    const QRect tr(tx, r.top(), r.right() - tx - arrowW, r.height());
    const int flags = Qt::AlignVCenter | Qt::TextShowMnemonic | Qt::TextDontClip | Qt::TextSingleLine
                      | (styleHint(SH_UnderlineShortcut, o, w) ? 0 : Qt::TextHideMnemonic);
    p->drawText(tr, flags | Qt::AlignLeft, label);
    if (!shortcut.isEmpty()) {
        const QRect sr(r.left(), r.top(), r.width() - arrowW - 4, r.height());
        p->drawText(sr, Qt::AlignVCenter | Qt::AlignRight | Qt::TextSingleLine, shortcut);
    }
    if (o->menuItemType == QStyleOptionMenuItem::SubMenu) {
        const QRect ar(r.right() - arrowW + 2, r.top(), arrowW - 6, r.height());
        drawGlyphCentered(p, ar, Gl::chevRight, text);
    }
}

void Style::drawMenuBarItem(const QStyleOptionMenuItem *o, QPainter *p, const QWidget *w) const
{
    const bool enabled = o->state & State_Enabled;
    const bool sel = o->state & State_Selected;
    const bool down = o->state & State_Sunken;
    fillSnapped(p, o->rect, Col::MenuBarFill);
    if (sel && enabled)
        fillSnapped(p, o->rect, down ? Col::MenuBarDown : Col::MenuBarHot);
    int flags = Qt::AlignCenter | Qt::TextShowMnemonic | Qt::TextDontClip | Qt::TextSingleLine;
    if (!styleHint(SH_UnderlineShortcut, o, w))
        flags |= Qt::TextHideMnemonic;
    p->setPen(enabled ? Col::Text : Col::TextOff);
    p->setFont(o->font);
    p->drawText(o->rect, flags, o->text);
}

void Style::drawTabShape(const QStyleOptionTab *o, QPainter *p, const QWidget *) const
{
    const bool sel = o->state & State_Selected;
    const bool hot = (o->state & State_MouseOver) && (o->state & State_Enabled) && !sel;
    QColor fill = sel ? Col::TabSelFill : Col::TabFill;
    QColor border = Col::TabBorder;
    if (hot) { fill = Col::TabHotFill; border = Col::TabHotBorder; }

    QRect r = o->rect;
    // unselected tabs are 2px shorter and sit toward the pane; selected one grows by 2
    const int shrink = sel ? 0 : 2;
    using TS = QTabBar::Shape;
    const TS sh = o->shape;
    const bool north = sh == QTabBar::RoundedNorth || sh == QTabBar::TriangularNorth;
    const bool south = sh == QTabBar::RoundedSouth || sh == QTabBar::TriangularSouth;
    const bool west  = sh == QTabBar::RoundedWest  || sh == QTabBar::TriangularWest;
    QRect box = r;
    QRect open;           // strip along the edge touching the pane, repaint with pane colour
    if (north) {
        box.adjust(0, shrink, 0, 0);
        open = QRect(box.left() + 1, box.bottom(), box.width() - 2, 1);
    } else if (south) {
        box.adjust(0, 0, 0, -shrink);
        open = QRect(box.left() + 1, box.top(), box.width() - 2, 1);
    } else if (west) {
        box.adjust(shrink, 0, 0, 0);
        open = QRect(box.right(), box.top() + 1, 1, box.height() - 2);
    } else {
        box.adjust(0, 0, -shrink, 0);
        open = QRect(box.left(), box.top() + 1, 1, box.height() - 2);
    }
    // keep tabs touching: neighbours share a border pixel via overlap, no extra work
    drawBox(p, box, fill, border);
    if (sel)
        fillSnapped(p, open, Col::TabSelFill);
}

void Style::drawProgress(const QStyleOptionProgressBar *o, QPainter *p, const QWidget *, bool groove, bool contents) const
{
    const QRect r = o->rect;
    const bool vertical = !(o->state & State_Horizontal);
    if (groove)
        drawBox(p, r, Col::PbBack, Col::PbBorder);
    if (!contents)
        return;
    const QRect in = r.adjusted(1, 1, -1, -1);
    if (in.isEmpty())
        return;
    if (o->minimum == 0 && o->maximum == 0) {
        // marquee: a 30% block sliding across
        const qreal ph = marqueePhase();
        const int len = vertical ? in.height() : in.width();
        const int bw = qMax(12, len * 30 / 100);
        const int pos = int((len + bw) * ph) - bw;
        QRect b = vertical ? QRect(in.left(), in.bottom() + 1 - pos - bw, in.width(), bw)
                           : QRect(in.left() + pos, in.top(), bw, in.height());
        b = b.intersected(in);
        if (!b.isEmpty())
            fillSnapped(p, b, Col::PbFill);
        return;
    }
    const qint64 range = qint64(o->maximum) - o->minimum;
    if (range <= 0)
        return;
    const qreal frac = qBound<qreal>(0, qreal(o->progress - o->minimum) / range, 1);
    const int len = vertical ? in.height() : in.width();
    int fl = int(std::lround(len * frac));
    if (fl <= 0)
        return;
    QRect f;
    if (vertical)
        f = QRect(in.left(), in.bottom() + 1 - fl, in.width(), fl);
    else if (o->direction == Qt::RightToLeft || o->invertedAppearance)
        f = QRect(in.right() + 1 - fl, in.top(), fl, in.height());
    else
        f = QRect(in.left(), in.top(), fl, in.height());
    fillSnapped(p, f, Col::PbFill);
}

void Style::drawHeaderSection(const QStyleOptionHeader *o, QPainter *p, const QWidget *) const
{
    QColor fill = Col::HdrFill;
    if (o->state & State_Enabled) {
        if (o->state & State_Sunken)         fill = Col::HdrDown;
        else if (o->state & State_MouseOver) fill = Col::HdrHot;
    }
    fillSnapped(p, o->rect, fill);
    const QRect r = o->rect;
    if (o->orientation == Qt::Horizontal) {
        if (o->position != QStyleOptionHeader::End && o->position != QStyleOptionHeader::OnlyOneSection)
            fillSnapped(p, QRect(r.right(), r.top() + 4, 1, r.height() - 8), Col::HdrDivider);
        else
            fillSnapped(p, QRect(r.right(), r.top() + 4, 1, r.height() - 8), Col::HdrDivider);
        fillSnapped(p, QRect(r.left(), r.bottom(), r.width(), 1), Col::HdrDivider);
    } else {
        fillSnapped(p, QRect(r.right(), r.top(), 1, r.height()), Col::HdrDivider);
        fillSnapped(p, QRect(r.left() + 4, r.bottom(), r.width() - 8, 1), Col::HdrDivider);
    }
}

void Style::drawControl(ControlElement ce, const QStyleOption *o, QPainter *p, const QWidget *w) const
{
    switch (ce) {
    case CE_PushButton: {
        const auto *b = qstyleoption_cast<const QStyleOptionButton *>(o);
        if (!b)
            break;
        QStyleOptionButton bb = *b;
        proxy()->drawControl(CE_PushButtonBevel, &bb, p, w);
        QStyleOptionButton lbl = *b;
        lbl.rect = proxy()->subElementRect(SE_PushButtonContents, b, w);
        proxy()->drawControl(CE_PushButtonLabel, &lbl, p, w);
        if (b->state & State_HasFocus) {
            QStyleOptionFocusRect fr;
            fr.QStyleOption::operator=(*b);
            fr.rect = proxy()->subElementRect(SE_PushButtonFocusRect, b, w);
            proxy()->drawPrimitive(PE_FrameFocusRect, &fr, p, w);
        }
        return;
    }
    case CE_PushButtonBevel: {
        const auto *b = qstyleoption_cast<const QStyleOptionButton *>(o);
        if (!b)
            break;
        drawPushButtonBevel(b, p, w);
        if (b->features & QStyleOptionButton::HasMenu) {
            const QRect ar(b->rect.right() - 14, b->rect.top(), 12, b->rect.height());
            drawGlyphCentered(p, ar, Gl::chevDown, (b->state & State_Enabled) ? Col::Text : Col::ChkOffMark);
        }
        return;
    }
    case CE_PushButtonLabel: {
        const auto *b = qstyleoption_cast<const QStyleOptionButton *>(o);
        if (!b)
            break;
        QRect r = b->rect;
        if (b->features & QStyleOptionButton::HasMenu)
            r.setRight(r.right() - 12);
        const bool enabled = b->state & State_Enabled;
        const QColor tc = enabled ? b->palette.color(QPalette::ButtonText) : Col::BtnTextOff;
        int tf = Qt::AlignVCenter | Qt::TextShowMnemonic;
        if (!styleHint(SH_UnderlineShortcut, b, w))
            tf |= Qt::TextHideMnemonic;
        const bool hasIcon = !b->icon.isNull();
        const bool hasText = !b->text.isEmpty();
        int iconW = 0;
        QPixmap pm;
        if (hasIcon) {
            const QIcon::Mode m = enabled ? ((b->state & State_MouseOver) ? QIcon::Active : QIcon::Normal) : QIcon::Disabled;
            pm = iconPx(b->icon, b->iconSize, p->device()->devicePixelRatioF(), m, (b->state & State_On) ? QIcon::On : QIcon::Off);
            iconW = b->iconSize.width();
        }
        const int spacing = hasIcon && hasText ? 4 : 0;
        const int textW = hasText ? b->fontMetrics.size(Qt::TextShowMnemonic, b->text).width() : 0;
        int total = iconW + spacing + textW;
        int x = r.left() + (r.width() - total) / 2;
        if (!hasText)
            x = r.left() + (r.width() - iconW) / 2;
        if (hasIcon) {
            p->drawPixmap(QPoint(x, r.top() + (r.height() - b->iconSize.height()) / 2), pm);
            x += iconW + spacing;
        }
        if (hasText) {
            p->setPen(tc);
            p->drawText(QRect(x, r.top(), qMax(textW, r.right() + 1 - x), r.height()), tf | Qt::AlignLeft, b->text);
        }
        return;
    }
    case CE_CheckBox:
    case CE_RadioButton: {
        const auto *b = qstyleoption_cast<const QStyleOptionButton *>(o);
        if (!b)
            break;
        const bool radio = ce == CE_RadioButton;
        QStyleOptionButton ind = *b;
        ind.rect = proxy()->subElementRect(radio ? SE_RadioButtonIndicator : SE_CheckBoxIndicator, b, w);
        proxy()->drawPrimitive(radio ? PE_IndicatorRadioButton : PE_IndicatorCheckBox, &ind, p, w);
        QStyleOptionButton lbl = *b;
        lbl.rect = proxy()->subElementRect(radio ? SE_RadioButtonContents : SE_CheckBoxContents, b, w);
        proxy()->drawControl(radio ? CE_RadioButtonLabel : CE_CheckBoxLabel, &lbl, p, w);
        if (b->state & State_HasFocus) {
            QStyleOptionFocusRect fr;
            fr.QStyleOption::operator=(*b);
            fr.rect = proxy()->subElementRect(radio ? SE_RadioButtonFocusRect : SE_CheckBoxFocusRect, b, w);
            proxy()->drawPrimitive(PE_FrameFocusRect, &fr, p, w);
        }
        return;
    }
    case CE_CheckBoxLabel:
    case CE_RadioButtonLabel: {
        const auto *b = qstyleoption_cast<const QStyleOptionButton *>(o);
        if (!b)
            break;
        const bool enabled = b->state & State_Enabled;
        int tf = Qt::AlignVCenter | Qt::TextShowMnemonic | Qt::AlignLeft;
        if (!styleHint(SH_UnderlineShortcut, b, w))
            tf |= Qt::TextHideMnemonic;
        QRect r = b->rect;
        if (!b->icon.isNull()) {
            const QIcon::Mode m = enabled ? QIcon::Normal : QIcon::Disabled;
            const QPixmap pm = iconPx(b->icon, b->iconSize, p->device()->devicePixelRatioF(), m);
            p->drawPixmap(QPoint(r.left(), r.top() + (r.height() - b->iconSize.height()) / 2), pm);
            r.setLeft(r.left() + b->iconSize.width() + 4);
        }
        p->setPen(enabled ? b->palette.color(QPalette::WindowText) : Col::TextOff);
        p->drawText(r, tf, b->text);
        return;
    }
    case CE_MenuItem:
        if (const auto *m = qstyleoption_cast<const QStyleOptionMenuItem *>(o)) {
            drawMenuItem(m, p, w);
            return;
        }
        break;
    case CE_MenuBarItem:
        if (const auto *m = qstyleoption_cast<const QStyleOptionMenuItem *>(o)) {
            drawMenuBarItem(m, p, w);
            return;
        }
        break;
    case CE_MenuBarEmptyArea:
        fillSnapped(p, o->rect, Col::MenuBarFill);
        return;
    case CE_MenuScroller:
        fillSnapped(p, o->rect, Col::MenuFill);
        drawGlyphCentered(p, o->rect, (o->state & State_DownArrow) ? Gl::triDown : Gl::triUp, Col::Text);
        return;
    case CE_MenuTearoff:
        fillSnapped(p, o->rect, Col::MenuFill);
        return;
    case CE_MenuEmptyArea:
        fillSnapped(p, o->rect, Col::MenuFill);
        return;

    case CE_TabBarTab: {
        const auto *t = qstyleoption_cast<const QStyleOptionTab *>(o);
        if (!t)
            break;
        proxy()->drawControl(CE_TabBarTabShape, t, p, w);
        proxy()->drawControl(CE_TabBarTabLabel, t, p, w);
        return;
    }
    case CE_TabBarTabShape:
        if (const auto *t = qstyleoption_cast<const QStyleOptionTab *>(o)) {
            drawTabShape(t, p, w);
            return;
        }
        break;
    case CE_TabBarTabLabel: {
        const auto *t = qstyleoption_cast<const QStyleOptionTab *>(o);
        if (!t)
            break;
        QStyleOptionTab tab = *t;
        const bool sel = t->state & State_Selected;
        const bool north = t->shape == QTabBar::RoundedNorth || t->shape == QTabBar::TriangularNorth;
        const bool south = t->shape == QTabBar::RoundedSouth || t->shape == QTabBar::TriangularSouth;
        const bool west = t->shape == QTabBar::RoundedWest || t->shape == QTabBar::TriangularWest;
        const bool vertical = !(north || south);
        // span = everything the label may use. For horizontal tabs QCommonStyle's text rect already
        // excludes the icon and the close/left/right buttons, so the icon goes *left* of it.
        const QSize isz = t->icon.isNull() ? QSize(0, 0) : (t->iconSize.isValid() ? t->iconSize : QSize(16, 16));
        const int iconGap = isz.width() > 0 ? 4 : 0;
        QRect content;
        if (vertical) {
            content = t->rect.adjusted(0, m_cfg.tabH, 0, -m_cfg.tabH);
        } else {
            content = proxy()->subElementRect(SE_TabBarTabText, t, w);
            content.setLeft(content.left() - isz.width() - iconGap);
        }
        if (!sel) {
            // unselected tabs are drawn 2px toward the pane
            if (north) content.translate(0, 1);
            else if (south) content.translate(0, -1);
            else if (west) content.translate(1, 0);
            else content.translate(-1, 0);
        }
        p->save();
        if (vertical) {
            const QRect r = content;
            p->translate(r.center());
            p->rotate(west ? -90 : 90);
            content = QRect(-r.height() / 2, -r.width() / 2, r.height(), r.width());
        }
        int tf = Qt::AlignVCenter | Qt::AlignLeft | Qt::TextShowMnemonic | Qt::TextSingleLine;
        if (!styleHint(SH_UnderlineShortcut, t, w))
            tf |= Qt::TextHideMnemonic;
        // elide to the space that is really available, then centre icon + text as a group
        Qt::TextElideMode elide = Qt::ElideRight;
        if (const auto *tb = qobject_cast<const QTabBar *>(w))
            elide = tb->elideMode() == Qt::ElideNone ? Qt::ElideRight : tb->elideMode();
        const QString label = t->text;   // (mnemonics: '&' handled by drawText)
        const int avail = qMax(0, content.width() - isz.width() - iconGap);
        const QString shown = t->fontMetrics.elidedText(label, elide, avail, Qt::TextShowMnemonic);
        const int textW = t->fontMetrics.size(Qt::TextShowMnemonic, shown).width();
        const int groupW = isz.width() + iconGap + textW;
        int x = content.left() + qMax(0, (content.width() - groupW) / 2);
        if (!t->icon.isNull()) {
            const QIcon::Mode m = (t->state & State_Enabled) ? QIcon::Normal : QIcon::Disabled;
            const QPixmap pm = iconPx(t->icon, isz, p->device()->devicePixelRatioF(), m);
            p->drawPixmap(QPoint(x, content.center().y() - isz.height() / 2 + 1), pm);
            x += isz.width() + iconGap;
        }
        const QRect textRect(x, content.top(), qMax(textW, 0) + 1, content.height());
        p->setPen((t->state & State_Enabled) ? t->palette.color(QPalette::WindowText) : Col::TextOff);
        p->drawText(textRect, tf, shown);
        p->restore();
        if ((t->state & State_HasFocus) && sel) {
            QStyleOptionFocusRect fr;
            fr.QStyleOption::operator=(*t);
            fr.rect = proxy()->subElementRect(SE_TabBarTabText, t, w).adjusted(-1, -1, 1, 1);
            proxy()->drawPrimitive(PE_FrameFocusRect, &fr, p, w);
        }
        return;
    }
    case CE_TabBarTabLabel + 1000:
        break;
    case CE_ProgressBar: {
        const auto *pb = qstyleoption_cast<const QStyleOptionProgressBar *>(o);
        if (!pb)
            break;
        QStyleOptionProgressBar g = *pb;
        g.rect = proxy()->subElementRect(SE_ProgressBarGroove, pb, w);
        proxy()->drawControl(CE_ProgressBarGroove, &g, p, w);
        g.rect = proxy()->subElementRect(SE_ProgressBarContents, pb, w);
        proxy()->drawControl(CE_ProgressBarContents, &g, p, w);
        if (pb->textVisible) {
            g.rect = proxy()->subElementRect(SE_ProgressBarLabel, pb, w);
            proxy()->drawControl(CE_ProgressBarLabel, &g, p, w);
        }
        return;
    }
    case CE_ProgressBarGroove:
        if (const auto *pb = qstyleoption_cast<const QStyleOptionProgressBar *>(o)) {
            drawProgress(pb, p, w, true, false);
            return;
        }
        break;
    case CE_ProgressBarContents:
        if (const auto *pb = qstyleoption_cast<const QStyleOptionProgressBar *>(o)) {
            // contents rect == groove rect shrunk by 1; drawProgress expects the full groove
            QStyleOptionProgressBar full = *pb;
            full.rect = pb->rect.adjusted(-1, -1, 1, 1);
            drawProgress(&full, p, w, false, true);
            return;
        }
        break;
    case CE_ProgressBarLabel: {
        const auto *pb = qstyleoption_cast<const QStyleOptionProgressBar *>(o);
        if (!pb)
            break;
        p->setPen(Col::Text);
        p->drawText(pb->rect, Qt::AlignCenter, pb->text);
        return;
    }
    case CE_HeaderSection:
        if (const auto *h = qstyleoption_cast<const QStyleOptionHeader *>(o)) {
            drawHeaderSection(h, p, w);
            return;
        }
        break;
    case CE_HeaderLabel: {
        const auto *h = qstyleoption_cast<const QStyleOptionHeader *>(o);
        if (!h)
            break;
        QRect r = h->rect;
        if (!h->icon.isNull()) {
            const QPixmap pm = iconPx(h->icon, QSize(16, 16), p->device()->devicePixelRatioF(),
                                              (h->state & State_Enabled) ? QIcon::Normal : QIcon::Disabled);
            p->drawPixmap(QPoint(r.left(), r.center().y() - 8 + 1), pm);
            r.setLeft(r.left() + 20);
        }
        p->setPen(h->palette.color((h->state & State_Enabled) ? QPalette::Active : QPalette::Disabled, QPalette::ButtonText));
        p->drawText(r, h->textAlignment | Qt::AlignVCenter, h->text);
        return;
    }
    case CE_Header: {
        const auto *h = qstyleoption_cast<const QStyleOptionHeader *>(o);
        if (!h)
            break;
        QStyleOptionHeader s = *h;
        proxy()->drawControl(CE_HeaderSection, &s, p, w);
        QStyleOptionHeader l = *h;
        l.rect = proxy()->subElementRect(SE_HeaderLabel, h, w);
        proxy()->drawControl(CE_HeaderLabel, &l, p, w);
        if (h->sortIndicator != QStyleOptionHeader::None) {
            QStyleOptionHeader a = *h;
            a.rect = proxy()->subElementRect(SE_HeaderArrow, h, w);
            proxy()->drawPrimitive(PE_IndicatorHeaderArrow, &a, p, w);
        }
        return;
    }
    case CE_HeaderEmptyArea:
        fillSnapped(p, o->rect, Col::HdrFill);
        fillSnapped(p, QRect(o->rect.left(), o->rect.bottom(), o->rect.width(), 1), Col::HdrDivider);
        return;
    case CE_ShapedFrame: {
        const auto *f = qstyleoption_cast<const QStyleOptionFrame *>(o);
        if (!f)
            break;
        const int shape = f->frameShape;
        if (shape == QFrame::NoFrame)
            return;
        if (shape == QFrame::HLine || shape == QFrame::VLine) {
            const QColor c = Col::MenuSep;
            if (shape == QFrame::HLine)
                fillSnapped(p, QRect(o->rect.left(), o->rect.center().y(), o->rect.width(), 1), c);
            else
                fillSnapped(p, QRect(o->rect.center().x(), o->rect.top(), 1, o->rect.height()), c);
            return;
        }
        if (shape == QFrame::StyledPanel || shape == QFrame::Panel || shape == QFrame::WinPanel
            || shape == QFrame::Box) {
            if (w && (w->inherits("QAbstractScrollArea") || qobject_cast<const QTextEdit *>(w))) {
                const QColor c = (o->state & State_Enabled) ? Col::EditBorder : Col::EditOffBorder;
                const QWidget *scroll = w;
                if (scroll && (o->state & State_HasFocus) && qobject_cast<const QTextEdit *>(w))
                    drawFrame(p, o->rect, Col::EditFocus);
                else
                    drawFrame(p, o->rect, (qobject_cast<const QTextEdit *>(w) || qobject_cast<const QPlainTextEdit *>(w)) ? c : Col::ListBorder);
            } else if (f->lineWidth > 0) {
                drawFrame(p, o->rect, Col::ListBorder);
            }
            return;
        }
        if (shape == QFrame::Box || shape == QFrame::WinPanel)
            return;
        break;
    }
    case CE_RubberBand: {
        p->save();
        p->setPen(Qt::NoPen);
        QColor c = Col::Accent;
        c.setAlpha(64);
        p->fillRect(o->rect, c);
        c.setAlpha(255);
        p->restore();
        drawFrame(p, o->rect, Col::Accent);
        return;
    }
    case CE_Splitter:
    case CE_ToolBar:
        if (ce == CE_Splitter)
            return;
        fillSnapped(p, o->rect, o->palette.color(QPalette::Window));
        return;
    case CE_SizeGrip: {
        const QRect r = o->rect;
        const bool rtl = o->direction == Qt::RightToLeft;
        const int step = 4;
        for (int row = 0; row < 3; ++row)
            for (int col = 0; col <= row; ++col) {
                const int x = rtl ? r.left() + 2 + (2 - row + col) * step - 0 : r.right() - 2 - (row - col) * step - 1;
                const int y = r.bottom() - 2 - col * step - 1;
                (void)x;
                const int dx = rtl ? r.left() + 3 + (row - col) * step : r.right() - 4 - (row - col) * step;
                fillSnapped(p, QRect(dx, y, 2, 2), Col::Grip);
            }
        return;
    }
    case CE_ToolButtonLabel:
        break; // QCommonStyle handles label layout well enough; colours come from palette
    case CE_ToolBoxTab:
    case CE_ToolBoxTabShape: {
        const bool hot = o->state & State_MouseOver;
        const bool sel = o->state & State_Selected;
        drawBox(p, o->rect, sel ? Col::TbDownFill : (hot ? Col::TbHotFill : Col::BtnFill),
                sel ? Col::TbDownBorder : (hot ? Col::TbHotBorder : Col::BtnBorder));
        if (ce == CE_ToolBoxTab) {
            p->setPen(o->palette.color(QPalette::ButtonText));
            if (const auto *tb = qstyleoption_cast<const QStyleOptionToolBox *>(o))
                p->drawText(o->rect.adjusted(8, 0, -8, 0), Qt::AlignVCenter | Qt::TextShowMnemonic, tb->text);
        }
        return;
    }
    case CE_DockWidgetTitle: {
        const auto *d = qstyleoption_cast<const QStyleOptionDockWidget *>(o);
        if (!d)
            break;
        fillSnapped(p, d->rect, o->palette.color(QPalette::Window));
        const QRect tr = d->rect.adjusted(4, 0, -4, 0);
        p->setPen(o->palette.color(QPalette::WindowText));
        p->drawText(tr, Qt::AlignVCenter | Qt::AlignLeft | Qt::TextSingleLine,
                    d->fontMetrics.elidedText(d->title, Qt::ElideRight, tr.width() - 40));
        return;
    }
    case CE_ComboBoxLabel: {
        const auto *c = qstyleoption_cast<const QStyleOptionComboBox *>(o);
        if (!c)
            break;
        // QComboBox passes the full control rect here; the label itself must use
        // the edit-field subcontrol so the configured comboH inset is applied.
        QRect r = proxy()->subControlRect(CC_ComboBox, c, SC_ComboBoxEditField, w);
        if (!c->currentIcon.isNull()) {
            const QIcon::Mode m = (c->state & State_Enabled) ? QIcon::Normal : QIcon::Disabled;
            const QSize isz = c->iconSize.isValid() ? c->iconSize : QSize(16, 16);
            const QPixmap pm = iconPx(c->currentIcon, isz, p->device()->devicePixelRatioF(), m);
            p->drawPixmap(QPoint(r.left(), r.center().y() - isz.height() / 2 + 1), pm);
            r.setLeft(r.left() + isz.width() + 4);
        }
        p->setPen((c->state & State_Enabled) ? Col::Text : Col::BtnTextOff);
        p->drawText(r, Qt::AlignVCenter | Qt::AlignLeft | Qt::TextSingleLine,
                    c->fontMetrics.elidedText(c->currentText, Qt::ElideRight, r.width()));
        return;
    }
    case CE_ItemViewItem: {
        const auto *v = qstyleoption_cast<const QStyleOptionViewItem *>(o);
        if (!v)
            break;
        // selected text stays in the normal text colour on Win32 list controls
        QStyleOptionViewItem opt = *v;
        if (w && w->inherits("QComboBoxListView")) {
            if (opt.state & (State_Selected | State_MouseOver)) {
                opt.state |= State_Selected;
                opt.palette.setColor(QPalette::Text, Col::onAccent());
                opt.palette.setColor(QPalette::HighlightedText, Col::onAccent());
                opt.state &= ~State_HasFocus;
            }
            QCommonStyle::drawControl(ce, &opt, p, w);
            return;
        }
        for (QPalette::ColorGroup g : {QPalette::Active, QPalette::Inactive, QPalette::Disabled})
            opt.palette.setColor(g, QPalette::HighlightedText, opt.palette.color(g, QPalette::Text));
        QCommonStyle::drawControl(ce, &opt, p, w);
        return;
    }
    case CE_ScrollBarAddLine:
    case CE_ScrollBarSubLine:
    case CE_ScrollBarAddPage:
    case CE_ScrollBarSubPage:
    case CE_ScrollBarSlider:
    case CE_ScrollBarFirst:
    case CE_ScrollBarLast:
    default:
        break;
    }
    QCommonStyle::drawControl(ce, o, p, w);
}

} // namespace Win10

namespace Win10 {
bool Style::eventFilter(QObject *obj, QEvent *ev)
{
    if (ev->type() == QEvent::Paint) {
        if (auto *mb = qobject_cast<QMessageBox *>(obj)) {
            // Win32 MessageBox: white message area above a grey command strip
            QPainter p(mb);
            p.fillRect(mb->rect(), Col::MsgBody);
            if (auto *bb = mb->findChild<QDialogButtonBox *>()) {
                if (bb->isVisible()) {
                    const int top = bb->geometry().top() - 12;
                    p.fillRect(QRect(0, top, mb->width(), mb->height() - top), Col::MsgStrip);
                }
            }
        }
    }
    return QCommonStyle::eventFilter(obj, ev);
}
}
