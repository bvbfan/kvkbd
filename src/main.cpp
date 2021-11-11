/*
 * This file is part of the Kvkbd project.
 * Copyright (C) 2007-2014 Todor Gyumyushev <yodor1@gmail.com>
 * Copyright (C) 2008 Guillaume Martres <smarter@ubuntu.com>
 *
 * This program is free software; you can redistribute it and/or
 * modify it under the terms of the GNU General Public License
 * as published by the Free Software Foundation; either version 2
 * of the License, or (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program; see the file COPYING.  If not, write to
 * the Free Software Foundation, Inc., 51 Franklin Street, Fifth Floor,
 * Boston, MA 02110-1301, USA.
 */

#include "kvkbdapp.h"
#include <KAboutData>
#include <KLocalizedString>

#include <QCommandLineOption>
#include <QCommandLineParser>

static const char description[] =
    I18N_NOOP("A virtual keyboard for KDE");

static QString version = QStringLiteral("0.8.0");

int main(int argc, char **argv)
{
    KvkbdApp app(argc, argv);

    KAboutData about(QStringLiteral("kvkbd"), i18n("Kvkbd"), version, i18n(description),
                     KAboutLicense::LGPL_V3, i18n("(C) 2007-2021 The Kvkbd Developers"));
    about.addAuthor(i18n("Todor Gyumyushev"), i18n("Original author"), "yodor1@gmail.com");
    about.addAuthor(i18n("Guillaume Martres"), i18n("KDE4 port"), "smarter@ubuntu.com");
    about.addAuthor(i18n("Anthony Fieroni"), i18n("KDE5 port"), "bvbfan@abv.bg");
    about.addAuthor(i18n("Fredrick R. Brennan"), i18n("Wayland port"), "copypaste@kittens.ph");
    app.setWindowIcon(QIcon(KVKBD_ICON));

    KAboutData::setApplicationData(about);

    QCommandLineParser parser;
    QCommandLineOption loginhelper("loginhelper", i18n("Stand alone version for use with KDM or XDM.\n"
                                     "See Kvkbd Handbook for information on how to use this option."));
    parser.addHelpOption();
    parser.addVersionOption();
    parser.addOption(loginhelper);
    parser.process(app);

    app.initGui();

    return app.exec();
}
