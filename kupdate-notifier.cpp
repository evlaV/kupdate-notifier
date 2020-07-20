/*
 * SPDX-License-Identifier: LGPL-2.1+
 *
 * Copyright © 2020 Collabora Ltd.
 *
 * This file is part of kupdate-notifier.
 *
 * kupdate-notifier is free software; you can redistribute it and/or modify it
 * under the terms of the GNU Lesser General Public License as published by the
 * Free Software Foundation; either version 2.1 of the License, or (at your
 * option) any later version.
 *
 * This file is based on knotifications (tests/kstatusnotifieritemtest.cpp).
 *
 * Copyright 2009 by Marco Martin <notmart@gmail.com>
 */

#include "kupdate-notifier.h"

#include <kstatusnotifieritem.h>
#include <QLabel>
#include <QMenu>
#include <QDBusMessage>
#include <QDBusPendingCall>
#include <QDBusConnection>
#include <QApplication>

#include <QDebug>

UpdateStatusNotifierItem::UpdateStatusNotifierItem(QObject *parent, KStatusNotifierItem *tray)
    : QObject(parent)
    , m_checkForUpdate(QStringLiteral("Check for update"), tray->contextMenu())
    , m_rebootAndUpdate(QStringLiteral("Reboot and update"), tray->contextMenu())
{
    QMenu *menu = tray->contextMenu();
    m_tray = tray;

    connect(&m_process, QOverload<QProcess::ProcessError>::of(&QProcess::errorOccurred), this, &UpdateStatusNotifierItem::errorOccurred);
    connect(&m_process, QOverload<int, QProcess::ExitStatus>::of(&QProcess::finished), this, &UpdateStatusNotifierItem::finished);
    connect(&m_process, SIGNAL(readyReadStandardError()), this, SLOT(readyReadStandardError()));
    connect(&m_process, SIGNAL(started()), this, SLOT(started()));
    connect(&m_process, SIGNAL(stateChanged(QProcess::ProcessState)), this, SLOT(stateChanged(QProcess::ProcessState)));

    QAction *needsAttention = new QAction(QStringLiteral("Set needs attention"), menu);
    QAction *active = new QAction(QStringLiteral("Set active"), menu);
    QAction *passive = new QAction(QStringLiteral("Set passive"), menu);

    menu->addAction(&m_checkForUpdate);
    menu->addAction(&m_rebootAndUpdate);
    menu->addAction(needsAttention);
    menu->addAction(active);
    menu->addAction(passive);

    connect(&m_checkForUpdate, &QAction::triggered, this, &UpdateStatusNotifierItem::checkForUpdate);
    connect(&m_rebootAndUpdate, &QAction::triggered, this, &UpdateStatusNotifierItem::rebootAndUpdate);
    connect(needsAttention, &QAction::triggered, this, &UpdateStatusNotifierItem::setNeedsAttention);
    connect(active, &QAction::triggered, this, &UpdateStatusNotifierItem::setActive);
    connect(passive, &QAction::triggered, this, &UpdateStatusNotifierItem::setPassive);

    m_upToDate = true;
    m_rebootAndUpdate.setDisabled(m_upToDate);

    m_timer.start(0);
    QObject::connect(&m_timer, SIGNAL(timeout()), this, SLOT(checkForUpdate()));
}

void UpdateStatusNotifierItem::checkForUpdate()
{
    if (m_process.state() != QProcess::NotRunning) {
        if (m_checkingForUpdate) {
            qInfo() << "Cancel checking for update!";
            m_process.terminate();
        }
        return;
    }

    m_checkingForUpdate = true;
    m_process.start("kupdate-notifier.action", QStringList() << "check-for-update");
}

void UpdateStatusNotifierItem::rebootAndUpdate()
{
    if (m_process.state() != QProcess::NotRunning)
        return;

    m_checkingForUpdate = false;
    m_process.start("kupdate-notifier.action", QStringList() << "reboot-and-update");
}

void UpdateStatusNotifierItem::setNeedsAttention()
{
    qDebug() << "Asking for attention";
    m_tray->showMessage(QStringLiteral("New update available"), QStringLiteral("A new update is available!"), QStringLiteral("update-low"), 3000);
    m_tray->setStatus(KStatusNotifierItem::NeedsAttention);
}

void UpdateStatusNotifierItem::setActive()
{
    qDebug() << "Systray icon in active state";
    m_tray->setStatus(KStatusNotifierItem::Active);
}

