#
#  SPDX-License-Identifier: LGPL-2.1+
#
#  Copyright © 2020-2021 Collabora Ltd.
#
#  This file is part of kupdate-notifier.
#
#  kupdate-notifier is free software; you can redistribute it and/or modify it
#  under the terms of the GNU Lesser General Public License as published by the
#  Free Software Foundation; either version 2.1 of the License, or (at your
#  option) any later version.

.PHONY: all
all: kupdate-notifier

kupdate-notifier: moc_kupdate-notifier.cpp
kupdate-notifier: override CXXFLAGS += -fPIC
kupdate-notifier: override CXXFLAGS += -I /usr/include/qt
kupdate-notifier: override CXXFLAGS += -I /usr/include/qt/QtCore
kupdate-notifier: override CXXFLAGS += -I /usr/include/qt/QtWidgets
kupdate-notifier: override CXXFLAGS += -I /usr/include/qt/QtDBus
kupdate-notifier: override CXXFLAGS += -I /usr/include/qt/QtGui
kupdate-notifier: override LDLIBS += -lQt5Core
kupdate-notifier: override LDLIBS += -lQt5Widgets
kupdate-notifier: override LDLIBS += -lQt5DBus
kupdate-notifier: override LDLIBS += -lQt5Gui
kupdate-notifier: override CXXFLAGS += -I /usr/include/KF5/KNotifications
kupdate-notifier: override CXXFLAGS += -I /usr/include/KF5/KConfigCore
kupdate-notifier: override LDLIBS += -lKF5Notifications
kupdate-notifier: override LDLIBS += -lKF5ConfigCore

.PHONY: kupdatenotifierrc
kupdatenotifierrc:
	kwriteconfig5 --file $(CURDIR)/$@ \
	              --group General \
	              --key ActionScript \
	              --type string \
	              kupdate-notifier.action
	kwriteconfig5 --file $(CURDIR)/$@ \
	              --group General \
	              --key TimerSecond \
	              --type integer \
	              3600
	kwriteconfig5 --file $(CURDIR)/$@ \
	              --group General \
	              --key OnlineUpdates \
	              --type boolean \
	              true
	kwriteconfig5 --file $(CURDIR)/$@ \
	              --group General \
	              --key OfflineUpdates \
	              --type boolean \
	              false
	kwriteconfig5 --file $(CURDIR)/$@ \
	              --group General \
	              --key ToolTipTitle \
	              --type string \
	              "KUpdate Notifier"
	kwriteconfig5 --file $(CURDIR)/$@ \
	              --group General \
	              --key ToolTipSubTitle \
	              --type string \
	              "This is a test of the new systemtray specification"
	kwriteconfig5 --file $(CURDIR)/$@ \
	              --group General \
	              --key Icon \
	              --type string \
	              "update-none"
	kwriteconfig5 --file $(CURDIR)/$@ \
	              --group General \
	              --key OverlayIcon \
	              --type string \
	              "emblem-important"
	kwriteconfig5 --file $(CURDIR)/$@ \
	              --group General \
	              --key AttentionIcon \
	              --type string \
	              "update-high"
	kwriteconfig5 --file $(CURDIR)/$@ \
	              --group General \
	              --key AttentionIcon \
	              --type string \
	              "update-low"

.PHONY: run
run: PATH := $(CURDIR):$(PATH)
run: kupdate-notifier
	kupdate-notifier kupdate-notifier.action 3600

.PHONY: install
install: PREFIX ?= /usr/local
install:
	install -Dm755 kupdate-notifier $(DESTDIR)$(PREFIX)/bin/kupdate-notifier
	install -Dm755 kupdate-notifier.action $(DESTDIR)$(PREFIX)/share/kupdate-notifier/examples/kupdate-notifier.action
	install -Dm644 kupdate-notifier.service $(DESTDIR)$(PREFIX)/share/kupdate-notifier/examples/kupdate-notifier.service
	completionsdir=$${BASHCOMPLETIONSDIR:-$$(pkg-config --define-variable=prefix=$(PREFIX) \
	                             --variable=completionsdir \
	                             bash-completion)}; \
	if [ -n "$$completionsdir" ]; then \
		install -D -m 644 bash-completion $(DESTDIR)$$completionsdir/kupdate-notifier; \
	fi

.PHONY: clean
clean:
	rm -f kupdate-notifier moc_kupdate-notifier.cpp kupdatenotifierrc

moc_%.cpp: %.h
	moc $(DEFINES) $(INCPATH) $< -o $@
