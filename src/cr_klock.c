#include <pthread.h>
#include "cr_klock.h"

/* Recursive: one kernel call can appear inside the arguments of another. The lock is a leaf: it is only
 * held for the duration of a single SDK call, which never takes any CheatRunner lock, so the order is
 * always g_ptrace_ucred_lock -> g_klock and never the reverse. */
static pthread_mutex_t g_klock;
static pthread_once_t g_klock_once = PTHREAD_ONCE_INIT;

static void
klock_init(void) {
  pthread_mutexattr_t a;
  pthread_mutexattr_init(&a);
  pthread_mutexattr_settype(&a, PTHREAD_MUTEX_RECURSIVE);
  pthread_mutex_init(&g_klock, &a);
  pthread_mutexattr_destroy(&a);
}

void
cr_klock(void) {
  pthread_once(&g_klock_once, klock_init);
  pthread_mutex_lock(&g_klock);
}

void
cr_kunlock(void) {
  pthread_mutex_unlock(&g_klock);
}
