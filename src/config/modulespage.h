// SPDX-License-Identifier: GPL-3.0-or-later
// SPDX-FileCopyrightText: 2017-2019 Alejandro Sirgo Rica & Contributors

#pragma once

#include <QWidget>

class QCheckBox;
class QLabel;

// The landing page of the settings window: one rich card per feature
// module (screenshot, clipboard history, rack), each with an icon, a
// description, a status dot and a pill switch.
class ModulesPage : public QWidget
{
    Q_OBJECT
public:
    explicit ModulesPage(QWidget* parent = nullptr);

    void updateComponents();

private:
    struct ModuleRow
    {
        QCheckBox* toggle;
        QLabel* dot;
    };

    QWidget* createModuleCard(const QString& iconPath,
                              const QString& title,
                              const QString& description,
                              bool checked,
                              QLabel** dotOut,
                              QCheckBox** toggleOut);

    QCheckBox* m_screenshotToggle;
    QCheckBox* m_clipboardToggle;
    QCheckBox* m_rackToggle;
    QLabel* m_screenshotDot;
    QLabel* m_clipboardDot;
    QLabel* m_rackDot;
};
