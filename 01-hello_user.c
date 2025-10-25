#include <stdio.h>
#include <bpf/libbpf.h>
#include <unistd.h>

int main(int argc, char **argv) {
  struct bpf_object *obj;
  int err;

  obj = bpf_object__open_file("01-hello_kern.o", NULL);
  if (!obj) {
    fprintf(stderr, "ERROR while opening object file");
    return 1;
  }

  printf("File loaded with success");
}
