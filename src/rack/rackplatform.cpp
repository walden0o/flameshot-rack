// SPDX-License-Identifier: GPL-3.0-or-later
// SPDX-FileCopyrightText: 2026 flameshot-rack contributors

#include "rackplatform.h"

#include <QGuiApplication>

namespace rackplatform {

bool rackSupported()
{
#if defined(Q_OS_MACOS) || defined(Q_OS_WIN)
    return true;
#else
    // Wayland compositors do not expose the global pointer position, which
    // the edge-hover detection relies on.
    return QGuiApplication::platformName() == QLatin1String("xcb");
#endif
}

bool hotkeysSelfRegistered()
{
#if defined(Q_OS_MACOS) || defined(Q_OS_WIN)
    return true;
#else
    return false;
#endif
}

} // namespace rackplatform
