// SPDX-License-Identifier: GPL-3.0-or-later
// SPDX-FileCopyrightText: 2026 flameshot-rack contributors

#pragma once

#include <QAbstractButton>

// A macOS-style pill toggle painted entirely by hand: Qt's style insists on
// drawing the check glyph on top of any styled QCheckBox indicator, which
// corrupts image-based switches.
class PillSwitch : public QAbstractButton
{
    Q_OBJECT
public:
    explicit PillSwitch(QWidget* parent = nullptr);

    QSize sizeHint() const override;

protected:
    void paintEvent(QPaintEvent* event) override;
};
