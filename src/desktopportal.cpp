/*
 * SPDX-FileCopyrightText: 2016 Red Hat Inc
 *
 * SPDX-License-Identifier: LGPL-2.0-or-later
 *
 * SPDX-FileCopyrightText: 2016 Jan Grulich <jgrulich@redhat.com>
 */

#include "desktopportal.h"
#include "desktopportal_debug.h"
#include "session.h"

#include <QDBusConnection>
#include <QDBusServiceWatcher>

#include "access.h"
#include "account.h"
#include "appchooser.h"
#include "background.h"
#ifdef HAVE_WAYLAND
#include "clipboard.h"
#endif
#include "dynamiclauncher.h"
#include "email.h"
#include "filechooser.h"
#include "globalshortcuts.h"
#include "inhibit.h"
#include "inputcapture.h"
#include "print.h"
#ifdef HAVE_WAYLAND
#include "remotedesktop.h"
#endif
#ifdef HAVE_WAYLAND
#include "screencast.h"
#endif
#include "screenshot.h"
#include "settings.h"
#include "usb.h"
#include "wallpaper.h"
#ifdef HAVE_WAYLAND
#include "waylandintegration.h"
#endif

DesktopPortal::DesktopPortal(QObject *parent)
    : QObject(parent)
    , m_access(new AccessPortal(this))
    , m_account(new AccountPortal(this))
    , m_appChooser(new AppChooserPortal(this))
    , m_email(new EmailPortal(this))
    , m_fileChooser(new FileChooserPortal(this))
    , m_inhibit(new InhibitPortal(this))
    , m_print(new PrintPortal(this))
    , m_settings(new SettingsPortal(this,
                                    [this](const QDBusError &error) {
                                        sendErrorReply(error.name(), error.message());
                                    }))
    , m_dynamicLauncher(new DynamicLauncherPortal(this))
    , m_frontendWatcher(QStringLiteral("org.freedesktop.portal.Desktop"), QDBusConnection::sessionBus(), QDBusServiceWatcher::WatchForUnregistration)
{
    const QByteArray xdgCurrentDesktop = qgetenv("XDG_CURRENT_DESKTOP");
    if (xdgCurrentDesktop.compare("KDE", Qt::CaseInsensitive) == 0) {
        new GlobalShortcutsPortal(this);

        m_background = new BackgroundPortal(this, this);
#ifdef HAVE_WAYLAND
        m_screenCast = new ScreenCastPortal(this);
#endif
#ifdef HAVE_WAYLAND
        m_remoteDesktop = new RemoteDesktopPortal(this);
#endif
        m_screenshot = new ScreenshotPortal(this);
        new InputCapturePortal(this);
#ifdef HAVE_WAYLAND
        new ClipboardPortal(this);
#endif
        new WallpaperPortal(this);
#ifdef HAVE_WAYLAND
        WaylandIntegration::init();
#endif
    }
    new UsbPortal(this);

    // Fail-safe: close all sessions if the portal frontend disappears without closing them.
    connect(&m_frontendWatcher, &QDBusServiceWatcher::serviceUnregistered, this, [] {
        Session::closeAll();
    });
}

#include "moc_desktopportal.cpp"
