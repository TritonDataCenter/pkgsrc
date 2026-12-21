$NetBSD$

Include the declarations for both interface lookup functions when only
if_indextoname is detected.  On illumos, _XOPEN_SOURCE exposes the
POSIX buffer size IF_NAMESIZE but hides IFNAMSIZ.

--- ext/sockets/sockets.c.orig
+++ ext/sockets/sockets.c
@@ -51,8 +51,11 @@
 # include <sys/uio.h>
 # define set_errno(a) (errno = a)
 # include "php_sockets.h"
-# ifdef HAVE_IF_NAMETOINDEX
+# if defined(HAVE_IF_NAMETOINDEX) || defined(HAVE_IF_INDEXTONAME)
 #  include <net/if.h>
+#  if !defined(IFNAMSIZ) && defined(IF_NAMESIZE)
+#   define IFNAMSIZ IF_NAMESIZE
+#  endif
 # endif
 # if defined(HAVE_LINUX_SOCK_DIAG_H)
 #  include <linux/sock_diag.h>
