/*
 * Fixups for kernel version differences to allow for out of tree builds
 * of the Coda kernel module.
 */
#ifndef _KVER_COMPAT_H_
#define _KVER_COMPAT_H_

#include <linux/version.h>

/*
 * Linux 7.4
 */
#if LINUX_VERSION_CODE < KERNEL_VERSION(7, 4, 0)
// commit 41839e7bd92a16aed96a35ac61042b1291dac8f1
// Author: Christian Brauner <brauner@kernel.org>
// Date:   Tue Sep 01 14:14:37 2026 +0200
//
//     fs: port ->permission() to pass const mnt_idmap
// commit 8ee61322bb530771f78309a5b25eb5485ff0ff90
// Author: Christian Brauner <brauner@kernel.org>
// Date:   Tue Sep 01 14:14:44 2026 +0200
//
//     fs: port ->rename() to pass const mnt_idmap
// commit 566707035a6e0c859632523f679d9454ebbbe184
// Author: Christian Brauner <brauner@kernel.org>
// Date:   Tue Sep 01 14:14:45 2026 +0200
//
//     fs: port ->mkdir() to pass const mnt_idmap
// commit 6bd532e338759278b5cc1e912cf9b67a997e658c
// Author: Christian Brauner <brauner@kernel.org>
// Date:   Tue Sep 01 14:14:46 2026 +0200
//
//     fs: port ->symlink() to pass const mnt_idmap
// commit eb50cbe14ff97ea533708bfc40a74df7af380e5f
// Author: Christian Brauner <brauner@kernel.org>
// Date:   Tue Sep 01 14:14:47 2026 +0200
//
//     fs: port ->create() to pass const mnt_idmap
// commit c3150ded7bc0e66e2325ab066ab6a1cfa3140b6c
// Author: Christian Brauner <brauner@kernel.org>
// Date:   Tue Sep 01 14:14:48 2026 +0200
//
//     fs: port ->getattr() to pass const mnt_idmap
// commit e2f0d6d4569d14609644c45b029e23428069175b
// Author: Christian Brauner <brauner@kernel.org>
// Date:   Tue Sep 01 14:14:49 2026 +0200
//
//     fs: port ->setattr() to pass const mnt_idmap
//
// The const was only added in 7.4, and VFS still expects a non-const
// mnt_idmap pointer on older kernels.
#define CODA_IDMAP struct mnt_idmap
#else
#define CODA_IDMAP const struct mnt_idmap
#endif

#if LINUX_VERSION_CODE < KERNEL_VERSION(5, 12, 0)
#define CODA_IDMAP_PTR NULL
#else
#define CODA_IDMAP_PTR idmap
#endif

#if LINUX_VERSION_CODE < KERNEL_VERSION(7, 4, 0)
// commit 87ea037a9166a5842356ce68e3585fc6e756603b
// Author: Hungyu Lin <dennylin0707@gmail.com>
// Date:   Thu Nov 05 05:14:06 2026 +0000
//
//     coda: honor the append state of each write
//
// RWF_NOAPPEND only appeared in 6.9; without it we simply fall back to the
// old (non-append-aware) behaviour.
#ifndef RWF_NOAPPEND
#define RWF_NOAPPEND 0
#endif
#endif

/*
 * Linux 7.3
 */
#if LINUX_VERSION_CODE < KERNEL_VERSION(7, 3, 0)
// commit 2f3a7a488cf289d0af85a3ba62c1393c52d7b83d
// Author: Jori Koolstra <jkoolstra@xs4all.nl>
// Date:   Tue Jun 30 12:53:30 2026 +0200
//
//     vfs: pass S_IFDIR mode to vfs_prepare_mode()
//
// coda_mkdir() masks S_IFDIR out again, which is harmless before 7.3.
#endif

#if LINUX_VERSION_CODE < KERNEL_VERSION(7, 3, 0)
// commit b2f1e6301efa4a80becdb0715416c3cbc693fbb4
// Author: NeilBrown <neil@brown.name>
// Date:   Wed Jul 01 21:51:55 2026 +1000
//
//     Remove excl arg to ->create inode_operation
//
// Kernels before 7.3 pass a trailing "bool excl" argument.
#define CODA_CREATE_EXCL , bool excl
#else
#define CODA_CREATE_EXCL
#endif

/*
 * Linux 7.1
 */
#if LINUX_VERSION_CODE < KERNEL_VERSION(7, 1, 0)
// commit 0b2600f81cefcdfcda58d50df7be8fd48ada8ce2
// Author: Jeff Layton <jlayton@kernel.org>
// Date:   Wed Mar 04 10:32:42 2026 -0500
//
//     treewide: change inode->i_ino from unsigned long to u64
//
// Older kernels use unsigned long; coda only prints i_ino, so the explicit
// casts in the print formats are enough.
#endif

#if LINUX_VERSION_CODE < KERNEL_VERSION(7, 1, 0)
// commit 6fa6e4e21afd9360c7cdc24b8c1bdf6df274940c
// Author: Al Viro <viro@zeniv.linux.org.uk>
// Date:   Sun Feb 01 12:10:54 2026 -0500
//
//     coda: is_bad_inode() is always false there
//
// No compatibility code needed; is_bad_inode() exists on all older kernels.
#endif

#if LINUX_VERSION_CODE < KERNEL_VERSION(7, 1, 0)
// commit e6d683673167763ac364108b0b0eb10d0c605868
// Author: Al Viro <viro@zeniv.linux.org.uk>
// Date:   Sun Feb 01 12:18:30 2026 -0500
//
//     sanitize coda_dentry_delete()
#endif

#if LINUX_VERSION_CODE < KERNEL_VERSION(7, 1, 0)
// commit e252ed8988578f01da5a4f5aa4c2269f96f03951
// Author: Al Viro <viro@zeniv.linux.org.uk>
// Date:   Sun Feb 01 12:33:37 2026 -0500
//
//     coda_flag_children(): fix a UAF
#endif

/*
 * Linux 7.0
 */
