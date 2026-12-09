#include <stdio.h>
#include <stdint.h>

int main(void) {
  // static 12-element array = 12 bytes
  unsigned char buffer[12];

  uint32_t filesize;
  filesize = buffer[4] * 1 + buffer[5] * 256 + buffer[6] * 256*256 + buffer[7] * 256*256*256;

  FILE* fptr = fopen("/tmp/test.wav", "rb");
  if (fptr == NULL) {
    perror("Error opening file");
    return 1;
  }

  // RIFF container must be 12 bytes
  size_t read = fread(buffer, 1, 12, fptr);
    if (read == 12) {
      printf("%.4s\n", buffer);     // "RIFF" - first 4 bytes of the array
      printf("%.4s\n", buffer + 8); // "WAVE" - after 8 bytes, the 4 bytes of the array
      printf("%.d\n", filesize);
      fclose(fptr);
      return 0;
  } else {
      fprintf(stderr, "%zu\n", read);
      fclose(fptr);
      return 1;
  }

}
