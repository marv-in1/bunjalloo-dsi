/*
  SPDX-License-Identifier: GPL-3.0-or-later

  Debug logging to a file on the SD card.

  Writes a small log of navigation and download events to
  /data/bunjalloo/debug.log (DATADIR on the SD card). This is meant to
  help diagnosing crashes on real hardware where no debugger output is
  available: when the browser crashes, the last lines of the log show
  which page was being loaded and how much heap memory was still free.
*/
#ifndef DebugLog_h_seen
#define DebugLog_h_seen

#include <string>

class DebugLog
{
  public:
    /** Write one line to the debug log file. */
    static void write(const std::string & line);

  private:
    static bool m_initialized;
};

#endif
