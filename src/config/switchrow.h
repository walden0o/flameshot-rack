// SPDX-License-Identifier: GPL-3.0-or-later
// SPDX-FileCopyrightText: 2026 flameshot-rack contributors

#pragma once

#include <QCheckBox>

// A settings row that looks like a GNOME/macOS switch row — label on the
// left, pill switch on the right — while remaining a plain QCheckBox
// externally, so existing state/signal code keeps working unchanged.
class SwitchRow : public QCheckBox
{
    Q_OBJECT
public:
    explicit SwitchRow(const QString& text, QWidget* parent = nullptr);

    QSize sizeHint() const override;
    // QCheckBox::hitButton defers to the style's click rect, which the
    // settings stylesheet computes as a tiny indicator-only area — most of
    // the row becomes dead to clicks. The whole row is the switch.
    bool hitButton(const QPoint& pos) const override;

protected:
    void paintEvent(QPaintEvent* event) override;
    void enterEvent(QEnterEvent* event) override;
    void leaveEvent(QEvent* event) override;
    void focusInEvent(QFocusEvent* event) override;
    void focusOutEvent(QFocusEvent* event) override;
};
