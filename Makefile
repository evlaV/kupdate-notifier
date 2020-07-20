#
#  SPDX-License-Identifier: LGPL-2.1+
#
#  Copyright © 2020 Collabora Ltd.
#  Copyright © 2020 Valve Corporation.
#
#  This file is part of steamos-update-notifier.
#
#  steamos-update-notifier is free software; you can redistribute it and/or
#  modify it under the terms of the GNU Lesser General Public License as
#  published by the Free Software Foundation; either version 2.1 of the License,
#  or (at your option) any later version.

.PHONY: all
all: steamos-update-notifier 

steamos-update-notifier: moc_steamos-update-notifier.cpp
steamos-update-notifier: override CXXFLAGS += -fPIC
steamos-update-notifier: override CXXFLAGS += -I /usr/include/qt
steamos-update-notifier: override CXXFLAGS += -I /usr/include/qt/QtCore
steamos-update-notifier: override CXXFLAGS += -I /usr/include/qt/QtWidgets
steamos-update-notifier: override CXXFLAGS += -I /usr/include/qt/QtDBus
steamos-update-notifier: override CXXFLAGS += -I /usr/include/qt/QtGui
steamos-update-notifier: override LDLIBS += -lQt5Core
steamos-update-notifier: override LDLIBS += -lQt5Widgets
steamos-update-notifier: override LDLIBS += -lQt5DBus
steamos-update-notifier: override LDLIBS += -lQt5Gui
steamos-update-notifier: override CXXFLAGS += -I /usr/include/KF5/KNotifications
steamos-update-notifier: override LDLIBS += -lKF5Notifications

.PHONY: install
install: PREFIX ?= /usr/local
install:
	install -Dm755 steamos-update-notifier $(DESTDIR)$(PREFIX)/bin/steamos-update-notifier

.PHONY: clean
clean:
	rm -f steamos-update-notifier moc_steamos-update-notifier.cpp

moc_%.cpp: %.h
	moc $(DEFINES) $(INCPATH) $< -o $@
