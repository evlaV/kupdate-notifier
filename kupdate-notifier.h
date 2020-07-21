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
 * This file is based on knotifications (tests/kstatusnotifieritemtest.h).
 *
 * Copyright 2009 by Marco Martin <notmart@gmail.com>
 */

#ifndef UPDATESTATUSNOTIFIERITEM_H
#define UPDATESTATUSNOTIFIERITEM_H

#include <QObject>
#include <QTimer>
#include <QAction>
#include <QProcess>

class KStatusNotifierItem;

class UpdateStatusNotifierItem : public QObject
{
    Q_OBJECT

public:
    UpdateStatusNotifierItem(QObject *parent, KStatusNotifierItem *tray, const QString &actionScript, int timerMilliSecond);
    //~UpdateStatusNotifierItem();

public Q_SLOTS:
    void checkForUpdate();
    void rebootAndUpdate();
    void errorOccurred(QProcess::ProcessError error);
    void finished(int exitCode, QProcess::ExitStatus exitStatus);
    void readyReadStandardError();
    void started();
    void stateChanged(QProcess::ProcessState newState);
private:
    void promptReboot();
    KStatusNotifierItem *m_tray;
    QTimer m_timer;
    bool m_checkingForUpdate;
    QAction m_checkForUpdate;
    bool m_upToDate;
    QAction m_rebootAndUpdate;
    QProcess m_process;
    QString m_actionScript;
    int m_timerMilliSecond;
};

#endif
