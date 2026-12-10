// SPDX-License-Identifier: GPL-3.0-or-later
// SPDX-FileCopyrightText: 2017-2019 Alejandro Sirgo Rica & Contributors

#include "globalshortcutfilter.h"
#include "core/flameshot.h"
#include "utils/abstractlogger.h"
#include "utils/confighandler.h"

#include <qt_windows.h>

namespace {
constexpr int CaptureHotkeyId = 1;
constexpr int HistoryHotkeyId = 2;
}

GlobalShortcutFilter::GlobalShortcutFilter(QObject* parent)
  : QObject(parent)
{
    reloadConfiguration();
    QObject::connect(ConfigHandler::getInstance(),
                     &ConfigHandler::fileChanged,
                     this,
                     [this] { reloadConfiguration(); });
}

GlobalShortcutFilter::~GlobalShortcutFilter()
{
    unregisterHotkeys();
}

void GlobalShortcutFilter::reloadConfiguration()
{
    if (!ConfigHandler().screenshotEnabled()) {
        // Release the system-wide registrations while the screenshot module is
        // off so other applications can use these key combinations.
        unregisterHotkeys();
        return;
    }
    registerHotkeys();
}

void GlobalShortcutFilter::registerHotkeys()
{
    if (!m_captureRegistered) {
        m_captureRegistered = RegisterHotKey(
          nullptr, CaptureHotkeyId, MOD_NOREPEAT, VK_SNAPSHOT);
        if (!m_captureRegistered) {
            AbstractLogger::warning()
              << QObject::tr("Failed to register the Print Screen hotkey: "
                             "another application may already use it");
        }
    }

#ifdef ENABLE_IMGUR
    if (!m_historyRegistered) {
        m_historyRegistered =
          RegisterHotKey(nullptr,
                         HistoryHotkeyId,
                         MOD_SHIFT | MOD_NOREPEAT,
                         VK_SNAPSHOT);
        if (!m_historyRegistered) {
            AbstractLogger::warning()
              << QObject::tr("Failed to register the screenshot history "
                             "hotkey: another application may already use it");
        }
    }
#endif
}

void GlobalShortcutFilter::unregisterHotkeys()
{
    if (m_captureRegistered) {
        UnregisterHotKey(nullptr, CaptureHotkeyId);
        m_captureRegistered = false;
    }
    if (m_historyRegistered) {
        UnregisterHotKey(nullptr, HistoryHotkeyId);
        m_historyRegistered = false;
    }
}

bool GlobalShortcutFilter::nativeEventFilter(const QByteArray& eventType,
                                             void* message,
                                             qintptr* result)
{
    Q_UNUSED(eventType)
    Q_UNUSED(result)

    MSG* msg = static_cast<MSG*>(message);
    if (msg->message == WM_HOTKEY && ConfigHandler().screenshotEnabled()) {
        // TODO: this is just a temporary workaround; proper global
        // support would need custom shortcuts defined by the user.
        const quint32 keycode = HIWORD(msg->lParam);
        const quint32 modifiers = LOWORD(msg->lParam);
#ifdef ENABLE_IMGUR
        // Show screenshots history
        if (VK_SNAPSHOT == keycode && MOD_SHIFT == modifiers) {
            Flameshot::instance()->history();
            return true;
        }
#endif
        // Capture screen
        if (VK_SNAPSHOT == keycode && 0 == modifiers) {
            Flameshot::instance()->requestCapture(
              CaptureRequest(CaptureRequest::GRAPHICAL_MODE));
            return true;
        }
    }
    return false; // Forward event to Qt
}
