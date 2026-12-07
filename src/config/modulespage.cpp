// SPDX-License-Identifier: GPL-3.0-or-later
// SPDX-FileCopyrightText: 2017-2019 Alejandro Sirgo Rica & Contributors

#include "modulespage.h"
#include "utils/confighandler.h"

#include <QCheckBox>
#include <QFrame>
#include <QHBoxLayout>
#include <QLabel>
#include <QStyle>
#include <QVBoxLayout>

namespace {

void syncDot(QLabel* dot, bool on)
{
    dot->setProperty("on", on);
    // setProperty alone does not repaint; repolish is required.
    dot->style()->polish(dot);
}

} // namespace

ModulesPage::ModulesPage(QWidget* parent)
  : QWidget(parent)
{
    auto* layout = new QVBoxLayout(this);
    layout->setContentsMargins(24, 20, 24, 24);
    layout->setSpacing(12);
    layout->setAlignment(Qt::AlignTop);

    auto* title = new QLabel(tr("Modules"), this);
    title->setObjectName(QStringLiteral("pageTitle"));
    layout->addWidget(title);

    auto* hint = new QLabel(
      tr("Disabled modules stop their background services and free the tray "
         "slot."),
      this);
    hint->setObjectName(QStringLiteral("hintText"));
    hint->setWordWrap(true);
    layout->addWidget(hint);

    auto* features = new QLabel(tr("Features").toUpper(), this);
    features->setObjectName(QStringLiteral("sectionHeader"));
    layout->addWidget(features);

    ConfigHandler config;

    auto* captureCard =
      createModuleCard(QStringLiteral(":/img/settings/module_capture.svg"),
                       tr("Screenshot & Annotation"),
                       tr("Core capture overlay, tools and tray trigger."),
                       config.screenshotEnabled(),
                       &m_screenshotDot,
                       &m_screenshotToggle);
    layout->addWidget(captureCard);
    connect(m_screenshotToggle, &QCheckBox::toggled, this, [this](bool on) {
        ConfigHandler().setScreenshotEnabled(on);
        syncDot(m_screenshotDot, on);
    });

    auto* clipboardCard = createModuleCard(
      QStringLiteral(":/img/settings/module_clipboard.svg"),
      tr("Clipboard History"),
      tr("Records text and images in the background, independent of the "
         "rack; persisted across restarts until cleared."),
      config.rackClipboardHistory(),
      &m_clipboardDot,
      &m_clipboardToggle);
    layout->addWidget(clipboardCard);
    connect(m_clipboardToggle, &QCheckBox::toggled, this, [this](bool on) {
        ConfigHandler().setRackClipboardHistory(on);
        syncDot(m_clipboardDot, on);
    });

    auto* rackCard =
      createModuleCard(QStringLiteral(":/img/settings/module_rack.svg"),
                       tr("Screenshot Rack"),
                       tr("Clothesline panel at the top screen edge holding "
                          "recent cards."),
                       config.rackEnabled(),
                       &m_rackDot,
                       &m_rackToggle);
    layout->addWidget(rackCard);
    connect(m_rackToggle, &QCheckBox::toggled, this, [this](bool on) {
        ConfigHandler().setRackEnabled(on);
        syncDot(m_rackDot, on);
    });

    layout->addStretch();
}

QWidget* ModulesPage::createModuleCard(const QString& iconPath,
                                       const QString& title,
                                       const QString& description,
                                       bool checked,
                                       QLabel** dotOut,
                                       QCheckBox** toggleOut)
{
    auto* card = new QFrame(this);
    card->setObjectName(QStringLiteral("moduleCard"));
    card->setFixedHeight(88);
    auto* row = new QHBoxLayout(card);
    row->setContentsMargins(16, 16, 16, 16);
    row->setSpacing(16);

    auto* icon = new QLabel(card);
    icon->setFixedSize(32, 32);
    icon->setAlignment(Qt::AlignTop);
    icon->setContentsMargins(0, 2, 0, 0);
    icon->setPixmap(QIcon(iconPath).pixmap(32, 32));
    row->addWidget(icon, 0, Qt::AlignTop);

    auto* textBlock = new QVBoxLayout;
    textBlock->setSpacing(4);
    auto* titleRow = new QHBoxLayout;
    titleRow->setSpacing(8);
    auto* dot = new QLabel(card);
    dot->setObjectName(QStringLiteral("statusDot"));
    syncDot(dot, checked);
    titleRow->addWidget(dot, 0, Qt::AlignVCenter);
    auto* titleLabel = new QLabel(title, card);
    titleLabel->setObjectName(QStringLiteral("moduleTitle"));
    titleRow->addWidget(titleLabel);
    titleRow->addStretch();
    textBlock->addLayout(titleRow);

    auto* desc = new QLabel(description, card);
    desc->setObjectName(QStringLiteral("moduleDesc"));
    desc->setWordWrap(true);
    textBlock->addWidget(desc);
    row->addLayout(textBlock, 1);

    auto* toggle = new QCheckBox(card);
    toggle->setObjectName(QStringLiteral("moduleSwitch"));
    toggle->setAccessibleName(title);
    toggle->setAccessibleDescription(description);
    toggle->setChecked(checked);
    row->addWidget(toggle, 0, Qt::AlignRight | Qt::AlignVCenter);

    *dotOut = dot;
    *toggleOut = toggle;
    return card;
}

void ModulesPage::updateComponents()
{
    ConfigHandler config;
    m_screenshotToggle->setChecked(config.screenshotEnabled());
    syncDot(m_screenshotDot, config.screenshotEnabled());
    m_clipboardToggle->setChecked(config.rackClipboardHistory());
    syncDot(m_clipboardDot, config.rackClipboardHistory());
    m_rackToggle->setChecked(config.rackEnabled());
    syncDot(m_rackDot, config.rackEnabled());
}
