/* One global lock around every kernel read/write CheatRunner makes.
 *
 * The SDK (crt/kernel.c) reads and writes kernel memory through ONE global pipe and ONE pair of overlapped
 * sockets, with no lock: every kernel_copyin/kernel_copyout is three steps (aim the pipe buffer with
 * setsockopt, set the pipebuf, then read/write the pipe), and mdbg_copyin/copyout use kernel_* internally
 * and also swap the process authid/caps. CheatRunner calls these from several threads (game monitor, HTTP
 * handlers, cheat apply, hotkey hook) with nothing serialising them. When two threads interleave, one can
 * read or WRITE at the other's kernel address (kernel memory corruption -> "Fatal trap 12: page fault while
 * in kernel mode") or leave the pipe half set up (the next read blocks forever: an unkillable CheatRunner
 * stuck in the kernel, a game that cannot close, a console that only shuts down by force).
 *
 * Include this INSTEAD of <ps5/kernel.h>: it declares the SDK functions first and then redefines the ones
 * CheatRunner uses as macros that take a recursive global mutex around each call. Inside its own
 * expansion a macro name is not expanded again, so the inner call is the real SDK function. */
#pragma once
#include <ps5/kernel.h>
#include <ps5/mdbg.h>

void cr_klock(void);
void cr_kunlock(void);

#define CR_KL(expr) ({ cr_klock(); __typeof__(expr) _cr_kl_r = (expr); cr_kunlock(); _cr_kl_r; })

#define kernel_get_fw_version(...)       CR_KL(kernel_get_fw_version(__VA_ARGS__))
#define kernel_copyin(...)               CR_KL(kernel_copyin(__VA_ARGS__))
#define kernel_copyout(...)              CR_KL(kernel_copyout(__VA_ARGS__))
#define kernel_setlong(...)              CR_KL(kernel_setlong(__VA_ARGS__))
#define kernel_setint(...)               CR_KL(kernel_setint(__VA_ARGS__))
#define kernel_getlong(...)              CR_KL(kernel_getlong(__VA_ARGS__))
#define kernel_getint(...)               CR_KL(kernel_getint(__VA_ARGS__))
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
