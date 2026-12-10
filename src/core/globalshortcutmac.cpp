// SPDX-License-Identifier: GPL-3.0-or-later
// SPDX-FileCopyrightText: 2026 flameshot-rack contributors

#include "globalshortcutmac.h"

#if defined(Q_OS_MACOS)

#include "core/flameshot.h"
#include "utils/abstractlogger.h"
#include "utils/confighandler.h"

#include <QKeySequence>
#include <QtMath>

namespace {

constexpr OSType kFlameshotHotkeySignature =
  (static_cast<OSType>('f') << 24U) | (static_cast<OSType>('l') << 16U) |
  (static_cast<OSType>('s') << 8U) | static_cast<OSType>('h');

// Carbon virtual key codes are keyboard-layout independent. Only printable
// keys that map one-to-one to a Qt key are supported; anything else makes the
// sequence invalid and the hotkey is skipped with a warning.
quint32 macVirtualKeyCode(Qt::Key key, bool* ok)
{
    *ok = true;
    switch (key) {
        // ANSI letters, virtual key codes follow the physical key positions
        case Qt::Key_A:
            return 0x00;
        case Qt::Key_S:
            return 0x01;
        case Qt::Key_D:
            return 0x02;
        case Qt::Key_F:
            return 0x03;
        case Qt::Key_H:
            return 0x04;
        case Qt::Key_G:
            return 0x05;
        case Qt::Key_Z:
            return 0x06;
        case Qt::Key_X:
            return 0x07;
        case Qt::Key_C:
            return 0x08;
        case Qt::Key_V:
            return 0x09;
        case Qt::Key_B:
            return 0x0B;
        case Qt::Key_Q:
            return 0x0C;
        case Qt::Key_W:
            return 0x0D;
        case Qt::Key_E:
            return 0x0E;
        case Qt::Key_R:
            return 0x0F;
        case Qt::Key_Y:
            return 0x10;
        case Qt::Key_T:
            return 0x11;
        case Qt::Key_O:
            return 0x1F;
        case Qt::Key_U:
            return 0x20;
        case Qt::Key_I:
            return 0x22;
        case Qt::Key_P:
            return 0x23;
        case Qt::Key_L:
            return 0x25;
        case Qt::Key_J:
            return 0x26;
        case Qt::Key_K:
            return 0x28;
        case Qt::Key_N:
            return 0x2D;
        case Qt::Key_M:
            return 0x2E;
        // Digits
        case Qt::Key_1:
            return 0x12;
        case Qt::Key_2:
            return 0x13;
        case Qt::Key_3:
            return 0x14;
        case Qt::Key_4:
            return 0x15;
        case Qt::Key_6:
            return 0x16;
        case Qt::Key_5:
            return 0x17;
        case Qt::Key_9:
            return 0x19;
        case Qt::Key_7:
            return 0x1A;
        case Qt::Key_8:
            return 0x1C;
        case Qt::Key_0:
            return 0x1D;
        // Function keys
        case Qt::Key_F1:
            return 0x7A;
        case Qt::Key_F2:
            return 0x78;
        case Qt::Key_F3:
            return 0x63;
        case Qt::Key_F4:
            return 0x76;
        case Qt::Key_F5:
            return 0x60;
        case Qt::Key_F6:
            return 0x61;
        case Qt::Key_F7:
            return 0x62;
        case Qt::Key_F8:
            return 0x64;
        case Qt::Key_F9:
            return 0x65;
        case Qt::Key_F10:
            return 0x6D;
        case Qt::Key_F11:
            return 0x67;
        case Qt::Key_F12:
            return 0x6F;
        // Whitespace and editing keys
        case Qt::Key_Space:
            return 0x31;
        case Qt::Key_Tab:
            return 0x30;
        case Qt::Key_Return:
        case Qt::Key_Enter:
            return 0x24;
        case Qt::Key_Escape:
            return 0x35;
        case Qt::Key_Backspace:
            return 0x33;
        // Punctuation on the ANSI layout
        case Qt::Key_Minus:
            return 0x1B;
        case Qt::Key_Equal:
            return 0x18;
        case Qt::Key_BracketLeft:
            return 0x21;
        case Qt::Key_BracketRight:
            return 0x1E;
        case Qt::Key_Backslash:
            return 0x2A;
        case Qt::Key_Semicolon:
            return 0x29;
        case Qt::Key_Apostrophe:
            return 0x27;
        case Qt::Key_Comma:
            return 0x2B;
        case Qt::Key_Period:
            return 0x2F;
        case Qt::Key_Slash:
            return 0x2C;
        default:
            *ok = false;
            return 0;
    }
}

quint32 macCarbonModifiers(Qt::KeyboardModifiers modifiers)
{
    quint32 carbon = 0;
    // Qt-on-macOS convention: ControlModifier is the Command key and
    // MetaModifier is the physical Control key.
    if (modifiers.testFlag(Qt::ControlModifier)) {
        carbon |= cmdKey;
    }
    if (modifiers.testFlag(Qt::MetaModifier)) {
        carbon |= controlKey;
    }
    if (modifiers.testFlag(Qt::AltModifier)) {
        carbon |= optionKey;
    }
    if (modifiers.testFlag(Qt::ShiftModifier)) {
        carbon |= shiftKey;
    }
    return carbon;
}

bool parseHotkey(const QString& text, quint32* keyCode, quint32* modifiers)
{
    const QKeySequence sequence =
      QKeySequence::fromString(text, QKeySequence::PortableText);
    if (sequence.count() != 1) {
        return false;
    }
    const QKeyCombination combination = sequence[0];
    const Qt::Key key = combination.key();
    if (key == Qt::Key_unknown) {
        return false;
    }
    bool ok = false;
    const quint32 nativeKey = macVirtualKeyCode(key, &ok);
    if (!ok) {
        return false;
    }
    *keyCode = nativeKey;
    *modifiers = macCarbonModifiers(combination.keyboardModifiers());
    return true;
}

OSStatus hotkeyEventHandler(EventHandlerCallRef, EventRef event, void*)
{
    // The press originates from a globally registered hotkey; the only
    // action wired today is a graphical capture, matching the Windows filter.
    Flameshot::instance()->requestCapture(
      CaptureRequest(CaptureRequest::GRAPHICAL_MODE));
    return noErr;
}

} // namespace

