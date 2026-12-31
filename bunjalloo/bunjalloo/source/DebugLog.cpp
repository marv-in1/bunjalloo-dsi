/*
  SPDX-License-Identifier: GPL-3.0-or-later
*/
#include "DebugLog.h"
#include "File.h"
#include "System.h"
#include "config_defs.h"

#include <ctime>

bool DebugLog::m_initialized = false;

static const char * DEBUGLOG_FILE = DATADIR "debug.log";

void DebugLog::write(const std::string & line)
{
  if (not m_initialized)
  {
    // Start a new log on the first write so that a crash log from a
    // previous session doesn't get mixed with the current one.
    nds::File f;
    f.open(DEBUGLOG_FILE, "w");
    f.close();
    m_initialized = true;
  }

  nds::File f;
  f.open(DEBUGLOG_FILE, "a");
  if (not f.is_open())
    return;

  char timestamp[32];
  time_t now = time(NULL);
  struct tm * tm_now = localtime(&now);
  if (tm_now != NULL)
    strftime(timestamp, sizeof(timestamp), "%H:%M:%S", tm_now);
  else
    timestamp[0] = '\0';

  std::string text = "[";
  text += timestamp;
  text += "] ";
  text += line;
  text += "\n";
  f.write(text.c_str(), text.length());
  f.close();
}
