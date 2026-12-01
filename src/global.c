#include "runtime.h"
#include "src/core/lv_global.h"

/* LVGL reads all of its state through LV_GLOBAL_DEFAULT(), which with LV_ENABLE_GLOBAL_CUSTOM calls this
 * function (lib/lvgl/src/core/lv_global.h). It answers the calling thread's own lv_global_t: under ZTS each
 * PHP thread has its own module globals, so each thread has its own LVGL; an NTS build has the one. */
lv_global_t *lv_global_default(void)
{
	return (lv_global_t *) PHPLV_G(lv);
}

void *phplv_global_new(void)
{
	return pecalloc(1, sizeof(lv_global_t), 1);
}

void phplv_global_free(void *lv)
{
	pefree(lv, 1);
}

#ifdef ZTS
# include <pthread.h>

static pthread_mutex_t phplv_thorvg_mutex;

void phplv_thorvg_lock_init(void)
{
	pthread_mutexattr_t attr;

	pthread_mutexattr_init(&attr);
	pthread_mutexattr_settype(&attr, PTHREAD_MUTEX_RECURSIVE);
	pthread_mutex_init(&phplv_thorvg_mutex, &attr);
	pthread_mutexattr_destroy(&attr);
}

void phplv_thorvg_lock_destroy(void)
{
	pthread_mutex_destroy(&phplv_thorvg_mutex);
}

void phplv_thorvg_lock(void)
{
	pthread_mutex_lock(&phplv_thorvg_mutex);
}

void phplv_thorvg_unlock(void)
{
	pthread_mutex_unlock(&phplv_thorvg_mutex);
}
#endif
