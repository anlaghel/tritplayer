#include <stdio.h>
#include <stdint.h>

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
      printf("%u\n", filesize);

      unsigned char chunk_header[8];
      read = fread(chunk_header, 1, 8, fptr);
      if (read == 8) {
        uint32_t chunk_size = chunk_header[4] + ((uint32_t)chunk_header[5] << 8) + ((uint32_t)chunk_header[6] << 16) + ((uint32_t)chunk_header[7] << 24);
        printf("%.4s\n", chunk_header);
        printf("%u\n", chunk_size);
      }

      fclose(fptr);
      return 0;
  } else {
      fprintf(stderr, "%zu\n", read);
      fclose(fptr);
      return 1;
  }

}
