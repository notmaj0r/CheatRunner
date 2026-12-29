/* The SDK's kernel_* and mdbg_* calls share one pipe and socket pair with no lock, so threads must not overlap.
 * Include this instead of <ps5/kernel.h>, and after <ps5/mdbg.h>. */
#pragma once
#include <ps5/kernel.h>

void cr_klock(void);
void cr_kunlock(void);

#define CR_KL(expr) ({ cr_klock(); __typeof__(expr) _cr_kl_r = (expr); cr_kunlock(); _cr_kl_r; })

#define kernel_get_fw_version(...)       CR_KL(kernel_get_fw_version(__VA_ARGS__))
#define kernel_copyin(...)               CR_KL(kernel_copyin(__VA_ARGS__))
#define kernel_copyout(...)              CR_KL(kernel_copyout(__VA_ARGS__))
#define kernel_getlong(...)              CR_KL(kernel_getlong(__VA_ARGS__))
#define kernel_get_proc(...)             CR_KL(kernel_get_proc(__VA_ARGS__))
#define kernel_get_proc_file(...)        CR_KL(kernel_get_proc_file(__VA_ARGS__))
#define kernel_get_vmem_protection(...)  CR_KL(kernel_get_vmem_protection(__VA_ARGS__))
#define kernel_mprotect(...)             CR_KL(kernel_mprotect(__VA_ARGS__))
#define kernel_overlap_sockets(...)      CR_KL(kernel_overlap_sockets(__VA_ARGS__))
#define kernel_dynlib_handle(...)        CR_KL(kernel_dynlib_handle(__VA_ARGS__))
#define kernel_dynlib_dlsym(...)         CR_KL(kernel_dynlib_dlsym(__VA_ARGS__))
#define kernel_dynlib_resolve(...)       CR_KL(kernel_dynlib_resolve(__VA_ARGS__))
#define kernel_dynlib_mapbase_addr(...)  CR_KL(kernel_dynlib_mapbase_addr(__VA_ARGS__))
#define kernel_get_ucred_authid(...)     CR_KL(kernel_get_ucred_authid(__VA_ARGS__))
#define kernel_set_ucred_authid(...)     CR_KL(kernel_set_ucred_authid(__VA_ARGS__))
#define kernel_get_ucred_caps(...)       CR_KL(kernel_get_ucred_caps(__VA_ARGS__))
#define kernel_set_ucred_caps(...)       CR_KL(kernel_set_ucred_caps(__VA_ARGS__))
#define kernel_get_ucred_attrs(...)      CR_KL(kernel_get_ucred_attrs(__VA_ARGS__))
#define kernel_set_ucred_attrs(...)      CR_KL(kernel_set_ucred_attrs(__VA_ARGS__))
#define kernel_get_root_vnode(...)       CR_KL(kernel_get_root_vnode(__VA_ARGS__))
#define kernel_set_proc_rootdir(...)     CR_KL(kernel_set_proc_rootdir(__VA_ARGS__))
#define kernel_set_proc_jaildir(...)     CR_KL(kernel_set_proc_jaildir(__VA_ARGS__))
#define kernel_set_ucred_uid(...)        CR_KL(kernel_set_ucred_uid(__VA_ARGS__))
#define kernel_set_ucred_ruid(...)       CR_KL(kernel_set_ucred_ruid(__VA_ARGS__))
#define kernel_set_ucred_svuid(...)      CR_KL(kernel_set_ucred_svuid(__VA_ARGS__))
#define kernel_set_ucred_rgid(...)       CR_KL(kernel_set_ucred_rgid(__VA_ARGS__))
#define kernel_set_ucred_svgid(...)      CR_KL(kernel_set_ucred_svgid(__VA_ARGS__))
#define mdbg_copyout(...)                CR_KL(mdbg_copyout(__VA_ARGS__))
#define mdbg_copyin(...)                 CR_KL(mdbg_copyin(__VA_ARGS__))
