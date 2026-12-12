/* Copyright (C) 2026 Lars Brinkhoff <lars@nocrew.org>

    This program is free software: you can redistribute it and/or modify
    it under the terms of the GNU General Public License as published by
    the Free Software Foundation, either version 2 of the License, or
    (at your option) any later version.

    This program is distributed in the hope that it will be useful,
    but WITHOUT ANY WARRANTY; without even the implied warranty of
    MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
    GNU General Public License for more details.

    You should have received a copy of the GNU General Public License
    along with this program.  If not, see <http://www.gnu.org/licenses/>.  */

#include <stdio.h>

#include "libword.h"

#define DSK8 0446353300000LL /* DSK8 in SIXBIT */

static int start_of_file = 1;

static void
rewind_cpm_word (FILE *f)
{
  start_of_file = 1;
  rewind (f);
}

static int
get_byte (FILE *f)
{
  int c = fgetc (f);
  return c == EOF ? 0 : c;
}

word_t
get_cpm_word (FILE *f)
{
  word_t x1, x2, x3, x4;
  word_t word;

  if (feof (f))
    return -1;

  x1 = get_byte (f);
  if (feof (f))
    return -1;
  x2 = get_byte (f);
  x3 = get_byte (f);
  x4 = get_byte (f);
  word = (x1 << 28) | (x2 << 20) | (x3 << 12) | (x4 << 4);

  if (start_of_file)
    {
      start_of_file = 0;
      if (word == DSK8)
        return get_cpm_word (f);
    }

  return word;
}

void
write_cpm_word (FILE *f, word_t word)
{
  fputc ((word >> 28) & 0xFF, f);
  fputc ((word >> 20) & 0xFF, f);
  fputc ((word >> 12) & 0xFF, f);
  fputc ((word >>  4) & 0xFF, f);
}

struct word_format cpm_word_format = {
  "cpm",
  get_cpm_word,
  rewind_cpm_word,
  by_five_octets,
  write_cpm_word,
  NULL
};
