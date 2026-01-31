#ifndef STD_THREADING_H
#define STD_THREADING_H

// Wrapper to handle MinGW win32 thread model limitations

#if defined(__MINGW32__)
// MinGW does not have std::thread/mutex implementations in win32 model.
// We use the mingw-std-threads polyfill.

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>

// Fix for missing Windows 7/Vista definitions in old MinGW
#ifndef CONDITION_VARIABLE_INIT
#define CONDITION_VARIABLE_INIT {0}
#endif
#ifndef CONDITION_VARIABLE_LOCKMODE_SHARED
#define CONDITION_VARIABLE_LOCKMODE_SHARED 1
#endif

#include <mingw.condition_variable.h>
#include <mingw.mutex.h>
#include <mingw.thread.h>

#else
// Standard environment
#include <condition_variable>
#include <mutex>
#include <thread>

#endif

#endif // STD_THREADING_H