#if LINUX_VERSION_CODE < KERNEL_VERSION(7, 0, 0)
// commit 69050f8d6d075dc01af7a5f2f550a8067510366f
// Author: Kees Cook <kees@kernel.org>
// Date:   Fri Feb 20 23:49:23 2026 -0800
//
//     treewide: Replace kmalloc with kmalloc_obj for non-scalar types
// commit bf4afc53b77aeaa48b5409da5c8da6bb4eff7f43
// Author: Linus Torvalds <torvalds@linux-foundation.org>
// Date:   Sat Feb 21 16:37:42 2026 -0800
//
//     Convert 'alloc_obj' family to use the new default GFP_KERNEL argument
#define kmalloc_obj(type)   kmalloc(sizeof(type), GFP_KERNEL)
#define kzalloc_obj(type)   kzalloc(sizeof(type), GFP_KERNEL)
#define kvzalloc_obj(type)  kvzalloc(sizeof(type), GFP_KERNEL)
#endif

/*
 * Linux 6.19
 */
#if LINUX_VERSION_CODE < KERNEL_VERSION(6, 19, 0)
// commit b4dbfd8653b34b0ab6c024ceda32af488c9b5602
// Author: Mateusz Guzik <mjguzik@gmail.com>
// Date:   Thu Oct 09 09:59:18 2025 +0200
//
//     Coccinelle-based conversion to use ->i_state accessors
#define inode_state_read_once(inode) ((inode)->i_state)
#endif

/*
 * Linux 6.17
 */
#if LINUX_VERSION_CODE < KERNEL_VERSION(6, 17, 0)
// commit 05fb0e666495cda068c068a681ecbbf8e57324d0
// Author: Al Viro <viro@zeniv.linux.org.uk>
// Date:   Sun Feb 23 19:39:47 2025 -0500
//
//     new helper: set_default_d_op()
#define set_default_d_op(sb, op) ((sb)->s_d_op = (op))
#endif

#if LINUX_VERSION_CODE < KERNEL_VERSION(6, 17, 0)
// commit 8668a0df07a39b5d78076c4220ca8bedc23464e5
// Author: NeilBrown <neil@brown.name>
// Date:   Mon Jun 09 09:09:35 2025 +1000
//
//     coda: use iterate_dir() in coda_readdir()
//
// iterate_dir() has been available (and exported) since long before 3.16.
#endif

#if LINUX_VERSION_CODE < KERNEL_VERSION(6, 17, 0)
// commit 20ca475d9860e14cf389f5a7d5ba9c6437d74613
// Author: Lorenzo Stoakes <lorenzo.stoakes@oracle.com>
// Date:   Mon Jun 16 20:33:20 2025 +0100
//
//     mm: rename call_mmap/mmap_prepare to vfs_mmap/mmap_prepare
#define vfs_mmap call_mmap
#endif

#if LINUX_VERSION_CODE < KERNEL_VERSION(6, 17, 0)
// commit b013ed403197f3f8c30ddb3ce66fe05a632b3493
// Author: Lorenzo Stoakes <lorenzo.stoakes@oracle.com>
// Date:   Mon Jun 16 20:33:22 2025 +0100
//
//     fs: consistently use can_mmap_file() helper
#define can_mmap_file(file) ((file)->f_op->mmap)
#endif

/*
 * Linux 6.15
 */
#if LINUX_VERSION_CODE < KERNEL_VERSION(6, 15, 0)
// commit 88d5baf69082e5b410296435008329676b687549
// Author: NeilBrown <neilb@suse.de>
// Date:   Thu Feb 27 12:32:53 2025 +1100
//
//     Change inode_operations.mkdir to return struct dentry *
//
// coda_mkdir() keeps the dentry-returning implementation and wraps it in an
// int-returning function for older kernels (see dir.c).
#endif

/*
 * Linux 6.14
 */
#if LINUX_VERSION_CODE < KERNEL_VERSION(6, 14, 0)
// commit 5be1fa8abd7b049f51e6e98e75a37eef5ae2c296
// Author: Al Viro <viro@zeniv.linux.org.uk>
// Date:   Sun Dec 08 00:28:51 2024 -0500
//
//     Pass parent directory inode and expected name to ->d_revalidate()
//
// coda_dentry_revalidate() does not use either argument.
#endif

#if LINUX_VERSION_CODE < KERNEL_VERSION(6, 14, 0)
// commit 1751f872cc97f992ed5c4c72c55588db1f0021e1
// Author: Joel Granados <joel.granados@kernel.org>
// Date:   Tue Jan 28 13:48:37 2025 +0100
//
//     treewide: const qualify ctl_tables where applicable
//
// register_sysctl() only started accepting a const table in 6.14.
#define CODA_CTL_TABLE_CONST
#else
#define CODA_CTL_TABLE_CONST const
#endif

/*
 * Linux 6.12
 */
#if LINUX_VERSION_CODE < KERNEL_VERSION(6, 12, 0)
// commit 66e5cfee6280a361c429b6a6bfd66044e4644e86
// Author: Aleksa Sarai <cyphar@cyphar.com>
// Date:   Wed Jul 31 23:10:28 2024 +1000
//
//     coda: use param->file for FSCONFIG_SET_FD
//
// fs_parameter.file is part of the fs_context API since 5.4, so the
// fs_context path needs no extra compatibility code here.
#endif

/*
 * Linux 6.11
 */
#if LINUX_VERSION_CODE < KERNEL_VERSION(6, 11, 0)
// commit 8c30a7344abedf25002baed6196cf41b6fb75c0e
// Author: Matthew Wilcox (Oracle) <willy@infradead.org>
// Date:   Thu May 30 21:20:54 2024 +0100
//
//     coda: Convert coda_symlink_filler() to use folio_end_read()
//
// folio_end_read() only exists from 6.11; older kernels keep the
// SetPageUptodate()/unlock_page() pair in symlink.c.
#endif

/*
 * Linux 6.9
 */
#if LINUX_VERSION_CODE < KERNEL_VERSION(6, 9, 0)
// commit 5916f439f2eb81eef98703b9a8f1dc91e3aa7129
// Author: David Howells <dhowells@redhat.com>
// Date:   Wed Feb 21 09:40:03 2024 -0600
//
//     Convert coda to use the new mount API
//
// get_tree_nodev() is used from 5.4 onwards; older kernels keep the
// legacy get_sb/mount_nodev path in inode.c.
#endif

#if LINUX_VERSION_CODE < KERNEL_VERSION(6, 9, 0)
// commit f88c3fb81c4badb46c2fef7d168ff138043e86bb
// Author: Linus Torvalds <torvalds@linux-foundation.org>
// Date:   Tue Mar 12 11:41:15 2024 -0700
//
//     mm, slab: remove last vestiges of SLAB_MEM_SPREAD
#endif

/*
 * Linux 6.8
 */
