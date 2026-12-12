// SPDX-License-Identifier: GPL-3.0-or-later
// SPDX-FileCopyrightText: 2026 flameshot-rack contributors

#include "pillswitch.h"

#include "settingstheme.h"

#include <QPainter>
#include <QPainterPath>

PillSwitch::PillSwitch(QWidget* parent)
  : QAbstractButton(parent)
{
    setCheckable(true);
    setFixedSize(42, 24);
    setCursor(Qt::PointingHandCursor);
}

QSize PillSwitch::sizeHint() const
{
    return { 42, 24 };
}

void PillSwitch::paintEvent(QPaintEvent*)
{
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);

    const QRectF track(0, 0, 42, 24);
    const bool on = isChecked();

    p.setPen(Qt::NoPen);
    p.setBrush(QColor(on ? settingstheme::accent()
                         : settingstheme::token(QStringLiteral("pillOff"))));
    p.drawRoundedRect(track, 12, 12);

    const qreal knobR = 9;
    const qreal knobX = on ? 30 : 12;
    p.setBrush(QColor("#FFFFFF"));
    p.drawEllipse(QPointF(knobX, 12), knobR, knobR);

    if (!isEnabled()) {
        p.setBrush(QColor(255, 255, 255, 120));
        p.drawRoundedRect(track, 12, 12);
    }
}
