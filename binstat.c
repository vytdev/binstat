#include <stddef.h>
#include <stdio.h>



unsigned int byte_counts[256];


#define BUFSZ 524288
char buffer[BUFSZ];



int main (int argc, char **argv)
{
  if (argc < 2) {
    fprintf(stderr, "usage: %s DATAFILE\n", argv[0]);
    return 1;
  }

  for (int i = 0; i < 256; i++)
    byte_counts[i] = 0;

  FILE *f = fopen(argv[1], "rb");

  fseek(f, 0, SEEK_END);
  size_t size = ftell(f);
  fseek(f, 0, SEEK_SET);

  while (1) {
    size_t got = fread(buffer, 1, BUFSZ, f);
    if (ferror(f)) {
      perror("fread");
      return 1;
    }
    for (size_t i = 0; i < got; i++) {
      char b = buffer[i];
      byte_counts[b]++;
    }
    if (got == 0)
      break;
  }

  for (int i = 0; i < 256; i += 4) {
    for (int k = 0; k < 4; k++) {
      char byte_val = i + k;
      int count = byte_counts[byte_val];
      float percent = ((float)count / size) * 100.0f;
      printf("  %3u: %-6u (%.1f)",
            byte_val, count, percent);
    }
    fputc('\n', stdout);
  }

  fclose(f);
  return 0;
}
