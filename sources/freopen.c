/*
 * freopen.c
 *
 *  Created on: 12.07.2017
 *      Author: og
 */

#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <mint/osbind.h>
#include "lib.h"


/* remove fp from the list of open streams, return 1 if it was found */
static int unlink_stream(FILE *fp)
{
    FILE **prev;

    for (prev = &__stdio_head; *prev != NULL; prev = &(*prev)->__next)
    {
        if (*prev == fp)
        {
            *prev = fp->__next;
            return 1;
        }
    }

    return 0;
}


/*
 * The stream object itself must be reused, since the caller keeps using
 * the pointer (e.g. freopen("file", "w", stdout) redirects stdout).
 */
FILE *freopen(const char *path, const char *mode, FILE *stream)
{
    FILE *fp;
    FILE *next;

    if (stream == NULL || stream->__magic != _IOMAGIC)
    {
        __set_errno(EBADF);
        return NULL;
    }

    if (path == NULL)
    {
        /* changing the mode of the open file is not supported */
        __set_errno(EINVAL);
        return NULL;
    }

    /* close the old file first, errors are ignored */
    (void)Fclose(FILE_GET_HANDLE(stream));

    fp = fopen(path, mode);

    if (fp == NULL)
    {
        /* the original stream is closed in any case */
        FILE_SET_HANDLE(stream, -7);
        stream->__magic = 0;

        if (unlink_stream(stream))
            free(stream);

        return NULL;
    }

    /* fopen() put the new stream object at the head of the list; move its contents into the old one */
    (void)unlink_stream(fp);
    next = stream->__next;
    *stream = *fp;
    stream->__next = next;
    free(fp);

    return stream;
}
