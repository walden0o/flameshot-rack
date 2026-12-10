// SPDX-License-Identifier: GPL-3.0-or-later
// SPDX-FileCopyrightText: 2026 flameshot-rack contributors

#pragma once

#include <QObject>
#include <QVector>

#if defined(Q_OS_MACOS)

#include <Carbon/Carbon.h>

/**
 * @brief macOS global hotkey owner using Carbon RegisterEventHotKey.
 *
 * The Windows counterpart (GlobalShortcutFilter) registers fixed hotkeys once
 * and never releases them. On macOS the registration is module-aware: while
 * the screenshot module (screenshotEnabled config) is off, the hotkeys are
 * unregistered at the system level so other applications can use those key
 * combinations; they are registered again when the module is re-enabled.
 * Configuration changes are picked up through ConfigHandler::fileChanged.
 */
class MacGlobalShortcutManager : public QObject
{
    Q_OBJECT
public:
    explicit MacGlobalShortcutManager(QObject* parent = nullptr);
    ~MacGlobalShortcutManager() override;

private:
    void reloadConfiguration();
    void registerHotkeys();
    void unregisterHotkeys();

    struct Registration
    {
        EventHotKeyRef reference = nullptr;
    };
    QVector<Registration> m_registrations;
    QString m_activeSequence;
    bool m_eventHandlerInstalled = false;
};

#endif // Q_OS_MACOS
