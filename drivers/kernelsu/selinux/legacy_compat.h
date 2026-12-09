/* Compatibility helpers for pre-5.10 SELinux policy layout. */
#ifndef __KSU_SELINUX_LEGACY_COMPAT_H
#define __KSU_SELINUX_LEGACY_COMPAT_H

#include <linux/version.h>

#include "ss/services.h"
#include "ss/sidtab.h"

#if LINUX_VERSION_CODE < KERNEL_VERSION(5, 10, 0)
/*
 * Before 5.10, SELinux keeps policydb, sidtab and policy generation in
 * struct selinux_ss instead of a separately allocated struct selinux_policy.
 * This adapter is an owned snapshot, never an alias of the live policy.
 */
struct selinux_policy {
    struct policydb policydb;
    struct sidtab *sidtab;
    u32 latest_granting;
};

struct selinux_policy *ksu_dup_active_sepolicy(u32 *generation);
int ksu_install_active_sepolicy(struct selinux_policy *new_policy);
#endif

#endif
