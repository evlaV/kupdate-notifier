/*
 * SPDX-License-Identifier: LGPL-2.1+
 *
 * Copyright © 2020 Collabora Ltd.
 * Copyright © 2020 Valve Corporation.
 *
 * This file is part of steamos-update-notifier.
 *
 * steamos-update-notifier is free software; you can redistribute it and/or
 * modify it under the terms of the GNU Lesser General Public License as
 * published by the Free Software Foundation; either version 2.1 of the License,
 * or (at your option) any later version.
 *
 * This file is based on knotifications (tests/kstatusnotifieritemtest.cpp).
 *
 * Copyright 2009 by Marco Martin <notmart@gmail.com>
 */

#include "steamos-update-notifier.h"

#include <kstatusnotifieritem.h>
#include <QLabel>
#include <QMenu>
#include <QApplication>

#include <QCommandLineParser>

#include <QDebug>

UpdateStatusNotifierItem::UpdateStatusNotifierItem(QObject *parent, KStatusNotifierItem *tray)
    : QObject(parent)
{
    QMenu *menu = tray->contextMenu();
    m_tray = tray;

    QAction *needsAttention = new QAction(QStringLiteral("Set needs attention"), menu);
    QAction *active = new QAction(QStringLiteral("Set active"), menu);
    QAction *passive = new QAction(QStringLiteral("Set passive"), menu);

    menu->addAction(needsAttention);
    menu->addAction(active);
    menu->addAction(passive);

    connect(needsAttention, &QAction::triggered, this, &UpdateStatusNotifierItem::setNeedsAttention);
    connect(active, &QAction::triggered, this, &UpdateStatusNotifierItem::setActive);
    connect(passive, &QAction::triggered, this, &UpdateStatusNotifierItem::setPassive);
}

void UpdateStatusNotifierItem::setNeedsAttention()
{
    qDebug() << "Asking for attention";
    m_tray->showMessage(QStringLiteral("New version of SteamOS"), QStringLiteral("A new version of SteamOS is available!"), QStringLiteral("update-low"), 3000);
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

int main(int argc, char **argv)
{
    QApplication app(argc, argv);

    int ksniCount;
    QString iconName;
    {
        QCommandLineParser parser;
        parser.setApplicationDescription(QCoreApplication::translate("main", "KStatusNotifierItemtest"));
        parser.addHelpOption();
        parser.addOption(QCommandLineOption(QStringList() << QStringLiteral("active-icon"), QCoreApplication::translate("main", "Name of active icon"), QStringLiteral("name"), QStringLiteral("update-none")));
        parser.addOption(QCommandLineOption(QStringList() << QStringLiteral("ksni-count"), QCoreApplication::translate("main", "How many instances of KStatusNotifierItem to create"), QStringLiteral("count"), QStringLiteral("1")));
        parser.process(app);

        if (parser.positionalArguments().count() != 0) {
            parser.showHelp();
            return (1);
        }
        ksniCount = parser.value(QStringLiteral("ksni-count")).toInt();
        iconName = parser.value(QStringLiteral("active-icon"));
    }

    if (!iconName.isEmpty()) {
        app.setWindowIcon(QIcon::fromTheme(iconName));
    }

    QLabel *l = new QLabel(QStringLiteral("System Tray Main Window"), nullptr);
    for (int x = 0; x < ksniCount; ++x) {
        KStatusNotifierItem *tray = new KStatusNotifierItem(l);

        new UpdateStatusNotifierItem(nullptr, tray);

        tray->setTitle(QStringLiteral("SteamOS Update Notifier"));
        tray->setIconByName(iconName);
        //tray->setIconByPixmap(QIcon::fromTheme(iconName));
        tray->setAttentionIconByName("update-low");
        tray->setOverlayIconByName(QStringLiteral("emblem-important"));
        tray->setStatus(KStatusNotifierItem::Active);

        tray->setToolTipIconByName(QStringLiteral("update-low"));
        tray->setToolTipTitle(QStringLiteral("SteamOS Update"));
        tray->setToolTipSubTitle(QStringLiteral("This is a test of the new systemtray specification"));

        tray->setToolTip(QStringLiteral("update-low"), QStringLiteral("SteamOS Update Notifier #%1").arg(x + 1), QStringLiteral("This is a test of the new systemtray specification"));

        tray->showMessage(QStringLiteral("Checking for update"), QStringLiteral("Checking for a new version of SteamOS, please wait..."), QStringLiteral("update-none"), 10000);
        //tray->setStandardActionsEnabled(false);
    }

    return app.exec();
}

