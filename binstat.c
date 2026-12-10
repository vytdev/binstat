#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>





#define BUFSZ 524288
char buffer[BUFSZ];
/* read from f into buffer */
size_t readbuf (FILE *f)
{
  size_t got = fread(buffer, 1, BUFSZ, f);
  if (ferror(f)) {
    perror("fread");
    exit(1);
  }
  return got;
}




/* stat byte count */
int byte_count (FILE *f, size_t size)
{
  static unsigned int byte_counts[256];
  memset(byte_counts, 0, sizeof(byte_counts));

  size_t done = 0;
  while (size > done) {
    size_t got = readbuf(f);
    for (size_t i = 0; i < got; i++) {
      char b = buffer[i];
      byte_counts[b]++;
    }
    if (got == 0)
      break;
    done += got;
  }

  if (done != size)
    fprintf(stderr, "error: read incomplete\n");

  for (int i = 0; i < 256; i += 4) {
    for (int k = 0; k < 4; k++) {
      char byte_val = i + k;
      int count = byte_counts[byte_val];
      float percent = ((float)count / done) * 100.0f;
      printf("  %3u: %-6u (%.1f)",
            byte_val, count, percent);
    }
    fputc('\n', stdout);
  }

  return 0;
}



/* stat bit count */
int bit_count (FILE *f, size_t size)
{
  static unsigned int bit_counts[8];
  memset(bit_counts, 0, sizeof(bit_counts));

  size_t done = 0;
  while (1) {
    size_t got = readbuf(f);
    for (size_t i = 0; i < got; i++) {
      char b = buffer[i];
      for (int k = 0; k < 8; k++)
        bit_counts[k] += (b >> k) & 1;
    }
    if (got == 0)
      break;
    done += got;
  }

  if (done != size)
    fprintf(stderr, "error: read incomplete\n");

  for (int i = 0; i < 8; i++) {
    int count = bit_counts[i];
    float percent = ((float)count / done / 8) * 100.0f;
    printf("  bit %d: %-10u (%.2f)\n",
        i, count, percent);
  }

  return 0;
}



int main (int argc, char **argv)
{
  char *mode = argv[1];
  if (argc < 3 || strcmp(mode, "help") == 0) {
    fprintf(stderr,
        "usage: %s MODE DATAFILE\n"
        "  help     show this help\n"
        "  byte     count bytes\n"
        "  bit      count bits\n",
        argv[0]);
    return 1;
  }

  FILE *f = fopen(argv[2], "rb");
  if (!f) {
    fprintf(stderr, "could not open file\n");
    return 1;
  }

  fseek(f, 0, SEEK_END);
  size_t size = ftell(f);
  fseek(f, 0, SEEK_SET);
  printf("total size: %zu\n", size);

  int retval;
  if (strcmp(mode, "byte") == 0)   retval = byte_count(f, size);
  if (strcmp(mode, "bit")  == 0)   retval = bit_count(f, size);

  fclose(f);
  return retval;
}
