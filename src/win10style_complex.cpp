#include "win10style.h"
#include "win10common.h"

namespace Win10 {

// ------------------------------------------------------------ scroll bar --
void Style::drawScrollBar(const QStyleOptionSlider *o, QPainter *p, const QWidget *w) const
{
    const bool horiz = o->orientation == Qt::Horizontal;
    const bool enabled = o->state & State_Enabled;
    const bool pressed = o->state & State_Sunken;
    const QRect sub = proxy()->subControlRect(CC_ScrollBar, o, SC_ScrollBarSubLine, w);
    const QRect add = proxy()->subControlRect(CC_ScrollBar, o, SC_ScrollBarAddLine, w);
    const QRect slider = proxy()->subControlRect(CC_ScrollBar, o, SC_ScrollBarSlider, w);

    fillSnapped(p, o->rect, Col::SbTrack);

    auto button = [&](const QRect &r, SubControl sc, const Glyph &g) {
        if (r.isEmpty())
            return;
        const bool active = o->activeSubControls & sc;
        QColor arrow = Col::SbArrow;
        if (!enabled) {
            arrow = Col::SbArrowOff;
        } else if (active && pressed) {
            fillSnapped(p, r, Col::SbBtnDown);
            arrow = Col::SbArrowDown;
        } else if (active) {
            fillSnapped(p, r, Col::SbBtnHot);
            arrow = Col::SbArrowHot;
        }
        drawGlyphCentered(p, r, g, arrow);
    };
    if (horiz) {
        const bool rtl = o->direction == Qt::RightToLeft;
        button(sub, SC_ScrollBarSubLine, rtl ? Gl::sTriRight : Gl::sTriLeft);
        button(add, SC_ScrollBarAddLine, rtl ? Gl::sTriLeft : Gl::sTriRight);
    } else {
        button(sub, SC_ScrollBarSubLine, Gl::sTriUp);
        button(add, SC_ScrollBarAddLine, Gl::sTriDown);
    }

    // pressed page area (track click) is not highlighted on Windows 10
    if (!enabled || slider.isEmpty() || o->maximum == o->minimum)
        return;
    QColor tc = Col::SbThumb;
    if ((o->activeSubControls & SC_ScrollBarSlider) && pressed)
        tc = Col::SbThumbDown;
    else if (o->activeSubControls & SC_ScrollBarSlider)
        tc = Col::SbThumbHot;
    // thumb is inset on the cross axis
    const QRect thumb = horiz ? slider.adjusted(0, 2, 0, -2) : slider.adjusted(2, 0, -2, 0);
    fillSnapped(p, thumb, tc);
}

// ---------------------------------------------------------------- slider --
void Style::drawSlider(const QStyleOptionSlider *o, QPainter *p, const QWidget *w) const
{
    const bool horiz = o->orientation == Qt::Horizontal;
    const bool enabled = o->state & State_Enabled;
    const QRect handle = proxy()->subControlRect(CC_Slider, o, SC_SliderHandle, w);
    QRect groove = proxy()->subControlRect(CC_Slider, o, SC_SliderGroove, w);

    if (o->subControls & SC_SliderGroove) {
        QRect g = horiz ? QRect(groove.left(), handle.center().y() - 1, groove.width(), 4)
                        : QRect(handle.center().x() - 1, groove.top(), 4, groove.height());
        drawBox(p, g, Col::SlTrackFill, Col::SlTrackBorder);
    }

    if (o->subControls & SC_SliderTickmarks) {
        const int interval = o->tickInterval;
        if (interval > 0 && o->tickPosition != QSlider::NoTicks) {
            const int len = proxy()->pixelMetric(PM_SliderLength, o, w);
            const int avail = (horiz ? groove.width() : groove.height()) - len;
            const int range = o->maximum - o->minimum;
            for (int v = o->minimum; v <= o->maximum; v += interval) {
                int pos = QStyle::sliderPositionFromValue(o->minimum, o->maximum, v, avail, o->upsideDown) + len / 2;
                if (range == 0)
                    pos = len / 2;
                if (horiz) {
                    const int x = groove.left() + pos;
                    if (o->tickPosition & QSlider::TicksAbove)
                        fillSnapped(p, QRect(x, handle.top() - 5, 1, 3), Col::SlTick);
                    if (o->tickPosition & QSlider::TicksBelow)
                        fillSnapped(p, QRect(x, handle.bottom() + 3, 1, 3), Col::SlTick);
                } else {
                    const int y = groove.top() + pos;
                    if (o->tickPosition & QSlider::TicksAbove)
                        fillSnapped(p, QRect(handle.left() - 5, y, 3, 1), Col::SlTick);
                    if (o->tickPosition & QSlider::TicksBelow)
                        fillSnapped(p, QRect(handle.right() + 3, y, 3, 1), Col::SlTick);
                }
                if (interval <= 0)
                    break;
            }
        }
    }

    if (o->subControls & SC_SliderHandle) {
        QColor c = Col::SlThumb;
        if (!enabled)
            c = Col::SlThumbOff;
        else if ((o->activeSubControls & SC_SliderHandle) && (o->state & State_Sunken))
            c = Col::SlThumbDown;
        else if (o->activeSubControls & SC_SliderHandle)
            c = Col::SlThumbHot;

        const QSlider::TickPosition tp = o->tickPosition;
        if (tp == QSlider::NoTicks || tp == QSlider::TicksBothSides) {
            fillSnapped(p, horiz ? QRect(handle.left(), handle.top() + 1, 11, 19)
                                 : QRect(handle.left() + 1, handle.top(), 19, 11), c);
        } else {
            // pentagon pointing at the ticks
            const bool below = tp & QSlider::TicksBelow;
            QPolygonF poly;
            if (horiz) {
                const qreal l = handle.left(), r = l + 11, cy = handle.center().y();
                const qreal t = cy - 9, b = cy + 10;
                if (below)
                    poly << QPointF(l, t) << QPointF(r, t) << QPointF(r, b - 5.5) << QPointF(l + 5.5, b) << QPointF(l, b - 5.5);
                else
                    poly << QPointF(l, t + 5.5) << QPointF(l + 5.5, t) << QPointF(r, t + 5.5) << QPointF(r, b) << QPointF(l, b);
            } else {
                const qreal t = handle.top(), b = t + 11, cx = handle.center().x();
                const qreal l = cx - 9, r = cx + 10;
                if (below) // ticks on the right in a vertical slider
                    poly << QPointF(l, t) << QPointF(r - 5.5, t) << QPointF(r, t + 5.5) << QPointF(r - 5.5, b) << QPointF(l, b);
                else
                    poly << QPointF(l + 5.5, t) << QPointF(r, t) << QPointF(r, b) << QPointF(l + 5.5, b) << QPointF(l, t + 5.5);
            }
            p->save();
            p->setRenderHint(QPainter::Antialiasing, true);
            p->setPen(Qt::NoPen);
            p->setBrush(c);
            p->drawPolygon(poly);
            p->restore();
        }
    }

    if (o->state & State_HasFocus && o->state & State_KeyboardFocusChange) {
        QStyleOptionFocusRect fr;
        fr.QStyleOption::operator=(*o);
        fr.rect = o->rect;
        proxy()->drawPrimitive(PE_FrameFocusRect, &fr, p, w);
    }
}

// -------------------------------------------------------------- combo box --
void Style::drawComboBox(const QStyleOptionComboBox *o, QPainter *p, const QWidget *w) const
{
    const bool enabled = o->state & State_Enabled;
    const QRect arrow = proxy()->subControlRect(CC_ComboBox, o, SC_ComboBoxArrow, w);
    const QColor arrowCol = enabled ? Col::Text : Col::ChkOffMark;

    if (!o->editable) {
        QColor fill, border;
        const bool open = (o->state & State_On) || ((o->state & State_Sunken) && (o->activeSubControls & SC_ComboBoxArrow));
        St s = !enabled ? St::Off : (open ? St::Down : ((o->state & State_MouseOver) ? St::Hot : St::Normal));
        buttonColors(s, fill, border);
        if (s == St::Normal && (o->state & State_HasFocus))
            border = Col::Accent;
        drawBox(p, o->rect, fill, border);
        drawGlyphCentered(p, arrow, Gl::chevDown, arrowCol);
        if ((o->state & State_HasFocus) && (o->state & State_KeyboardFocusChange)) {
            QStyleOptionFocusRect fr;
            fr.QStyleOption::operator=(*o);
            fr.rect = proxy()->subControlRect(CC_ComboBox, o, SC_ComboBoxEditField, w).adjusted(-1, 2, 1, -2);
            proxy()->drawPrimitive(PE_FrameFocusRect, &fr, p, w);
        }
        return;
    }

    QStyleOption fo = *o;
    if (w && w->focusProxy() == nullptr) {
        if (const auto *cb = qobject_cast<const QComboBox *>(w)) {
            if (cb->lineEdit() && cb->lineEdit()->hasFocus())
                fo.state |= State_HasFocus;
        }
    }
    drawEditFrame(&fo, p, w, true);
    QColor fill, border;
    const bool pressed = (o->state & State_Sunken) && (o->activeSubControls & SC_ComboBoxArrow);
    const bool hot = (o->state & State_MouseOver) && (o->activeSubControls & SC_ComboBoxArrow);
    buttonColors(!enabled ? St::Off : pressed ? St::Down : hot ? St::Hot : St::Normal, fill, border);
    drawBox(p, arrow, fill, border);
    drawGlyphCentered(p, arrow, Gl::chevDown, arrowCol);
}

// -------------------------------------------------------------- spin box --
void Style::drawSpinBox(const QStyleOptionSpinBox *o, QPainter *p, const QWidget *w) const
{
    const bool enabled = o->state & State_Enabled;
    if (o->frame)
        drawEditFrame(o, p, w, true);
    else
        fillSnapped(p, o->rect, o->palette.color(QPalette::Base));

    auto button = [&](SubControl sc, bool stepOk, const Glyph &g) {
        const QRect r = proxy()->subControlRect(CC_SpinBox, o, sc, w);
        if (r.isEmpty())
            return;
        const bool ok = enabled && stepOk;
        if (ok && (o->activeSubControls & sc)) {
            if (o->state & State_Sunken)
                drawBox(p, r, Col::BtnDownFill, Col::BtnDownBorder);
            else
                drawBox(p, r, Col::BtnHotFill, Col::BtnHotBorder);
        } else {
            fillSnapped(p, r, o->palette.color(QPalette::Base));
        }
        drawGlyphCentered(p, r, g, ok ? Col::Text : Col::ChkOffMark);
    };
    button(SC_SpinBoxUp, o->stepEnabled & QAbstractSpinBox::StepUpEnabled, Gl::sChevUp);
    button(SC_SpinBoxDown, o->stepEnabled & QAbstractSpinBox::StepDownEnabled, Gl::sChevDown);
}

// ------------------------------------------------------------- group box --
void Style::drawGroupBox(const QStyleOptionGroupBox *o, QPainter *p, const QWidget *w) const
{
    const bool enabled = o->state & State_Enabled;
    const QRect frame = proxy()->subControlRect(CC_GroupBox, o, SC_GroupBoxFrame, w);
    drawFrame(p, frame, Col::GroupBorder);

    const bool hasText = !o->text.isEmpty();
    QRect label = proxy()->subControlRect(CC_GroupBox, o, SC_GroupBoxLabel, w);
    const QRect check = proxy()->subControlRect(CC_GroupBox, o, SC_GroupBoxCheckBox, w);
    if (hasText || (o->subControls & SC_GroupBoxCheckBox)) {
        QRect clear = label;
        if (o->subControls & SC_GroupBoxCheckBox)
            clear = clear.united(check);
        fillSnapped(p, clear.adjusted(-2, 0, 2, 0), o->palette.color(QPalette::Window));
    }
    if (o->subControls & SC_GroupBoxCheckBox) {
        QStyleOptionButton b;
        b.QStyleOption::operator=(*o);
        b.rect = check;
        if (o->activeSubControls & SC_GroupBoxCheckBox)
            b.state |= State_MouseOver;
        proxy()->drawPrimitive(PE_IndicatorCheckBox, &b, p, w);
        if ((o->state & State_HasFocus) && (o->state & State_KeyboardFocusChange)) {
            QStyleOptionFocusRect fr;
            fr.QStyleOption::operator=(*o);
            fr.rect = label.adjusted(-1, 0, 1, 0);
            proxy()->drawPrimitive(PE_FrameFocusRect, &fr, p, w);
        }
    }
    if (hasText) {
        int tf = Qt::AlignVCenter | Qt::AlignLeft | Qt::TextShowMnemonic | Qt::TextSingleLine;
        if (!styleHint(SH_UnderlineShortcut, o, w))
            tf |= Qt::TextHideMnemonic;
        p->setPen(enabled ? o->palette.color(QPalette::WindowText) : Col::TextOff);
        p->drawText(label, tf, o->text);
    }
}

// ------------------------------------------------------------- title bar --
void Style::drawTitleBar(const QStyleOptionTitleBar *o, QPainter *p, const QWidget *w) const
{
    const bool active = o->titleBarState & State_Active;
    fillSnapped(p, o->rect, active ? Col::Base : Col::TitleInactive);
    const QRect tr = proxy()->subControlRect(CC_TitleBar, o, SC_TitleBarLabel, w);
    p->setPen(active ? Col::Text : Col::TitleTextOff);
    p->drawText(tr.adjusted(2, 0, 0, 0), Qt::AlignVCenter | Qt::AlignLeft | Qt::TextSingleLine, o->text);
    if (!o->icon.isNull()) {
        const QRect sm = proxy()->subControlRect(CC_TitleBar, o, SC_TitleBarSysMenu, w);
        p->drawPixmap(sm.topLeft() + QPoint(0, (sm.height() - 16) / 2), o->icon.pixmap(16, 16));
    }
    auto btn = [&](SubControl sc, StandardPixmap sp) {
        if (!(o->subControls & sc))
            return;
        const QRect r = proxy()->subControlRect(CC_TitleBar, o, sc, w);
        if (o->activeSubControls & sc) {
            const bool down = o->state & State_Sunken;
            if (sc == SC_TitleBarCloseButton)
                fillSnapped(p, r, down ? QColor(0xF1, 0x70, 0x7A) : Col::CloseHot);
            else
                fillSnapped(p, r, down ? Col::TbDownFill : Col::TbHotFill);
        }
        const bool whiteGlyph = sc == SC_TitleBarCloseButton && (o->activeSubControls & sc);
        QIcon ic = standardIcon(sp, o, w);
        QPixmap pm = iconPx(ic, QSize(16, 16), p->device()->devicePixelRatioF());
        if (whiteGlyph) {
            QPainter tp(&pm);
            tp.setCompositionMode(QPainter::CompositionMode_SourceIn);
            tp.fillRect(pm.rect(), Qt::white);
        }
        const QSizeF ps = pxLogicalSize(pm);
        p->drawPixmap(QPointF(r.center().x() - ps.width() / 2 + 0.5, r.center().y() - ps.height() / 2 + 0.5), pm);
    };
    btn(SC_TitleBarMinButton, SP_TitleBarMinButton);
    btn(SC_TitleBarMaxButton, SP_TitleBarMaxButton);
    btn(SC_TitleBarNormalButton, SP_TitleBarNormalButton);
    btn(SC_TitleBarCloseButton, SP_TitleBarCloseButton);
}

void Style::drawComplexControl(ComplexControl cc, const QStyleOptionComplex *o, QPainter *p, const QWidget *w) const
{
    switch (cc) {
    case CC_ScrollBar:
        if (const auto *s = qstyleoption_cast<const QStyleOptionSlider *>(o)) {
            if (s->rect.topLeft() != QPoint(0, 0)) {
                // QCommonStyle reports scroll bar sub-rects relative to the origin
                QStyleOptionSlider moved = *s;
                moved.rect.moveTo(0, 0);
                p->save();
                p->translate(s->rect.topLeft());
                drawScrollBar(&moved, p, w);
                p->restore();
            } else {
                drawScrollBar(s, p, w);
            }
            return;
        }
        break;
    case CC_Slider:
        if (const auto *s = qstyleoption_cast<const QStyleOptionSlider *>(o)) {
            drawSlider(s, p, w);
            return;
        }
        break;
    case CC_ComboBox:
        if (const auto *c = qstyleoption_cast<const QStyleOptionComboBox *>(o)) {
            drawComboBox(c, p, w);
            return;
        }
        break;
    case CC_SpinBox:
        if (const auto *s = qstyleoption_cast<const QStyleOptionSpinBox *>(o)) {
            drawSpinBox(s, p, w);
            return;
        }
        break;
    case CC_GroupBox:
        if (const auto *g = qstyleoption_cast<const QStyleOptionGroupBox *>(o)) {
            drawGroupBox(g, p, w);
            return;
        }
        break;
    case CC_TitleBar:
        if (const auto *t = qstyleoption_cast<const QStyleOptionTitleBar *>(o)) {
            drawTitleBar(t, p, w);
            return;
        }
        break;
    default:
        break;
    }
    QCommonStyle::drawComplexControl(cc, o, p, w);
}

// ------------------------------------------------------- sub controls etc --
QRect Style::subControlRect(ComplexControl cc, const QStyleOptionComplex *o, SubControl sc, const QWidget *w) const
{
    switch (cc) {
    case CC_ComboBox:
        if (const auto *c = qstyleoption_cast<const QStyleOptionComboBox *>(o)) {
            const QRect r = c->rect;
            const int aw = 17;
            switch (sc) {
            case SC_ComboBoxFrame:     return r;
            case SC_ComboBoxArrow:
                return c->editable ? QRect(r.right() - aw, r.top() + 1, aw, r.height() - 2)
                                   : QRect(r.right() + 1 - aw, r.top(), aw, r.height());
            case SC_ComboBoxEditField:
                return c->editable ? r.adjusted(1, 1, -aw - 1, -1) : QRect(r.left() + m_cfg.comboH, r.top() + 1, r.width() - aw - m_cfg.comboH, r.height() - 2);
            case SC_ComboBoxListBoxPopup:
                return c->editable ? r : r;
            default: break;
            }
        }
        break;
    case CC_SpinBox:
        if (const auto *s = qstyleoption_cast<const QStyleOptionSpinBox *>(o)) {
            const QRect r = s->rect;
            const int bw = s->buttonSymbols == QAbstractSpinBox::NoButtons ? 0 : 16;
            const int fw = s->frame ? 1 : 0;
            const int h = r.height() - 2 * fw;
            const int up = h / 2 + (h % 2);   // top button gets the odd pixel
            switch (sc) {
            case SC_SpinBoxFrame:     return r;
            case SC_SpinBoxUp:        return bw ? QRect(r.right() + 1 - fw - bw, r.top() + fw, bw, up) : QRect();
            case SC_SpinBoxDown:      return bw ? QRect(r.right() + 1 - fw - bw, r.top() + fw + up, bw, h - up) : QRect();
            case SC_SpinBoxEditField: return QRect(r.left() + fw, r.top() + fw, r.width() - 2 * fw - bw, h);
            default: break;
            }
        }
        break;
    case CC_Slider:
        if (const auto *s = qstyleoption_cast<const QStyleOptionSlider *>(o)) {
            const bool horiz = s->orientation == Qt::Horizontal;
            const int len = 11, thick = 21, tickRoom = 7;
            const int above = (s->tickPosition & QSlider::TicksAbove) ? tickRoom : 0;
            const int below = (s->tickPosition & QSlider::TicksBelow) ? tickRoom : 0;
            const QRect r = s->rect;
            const int span = (horiz ? r.width() : r.height()) - len;
            const int pos = QStyle::sliderPositionFromValue(s->minimum, s->maximum, s->sliderPosition, qMax(span, 0), s->upsideDown);
            if (horiz) {
                const int y0 = r.top() + (r.height() - (above + thick + below)) / 2 + above;
                if (sc == SC_SliderGroove)  return QRect(r.left(), y0, r.width(), thick);
                if (sc == SC_SliderHandle)  return QRect(r.left() + pos, y0, len, thick);
            } else {
                const int x0 = r.left() + (r.width() - (above + thick + below)) / 2 + above;
                if (sc == SC_SliderGroove)  return QRect(x0, r.top(), thick, r.height());
                if (sc == SC_SliderHandle)  return QRect(x0, r.top() + pos, thick, len);
            }
            if (sc == SC_SliderTickmarks)   return r;
        }
        break;
    case CC_GroupBox:
        if (const auto *g = qstyleoption_cast<const QStyleOptionGroupBox *>(o)) {
            const QFontMetrics fm(g->fontMetrics);
            const bool hasCheck = g->subControls & SC_GroupBoxCheckBox;
            const int th = qMax(fm.height(), hasCheck ? 13 : 0);
            const int tw = g->text.isEmpty() ? 0 : fm.size(Qt::TextShowMnemonic, g->text).width() + 1;
            const int left = g->rect.left() + 9;
            const int cw = hasCheck ? 13 + 5 : 0;
            switch (sc) {
            case SC_GroupBoxFrame:
                return QRect(g->rect.left(), g->rect.top() + th / 2, g->rect.width(), g->rect.height() - th / 2);
            case SC_GroupBoxCheckBox:
                return QRect(left, g->rect.top() + (th - 13) / 2, 13, 13);
            case SC_GroupBoxLabel:
                return QRect(left + cw, g->rect.top(), tw, th);
            case SC_GroupBoxContents: {
                const int top = g->text.isEmpty() && !hasCheck ? 0 : th;
                return QRect(g->rect.left() + 1, g->rect.top() + top + 1, g->rect.width() - 2, g->rect.height() - top - 2);
            }
            default: break;
            }
        }
        break;
    default:
        break;
    }
    return QCommonStyle::subControlRect(cc, o, sc, w);
}

QRect Style::subElementRect(SubElement se, const QStyleOption *o, const QWidget *w) const
{
    switch (se) {
    case SE_PushButtonContents:     return o->rect.adjusted(2, 2, -2, -2);
    case SE_PushButtonFocusRect:    return o->rect.adjusted(3, 3, -3, -3);
    case SE_ProgressBarGroove:
    case SE_ProgressBarLabel:       return o->rect;
    case SE_ProgressBarContents:    return o->rect.adjusted(1, 1, -1, -1);
    case SE_HeaderLabel: {
        QRect r = o->rect.adjusted(6, 0, -6, 0);
        return r;
    }
    case SE_HeaderArrow: {
        const QRect r = o->rect;
        return QRect(r.center().x() - 3, r.top() + 1, 7, 5);
    }
    case SE_LineEditContents:
        return o->rect.adjusted(1 + m_cfg.editH, 1, -1 - m_cfg.editH, -1);
    case SE_ComboBoxFocusRect:
        return o->rect.adjusted(3, 3, -3, -3);
    case SE_FrameContents:
    case SE_ShapedFrameContents:
        if (w && w->inherits("QAbstractScrollArea"))
            return o->rect.adjusted(1, 1, -1, -1);
        break;
    default:
        break;
    }
    return QCommonStyle::subElementRect(se, o, w);
}

QSize Style::sizeFromContents(ContentsType ct, const QStyleOption *o, const QSize &sz, const QWidget *w) const
{
    switch (ct) {
    case CT_PushButton: {
        const auto *b = qstyleoption_cast<const QStyleOptionButton *>(o);
        int width = sz.width() + 2 * m_cfg.buttonH;
        int height = qMax(sz.height() + 2 * m_cfg.buttonV, m_cfg.controlMinHeight);
        if (b) {
            if (b->features & QStyleOptionButton::HasMenu)
                width += 12;
            if (!b->text.isEmpty() && !(b->features & QStyleOptionButton::Flat))
                width = qMax(width, m_cfg.buttonMinWidth);
        }
        return QSize(width, height);
    }
    case CT_CheckBox:
    case CT_RadioButton: {
        const int ind = 13, gap = 5;
        const auto *b = qstyleoption_cast<const QStyleOptionButton *>(o);
        int width = sz.width() + ind + (b && (!b->text.isEmpty() || !b->icon.isNull()) ? gap : 0);
        return QSize(width + 2, qMax(sz.height() + 2 * m_cfg.checkV, 17));
    }
    case CT_LineEdit:
        return QSize(sz.width() + 2 + 2 * m_cfg.editH, qMax(sz.height() + 2 * m_cfg.editV, m_cfg.controlMinHeight));
    case CT_ComboBox:
        return QSize(sz.width() + m_cfg.comboH + 17 + 4, qMax(sz.height() + 2 * m_cfg.comboV, m_cfg.controlMinHeight));
    case CT_SpinBox:
        return QSize(sz.width() + 2 + 16 + 2 * m_cfg.editH, qMax(sz.height() + 2 * m_cfg.spinV, m_cfg.controlMinHeight));
    case CT_MenuItem: {
        const auto *m = qstyleoption_cast<const QStyleOptionMenuItem *>(o);
        if (!m)
            break;
        if (m->menuItemType == QStyleOptionMenuItem::Separator)
            return QSize(sz.width(), 7);
        int width = sz.width() + m_cfg.menuGutter + 4 + 20 + m_cfg.menuRight;
        if (m->text.contains(QLatin1Char('\t')))
            width += 16;
        return QSize(width, qMax(sz.height() + 2 * m_cfg.menuV, 18 + 2 * m_cfg.menuV));
    }
    case CT_MenuBarItem:
        return QSize(sz.width() + 2 * m_cfg.menuBarH, qMax(sz.height() + 2 * m_cfg.menuBarV, 16 + 2 * m_cfg.menuBarV));
    case CT_MenuBar:
        return sz;
    case CT_TabBarTab: {
        QSize s = QCommonStyle::sizeFromContents(ct, o, sz, w);
        return s;
    }
    case CT_HeaderSection: {
        // QHeaderView passes an empty size and expects the style to measure the option itself
        const auto *h = qstyleoption_cast<const QStyleOptionHeader *>(o);
        QSize t(0, 0);
        int extra = 2 * m_cfg.headerH;
        if (h) {
            t = h->fontMetrics.size(Qt::TextShowMnemonic, h->text);
            if (!h->icon.isNull())
                extra += 16 + (h->text.isEmpty() ? 0 : 4);
        }
        return QSize(t.width() + extra, qMax(t.height() + 2 * m_cfg.headerV, 21 + 2 * m_cfg.headerV));
    }
    case CT_ProgressBar: {
        const auto *pb = qstyleoption_cast<const QStyleOptionProgressBar *>(o);
        if (pb && !pb->textVisible)
            return (pb->state & State_Horizontal) ? QSize(sz.width(), 15) : QSize(15, sz.height());
        return QSize(sz.width(), qMax(sz.height(), 15));
    }
    case CT_Slider: {
        const auto *s = qstyleoption_cast<const QStyleOptionSlider *>(o);
        int thick = 21;
        if (s) {
            if (s->tickPosition & QSlider::TicksAbove) thick += 7;
            if (s->tickPosition & QSlider::TicksBelow) thick += 7;
        }
        if (s && s->orientation == Qt::Horizontal)
            return QSize(sz.width(), thick);
        return QSize(thick, sz.height());
    }
    case CT_ToolButton:
        return QSize(sz.width() + 2 * m_cfg.toolButton, sz.height() + 2 * m_cfg.toolButton);
    case CT_ItemViewItem: {
        QSize s = QCommonStyle::sizeFromContents(ct, o, sz, w);
        s.rheight() += 2 * m_cfg.itemV;
        return s;
    }
    case CT_SizeGrip:
        return QSize(16, 16);
    default:
        break;
    }
    return QCommonStyle::sizeFromContents(ct, o, sz, w);
}

} // namespace Win10
