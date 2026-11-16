/* readdir routine */

/* under MiNT (v0.9 or better) these use the appropriate system calls.
 * under TOS or older versions of MiNT, they use Fsfirst/Fsnext
 *
 * Written by Eric R. Smith and placed in the public domain
 */

#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <dirent.h>
#include <errno.h>
#include "lib.h"



/* Reentrant version of readdir, use is deprecated because it imposes
   a performance loss.  The ordinary readdir() is already thread-safe
   in the MiNTLib but the existence of readdir_r() may facilitate 
   writing or compiling portable code.  */
int readdir_r(DIR *dirp, struct dirent *entry, struct dirent **result)
{
    struct dirent *d;
    int saved_errno = errno;

    if (result == NULL || entry == NULL)
        return EINVAL;

    *result = NULL;

    /* readdir() only sets errno on errors, not at the end of the directory */
    __set_errno(0);
    d = readdir(dirp);

    if (d == NULL)
    {
        int err = errno;

        __set_errno(saved_errno);
        /* end of directory: 0 with *result == NULL, otherwise the error number */
        return err;
    }

    __set_errno(saved_errno);
    *entry = *d;
    *result = entry;
    return 0;
}
