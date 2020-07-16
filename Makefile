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
all: kstatusnotifieritemtest 

kstatusnotifieritemtest: moc_kstatusnotifieritemtest.cpp
kstatusnotifieritemtest: override CXXFLAGS += -fPIC
kstatusnotifieritemtest: override CXXFLAGS += -I /usr/include/qt
kstatusnotifieritemtest: override CXXFLAGS += -I /usr/include/qt/QtCore
kstatusnotifieritemtest: override CXXFLAGS += -I /usr/include/qt/QtWidgets
kstatusnotifieritemtest: override CXXFLAGS += -I /usr/include/qt/QtGui
kstatusnotifieritemtest: override LDLIBS += -lQt5Core
kstatusnotifieritemtest: override LDLIBS += -lQt5Widgets
kstatusnotifieritemtest: override LDLIBS += -lQt5Gui
kstatusnotifieritemtest: override CXXFLAGS += -I /usr/include/KF5/KNotifications
kstatusnotifieritemtest: override LDLIBS += -lKF5Notifications

.PHONY: install
install: PREFIX ?= /usr/local
install:
	install -Dm755 kstatusnotifieritemtest $(DESTDIR)$(PREFIX)/bin/kstatusnotifieritemtest

.PHONY: clean
clean:
	rm -f kstatusnotifieritemtest moc_kstatusnotifieritemtest.cpp

moc_%.cpp: %.h
	moc $(DEFINES) $(INCPATH) $< -o $@
