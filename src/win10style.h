#pragma once

#include <QtWidgets>
#include "win10config.h"
#include <QCommonStyle>
#include <QElapsedTimer>
#include <QSet>
#include <QTimer>

namespace Win10 {

class Style : public QCommonStyle
{
    Q_OBJECT
public:
    explicit Style(bool dark = false);                 // reads the user's config file
    Style(bool dark, const Config &cfg);               // explicit config (settings tool preview, tests)
    bool isDark() const { return m_dark; }
    ~Style() override;

    QPalette standardPalette() const override;

    void polish(QApplication *app) override;
    void polish(QPalette &pal) override;
    void polish(QWidget *w) override;
    void unpolish(QWidget *w) override;
    using QCommonStyle::polish;
    using QCommonStyle::unpolish;

    bool eventFilter(QObject *obj, QEvent *ev) override;

    int pixelMetric(PixelMetric m, const QStyleOption *opt = nullptr, const QWidget *w = nullptr) const override;
    int styleHint(StyleHint h, const QStyleOption *opt = nullptr, const QWidget *w = nullptr,
                  QStyleHintReturn *ret = nullptr) const override;
    QSize sizeFromContents(ContentsType ct, const QStyleOption *opt, const QSize &sz,
                           const QWidget *w = nullptr) const override;
    QRect subElementRect(SubElement se, const QStyleOption *opt, const QWidget *w = nullptr) const override;
    QRect subControlRect(ComplexControl cc, const QStyleOptionComplex *opt, SubControl sc,
                         const QWidget *w = nullptr) const override;

    void drawPrimitive(PrimitiveElement pe, const QStyleOption *opt, QPainter *p,
                       const QWidget *w = nullptr) const override;
    void drawControl(ControlElement ce, const QStyleOption *opt, QPainter *p,
                     const QWidget *w = nullptr) const override;
    void drawComplexControl(ComplexControl cc, const QStyleOptionComplex *opt, QPainter *p,
                            const QWidget *w = nullptr) const override;

    QPixmap standardPixmap(StandardPixmap sp, const QStyleOption *opt = nullptr,
                           const QWidget *w = nullptr) const override;
    QIcon standardIcon(StandardPixmap sp, const QStyleOption *opt = nullptr,
                       const QWidget *w = nullptr) const override;
    int layoutSpacing(QSizePolicy::ControlType c1, QSizePolicy::ControlType c2, Qt::Orientation o,
                      const QStyleOption *opt = nullptr, const QWidget *w = nullptr) const override;

    // 0..1 phase of the marquee animation (shared by all busy progress bars)
    qreal marqueePhase() const;

private:
    void drawScrollBar(const QStyleOptionSlider *o, QPainter *p, const QWidget *w) const;
    void drawSlider(const QStyleOptionSlider *o, QPainter *p, const QWidget *w) const;
    void drawComboBox(const QStyleOptionComboBox *o, QPainter *p, const QWidget *w) const;
    void drawSpinBox(const QStyleOptionSpinBox *o, QPainter *p, const QWidget *w) const;
    void drawGroupBox(const QStyleOptionGroupBox *o, QPainter *p, const QWidget *w) const;
    void drawTitleBar(const QStyleOptionTitleBar *o, QPainter *p, const QWidget *w) const;

    void drawMenuItem(const QStyleOptionMenuItem *o, QPainter *p, const QWidget *w) const;
    void drawMenuBarItem(const QStyleOptionMenuItem *o, QPainter *p, const QWidget *w) const;
    void drawTabShape(const QStyleOptionTab *o, QPainter *p, const QWidget *w) const;
    void drawProgress(const QStyleOptionProgressBar *o, QPainter *p, const QWidget *w, bool groove,
                      bool contents) const;
    void drawHeaderSection(const QStyleOptionHeader *o, QPainter *p, const QWidget *w) const;
    void drawCheckIndicator(const QStyleOption *o, QPainter *p, bool radio) const;
    void drawEditFrame(const QStyleOption *o, QPainter *p, const QWidget *w, bool fill) const;
    void drawPushButtonBevel(const QStyleOptionButton *o, QPainter *p, const QWidget *w) const;
    void drawToolButtonBevel(const QStyleOption *o, QPainter *p, const QWidget *w) const;
    void drawFocusRect(const QStyleOption *o, QPainter *p) const;

    static bool isEditLike(const QWidget *w);
    bool followsDesktop() const;
    void tickBusyBars();

    bool m_dark = false;
    Config m_cfg;   // effective user configuration
    QSet<QObject *> m_busyBars;
    QTimer m_busyTimer;
    QElapsedTimer m_clock;
};

} // namespace Win10