#if LINUX_VERSION_CODE < KERNEL_VERSION(6, 8, 0)
// commit e389b76a7ee1b62392ab52c22f9ba81f23145824
// Author: Amir Goldstein <amir73il@gmail.com>
// Date:   Wed Nov 22 14:27:08 2023 +0200
//
//     coda: change locking order in coda_file_write_iter()
#endif

#if LINUX_VERSION_CODE < KERNEL_VERSION(6, 8, 0)
// commit 269aed7014b3db9acdbc5a5e163d8a6c62e0e770
// Author: Amir Goldstein <amir73il@gmail.com>
// Date:   Wed Nov 22 14:27:09 2023 +0200
//
//     fs: move file_start_write() into vfs_iter_write()
//
// Before 6.8 callers had to take the write freeze protection themselves.
#define CODA_ITER_WRITE_START(file) file_start_write(file)
#define CODA_ITER_WRITE_END(file)   file_end_write(file)
#else
#define CODA_ITER_WRITE_START(file) do { } while (0)
#define CODA_ITER_WRITE_END(file)   do { } while (0)
#endif

#if LINUX_VERSION_CODE < KERNEL_VERSION(6, 8, 0)
// commit b31559f8e471f402cd71117f35b9cde52d192138
// Author: Al Viro <viro@zeniv.linux.org.uk>
// Date:   Tue Nov 07 12:35:37 2023 -0500
//
//     coda_flag_children(): cope with dentries turning negative
#endif

#if LINUX_VERSION_CODE < KERNEL_VERSION(6, 8, 0)
// commit da549bdd15c295c24b2ee7ffe7ad0f3877fa8a87
// Author: Al Viro <viro@zeniv.linux.org.uk>
// Date:   Tue Nov 07 02:00:39 2023 -0500
//
//     dentry: switch the lists of children to hlist
//
// cache.c walks d_subdirs/d_child on older kernels and d_children/d_sib on
// 6.8+.
#endif

#if LINUX_VERSION_CODE < KERNEL_VERSION(6, 8, 0)
// commit 00992a1358b67d6a4e612e1be538bdfe0a2a30ff
// Author: Joel Granados <j.granados@samsung.com>
// Date:   Tue Nov 21 10:35:19 2023 +0100
//
//     coda: Remove the now superfluous sentinel elements from ctl_table array
//
// Older kernels need the trailing empty entry, which sysctl.c adds back
// for < 6.8.
#endif

/*
 * Linux 6.6
 */
#if LINUX_VERSION_CODE < KERNEL_VERSION(6, 6, 0)
// commit ea9b53d4ae6619963f760bc5f3a1411b59a803f1
// Author: Jeff Layton <jlayton@kernel.org>
// Date:   Wed Jul 05 15:00:56 2023 -0400
//
//     coda: convert to ctime accessor functions
#endif

#if LINUX_VERSION_CODE < KERNEL_VERSION(6, 6, 0)
// commit 0d72b92883c651a11059d93335f33d65c6eb653b
// Author: Jeff Layton <jlayton@kernel.org>
// Date:   Mon Aug 07 15:38:33 2023 -0400
//
//     fs: pass the request_mask to generic_fillattr
#if LINUX_VERSION_CODE < KERNEL_VERSION(5, 12, 0)
#define generic_fillattr(ns, mask, inode, stat) generic_fillattr(inode, stat)
#else
#define generic_fillattr(ns, mask, inode, stat) generic_fillattr(ns, inode, stat)
#endif
#endif

/*
 * Linux 6.7
 */
#if LINUX_VERSION_CODE < KERNEL_VERSION(6, 7, 0)
// commit 581a4d0030011367dec1defff3361d982674c294
// Author: Jeff Layton <jlayton@kernel.org>
// Date:   Wed Oct 04 14:52:10 2023 -0400
//
//     coda: convert to new timestamp accessors
#define inode_set_atime_to_ts(inode, ts) \
	((inode)->i_atime = (ts), (ts))
#define inode_set_mtime_to_ts(inode, ts) \
	((inode)->i_mtime = (ts), (ts))
#define inode_set_ctime_to_ts(inode, ts) \
	((inode)->i_ctime = (ts), (ts))
#define inode_set_ctime_current(inode) \
	inode_set_ctime_to_ts(inode, current_time(inode))
#endif

/*
 * Linux 6.5
 */
#if LINUX_VERSION_CODE < KERNEL_VERSION(6, 5, 0)
// commit a1be2935d0914ce44e8fcc4e73b3cc6256f96140
// Author: David Howells <dhowells@redhat.com>
// Date:   Mon May 22 14:49:58 2023 +0100
//
//     coda: Implement splice-read
//
// vfs_splice_read() was only made available (and exported) in 6.5.
static inline ssize_t vfs_splice_read(struct file *in, loff_t *ppos,
				      struct pipe_inode_info *pipe, size_t len,
				      unsigned int flags)
{
	ssize_t (*splice_read)(struct file *, loff_t *,
			       struct pipe_inode_info *, size_t, unsigned int);

	splice_read = in->f_op->splice_read;
	if (!splice_read)
		splice_read = generic_file_splice_read;

	return splice_read(in, ppos, pipe, len, flags);
}
#endif

#if LINUX_VERSION_CODE < KERNEL_VERSION(6, 5, 0)
// commit 3e3271549670783be20e233a2b78a87a0b04c715
// Author: Linus Torvalds <torvalds@linux-foundation.org>
// Date:   Sat Aug 05 12:25:01 2023 -0700
//
//     vfs: get rid of old '->iterate' directory operation
//
// wrap_directory_iterator() only exists from 6.5.  On older kernels the
// shared inode lock is already taken by iterate_dir(), so a plain call is
// equivalent.
#if LINUX_VERSION_CODE >= KERNEL_VERSION(4, 7, 0)
#define WRAP_DIR_ITER(x) \
	static int shared_##x(struct file *file, struct dir_context *ctx) \
	{ return x(file, ctx); }
#endif
#endif

/*
 * Linux 6.4
 */
#if LINUX_VERSION_CODE < KERNEL_VERSION(6, 4, 0)
// commit 1aaba11da9aa7d7d6b52a74d45b31cac118295a1
// Author: Greg Kroah-Hartman <gregkh@linuxfoundation.org>
// Date:   Mon Mar 13 19:18:35 2023 +0100
//
//     driver core: class: remove module * from class_create()
#define CODA_CLASS_CREATE(name) class_create(THIS_MODULE, name)
#else
#define CODA_CLASS_CREATE(name) class_create(name)
#endif

