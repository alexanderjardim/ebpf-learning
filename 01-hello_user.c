#include <stdio.h>
#include <bpf/libbpf.h>
#include <unistd.h>

int main(int argc, char **argv) {
  struct bpf_object *obj;
  struct bpf_program *prog; // <-- ADD THIS
  struct bpf_link *link;
  int err;

  obj = bpf_object__open_file("01-hello_kern.o", NULL);
  if (!obj) {
    fprintf(stderr, "ERROR while opening object file");
    return 1;
  }

  printf("eBPF File opened with success\n");
  
  err = bpf_object__load(obj);
  if (err) {
    fprintf(stderr, "ERROR while loading the EBPF file into the kernel\n");
    bpf_object__close(obj); //clean up
    return 2;
  }
  printf("eBPF file loaded in the kernel with success\n");

// === REPLACE THIS ===
  // err = bpf_object__attach(obj);
  // if (err) {
  //     fprintf(stderr, "ERROR: attaching BPF program failed\n");
  //     bpf_object__close(obj);
  //     return 1;
  // }
  // ====================

  // === WITH THIS ===
  // Find the first (and only) program in our object
  prog = bpf_object__next_program(obj, NULL);
  if (!prog) {
      fprintf(stderr, "ERROR: no bpf program found in object\n");
      bpf_object__close(obj);
      return 2;
  }

  // Attach just that program
  link = bpf_program__attach(prog);
  if (!link) {
      fprintf(stderr, "ERROR: attaching BPF program failed\n");
      bpf_object__close(obj);
      return 3;
  }
  // ====================

  printf("Successfully attached BPF program! Press Ctrl-C to stop.\n");

  while(1) {
    sleep(1);
  }
/*
    * Note: In this simple example, the code below is
    * unreachable. A real program would catch the
    * Ctrl-C signal (SIGINT) and run the cleanup.
    */
  bpf_link__destroy(link); // <-- Add proper cleanup
  bpf_object__close(obj); // Clean up at the end

  return 0;
}
