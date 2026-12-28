#include <stdlib.h>
#include <stdio.h>

#include "editor.h"

unsigned char * InitializeBuffer(long filesize);

unsigned int * FillOffsets(long filesize);

struct ByteRow * FillByteRows(long filesize);