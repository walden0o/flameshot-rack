// SPDX-License-Identifier: GPL-3.0-or-later
// SPDX-FileCopyrightText: 2026 flameshot-rack contributors

#pragma once

#include <QApplication>
#include <QHash>
#include <QPalette>
#include <QString>

// Light/dark token sets for the settings window and its hand-painted
// widgets. The settings stylesheet references tokens (@name@) which
// ConfigWindow substitutes from here, so one stylesheet serves both modes.
namespace settingstheme {

inline bool dark()
{
    // Explicit override wins: some platform themes misreport the palette.
    const QByteArray forced = qgetenv("SNAPRACK_SETTINGS_THEME");
    if (forced == "dark") {
        return true;
    }
    if (forced == "light") {
        return false;
    }
    return QApplication::palette()
             .color(QPalette::Window)
             .lightness() < 128;
}

inline QHash<QString, QString> tokens()
{
    if (dark()) {
        return {
            { QStringLiteral("windowBg"), QStringLiteral("#1E1E1E") },
            { QStringLiteral("pageBg"), QStringLiteral("#242424") },
            { QStringLiteral("cardBg"), QStringLiteral("#2E2E2E") },
            { QStringLiteral("cardHoverBg"), QStringLiteral("#363636") },
            { QStringLiteral("sidebarBg"), QStringLiteral("#1E1E1E") },
            { QStringLiteral("sidebarHover"), QStringLiteral("#333333") },
            { QStringLiteral("sidebarSelected"), QStringLiteral("#3F3F3F") },
            { QStringLiteral("border"), QStringLiteral("#474747") },
            { QStringLiteral("text"), QStringLiteral("#ECECEC") },
            { QStringLiteral("textSecondary"), QStringLiteral("#BDBDBD") },
            { QStringLiteral("textMuted"), QStringLiteral("#9A9A9A") },
            { QStringLiteral("inputBg"), QStringLiteral("#1A1A1A") },
            { QStringLiteral("rowHover"), QStringLiteral("#383838") },
            { QStringLiteral("rowFocus"), QStringLiteral("#303030") },
            { QStringLiteral("pillOff"), QStringLiteral("#565656") },
            { QStringLiteral("buttonBg"), QStringLiteral("#333333") },
            { QStringLiteral("buttonHoverBg"), QStringLiteral("#3D3D3D") },
            { QStringLiteral("menuSelectedBg"), QStringLiteral("#3A5F8A") },
        };
    }
    return {
        { QStringLiteral("windowBg"), QStringLiteral("#F6F5F4") },
        { QStringLiteral("pageBg"), QStringLiteral("#FFFFFF") },
        { QStringLiteral("cardBg"), QStringLiteral("#FFFFFF") },
        { QStringLiteral("cardHoverBg"), QStringLiteral("#FCFCFB") },
        { QStringLiteral("sidebarBg"), QStringLiteral("#F6F5F4") },
        { QStringLiteral("sidebarHover"), QStringLiteral("#EDEDEB") },
        { QStringLiteral("sidebarSelected"), QStringLiteral("#E0E0DC") },
        { QStringLiteral("border"), QStringLiteral("#DCDAD7") },
        { QStringLiteral("text"), QStringLiteral("#2C2C2C") },
        { QStringLiteral("textSecondary"), QStringLiteral("#4A4A4A") },
        { QStringLiteral("textMuted"), QStringLiteral("#7A7A7A") },
        { QStringLiteral("inputBg"), QStringLiteral("#F6F5F4") },
        { QStringLiteral("rowHover"), QStringLiteral("#F0EFEE") },
        { QStringLiteral("rowFocus"), QStringLiteral("#F6F5F4") },
        { QStringLiteral("pillOff"), QStringLiteral("#DCDAD7") },
        { QStringLiteral("buttonBg"), QStringLiteral("#FFFFFF") },
        { QStringLiteral("buttonHoverBg"), QStringLiteral("#F6F5F4") },
        { QStringLiteral("menuSelectedBg"), QStringLiteral("#EBF3FD") },
    };
}

inline QString token(const QString& name)
{
    return tokens().value(name);
}

// Shared accent, identical in both modes.
inline QString accent()
{
    return QStringLiteral("#3584E4");
}

} // namespace settingstheme
