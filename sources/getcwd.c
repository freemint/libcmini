/*
 * getcwd.c
 *
 *  Created on: 25.07.2019
 *      Author: og
 */

#include <unistd.h>
#include <errno.h>
#include <string.h>
#include <stdio.h>
#include <mint/osbind.h>
#include <mint/mintbind.h>
#include "lib.h"


char* getcwd(char* buffer, size_t bufflen)
{
    char path[PATH_MAX + 2];
    size_t len;
    long rc;

    if ((long)bufflen < 0)
    {
        __set_errno(ERANGE);
        return NULL;
    }

    /* Dgetcwd() knows the size of the buffer; plain TOS only has Dgetpath() */
    rc = Dgetcwd(&path[2], 0, sizeof(path) - 2);

    if (rc == -ENOSYS)
    {
        rc = Dgetpath(&path[2], 0);
    }

    if (rc < 0)
    {
        __set_errno(rc == -ERANGE ? ERANGE : ENODEV);
        return NULL;
    }

    path[0] = 'A' + Dgetdrv();
    path[1] = ':';
    len = strlen(path);

    if (buffer == NULL && bufflen == 0)
    {
        /* buffer is NULL and bufflen is 0 -> allocate as much bytes as needed */
        return strdup(path);
    }

    if (bufflen <= len)
    {
        /* bufflen is too small */
        __set_errno(ERANGE);
        return NULL;
    }

    if (buffer == NULL)
    {
        buffer = malloc(bufflen);

        if (buffer == NULL)
            return NULL;
    }

    strcpy(buffer, path);

    return buffer;
}
