/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Re:Kernel header for Linux 4.9.227
 */
#ifndef _REKERNEL_H
#define _REKERNEL_H

#include <linux/init.h>
#include <linux/types.h>
#include <linux/sched.h>
#include <linux/freezer.h>

#define NETLINK_REKERNEL_MAX     		26
#define NETLINK_REKERNEL_MIN     		22
#define USER_PORT        			100
#define PACKET_SIZE 				128
#define MIN_USERAPP_UID 			(10000)
#define MAX_SYSTEM_UID  			(2000)
#define RESERVE_ORDER				17
#define WARN_AHEAD_SPACE			(1 << RESERVE_ORDER)

static inline bool line_is_frozen(struct task_struct *task)
{
	if (!task || !task->group_leader)
		return false;
	return frozen(task->group_leader) || freezing(task->group_leader);
}

int start_rekernel_server(void);
int send_netlink_message(char *msg, uint16_t len);

#endif /* _REKERNEL_H */
