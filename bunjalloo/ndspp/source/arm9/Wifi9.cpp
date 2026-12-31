/*
  Copyright (C) 2007,2008 Richard Quirk

  This program is free software: you can redistribute it and/or modify
  it under the terms of the GNU General Public License as published by
  the Free Software Foundation, either version 3 of the License, or
  (at your option) any later version.

  This program is distributed in the hope that it will be useful,
  but WITHOUT ANY WARRANTY; without even the implied warranty of
  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
  GNU General Public License for more details.

  You should have received a copy of the GNU General Public License
  along with this program.  If not, see <http://www.gnu.org/licenses/>.
*/
#include <nds.h>
#include <dswifi9.h>
#include "Wifi9.h"
#include "System.h"

using namespace nds;

Wifi9::Wifi9():m_connected(false)
{
  initialise();
}
Wifi9 & Wifi9::instance()
{
  static Wifi9 s_wifi9;
  return s_wifi9;
}

bool Wifi9::connected() const
{
  return status() == ASSOCIATED;
}

void Wifi9::initialise()
{
  Wifi_InitDefault(WFC_CONNECT | WIFI_ATTEMPT_DSI_MODE);
  // Wifi_InitDefault() starts connecting to the configured access point
  // right away, so from here on the library is in "connected" mode.
  m_connected = true;
}

void Wifi9::connect()
{
  if (not m_connected)
  {
    // The radio was disabled: power it back on and reconnect to the
    // configured access point. Wifi_AutoConnect() is asynchronous, the
    // connection status is polled through status().
    Wifi_EnableWifi();
    Wifi_AutoConnect();
    m_connected = true;
    return;
  }

  // The library is active: reconnect if the association was lost.
  switch (status())
  {
    case DISCONNECTED:
    case CANNOTCONNECT:
      Wifi_AutoConnect();
      break;
    default:
      break;
  }
}

Wifi9::WifiStatus Wifi9::status() const
{
  // check status
  if (m_connected)
  {
    int s = Wifi_AssocStatus();
    if (s == ASSOCSTATUS_ASSOCIATED)
    {
      return ASSOCIATED;
    }
    if (s == ASSOCSTATUS_CANNOTCONNECT)
    {
      return CANNOTCONNECT;
    }
    return ASSOCIATING;
  }
  else
  {
    return DISCONNECTED;
  }
}

void Wifi9::disconnect()
{
  if (m_connected)
  {
    // Stop all wireless transmission and reception, but keep the library
    // initialized so that connect() can cheaply re-enable the radio.
    //
    // This also matters for the DSi sleep mode: leaving the wireless chip
    // active while the console is asleep can make the DSi hang when it
    // wakes up again.
    Wifi_DisableWifi();
    m_connected = false;
  }
}

int Wifi9::signalStrength() const
{
  if (not m_connected)
    return 0;

  Wifi_AccessPoint accessPoint;
  for (int ap = 0; ap < 3; ++ap)
  {
    int result = Wifi_GetAPData(ap, &accessPoint);
    if (result == WIFI_RETURN_OK)
    {
      return accessPoint.rssi;
    }
  }
  return 0;
}
