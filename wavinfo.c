#include <stdio.h>
#include <stdint.h>
#include <string.h>

int main(int argc, char *argv[]) {
  // static 12-element array = 12 bytes
  unsigned char buffer[12];

  if (argc != 2) {
    fprintf(stderr, "usage: ./wavinfo directory\n");
    return 1;
  }

  FILE* fptr = fopen(argv[1], "rb");
  if (fptr == NULL) {
    perror("Error opening file");
    return 1;
  }

  // RIFF container must be 12 bytes
  size_t read = fread(buffer, 1, 12, fptr);
    if (read == 12) {
      uint32_t filesize = buffer[4] + ((uint32_t)buffer[5] << 8) + ((uint32_t)buffer[6] << 16) + ((uint32_t)buffer[7] << 24); // << 8 = 256, 16 = 256*256, etc...

      printf("%.4s\n", buffer);     // "RIFF" - first 4 bytes of the array
      printf("%.4s\n", buffer + 8); // "WAVE" - after 8 bytes, the 4 bytes of the array
      printf("Filesize: %u\n", filesize);

      unsigned char chunk_header[8];

      while (fread(chunk_header, 1, 8, fptr) == 8) {
        uint32_t chunk_size = chunk_header[4] + ((uint32_t)chunk_header[5] << 8) + ((uint32_t)chunk_header[6] << 16) + ((uint32_t)chunk_header[7] << 24);
        if (memcmp(chunk_header, "fmt ", 4) == 0) {
          printf("%u\n", chunk_size);
          break;
        } else {
          fseek(fptr, chunk_size, SEEK_CUR); // skip chunk_size bytes from the current position the loop is into
        }
      }

      unsigned char fmt[16];
      read = fread(fmt, 1, 16, fptr);
      if (read == 16) {
        uint16_t channels = fmt[2] + ((uint16_t)fmt[3] << 8);
        uint32_t sample_rate = fmt[4] + ((uint32_t)fmt[5] << 8) + ((uint32_t)fmt[6] << 16) + ((uint32_t)fmt[7] << 24);
        uint16_t bit_depth = fmt[14] + ((uint16_t)fmt[15] << 8);

        printf("Channels: %u\n", channels);
        printf("Sample Rate: %u\n", sample_rate);
        printf("Bit Depth: %u\n", bit_depth);
      }

      fclose(fptr);
      return 0;
  } else {
      fprintf(stderr, "%zu\n", read);
      fclose(fptr);
      return 1;
  }

}