#if LINUX_VERSION_CODE < KERNEL_VERSION(6, 4, 0)
// commit 1119aaa823e6cc35f2e8c8793cfa58d923a15c1b
// Author: Luis Chamberlain <mcgrof@kernel.org>
// Date:   Fri Mar 10 13:48:17 2023 -0800
//
//     coda: simplify one-level sysctl registration for coda_table
//
// register_sysctl("coda", table) exists on all kernels using the
// fs_context mount path, so no compatibility code is needed.
#endif

/*
 * Linux 6.3
 */
#if LINUX_VERSION_CODE < KERNEL_VERSION(6, 3, 0)
// commit c1632a0f11209338fc300c66252bcc4686e609e8
// Author: Christian Brauner <brauner@kernel.org>
// Date:   Fri Jan 13 12:49:11 2023 +0100
//
//     fs: port ->setattr() to pass mnt_idmap
// commit b74d24f7a74ffd2d42ca883d84b7422b8d545901
// Author: Christian Brauner <brauner@kernel.org>
// Date:   Fri Jan 13 12:49:12 2023 +0100
//
//     fs: port ->getattr() to pass mnt_idmap
// commit 6c960e68aaed335a0040f16654f3c5e5bfcf9249
// Author: Christian Brauner <brauner@kernel.org>
// Date:   Fri Jan 13 12:49:13 2023 +0100
//
//     fs: port ->create() to pass mnt_idmap
// commit 7a77db95511c39be4b2db2ceca152ef589adc2dc
// Author: Christian Brauner <brauner@kernel.org>
// Date:   Fri Jan 13 12:49:14 2023 +0100
//
//     fs: port ->symlink() to pass mnt_idmap
// commit c54bd91e9eaba43f09aadc25b52ea869ff3b5587
// Author: Christian Brauner <brauner@kernel.org>
// Date:   Fri Jan 13 12:49:15 2023 +0100
//
//     fs: port ->mkdir() to pass mnt_idmap
// commit e18275ae55e07a2937e48134589c2f4c1d99a369
// Author: Christian Brauner <brauner@kernel.org>
// Date:   Fri Jan 13 12:49:17 2023 +0100
//
//     fs: port ->rename() to pass mnt_idmap
// commit 4609e1f18e19c3b302e1eb4858334bca1532f780
// Author: Christian Brauner <brauner@kernel.org>
// Date:   Fri Jan 13 12:49:22 2023 +0100
//
//     fs: port ->permission() to pass mnt_idmap
//
// 5.12 through 6.2 call the argument "struct user_namespace *mnt_userns".
#define mnt_idmap user_namespace
// nop_mnt_idmap only exists from 6.3; the initial user namespace is the
// equivalent identity mapping.
#define nop_mnt_idmap init_user_ns
#endif

#if LINUX_VERSION_CODE < KERNEL_VERSION(6, 3, 0)
// commit 48df133578c70185a95a49390d42df1996ddba2a
// Author: Kees Cook <keescook@chromium.org>
// Date:   Fri Jan 27 14:39:21 2023 -0800
//
//     coda: Avoid partial allocation of sig_inputArgs
#endif

/*
 * Linux 6.0
 */
#if LINUX_VERSION_CODE < KERNEL_VERSION(6, 0, 0)
// commit 9a0a9533239f682bfacbba509bb299acb8c94918
// Author: Matthew Wilcox (Oracle) <willy@infradead.org>
// Date:   Fri Apr 29 11:12:16 2022 -0400
//
//     coda: Convert coda_symlink_filler() to use a folio
//
// coda-dkms has carried this conversion since the 5.19 update.
#endif

#if LINUX_VERSION_CODE < KERNEL_VERSION(5, 19, 0)
// commit 65c0d259cb1721c49387f1db97245d5228616a16
// Author: Matthew Wilcox (Oracle) <willy@infradead.org>
// Date:   Fri Apr 29 11:12:16 2022 -0400
//
//    coda: Convert coda to read_folio
#endif

#if LINUX_VERSION_CODE < KERNEL_VERSION(5, 18, 0)
// commit fd60b28842df833477c42da6a6d63d0d114a5fcc
// Author: Muchun Song <songmuchun@bytedance.com>
// Date:   Tue Mar 22 14:41:03 2022 -0700
//
//    fs: allocate inode by using alloc_inode_sb()
#define alloc_inode_sb(_sb, cache, gfp) kmem_cache_alloc(cache, gfp)
#else
// commit cbcc268bb1ce5b539e7652d398e08e9b83dc4cef
// Author: Matthew Wilcox (Oracle) <willy@infradead.org>
// Date:   Sun Feb 13 17:23:58 2022 -0500
//
//     fs: Move many prototypes to pagemap.h
#include <linux/pagemap.h>
#endif

#if LINUX_VERSION_CODE < KERNEL_VERSION(5, 12, 0)
// commit 9da29c7f77cd04e5c9150e30f047521b6f20a918
// Author: Christian König <christian.koenig@amd.com>
// Date:   Fri Apr 23 14:28:51 2021 -0700
//
//     coda: fix reference counting in coda_file_mmap error path
// commit 549c7297717c32ee53f156cd949e055e601f67bb
// Author: Christian Brauner <christian.brauner@ubuntu.com>
// Date:   Thu Jan 21 14:19:43 2021 +0100
//
//     fs: make helpers idmap mount aware
#define coda_create(ns,a,b,c,d) coda_create(a,b,c,d)
#define coda_getattr(ns,a,b,c,d) coda_getattr(a,b,c,d)
#define coda_ioctl_permission(ns,a,b) coda_ioctl_permission(a,b)
#define coda_mkdir(ns,a,b,c) coda_mkdir(a,b,c)
#define coda_permission(ns,a,b) coda_permission(a,b)
#define coda_rename(ns,a,b,c,d,e) coda_rename(a,b,c,d,e)
#define coda_setattr(ns,a,b) coda_setattr(a,b)
#define coda_symlink(ns,a,b,c) coda_symlink(a,b,c)
// commit 0d56a4518d5eaf595a24ab2202e171330bb2ed72
// Author: Christian Brauner <christian.brauner@ubuntu.com>
// Date:   Thu Jan 21 14:19:30 2021 +0100
//
//     stat: handle idmapped mounts
#endif