MacGlobalShortcutManager::MacGlobalShortcutManager(QObject* parent)
  : QObject(parent)
{
    const EventTypeSpec eventTypes[] = {
        { kEventClassKeyboard, kEventHotKeyPressed },
    };
    const OSStatus status = InstallEventHandler(GetApplicationEventTarget(),
                                                hotkeyEventHandler,
                                                1,
                                                eventTypes,
                                                nullptr,
                                                nullptr);
    m_eventHandlerInstalled = (status == noErr);
    if (!m_eventHandlerInstalled) {
        AbstractLogger::warning()
          << QObject::tr("Failed to install the Carbon hotkey event handler");
    }

    reloadConfiguration();
    QObject::connect(ConfigHandler::getInstance(),
                     &ConfigHandler::fileChanged,
                     this,
                     [this] { reloadConfiguration(); });
}

MacGlobalShortcutManager::~MacGlobalShortcutManager()
{
    unregisterHotkeys();
}

void MacGlobalShortcutManager::reloadConfiguration()
{
    const bool enabled = ConfigHandler().screenshotEnabled();
    const QString sequence = ConfigHandler().globalHotkey().trimmed();
    if (!enabled) {
        // The screenshot module releases its native registrations so other
        // applications can use those key combinations.
        unregisterHotkeys();
        m_activeSequence.clear();
        return;
    }
    if (m_activeSequence == sequence && !m_registrations.isEmpty()) {
        return;
    }
    unregisterHotkeys();
    m_activeSequence = sequence;
    registerHotkeys();
}

void MacGlobalShortcutManager::registerHotkeys()
{
    if (!m_eventHandlerInstalled || m_activeSequence.isEmpty()) {
        return;
    }
    quint32 keyCode = 0;
    quint32 modifiers = 0;
    if (!parseHotkey(m_activeSequence, &keyCode, &modifiers)) {
        AbstractLogger::warning()
          << QObject::tr("Unsupported global hotkey sequence: %1")
               .arg(m_activeSequence);
        m_activeSequence.clear();
        return;
    }
    EventHotKeyRef reference = nullptr;
    const EventHotKeyID id{ kFlameshotHotkeySignature, 1 };
    const OSStatus status = RegisterEventHotKey(keyCode,
                                                modifiers,
                                                id,
                                                GetApplicationEventTarget(),
                                                kEventHotKeyExclusive,
                                                &reference);
    if (status != noErr) {
        AbstractLogger::warning()
          << QObject::tr(
               "Failed to register the global hotkey %1 (status %2): another "
               "application may already use it")
               .arg(m_activeSequence)
               .arg(static_cast<qint64>(status));
        return;
    }
    m_registrations.append({ reference });
}

void MacGlobalShortcutManager::unregisterHotkeys()
{
    for (const Registration& registration : m_registrations) {
        if (registration.reference != nullptr) {
            UnregisterEventHotKey(registration.reference);
        }
    }
    m_registrations.clear();
}

#endif // Q_OS_MACOS
