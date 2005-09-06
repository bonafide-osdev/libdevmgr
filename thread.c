#include "devmgr/devmgr_ipc.h"
#include "locks.h"
#include "os.h"

static lock thread_lock = initial_lock;
static pid_t devmgr_pid = INVALID_PID;

pid_t find_devmgr(void) {
	return find_ipc_threadsafe("devmgr", &thread_lock, &devmgr_pid);
}
