/*
 * SPDX-FileCopyrightText: 2016 Red Hat Inc
 *
 * SPDX-License-Identifier: LGPL-2.0-or-later
 *
 * SPDX-FileCopyrightText: 2016 Jan Grulich <jgrulich@redhat.com>
 */

#ifndef XDG_DESKTOP_PORTAL_KDE_DESKTOP_PORTAL_H
#define XDG_DESKTOP_PORTAL_KDE_DESKTOP_PORTAL_H

#include <QDBusContext>
#include <QDBusServiceWatcher>
#include <QObject>

class AccessPortal;
class AccountPortal;
class AppChooserPortal;
class BackgroundPortal;
class EmailPortal;
class FileChooserPortal;
class InhibitPortal;
class PrintPortal;
class ScreenshotPortal;
class SettingsPortal;
#ifdef HAVE_WAYLAND
class ScreenCastPortal;
#endif
#ifdef HAVE_WAYLAND
class RemoteDesktopPortal;
#endif
class DynamicLauncherPortal;

class DesktopPortal : public QObject, public QDBusContext
{
    Q_OBJECT
public:
    explicit DesktopPortal(QObject *parent = nullptr);

private:
    AccessPortal *const m_access;
    AccountPortal *const m_account;
    AppChooserPortal *const m_appChooser;
    BackgroundPortal *m_background = nullptr;
    EmailPortal *const m_email;
    FileChooserPortal *const m_fileChooser;
    InhibitPortal *const m_inhibit;
    PrintPortal *const m_print;
    ScreenshotPortal *m_screenshot = nullptr;
    SettingsPortal *const m_settings;
#ifdef HAVE_WAYLAND
    ScreenCastPortal *m_screenCast = nullptr;
#endif
#ifdef HAVE_WAYLAND
    RemoteDesktopPortal *m_remoteDesktop = nullptr;
#endif
    DynamicLauncherPortal *const m_dynamicLauncher;
    QDBusServiceWatcher m_frontendWatcher;
};

#endif // XDG_DESKTOP_PORTAL_KDE_DESKTOP_PORTAL_H
