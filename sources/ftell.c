#include <stdio.h>
#include <errno.h>
#include <mint/osbind.h>
#include "lib.h"

long ftell(FILE *stream) {
	long pos;

	if (stream == NULL || stream->__magic != _IOMAGIC) {
		__set_errno(EBADF);
		return -1L;
	}

	pos = Fseek(0, FILE_GET_HANDLE(stream), SEEK_CUR);

	if (pos < 0) {
		__set_errno(-pos);
		return -1L;
	}

	/* a character pushed back by ungetc() has not been read yet */
	if (stream->__pushback != EOF && pos > 0)
		--pos;

	return pos;
}
