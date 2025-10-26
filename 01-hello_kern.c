#include <linux/types.h>
#include <bpf/bpf_helpers.h>
#include <linux/bpf.h>

/*
 * Loads a kernel probe in the sys_execve kernel function
 */
SEC("kprobe/__x64_sys_execve")
int bpf_prog_exec(struct pt_regs *ctx) {
  bpf_printk("Hello world, from eBPF! A program was executed\\n");

  return 0;
};

char LICENSE[] SEC("license") = "GPL";
