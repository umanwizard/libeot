/* Copyright (c) 2013 Brennan T. Vincent <brennanv@email.arizona.edu>
 * This file is a part of libeot, which is licensed under the MPL license,
 * version 2.0. For full details, see the file LICENSE
 */

#ifndef __LIBEOT_SFNT_CONTAINER_H__
#define __LIBEOT_SFNT_CONTAINER_H__

#include <libeot/libeot.h>
#include <stdint.h>
#include <stdbool.h>

#include "../util/stream.h"

struct SFNTTable {
  char tag[4];
  uint8_t *buf;
  unsigned bufSize;
  unsigned offset;
  unsigned checksum;
};

struct SFNTContainer {
  unsigned numTables;
  unsigned _numTablesReserved;
  struct SFNTTable *tables;
  bool isTTF;
};

enum EOTError constructContainer(struct SFNTContainer **out);
enum EOTError reserveTables(struct SFNTContainer *ctr, unsigned num);
void freeContainer(struct SFNTContainer *ctr);
/* Takes a slot that reserveTables made, so the tables array never moves. */
enum EOTError addTable(struct SFNTContainer *ctr, const char *tag,
                       struct SFNTTable **newTableOut);
enum EOTError loadTableFromStream(struct SFNTTable *tbl, struct Stream *s);
enum EOTError dumpContainer(struct SFNTContainer *ctr, uint8_t **outBuf,
                            unsigned *outSize);

#endif /* #define __LIBEOT_SFNT_CONTAINER_H__ */