#if LINUX_VERSION_CODE < KERNEL_VERSION(5, 11, 0)
// commit 1527f926fd04490f648c42f42b45218a04754f87
// Author: Christian König <christian.koenig@amd.com>
// Date:   Fri Oct 9 15:08:55 2020 +0200
//
//     mm: mmap: fix fput in error path v2
#endif

#if LINUX_VERSION_CODE < KERNEL_VERSION(5, 8, 0)
// commit f476c6ed17d49553d40467514b4cb2dd2648e30f
// Author: Mauro Carvalho Chehab <mchehab+huawei@kernel.org>
// Date:   Mon Apr 27 23:17:01 2020 +0200
//
//     docs: filesystems: convert coda.txt to ReST
#endif

#if LINUX_VERSION_CODE < KERNEL_VERSION(5, 4, 0)
// commit ce6595a28a15c874aee374757dcd08f537d7b24d
// Author: Al Viro <viro@zeniv.linux.org.uk>
// Date:   Sun Jul 14 16:42:44 2019 -0400
//
//     kill the last users of user_{path,lpath,path_dir}()
// commit 22b139691f9eb8b9d0bfd7341fa7436cb7a9491d
// Author: Deepa Dinamani <deepa.kernel@gmail.com>
// Date:   Tue Jul 30 08:22:29 2019 -0700
//
//     fs: Fill in max and min timestamps in superblock
#endif

#if LINUX_VERSION_CODE < KERNEL_VERSION(5, 3, 0)
// commit a9fba24c6ac9b66c09dfc2a0e845ecace187e89c
// Author: Pedro Cuadra <pjcuadra@gmail.com>
// Date:   Tue Jul 16 16:29:13 2019 -0700
//
//     coda: add hinting support for partial file caching
// commit 5bb44810f47a00b608ed2cb9f892ae7ce37b02bd
// Author: Fabian Frederick <fabf@skynet.be>
// Date:   Tue Jul 16 16:29:09 2019 -0700
//
//     coda: ftoc validity check integration
// commit 7f6118ce95d2673f8c936dd47d9bbeb60f4d16ad
// Author: Fabian Frederick <fabf@skynet.be>
// Date:   Tue Jul 16 16:29:06 2019 -0700
//
//     coda: remove sb test in coda_fid_to_inode()
// commit 6975259ae30e05068e87ab35dfc4caefb47cffe2
// Author: Fabian Frederick <fabf@skynet.be>
// Date:   Tue Jul 16 16:29:03 2019 -0700
//
//     coda: remove sysctl object from module when unused
// commit f94845284abedf80b8d9ab37eafe0d8f737543e8
// Author: Fabian Frederick <fabf@skynet.be>
// Date:   Tue Jul 16 16:29:00 2019 -0700
//
//     coda: add __init to init_coda_psdev()
// commit 50e9a6efb0fa6ee54b2b8a311a75fc6ae2d6a0ec
// Author: Fabian Frederick <fabf@skynet.be>
// Date:   Tue Jul 16 16:28:57 2019 -0700
//
//     coda: use SIZE() for stat
// commit 79a0d65e77ed5e9081492848a1b936d19cdfbb0f
// Author: Fabian Frederick <fabf@skynet.be>
// Date:   Tue Jul 16 16:28:54 2019 -0700
//
//     coda: destroy mutex in put_super()
// commit 6dc280ebeed2c96a2fb933103dafe655a922b9c1
// Author: Jan Harkes <jaharkes@cs.cmu.edu>
// Date:   Tue Jul 16 16:28:51 2019 -0700
//
//     coda: remove uapi/linux/coda_psdev.h
// commit 8fc8b9df831387e0d02c1d0f5bb53d327e0d477a
// Author: David Howells <dhowells@redhat.com>
// Date:   Tue Jul 16 16:28:47 2019 -0700
//
//     coda: move internal defs out of include/linux/ [ver #2]
// commit b6a18c60080fcff0921e81991fec049394fb04e9
// Author: Jan Harkes <jaharkes@cs.cmu.edu>
// Date:   Tue Jul 16 16:28:44 2019 -0700
//
//     coda: bump module version
// commit 936dae4525322fb46f6f7bb407c5663c83e5d353
// Author: Dan Carpenter <dan.carpenter@oracle.com>
// Date:   Tue Jul 16 16:28:41 2019 -0700
//
//     coda: get rid of CODA_FREE()
// commit 4dc48193d748f0f0fbe37105a905466ff3a6ad50
// Author: Dan Carpenter <dan.carpenter@oracle.com>
// Date:   Tue Jul 16 16:28:38 2019 -0700
//
//     coda: get rid of CODA_ALLOC()
// commit 5e7c31dfe74703f428220384b2863525957cc160
// Author: Jan Harkes <jaharkes@cs.cmu.edu>
// Date:   Tue Jul 16 16:28:35 2019 -0700
//
//     coda: change Coda's user api to use 64-bit time_t in timespec
// commit 6ced9aa7b56baeb241a715df4539e60d5e3118e2
// Author: Arnd Bergmann <arnd@arndb.de>
// Date:   Tue Jul 16 16:28:32 2019 -0700
//
//     coda: stop using 'struct timespec' in user API
// commit 850622136ff2a1296b2c8aa5280a74a6a3aabe4e
// Author: Colin Ian King <colin.king@canonical.com>
// Date:   Tue Jul 16 16:28:29 2019 -0700
//
//     coda: clean up indentation, replace spaces with tab
// commit 9a05671dd8d85cbce6cf1a00727d5919c1e56192
// Author: Jan Harkes <jaharkes@cs.cmu.edu>
// Date:   Tue Jul 16 16:28:23 2019 -0700
//
//     coda: don't try to print names that were considered too long
// commit 6e51f8aa76b67d0a6eb168fd41a81e8478ae07a9
// Author: Jan Harkes <jaharkes@cs.cmu.edu>
// Date:   Tue Jul 16 16:28:16 2019 -0700
//
//     coda: potential buffer overflow in coda_psdev_write()
// commit 02551c23bcd85f0c68a8259c7b953d49d44f86af
// Author: Zhouyang Jia <jiazhouyang09@gmail.com>
// Date:   Tue Jul 16 16:28:13 2019 -0700
//
//     coda: add error handling for fget
// commit 7fa0a1da3dadfd9216df7745a1331fdaa0940d1c
// Author: Jan Harkes <jaharkes@cs.cmu.edu>
// Date:   Tue Jul 16 16:28:04 2019 -0700
//
//     coda: pass the host file in vma->vm_file on mmap
#endif

