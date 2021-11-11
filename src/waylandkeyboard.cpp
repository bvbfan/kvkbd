/*
 * <one line to give the library's name and an idea of what it does.>
 * Copyright (C) 2014 Todor Gyumyushev <yodor1@gmail.com>
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <http://www.gnu.org/licenses/>.
 *
 */
#include <QDesktopWidget>
#include <QDBusConnection>
#include <QDBusInterface>
#include <QDBusReply>
#include <QX11Info>

#include "waylandkeyboard.h"
#include "keysymconvert.h"

WaylandKeyboard::WaylandKeyboard(QObject *parent): VKeyboard(parent)
{
    disp = XOpenDisplay(NULL);
    QString service = "";
    QString path = "/Layouts";
    QString interface = "org.kde.KeyboardLayouts";

    QDBusConnection session = QDBusConnection::sessionBus();

    session.connect(service, path, interface, "currentLayoutChanged", this, SLOT(layoutChanged()));
    session.connect(service, path, interface, "layoutListChanged", this, SLOT(constructLayouts()));

    constructLayouts();
    groupTimer = new QTimer(parent);
    groupTimer->setInterval(250);

    connect(groupTimer, SIGNAL(timeout()), this, SLOT(queryModState()));
}

WaylandKeyboard::~WaylandKeyboard()
{
}

void WaylandKeyboard::start()
{
    layoutChanged();
    emit groupStateChanged(groupState);
    groupTimer->start();
}

void WaylandKeyboard::textForKeyCode(unsigned int keyCode, ButtonText& text)
{
    if (keyCode==0) {
        text.clear();
        return;
    }

    KeyCode button_code = keyCode;

    int keysyms_per_keycode = 0;

    KeySym *keysym = XGetKeyboardMapping (disp, button_code, 1, &keysyms_per_keycode);

    int index_normal = layout_index * 2;
    int index_shift = index_normal + 1;

    KeySym normal = keysym[index_normal];
    KeySym shift = keysym[index_shift];

    long int ret = kconvert.convert(normal);
    long int shiftRet = kconvert.convert(shift);

    QChar normalText = QChar((uint)ret);
    QChar shiftText = QChar((uint)shiftRet);

    //cout <<  "Normal Text " << normalText.toAscii() << " Shift Text: " << shiftText.toAscii() << std::endl;

    text.clear();
    text.append(normalText);
    text.append(shiftText);

    XFree ((char *) keysym);
}

void WaylandKeyboard::processKeyPress(unsigned int key)
{
}

void WaylandKeyboard::sendKey(unsigned int keycode)
{
}

void WaylandKeyboard::queryModState()
{
}

void WaylandKeyboard::constructLayouts()
{
}

void WaylandKeyboard::layoutChanged()
{
    //std::cerr << "LayoutChanged" << std::endl;

    QDBusInterface iface("org.kde.keyboard", "/Layouts", "org.kde.KeyboardLayouts", QDBusConnection::sessionBus());

    QDBusReply<QString> reply = iface.call("getCurrentLayout");

    if (reply.isValid()) {

        QString current_layout = reply.value();

        layout_index = layouts.indexOf(current_layout);

        emit layoutUpdated(layout_index, layouts.at(layout_index));
    } else {
        layout_index = 0;
        emit layoutUpdated(0, "us");
    }
}
