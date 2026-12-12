// SPDX-License-Identifier: GPL-3.0-or-later
// SPDX-FileCopyrightText: 2026 flameshot-rack contributors

#include "switchrow.h"

#include "settingstheme.h"

#include <QEnterEvent>
#include <QPainter>
#include <QStyleOptionFocusRect>

namespace {
constexpr int ROW_HEIGHT = 36;
constexpr int PILL_W = 42;
constexpr int PILL_H = 24;
constexpr int H_MARGIN = 12;
}

SwitchRow::SwitchRow(const QString& text, QWidget* parent)
  : QCheckBox(text, parent)
{
    setCursor(Qt::PointingHandCursor);
}

QSize SwitchRow::sizeHint() const
{
    return { 200, ROW_HEIGHT };
}

bool SwitchRow::hitButton(const QPoint& pos) const
{
    return rect().contains(pos);
}

void SwitchRow::enterEvent(QEnterEvent* event)
{
    update();
    QCheckBox::enterEvent(event);
}

void SwitchRow::leaveEvent(QEvent* event)
{
    update();
    QCheckBox::leaveEvent(event);
}

void SwitchRow::focusInEvent(QFocusEvent* event)
{
    update();
    QCheckBox::focusInEvent(event);
}

void SwitchRow::focusOutEvent(QFocusEvent* event)
{
    update();
    QCheckBox::focusOutEvent(event);
}

void SwitchRow::paintEvent(QPaintEvent*)
{
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);

    const QRect r = rect();

    if ((underMouse() || hasFocus()) && isEnabled()) {
        p.setPen(Qt::NoPen);
        p.setBrush(QColor(
          settingstheme::token(underMouse() ? QStringLiteral("rowHover")
                                            : QStringLiteral("rowFocus"))));
        p.drawRoundedRect(r.adjusted(2, 1, -2, -1), 6, 6);
    }

    // label
    p.setPen(isEnabled()
               ? QColor(settingstheme::token(QStringLiteral("text")))
               : QColor(settingstheme::token(QStringLiteral("textMuted"))));
    QRect textRect = r.adjusted(H_MARGIN, 0, -(PILL_W + H_MARGIN * 2), 0);
    const QString elided =
      fontMetrics().elidedText(text(), Qt::ElideRight, textRect.width());
    p.drawText(textRect, Qt::AlignVCenter | Qt::AlignLeft, elided);

    // pill
    const int pillX = r.right() - H_MARGIN - PILL_W + 1;
    const int pillY = r.center().y() - PILL_H / 2;
    const QRectF track(pillX, pillY, PILL_W, PILL_H);
    const bool on = isChecked();

    p.setPen(Qt::NoPen);
    QColor trackColor(on ? settingstheme::accent()
                         : settingstheme::token(QStringLiteral("pillOff")));
    if (!isEnabled()) {
        trackColor.setAlpha(120);
    }
    p.setBrush(trackColor);
    p.drawRoundedRect(track, PILL_H / 2.0, PILL_H / 2.0);

    const qreal knobR = 9;
    const qreal knobX =
      on ? track.right() - knobR - 3 : track.left() + knobR + 3;
    p.setBrush(QColor("#FFFFFF"));
    p.drawEllipse(QPointF(knobX, track.center().y()), knobR, knobR);
}