#if LINUX_VERSION_CODE < KERNEL_VERSION(5, 2, 0)
// commit d984892bd7e8f3a10ab4436f3916a84c3ee69606
// Author: Al Viro <viro@zeniv.linux.org.uk>
// Date:   Mon Apr 15 22:28:35 2019 -0400
//
//     coda: switch to ->free_inode()
#endif

#if LINUX_VERSION_CODE < KERNEL_VERSION(4, 18, 0)
// commit 95582b00838837fc07e042979320caf917ce3fe6
// Author: Deepa Dinamani <deepa.kernel@gmail.com>
// Date:   Tue May 8 19:36:02 2018 -0700
//
//     vfs: change inode times to use struct timespec64
#endif

#if LINUX_VERSION_CODE < KERNEL_VERSION(4, 16, 0)
// commit a9a08845e9acbd224e4ee466f5c1275ed50054e8
// Author: Linus Torvalds <torvalds@linux-foundation.org>
// Date:   Sun Feb 11 14:34:03 2018 -0800
//
//     vfs: do bulk POLL* -> EPOLL* replacement
#define EPOLLOUT POLLOUT
#define EPOLLIN POLLIN
#define EPOLLWRNORM POLLWRNORM
#define EPOLLRDNORM POLLRDNORM
// commit cfe39442ab8ce9670b4ddd04291b8cddb9cb1129
// Author: Al Viro <viro@zeniv.linux.org.uk>
// Date:   Thu Feb 1 12:14:57 2018 -0500
//
//     use linux/poll.h instead of asm/poll.h
// commit 168fe32a072a4b8dc81a3aebf0e5e588d38e2955
// commit 076ccb76e1a6cf0aa5371132efdd502a11e806f1
// Author: Al Viro <viro@zeniv.linux.org.uk>
// Date:   Mon Jul 3 01:02:18 2017 -0400
//
//     fs: annotate ->poll() instances
typedef unsigned int __poll_t;
#endif

#if LINUX_VERSION_CODE < KERNEL_VERSION(4, 15, 0)
// commit 1751e8a6cb935e555fcdbcb9ab4f0446e322ca3e
// Author: Linus Torvalds <torvalds@linux-foundation.org>
// Date:   Mon Nov 27 13:05:09 2017 -0800
//
//     Rename superblock flags (MS_xyz -> SB_xyz)
#define SB_NOATIME MS_NOATIME
// commit d337b66a4c52c7b04eec661d86c2ef6e168965a2
// Author: Jan Harkes <jaharkes@cs.cmu.edu>
// Date:   Wed Sep 27 15:52:12 2017 -0400
//
//     coda: fix 'kernel memory exposure attempt' in fsync
#endif

#if LINUX_VERSION_CODE < KERNEL_VERSION(4, 14, 0)
// commit b24413180f5600bcb3bb70fbed5cf186b60864bd
// Author: Greg Kroah-Hartman <gregkh@linuxfoundation.org>
// Date:   Wed Nov 1 15:07:57 2017 +0100
//
//     License cleanup: add SPDX GPL-2.0 license identifier to files with no license
// commit bdd1d2d3d251c65b74ac4493e08db18971c09240
// Author: Christoph Hellwig <hch@lst.de>
// Date:   Fri Sep 1 17:39:13 2017 +0200
//
//     fs: fix kernel_read prototype
#define kernel_read(a,buf,c,off) kernel_read(a,*(off),(void *)buf,c)
#endif

#if LINUX_VERSION_CODE < KERNEL_VERSION(4, 13, 0)
// commit abbb65899aecfc97bda64b6816d1e501754cfe1f
// Author: Christoph Hellwig <hch@lst.de>
// Date:   Sat May 27 11:16:52 2017 +0300
//
//     fs: implement vfs_iter_write using do_iter_write
#define vfs_iter_write(a,b,c,d) vfs_iter_write(a,b,c)
// commit 18e9710ee59ce3bd2a2512ddcd3f7ceebe8b8d17
// Author: Christoph Hellwig <hch@lst.de>
// Date:   Sat May 27 11:16:51 2017 +0300
//
//     fs: implement vfs_iter_read using do_iter_read
#define vfs_iter_read(a,b,c,d) vfs_iter_read(a,b,c)
#endif

#if LINUX_VERSION_CODE < KERNEL_VERSION(4, 12, 0)
// commit 752ade68cbd81d0321dfecc188f655a945551b25
// Author: Michal Hocko <mhocko@suse.com>
// Date:   Mon May 8 15:57:27 2017 -0700
//
//     treewide: use kv[mz]alloc* rather than opencoded variants
static inline void *kvmalloc(size_t size, gfp_t flags)
{
    if (size < PAGE_SIZE)
	return kzalloc(size, flags);
    else
	return vzalloc(size);
}
#define kvzalloc kvmalloc
// commit a5695a79088653c73c92ae8d48658cbc49f31884
// Author: Jan Kara <jack@suse.cz>
// Date:   Wed Apr 12 12:24:38 2017 +0200
//
//     coda: Convert to separately allocated bdi
#if LINUX_VERSION_CODE >= KERNEL_VERSION(4, 0, 0)
static inline int _super_setup_bdi(
    struct super_block *sb, struct venus_comm *vc)
{
    int error = bdi_setup_and_register(&vc->bdi, "coda");
    sb->s_bdi = &vc->bdi;
    return error;
}
#endif
#define super_setup_bdi(sb) _super_setup_bdi(sb, vc)
#else
#define bdi_destroy(a)
#endif