void UpdateStatusNotifierItem::setPassive()
{
    qDebug() << "Systray icon in passive state";
    m_tray->setStatus(KStatusNotifierItem::Passive);
}

void UpdateStatusNotifierItem::errorOccurred(QProcess::ProcessError error)
{
    qWarning() << "An error occured with process!" << error << m_process.errorString();
}

void UpdateStatusNotifierItem::finished(int exitCode, QProcess::ExitStatus exitStatus)
{
    KStatusNotifierItem::ItemStatus status = KStatusNotifierItem::Passive;
    QString title = QStringLiteral("System up-to-date");
    QString message = QStringLiteral("The system is up-to-date!");
    QString icon = QStringLiteral("update-none");
    int timeout = 3000;

    qInfo() << "Process is finished!" << exitCode << exitStatus;
    if (exitStatus != QProcess::NormalExit || exitCode == 127)
        return;

    if (not m_checkingForUpdate) {
        if (exitCode == 0)
            promptReboot();
        return;
    }

    if (exitCode == 0) {
        status = m_upToDate ? KStatusNotifierItem::NeedsAttention : KStatusNotifierItem::Active;
        title = QStringLiteral("Update available");
        message = QStringLiteral("An update is available!");
        icon = QStringLiteral("update-low");
        timeout = 5000;
        m_upToDate = false;
        m_rebootAndUpdate.setDisabled(m_upToDate);
    }

    QByteArray data = m_process.readAllStandardOutput();
    QString output = QString(data).trimmed().toLatin1().data();
    if (output.length() > 0)
        message = output;

    qInfo() << message.toLatin1().data();
    m_tray->setIconByName(icon);
    m_tray->setStatus(status);
    m_tray->showMessage(title, message, icon, timeout);
}

void UpdateStatusNotifierItem::readyReadStandardError()
{
    qDebug() << "Process is ready to read stderror";
    QByteArray data = m_process.readAllStandardError();
    qDebug() << QString(data).trimmed().toLatin1().data();
}

void UpdateStatusNotifierItem::started()
{
    if (not m_checkingForUpdate) {
        qInfo() << "Rebooting for update...";
        m_rebootAndUpdate.setDisabled(true);
        return;
    }

    qInfo() << "Checking for update...";
    m_tray->showMessage(QStringLiteral("Checking for update"), QStringLiteral("Checking for update, please wait..."), QStringLiteral("update-none"), 3000);
}

void UpdateStatusNotifierItem::stateChanged(QProcess::ProcessState newState)
{
    qDebug() << "Process has a state changed" << newState;
    if (not m_checkingForUpdate) {
        m_rebootAndUpdate.setDisabled(false);
	return;
    }

    if (newState != QProcess::NotRunning) {
        m_checkForUpdate.setText("Cancel");
        m_timer.stop();
        return;
    }

    m_checkForUpdate.setText("Check for update");
    m_timer.start(3600000);
}

void UpdateStatusNotifierItem::promptReboot() {
    QDBusConnection::sessionBus().asyncCall(
        QDBusMessage::createMethodCall(QStringLiteral("org.kde.LogoutPrompt"),
                                       QStringLiteral("/LogoutPrompt"),
                                       QStringLiteral("org.kde.LogoutPrompt"),
                                       QStringLiteral("promptReboot"))
    );
}

int main(int argc, char **argv)
{
    QApplication app(argc, argv);

    KStatusNotifierItem *tray = new KStatusNotifierItem();

    UpdateStatusNotifierItem *item = new UpdateStatusNotifierItem(nullptr, tray);

    tray->setTitle(QStringLiteral("KUpdate Notifier"));
    tray->setIconByName("update-none");
    //tray->setIconByPixmap(QIcon::fromTheme("update-none"));
    tray->setAttentionIconByName("update-low");
    tray->setOverlayIconByName(QStringLiteral("emblem-important"));
    tray->setStatus(KStatusNotifierItem::Passive);

    tray->setToolTipIconByName(QStringLiteral("update-low"));
    tray->setToolTipTitle(QStringLiteral("KUpdate Notifier"));
    tray->setToolTipSubTitle(QStringLiteral("This is a test of the new systemtray specification"));

    tray->setToolTip(QStringLiteral("update-low"), QStringLiteral("KUpdate Notifier"), QStringLiteral("This is a test of the new systemtray specification"));

    tray->setStandardActionsEnabled(false);

    return app.exec();
}

