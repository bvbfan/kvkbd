/*
 * Wayland support for kvkbd
 * Copyright (C) 2021 Fredrick R. Brennan <copypaste@kittens.ph>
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
#ifndef WAYLANDKEYBOARD_H
#define WAYLANDKEYBOARD_H

#include <X11/Xlib.h>
#include <KF5/KWindowSystem/fixx11h.h>
#include "keysymconvert.h"
#include "vkeyboard.h"

#include <QObject>
#include <QTimer>
#include <QStringList>
#include <QChar>
#include <QMap>

#include <QDesktopWidget>
#include <QDBusConnection>
#include <QDBusInterface>
#include <QDBusReply>
class WaylandKeyboard : public VKeyboard
{
    Q_OBJECT

public:
    WaylandKeyboard(QObject *parent=0);
    virtual ~WaylandKeyboard() override;
    void textForKeyCode(unsigned int keyCode, ButtonText& text) override;

public slots:
    virtual void processKeyPress(unsigned int) override;
    virtual void queryModState() override;
    virtual void constructLayouts() override;
    virtual void layoutChanged() override;
    virtual void start() override;

protected:
    void sendKey(unsigned int keycode);

    QStringList layouts;
    int layout_index;

    Display *disp;
    KeySymConvert kconvert;

    //bool queryModKeyState(KeySym keyCode);
    ModifierGroupStateMap groupState;
    QTimer *groupTimer;
};
#endif // WAYLANDKEYBOARD_H