#if LINUX_VERSION_CODE < KERNEL_VERSION(4, 11, 0)
// commit a528d35e8bfcc521d7cb70aaf03e1bd296c8493f
// Author: David Howells <dhowells@redhat.com>
// Date:   Tue Jan 31 16:46:22 2017 +0000
//
//     statx: Add a system call to make enhanced file info available
static inline int _coda_getattr(
    struct vfsmount *m, struct dentry *d, struct kstat *s)
{
    struct path p = {
        .mnt = m,
        .dentry = d
    };
    return coda_getattr(&p, s, 0, 0);
}
// commit 174cd4b1e5fbd0d74c68cf3a74f5bd4923485512
// Author: Ingo Molnar <mingo@kernel.org>
// Date:   Thu Feb 2 19:15:33 2017 +0100
//
//     sched/headers: Prepare to move signal wakeup & sigpending methods from <linux/sched.h> into <linux/sched/signal.h>
// commit 3f07c0144132e4f59d88055ac8ff3e691a5fa2b8
// Author: Ingo Molnar <mingo@kernel.org>
// Date:   Wed Feb 8 18:51:30 2017 +0100
//
//     sched/headers: Prepare for new header dependencies before moving code to <linux/sched/signal.h>
#include <linux/sched.h>
// commit f74ac01520c9f6d89bbc3c6931a72f757b742f86
// Author: Miklos Szeredi <mszeredi@redhat.com>
// Date:   Mon Feb 20 16:51:23 2017 +0100
//
//     mm: use helper for calling f_op->mmap()
#define call_mmap(file,vma) file->f_op->mmap(file,vma)
#else
#define _coda_getattr coda_getattr
#include <linux/sched/signal.h>
#endif

#if LINUX_VERSION_CODE < KERNEL_VERSION(4, 10, 0)
// commit dfeef68862edd7d4bafe68ef7aeb5f658ef24bb5
// Author: Miklos Szeredi <mszeredi@redhat.com>
// Date:   Fri Dec 9 16:45:04 2016 +0100
//
//     vfs: remove ".readlink = generic_readlink" assignments
#define _coda_readlink generic_readlink
#else
#define _coda_readlink NULL
#endif

#if LINUX_VERSION_CODE < KERNEL_VERSION(4, 9, 0)
// commit 82c156f853840645604acd7c2cebcb75ed1b6652
// Author: Al Viro <viro@zeniv.linux.org.uk>
// Date:   Thu Sep 22 23:35:42 2016 -0400
//
//     switch generic_file_splice_read() to use of ->read_iter()
#include "coda_fs_i.h"
static inline ssize_t _coda_file_splice_read(
        struct file *coda_file, loff_t *ppos,
        struct pipe_inode_info *pipe, size_t count,
        unsigned int flags)
{
       ssize_t (*splice_read)(struct file *, loff_t *,
                              struct pipe_inode_info *, size_t, unsigned int);
       struct coda_file_info *cfi;
       struct file *host_file;

       cfi = coda_ftoc(coda_file);
       host_file = cfi->cfi_container;

       splice_read = host_file->f_op->splice_read;
       if (!splice_read)
               splice_read = default_file_splice_read;

       return splice_read(host_file, ppos, pipe, count, flags);
}
// commit 02027d42c3f747945f19111d3da2092ed2148ac8
// Author: Deepa Dinamani <deepa.kernel@gmail.com>
// Date:   Wed Sep 14 07:48:05 2016 -0700
//
//     fs: Replace CURRENT_TIME_SEC with current_time() for inode timestamps
#define current_time(i) CURRENT_TIME_SEC
// commit 2773bf00aeb9bf39e022463272a61dd0ec9f55f4
// Author: Miklos Szeredi <mszeredi@redhat.com>
// Date:   Tue Sep 27 11:03:58 2016 +0200
//
//     fs: rename "rename2" i_op to "rename"
// commit 1cd66c93ba8cdb873258f58ae6a817b28a02bcc3
// Author: Miklos Szeredi <mszeredi@redhat.com>
// Date:   Tue Sep 27 11:03:58 2016 +0200
//
//     fs: make remaining filesystems use .rename2
int coda_rename(struct inode *old_dir, struct dentry *old_dentry,
		struct inode *new_dir, struct dentry *new_dentry,
		unsigned int flags);
static inline int _coda_rename(
        struct inode *oi, struct dentry *od,
        struct inode *ni, struct dentry *nd)
{
    return coda_rename(oi, od, ni, nd, 0);
}
#else
#define _coda_file_splice_read generic_file_splice_read
#define _coda_rename coda_rename
#endif

#if LINUX_VERSION_CODE < KERNEL_VERSION(4, 8, 0)
// commit 84c60b1388249a0167d5fe8160f84e66a1221ba8
// Author: Al Viro <viro@zeniv.linux.org.uk>
// Date:   Fri May 27 22:40:31 2016 -0400
//
//     drop redundant ->owner initializations
#endif

#if LINUX_VERSION_CODE < KERNEL_VERSION(4, 7, 0)
// commit 6192269444ebfbfb42e23c7a6a93c76ffe4b5e51
// Author: Al Viro <viro@zeniv.linux.org.uk>
// Date:   Wed Apr 20 23:08:32 2016 -0400
//
//     introduce a parallel variant of ->iterate()
#endif

#if LINUX_VERSION_CODE < KERNEL_VERSION(4, 5, 0)
// commit 1d5cfdb076288df5eb95545a547a39905e95c930
// Author: Tetsuo Handa <penguin-kernel@i-love.sakura.ne.jp>
// Date:   Fri Jan 22 15:11:02 2016 -0800
//
//     tree wide: use kvfree() than conditional kfree()/vfree()
// commit 5955102c9984fa081b2d570cfac75c97eecf8f3b
// Author: Al Viro <viro@zeniv.linux.org.uk>
// Date:   Fri Jan 22 15:40:57 2016 -0500
//
//     wrappers for ->i_mutex access
#define inode_lock(i)   mutex_lock(&i->i_mutex)
#define inode_unlock(i) mutex_unlock(&i->i_mutex)
// commit 5d097056c9a017a3b720849efb5432f37acabbac
// Author: Vladimir Davydov <vdavydov@virtuozzo.com>
// Date:   Thu Jan 14 15:18:21 2016 -0800
//
//     kmemcg: account certain kmem allocations to memcg
#define SLAB_ACCOUNT 0
// commit fceef393a538134f03b778c5d2519e670269342f
// Author: Al Viro <viro@zeniv.linux.org.uk>
// Date:   Tue Dec 29 15:58:39 2015 -0500
//
//     switch ->get_link() to delayed_call, kill ->put_link()
// commit 6b2553918d8b4e6de9853fd6315bec7271a2e592
// Author: Al Viro <viro@zeniv.linux.org.uk>
// Date:   Tue Nov 17 10:20:54 2015 -0500
//
//     replace ->follow_link() with new method that could stay in RCU mode
// commit 21fc61c73c3903c4c312d0802da01ec2b323d174
// Author: Al Viro <viro@zeniv.linux.org.uk>
// Date:   Tue Nov 17 01:07:57 2015 -0500
//
//     don't put symlink bodies in pagecache into highmem
#define inode_nohighmem(i)
#define _coda_symlink_kmap(p)   kmap(p)
#define _coda_symlink_kunmap(p) kunmap(p)
#else
#define _coda_symlink_kmap(p)   page_address(p)
#define _coda_symlink_kunmap(p)
#endif

