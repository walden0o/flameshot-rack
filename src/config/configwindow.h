// SPDX-License-Identifier: GPL-3.0-or-later
// SPDX-FileCopyrightText: 2017-2019 Alejandro Sirgo Rica & Contributors

#pragma once

#include <QWidget>

class FileNameEditor;
class ShortcutsWidget;
class GeneralConf;
class ModulesPage;
class QFileSystemWatcher;
class VisualsEditor;
class QListWidget;
class QStackedWidget;
class QIcon;

class ConfigWindow : public QWidget
{
    Q_OBJECT
public:
    explicit ConfigWindow(QWidget* parent = nullptr);

signals:
    void updateChildren();

protected:
    void keyPressEvent(QKeyEvent*);

private:
    QListWidget* m_navList;
    QStackedWidget* m_stack;

    FileNameEditor* m_filenameEditor;
    QWidget* m_filenameEditorTab;

    ShortcutsWidget* m_shortcuts;
    QWidget* m_shortcutsTab;

    GeneralConf* m_generalConfig;
    QWidget* m_generalConfigTab;

    VisualsEditor* m_visuals;
    QWidget* m_visualsTab;

    ModulesPage* m_modulesPage = nullptr;
    QWidget* m_modulesTab;

    void addPage(QWidget* widget,
                 const QIcon& icon,
                 const QString& title,
                 QWidget*& tabOut);
    void initErrorIndicator(QWidget* tab, QWidget* widget);
};
