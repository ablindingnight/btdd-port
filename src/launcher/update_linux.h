#ifndef BTDD_UPDATE_LINUX_H
#define BTDD_UPDATE_LINUX_H

/* After shutdown, install from a unique staging directory under dir. */
int update_linux_apply(const char *dir, const char *work);

#endif