#if LINUX_VERSION_CODE < KERNEL_VERSION(4, 4, 0)
// commit 3725e9dd5bef376ab87d41e40c437a6b2a20eb59
// Author: Jan Harkes <jaharkes@cs.cmu.edu>
// Date:   Wed Sep 9 15:38:01 2015 -0700
//
//     fs/coda: fix readlink buffer overflow
#endif

#if LINUX_VERSION_CODE < KERNEL_VERSION(4, 2, 0)
// commit db6172c41194576ba2a27e64fa2a5576d11d6eb9
// Author: Rasmus Villemoes <linux@rasmusvillemoes.dk>
// Date:   Thu Mar 19 12:28:04 2015 +0100
//
//     fs: cleanup slight list_entry abuse
#endif

#if LINUX_VERSION_CODE < KERNEL_VERSION(4, 1, 0)
// commit 2b0143b5c986be1ce8408b3aadc4709e0a94429d
// Author: David Howells <dhowells@redhat.com>
// Date:   Tue Mar 17 22:25:59 2015 +0000
//
//     VFS: normal filesystems (and lustre): d_inode() annotations
#define d_inode(de)  (de->d_inode)
#define d_really_is_positive(de) ((de) != NULL)
#define d_really_is_negative(de) ((de) == NULL)
// commit 5d5d568975307877e9195f5305f4240e506a2807
// Author: Al Viro <viro@zeniv.linux.org.uk>
// Date:   Fri Apr 3 15:41:18 2015 -0400
//
//     make new_sync_{read,write}() static
// commit c12c49e70218ed1bde28fc8182ac274889d15b9d
// Author: Al Viro <viro@zeniv.linux.org.uk>
// Date:   Fri Apr 3 10:58:11 2015 -0400
//
//     coda: switch to ->read_iter/->write_iter
#endif

#if LINUX_VERSION_CODE < KERNEL_VERSION(4, 0, 0)
// commit e36cb0b89ce20b4f8786a57e8a6bc8476f577650
// Author: David Howells <dhowells@redhat.com>
// Date:   Thu Jan 29 12:02:35 2015 +0000
//
//     VFS: (Scripted) Convert S_ISLNK/DIR/REG(dentry->d_inode) to d_is_*(dentry)
// commit b625032b10222c4406979c7604189f2bef29c5d0
// Author: Fabian Frederick <fabf@skynet.be>
// Date:   Tue Feb 17 13:45:25 2015 -0800
//
//     fs/coda/dir.c: forward declaration clean-up
// commit b4caecd48005fbed3949dde6c1cb233142fd69e9
// Author: Christoph Hellwig <hch@lst.de>
// Date:   Wed Jan 14 10:42:32 2015 +0100
//
//     fs: introduce f_op->mmap_capabilities for nommu mmap support
static inline int _super_setup_bdi(
    struct super_block *sb, struct venus_comm *vc)
{
    int error = bdi_setup_and_register(&vc->bdi, "coda", BDI_CAP_MAP_COPY);
    sb->s_bdi = &vc->bdi;
    return error;
}
#endif

#if LINUX_VERSION_CODE < KERNEL_VERSION(3, 19, 0)
// commit 93fe74b2e2b5d266d630f0c3f8287efcbe6ecd10
// Author: Al Viro <viro@zeniv.linux.org.uk>
// Date:   Thu Dec 11 13:19:03 2014 -0500
//
//     coda_venus_readdir(): use file_inode()
// commit 946e51f2bf37f1656916eb75bd0742ba33983c28
// Author: Al Viro <viro@zeniv.linux.org.uk>
// Date:   Sun Oct 26 19:19:16 2014 -0400
//
//     move d_rcu from overlapping d_child to overlapping d_alias
// commit a7400222e3eb7d5ce3820d2234905bbeafabd171
// Author: Al Viro <viro@zeniv.linux.org.uk>
// Date:   Tue Oct 21 15:20:42 2014 -0400
//
//     new helper: is_root_inode()
static inline bool is_root_inode(struct inode *inode)
{
    return inode == inode->i_sb->s_root->d_inode;
}
#endif

#if LINUX_VERSION_CODE < KERNEL_VERSION(3, 17, 0)
// commit 834b46c37a2900bc90b5f1c5a11815be5a025445
// Author: Fabian Frederick <fabf@skynet.be>
// Date:   Fri Aug 8 14:20:33 2014 -0700
//
//     fs/coda: use linux/uaccess.h
// 361a3bf00582469877f8d18ff20f1efa6b781274
// Author: John Stultz <john.stultz@linaro.org>
// Date:   Wed Jul 16 21:03:58 2014 +0000
//
//     time64: Add time64.h header and define struct timespec64
#if __BITS_PER_LONG == 64
#define timespec64 timespec
#else
typedef __s64 time64_t;
struct timespec64 {
	time64_t	tv_sec;
	long		tv_nsec;
};
#endif
#endif

#if LINUX_VERSION_CODE < KERNEL_VERSION(3, 16, 0)
#error "missing compatibility glue"
// commit a88bbbeef69daa4a9eebe656bd53ad8f8e657646
// Author: Joe Perches <joe@perches.com>
// Date:   Fri Jun 6 14:38:00 2014 -0700
//
//     coda: convert use of typedef ctl_table to struct ctl_table
// commit 6d6bd94f4d83d70cdff67d0bf2a64ef6878216e7
// Author: Fabian Frederick <fabf@skynet.be>
// Date:   Fri Jun 6 14:36:20 2014 -0700
//
//     fs/coda: use __func__
// commit f38cfb2564f5fead53eebd9617258ee0376b1906
// Author: Fabian Frederick <fabf@skynet.be>
// Date:   Fri Jun 6 14:36:19 2014 -0700
//
//     fs/coda: logging prefix uniformization
// commit d9b4b3195a06e646c357f6108a424569b1a920d9
// Author: Fabian Frederick <fabf@skynet.be>
// Date:   Fri Jun 6 14:36:18 2014 -0700
//
//     fs/coda: replace printk by pr_foo()
#endif

#endif /* _KVER_COMPAT_H_ */
