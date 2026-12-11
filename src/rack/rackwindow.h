// SPDX-License-Identifier: GPL-3.0-or-later
// SPDX-FileCopyrightText: 2017-2019 Alejandro Sirgo Rica & Contributors

#pragma once

#include "rackcontentmodel.h"
#include "rackentry.h"
#include "rackhoverpolicy.h"

#include <QDir>
#include <QElapsedTimer>
#include <QPropertyAnimation>
#include <QSet>
#include <QTimer>
#include <QWidget>

class QPainter;
#include <optional>

class QLabel;
class QLineEdit;
class QListWidget;
class QListWidgetItem;
class QToolButton;
class QScreen;

// Frameless always-on-top strip: a thin capsule handle at the top screen edge
// that expands into a clothesline of screenshot cards on hover.
class RackWindow final : public QWidget
{
    Q_OBJECT
public:
    RackWindow(RackContentModel& model, RackContentModel& clipboardModel);
    ~RackWindow() override;

    enum class View
    {
        Screenshots,
        Clipboard
    };

    void setClipboardHistoryEnabled(bool enabled);
    void setView(View view);
    [[nodiscard]] View view() const;
    void showClipboardHistory();
    void setDisplayMode(const QString& mode);
    void setPosition(const QString& position);
    void updateVisibility();
    void setCaptureActive(const QString& source, bool active);
    void setServiceEnabled(bool enabled);
    void toggle();
    void expand(bool activate = false);
    void dismiss();
    void collapse();
    [[nodiscard]] bool expanded() const;

signals:
    void copyRequested(const RackEntry& entry);
    void settingsRequested();

protected:
    void paintEvent(QPaintEvent* event) override;
    void resizeEvent(QResizeEvent* event) override;
    void changeEvent(QEvent* event) override;
    void closeEvent(QCloseEvent* event) override;
    void mousePressEvent(QMouseEvent* event) override;
    void keyPressEvent(QKeyEvent* event) override;

private:
    void paintRope(QPainter& painter);
    friend class RopeOverlay;
    [[nodiscard]] RackContentModel& currentModel() const;
    [[nodiscard]] bool interacting() const;
    [[nodiscard]] RackInteractionState interactionState() const;
    [[nodiscard]] QRect targetGeometry(bool expanded) const;
    [[nodiscard]] bool pointerInHoverArea(const QPoint& cursor) const;
    void animate(bool expanded);
    void trackPointer();
    void refresh();
    [[nodiscard]] std::optional<RackEntry> entry(const QString& id) const;
    QString exportEntry(const RackEntry& value);
    void removeExportedFile(const QString& id);
    void purgeExportedFiles();
    [[nodiscard]] static QDir exportDirectory();
    void dragEntry(const QString& id);
    void openEntry(const RackEntry& selected);
    void contextMenu(const QPoint& point);
    void finishInteraction();
    void retranslateUi();

    RackContentModel& m_model;
    RackContentModel& m_clipboardModel;
    QScreen* m_screen;
    View m_view = View::Screenshots;
    QString m_mode = QStringLiteral("hover");
    QString m_position = QStringLiteral("right");
    bool m_expanded = false;
    bool m_serviceEnabled = true;
    bool m_clipboardEnabled = false;
    bool m_refreshPending = false;
    int m_interactionDepth = 0;
    QSet<QString> m_captureSources;
    QWidget* m_body;
    QLabel* m_empty;
    QLabel* m_hint;
    QToolButton* m_settings;
    QToolButton* m_close;
    QToolButton* m_screenshotsTab;
    QToolButton* m_clipboardTab;
    QToolButton* m_clearHistory;
    QLineEdit* m_search;
    QListWidget* m_list;
    QWidget* m_ropeOverlay;
    QTimer m_closeTimer;
    QTimer m_pointerTimer;
    QElapsedTimer m_hotZoneSince;
    bool m_clickBlocked = false;
    QPropertyAnimation m_animation;
};
