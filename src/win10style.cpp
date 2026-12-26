#include "win10style.h"
#include "win10common.h"

#include <QIconEngine>
#include <functional>

namespace Win10 {

// ------------------------------------------------------------ icon engine --
namespace {
class FnIconEngine : public QIconEngine
{
public:
    using Fn = std::function<void(QPainter *, const QRect &)>;
    explicit FnIconEngine(Fn f) : m_fn(std::move(f)) {}
    QIconEngine *clone() const override { return new FnIconEngine(m_fn); }
    void paint(QPainter *p, const QRect &r, QIcon::Mode mode, QIcon::State) override
    {
        p->save();
        p->setRenderHint(QPainter::Antialiasing, true);
        if (mode == QIcon::Disabled)
            p->setOpacity(0.4);
        m_fn(p, r);
        p->restore();
    }
    QPixmap pixmap(const QSize &size, QIcon::Mode mode, QIcon::State state) override
    {
        QPixmap pm(size);
        pm.fill(Qt::transparent);
        QPainter p(&pm);
        paint(&p, QRect(QPoint(0, 0), size), mode, state);
        return pm;
    }

private:
    Fn m_fn;
};

QIcon fnIcon(FnIconEngine::Fn f) { return QIcon(new FnIconEngine(std::move(f))); }

void paintMsgCircle(QPainter *p, const QRect &r, const QColor &top, const QColor &bottom)
{
    QRectF c = QRectF(r).adjusted(r.width() * 0.03, r.height() * 0.03, -r.width() * 0.03, -r.height() * 0.03);
    QLinearGradient g(c.topLeft(), c.bottomLeft());
    g.setColorAt(0, top);
    g.setColorAt(1, bottom);
    p->setPen(Qt::NoPen);
    p->setBrush(g);
    p->drawEllipse(c);
}

void paintMsgText(QPainter *p, const QRect &r, const QString &t, const QColor &c)
{
    QFont f = QApplication::font();
    f.setBold(true);
    f.setPixelSize(int(r.height() * 0.62));
    p->setFont(f);
    p->setPen(c);
    p->drawText(r, Qt::AlignCenter, t);
}

QIcon msgIcon(QStyle::StandardPixmap sp)
{
    switch (sp) {
    case QStyle::SP_MessageBoxInformation:
        return fnIcon([](QPainter *p, const QRect &r) {
            paintMsgCircle(p, r, Col::tint(QColor(0x4F, 0xA8, 0xEE)), Col::tint(QColor(0x00, 0x67, 0xC0)));
            paintMsgText(p, r, QStringLiteral("i"), Qt::white);
        });
    case QStyle::SP_MessageBoxQuestion:
        return fnIcon([](QPainter *p, const QRect &r) {
            paintMsgCircle(p, r, Col::tint(QColor(0x4F, 0xA8, 0xEE)), Col::tint(QColor(0x00, 0x67, 0xC0)));
            paintMsgText(p, r, QStringLiteral("?"), Qt::white);
        });
    case QStyle::SP_MessageBoxCritical:
        return fnIcon([](QPainter *p, const QRect &r) {
            paintMsgCircle(p, r, QColor(0xF0, 0x5A, 0x4F), QColor(0xC4, 0x1E, 0x14));
            QRectF c = QRectF(r);
            const qreal m = r.width() * 0.32;
            QPen pen(Qt::white, r.width() * 0.11, Qt::SolidLine, Qt::RoundCap);
            p->setPen(pen);
            p->drawLine(QPointF(c.left() + m, c.top() + m), QPointF(c.right() - m, c.bottom() - m));
            p->drawLine(QPointF(c.right() - m, c.top() + m), QPointF(c.left() + m, c.bottom() - m));
        });
    case QStyle::SP_MessageBoxWarning:
        return fnIcon([](QPainter *p, const QRect &r) {
            QRectF c = QRectF(r).adjusted(r.width() * 0.02, r.height() * 0.06, -r.width() * 0.02, -r.height() * 0.06);
            QPainterPath path;
            path.moveTo(c.center().x(), c.top());
            path.lineTo(c.right(), c.bottom());
            path.lineTo(c.left(), c.bottom());
            path.closeSubpath();
            QLinearGradient g(c.topLeft(), c.bottomLeft());
            g.setColorAt(0, QColor(0xFF, 0xDA, 0x44));
            g.setColorAt(1, QColor(0xF2, 0xB8, 0x00));
            p->setPen(QPen(QColor(0xC9, 0x9A, 0x00), qMax<qreal>(1.0, r.width() / 32.0), Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
            p->setBrush(g);
            p->drawPath(path);
            QRect t = r.adjusted(0, int(r.height() * 0.16), 0, 0);
            paintMsgText(p, t, QStringLiteral("!"), QColor(0x20, 0x20, 0x20));
        });
    default:
        break;
    }
    return QIcon();
}

QIcon titleIcon(QStyle::StandardPixmap sp)
{
    auto line = [](QPainter *p, const QRect &r, auto draw) {
        p->setPen(QPen(Col::Text, qMax<qreal>(1.0, r.width() / 10.0)));
        p->setBrush(Qt::NoBrush);
        draw(p, QRectF(r).adjusted(r.width() * 0.2, r.height() * 0.2, -r.width() * 0.2, -r.height() * 0.2));
    };
    switch (sp) {
    case QStyle::SP_TitleBarCloseButton:
    case QStyle::SP_DockWidgetCloseButton:
        return fnIcon([line](QPainter *p, const QRect &r) {
            line(p, r, [](QPainter *p, const QRectF &c) {
                p->drawLine(c.topLeft(), c.bottomRight());
                p->drawLine(c.topRight(), c.bottomLeft());
            });
        });
    case QStyle::SP_TitleBarMinButton:
        return fnIcon([line](QPainter *p, const QRect &r) {
            line(p, r, [](QPainter *p, const QRectF &c) { p->drawLine(c.left(), c.center().y(), c.right(), c.center().y()); });
        });
    case QStyle::SP_TitleBarMaxButton:
        return fnIcon([line](QPainter *p, const QRect &r) {
            line(p, r, [](QPainter *p, const QRectF &c) { p->drawRect(c); });
        });
    case QStyle::SP_TitleBarNormalButton:
    case QStyle::SP_TitleBarUnshadeButton:
        return fnIcon([line](QPainter *p, const QRect &r) {
            line(p, r, [](QPainter *p, const QRectF &c) {
                const qreal o = c.width() * 0.25;
                p->drawRect(QRectF(c.left(), c.top() + o, c.width() - o, c.height() - o));
                p->drawLine(QPointF(c.left() + o, c.top() + o), QPointF(c.left() + o, c.top()));
                p->drawLine(QPointF(c.left() + o, c.top()), c.topRight());
                p->drawLine(c.topRight(), QPointF(c.right(), c.bottom() - o));
                p->drawLine(QPointF(c.right(), c.bottom() - o), QPointF(c.right() - o, c.bottom() - o));
            });
        });
    default:
        break;
    }
    return QIcon();
}
} // namespace

// ------------------------------------------------------------------ style --
Style::Style(bool dark) : Style(dark, Config::load())
{
}

Style::Style(bool dark, const Config &cfg) : m_dark(dark), m_cfg(cfg.effective())
{
    Col::apply(dark, nullptr, QColor(m_cfg.accent));
    m_clock.start();
    m_busyTimer.setInterval(25);
    connect(&m_busyTimer, &QTimer::timeout, this, &Style::tickBusyBars);
}

Style::~Style() = default;

qreal Style::marqueePhase() const
{
    return double(m_clock.elapsed() % 2400) / 2400.0;
}

void Style::tickBusyBars()
{
    bool any = false;
    for (QObject *o : std::as_const(m_busyBars)) {
        auto *pb = static_cast<QProgressBar *>(o);
        if (pb->minimum() == 0 && pb->maximum() == 0 && pb->isVisible()) {
            any = true;
            pb->update();
        }
    }
    if (!any)
        m_busyTimer.stop();
}

QPalette Style::standardPalette() const
{
    QPalette p;
    const QColor white(Qt::white), black(Qt::black);
    const bool d = Col::dark;
    p.setColor(QPalette::Window, Col::Face);
    p.setColor(QPalette::WindowText, Col::Text);
    p.setColor(QPalette::Base, Col::Base);
    p.setColor(QPalette::AlternateBase, Col::AltBase);
    p.setColor(QPalette::ToolTipBase, Col::TipFill);
    p.setColor(QPalette::ToolTipText, Col::TipText);
    p.setColor(QPalette::PlaceholderText, Col::TextOff);
    p.setColor(QPalette::Text, Col::Text);
    p.setColor(QPalette::Button, d ? Col::BtnFill : Col::Face);
    p.setColor(QPalette::ButtonText, Col::Text);
    p.setColor(QPalette::BrightText, white);
    p.setColor(QPalette::Light, d ? QColor(0x4A, 0x4A, 0x4A) : white);
    p.setColor(QPalette::Midlight, d ? QColor(0x3A, 0x3A, 0x3A) : QColor(0xE3, 0xE3, 0xE3));
    p.setColor(QPalette::Dark, d ? QColor(0x10, 0x10, 0x10) : QColor(0xA0, 0xA0, 0xA0));
    p.setColor(QPalette::Mid, d ? QColor(0x2D, 0x2D, 0x2D) : QColor(0xC8, 0xC8, 0xC8));
    p.setColor(QPalette::Shadow, d ? black : QColor(0x69, 0x69, 0x69));
    p.setColor(QPalette::Highlight, Col::Accent);
    p.setColor(QPalette::HighlightedText, Col::onAccent());
    p.setColor(QPalette::Link, Col::Link);
    p.setColor(QPalette::LinkVisited, Col::LinkVisited);

    p.setColor(QPalette::Disabled, QPalette::WindowText, Col::TextOff);
    p.setColor(QPalette::Disabled, QPalette::Text, Col::TextOff);
    p.setColor(QPalette::Disabled, QPalette::ButtonText, Col::BtnTextOff);
    p.setColor(QPalette::Disabled, QPalette::Highlight, Col::Face);
    p.setColor(QPalette::Disabled, QPalette::HighlightedText, Col::TextOff);

    // inactive selection is grey (Win32 list controls)
    p.setColor(QPalette::Inactive, QPalette::Highlight, Col::ItemInactive);
    p.setColor(QPalette::Inactive, QPalette::HighlightedText, Col::Text);
    return p;
}

bool Style::isEditLike(const QWidget *w)
{
    return w && (qobject_cast<const QLineEdit *>(w) || qobject_cast<const QTextEdit *>(w)
                 || qobject_cast<const QPlainTextEdit *>(w) || qobject_cast<const QAbstractSpinBox *>(w)
                 || qobject_cast<const QComboBox *>(w));
}

bool Style::followsDesktop() const
{
    if (m_cfg.colorSource == QLatin1String("windows"))
        return false;
    if (m_cfg.colorSource == QLatin1String("desktop"))
        return true;
    return qEnvironmentVariable("XDG_CURRENT_DESKTOP").contains(QLatin1String("KDE"), Qt::CaseInsensitive);
}

// Qt hands us the desktop's palette (KDE: the colour scheme with the chosen accent applied).
void Style::polish(QPalette &pal)
{
    Col::apply(m_dark, followsDesktop() ? &pal : nullptr, QColor(m_cfg.accent));
    pal = standardPalette();
}

void Style::polish(QApplication *app)
{
    QCommonStyle::polish(app);
    // By default the desktop's font (KDE font settings) is left alone. With Font/mode=win10 in the config
    // file, Segoe UI (or a fallback) is forced at Font/size points. Point sizes follow DPI/scale.
    if (m_cfg.fontMode == QLatin1String("win10")) {
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
        const QStringList families = QFontDatabase::families();
#else
        const QStringList families = QFontDatabase().families();
#endif
        QStringList candidates;
        if (!m_cfg.fontFamily.isEmpty())
            candidates << m_cfg.fontFamily;
        candidates << QStringLiteral("Segoe UI") << QStringLiteral("Selawik") << QStringLiteral("Open Sans")
                   << QStringLiteral("Noto Sans") << QStringLiteral("DejaVu Sans");
        for (const QString &name : std::as_const(candidates)) {
            if (families.contains(name)) {
                QFont f(name);
                f.setPointSizeF(m_cfg.fontSize);
                QApplication::setFont(f);
                break;
            }
        }
    }
}

void Style::polish(QWidget *w)
{
    QCommonStyle::polish(w);
    if (qobject_cast<QAbstractButton *>(w) || qobject_cast<QComboBox *>(w)
        || qobject_cast<QAbstractSpinBox *>(w) || qobject_cast<QLineEdit *>(w)
        || qobject_cast<QTabBar *>(w) || qobject_cast<QScrollBar *>(w) || qobject_cast<QSlider *>(w)
        || qobject_cast<QHeaderView *>(w) || qobject_cast<QGroupBox *>(w) || qobject_cast<QDial *>(w)
        || qobject_cast<QTextEdit *>(w) || qobject_cast<QPlainTextEdit *>(w)
        || qobject_cast<QMenuBar *>(w) || qobject_cast<QDockWidget *>(w)) {
        w->setAttribute(Qt::WA_Hover, true);
    }
    if (auto *hv = qobject_cast<QHeaderView *>(w))
        hv->viewport()->setAttribute(Qt::WA_Hover, true);
    if (qobject_cast<QMessageBox *>(w))
        w->installEventFilter(this);
    if (auto *pb = qobject_cast<QProgressBar *>(w)) {
        if (!m_busyBars.contains(pb)) {
            m_busyBars.insert(pb);
            connect(pb, &QObject::destroyed, this, [this](QObject *o) { m_busyBars.remove(o); });
        }
    }
}

void Style::unpolish(QWidget *w)
{
    if (qobject_cast<QAbstractButton *>(w) || qobject_cast<QComboBox *>(w)
        || qobject_cast<QAbstractSpinBox *>(w) || qobject_cast<QLineEdit *>(w)
        || qobject_cast<QTabBar *>(w) || qobject_cast<QScrollBar *>(w) || qobject_cast<QSlider *>(w)
        || qobject_cast<QHeaderView *>(w) || qobject_cast<QGroupBox *>(w) || qobject_cast<QDial *>(w)
        || qobject_cast<QTextEdit *>(w) || qobject_cast<QPlainTextEdit *>(w)
        || qobject_cast<QMenuBar *>(w) || qobject_cast<QDockWidget *>(w)) {
        w->setAttribute(Qt::WA_Hover, false);
    }
    if (qobject_cast<QProgressBar *>(w))
        m_busyBars.remove(w);
    if (qobject_cast<QMessageBox *>(w))
        w->removeEventFilter(this);
    QCommonStyle::unpolish(w);
}

// ---------------------------------------------------------------- metrics --
int Style::pixelMetric(PixelMetric m, const QStyleOption *opt, const QWidget *w) const
{
    switch (m) {
    case PM_ButtonMargin:               return 6;
    case PM_ButtonDefaultIndicator:     return 0;
    case PM_ButtonShiftHorizontal:
    case PM_ButtonShiftVertical:        return 0;
    case PM_MenuButtonIndicator:        return 12;
    case PM_DefaultFrameWidth:          return 1;
    case PM_SpinBoxFrameWidth:
    case PM_ComboBoxFrameWidth:         return 1;
    case PM_MdiSubWindowFrameWidth:     return 1;
    case PM_MdiSubWindowMinimizedWidth: return 160;

    case PM_LayoutLeftMargin:
    case PM_LayoutTopMargin:
    case PM_LayoutRightMargin:
    case PM_LayoutBottomMargin:         return m_cfg.layoutMargin;
    case PM_LayoutHorizontalSpacing:
    case PM_LayoutVerticalSpacing:      return -1; // use layoutSpacing()

    case PM_IndicatorWidth:
    case PM_IndicatorHeight:
    case PM_ExclusiveIndicatorWidth:
    case PM_ExclusiveIndicatorHeight:   return 13;
    case PM_CheckBoxLabelSpacing:
    case PM_RadioButtonLabelSpacing:    return m_cfg.checkSpacing;

    case PM_ScrollBarExtent:            return 17;
    case PM_ScrollBarSliderMin:         return 17;
    case PM_ScrollView_ScrollBarSpacing:return 0;
    case PM_ScrollView_ScrollBarOverlap:return 0;

    case PM_SliderThickness:            return 21;
    case PM_SliderControlThickness:     return 21;
    case PM_SliderLength:               return 11;
    case PM_SliderTickmarkOffset:       return 0;
    case PM_SliderSpaceAvailable:       break;

    case PM_TabBarTabHSpace:            return 2 * m_cfg.tabH;
    case PM_TabBarTabVSpace:            return 2 * m_cfg.tabV;
    case PM_TabBarTabShiftHorizontal:
    case PM_TabBarTabShiftVertical:     return 0;
    case PM_TabBarBaseHeight:           return 0;
    case PM_TabBarBaseOverlap:          return 1;
    case PM_TabBarTabOverlap:           return 1;
    case PM_TabBarScrollButtonWidth:    return 16;
    case PM_TabCloseIndicatorWidth:
    case PM_TabCloseIndicatorHeight:    return 16;

    case PM_MenuPanelWidth:             return 1;
    case PM_MenuHMargin:                return 1;
    case PM_MenuVMargin:                return 2;
    case PM_MenuScrollerHeight:         return 14;
    case PM_MenuTearoffHeight:          return 3;
    case PM_MenuDesktopFrameWidth:      return 0;

    case PM_SplitterWidth:              return 5;
    case PM_DockWidgetSeparatorExtent:  return 5;
    case PM_DockWidgetHandleExtent:     return 8;
    case PM_DockWidgetFrameWidth:       return 1;
    case PM_DockWidgetTitleMargin:      return 2;
    case PM_DockWidgetTitleBarButtonMargin: return 2;

    case PM_ToolBarFrameWidth:          return 0;
    case PM_ToolBarHandleExtent:        return 8;
    case PM_ToolBarItemMargin:          return 1;
    case PM_ToolBarItemSpacing:         return 1;
    case PM_ToolBarSeparatorExtent:     return 6;
    case PM_ToolBarExtensionExtent:     return 16;

    case PM_ToolTipLabelFrameWidth:     return 3;
    case PM_HeaderMargin:               return 6;
    case PM_HeaderMarkSize:             return 7;
    case PM_HeaderGripMargin:           return 4;
    case PM_TitleBarHeight:             return 30;
    case PM_SmallIconSize:              return 16;
    case PM_TextCursorWidth:            return 1;
    case PM_FocusFrameHMargin:          return 2;
    case PM_FocusFrameVMargin:          return 1;
    case PM_ProgressBarChunkWidth:      return 9;
    case PM_SizeGripSize:               return 16;
    case PM_DialogButtonsSeparator:     return 6;
    case PM_DialogButtonsButtonWidth:   return 75;
    case PM_DialogButtonsButtonHeight:  return 23;
    default:
        break;
    }
    return QCommonStyle::pixelMetric(m, opt, w);
}

// ------------------------------------------------------------- style hints --
int Style::styleHint(StyleHint h, const QStyleOption *opt, const QWidget *w, QStyleHintReturn *ret) const
{
    switch (h) {
    case SH_EtchDisabledText:
    case SH_DitherDisabledText:                 return 0;
    case SH_ScrollBar_MiddleClickAbsolutePosition: return 1;
    case SH_ScrollBar_LeftClickAbsolutePosition:   return 0;
    case SH_ScrollBar_ScrollWhenPointerLeavesControl: return 1;
    case SH_ScrollBar_ContextMenu:              return 1;
    case SH_ScrollBar_RollBetweenButtons:       return 0;
    case SH_ScrollBar_Transient:                return 0;
    case SH_ScrollView_FrameOnlyAroundContents: return 0;
    case SH_TabBar_Alignment:                   return Qt::AlignLeft;
    case SH_TabBar_ElideMode:                   return Qt::ElideRight;
    case SH_TabBar_CloseButtonPosition:         return QTabBar::RightSide;
    case SH_TabBar_PreferNoArrows:              return 0;
    case SH_TabWidget_DefaultTabPosition:       return QTabWidget::North;
    case SH_Header_ArrowAlignment:              return Qt::AlignTop | Qt::AlignHCenter;
    case SH_Slider_SnapToValue:                 return 0;
    case SH_Slider_SloppyKeyEvents:             return 0;
    case SH_ProgressDialog_CenterCancelButton:  return 0;
    case SH_ProgressDialog_TextLabelAlignment:  return Qt::AlignLeft | Qt::AlignVCenter;
    case SH_PrintDialog_RightAlignButtons:      return 1;
    case SH_MainWindow_SpaceBelowMenuBar:       return 0;
    case SH_FontDialog_SelectAssociatedText:    return 1;
    case SH_Menu_AllowActiveAndDisabled:        return 1;
    case SH_Menu_SpaceActivatesItem:            return 0;
    case SH_Menu_SubMenuPopupDelay:             return 400;
    case SH_Menu_Scrollable:                    return 1;
    case SH_Menu_SelectionWrap:                 return 1;
    case SH_Menu_SloppySubMenus:                return 1;
    case SH_Menu_SubMenuSloppyCloseTimeout:     return 300;
    case SH_Menu_MouseTracking:                 return 1;
    case SH_MenuBar_MouseTracking:              return 1;
    case SH_MenuBar_AltKeyNavigation:           return 1;
    case SH_Menu_KeyboardSearch:                return 1;
    case SH_Menu_FillScreenWithScroll:          return 0;
    case SH_Menu_Mask:                          return 0;
    case SH_ToolTip_Mask:                       return 0;
    case SH_ToolTip_WakeUpDelay:                return 500;
    case SH_ToolTip_FallAsleepDelay:            return 50;
    case SH_ComboBox_ListMouseTracking:         return 1;
    case SH_ComboBox_Popup:                     return 0;
    case SH_ComboBox_AllowWheelScrolling:       return 1;
    case SH_ComboBox_UseNativePopup:            return 0;
    case SH_ComboBox_PopupFrameStyle:           return QFrame::StyledPanel | QFrame::Plain;
    case SH_ItemView_ChangeHighlightOnFocus:    return 1;
    case SH_ItemView_ShowDecorationSelected:    return 1;
    case SH_ItemView_MovementWithoutUpdatingSelection: return 1;
    case SH_ItemView_PaintAlternatingRowColorsForEmptyArea: return 0;
    case SH_ItemView_ArrowKeysNavigateIntoChildren: return 1;
    case SH_Table_GridLineColor:                return int(Col::GridLine.rgba());
    case SH_GroupBox_TextLabelVerticalAlignment:return Qt::AlignVCenter;
    case SH_GroupBox_TextLabelColor:
        return int(opt ? opt->palette.color(QPalette::WindowText).rgba() : QColor(Qt::black).rgba());
    case SH_DialogButtonLayout:                 return QDialogButtonBox::WinLayout;
    case SH_DialogButtonBox_ButtonsHaveIcons:   return 0;
    case SH_Button_FocusPolicy:                 return Qt::StrongFocus;
    case SH_SpinBox_ClickAutoRepeatRate:        return 50;
    case SH_SpinBox_ClickAutoRepeatThreshold:   return 500;
    case SH_SpinBox_KeyPressAutoRepeatRate:     return 75;
    case SH_SpinControls_DisableOnBounds:       return 1;
    case SH_SpinBox_StepModifier:               return Qt::ControlModifier;
    case SH_RubberBand_Mask:                    return 0;
    case SH_ToolBox_SelectedPageTitleBold:      return 0;
    case SH_FormLayoutWrapPolicy:               return QFormLayout::DontWrapRows;
    case SH_FormLayoutFieldGrowthPolicy:        return QFormLayout::AllNonFixedFieldsGrow;
    case SH_FormLayoutFormAlignment:            return Qt::AlignLeft | Qt::AlignTop;
    case SH_FormLayoutLabelAlignment:           return Qt::AlignLeft;
    case SH_MessageBox_UseBorderForButtonSpacing: return 0;
    case SH_MessageBox_CenterButtons:           return 0;
    case SH_MessageBox_TextInteractionFlags:    return Qt::LinksAccessibleByMouse | Qt::TextSelectableByMouse;
    case SH_Widget_Animate:                     return 0;
    case SH_ToolButton_PopupDelay:              return 600;
    case SH_BlinkCursorWhenTextSelected:        return 0;
    case SH_TitleBar_NoBorder:                  return 1;
    case SH_UnderlineShortcut:
        // Windows hides mnemonics until Alt is pressed, but menus always show them
        if (w && (qobject_cast<const QMenu *>(w) || qobject_cast<const QMenuBar *>(w)))
            return opt && (opt->state & State_KeyboardFocusChange) ? 1 : 0;
        return opt ? ((opt->state & State_KeyboardFocusChange) ? 1 : 0) : 0;
    case SH_LineEdit_PasswordCharacter: {
        const QFontMetrics fm(w ? w->font() : QApplication::font());
        return fm.inFont(QChar(0x25CF)) ? 0x25CF : '*';
    }
    case SH_LineEdit_PasswordMaskDelay:         return 0;
    default:
        break;
    }
    return QCommonStyle::styleHint(h, opt, w, ret);
}

int Style::layoutSpacing(QSizePolicy::ControlType c1, QSizePolicy::ControlType c2, Qt::Orientation o,
                         const QStyleOption *, const QWidget *) const
{
    Q_UNUSED(c2)
    if (o == Qt::Horizontal)
        return c1 == QSizePolicy::Label ? 5 : m_cfg.layoutSpacingH;
    return m_cfg.layoutSpacingV;
}

// --------------------------------------------------------- standard icons --
QIcon Style::standardIcon(StandardPixmap sp, const QStyleOption *opt, const QWidget *w) const
{
    QIcon i = msgIcon(sp);
    if (i.isNull())
        i = titleIcon(sp);
    if (!i.isNull())
        return i;
    return QCommonStyle::standardIcon(sp, opt, w);
}

QPixmap Style::standardPixmap(StandardPixmap sp, const QStyleOption *opt, const QWidget *w) const
{
    QIcon i = msgIcon(sp);
    if (i.isNull())
        i = titleIcon(sp);
    if (!i.isNull())
        return i.pixmap(QSize(sp >= SP_TitleBarMenuButton && sp <= SP_TitleBarUnshadeButton ? 16 : 32,
                              sp >= SP_TitleBarMenuButton && sp <= SP_TitleBarUnshadeButton ? 16 : 32));
    return QCommonStyle::standardPixmap(sp, opt, w);
}

} // namespace Win10
