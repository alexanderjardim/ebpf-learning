#include <linux/bpf.h>
#include <bpf/bpf_helpers.h>

struct {
  __uint(type, BPF_MAP_TYPE_HASH); //map type
  __uint(max_entries, 1024);       //max number of entries
  __type(key, u32);                //key type
  __type(value, u64);              //value type
} pid_counts SEC(".maps");

/*
 * Loads a kernel probe in the sys_execve kernel function
 */
SEC("kprobe/__x64_sys_execve")
int bpf_prog_exec(struct pt_regs *ctx) {
  bpf_printk("Hello world, from eBPF! A program was executed\\n");

  return 0;
};

char LICENSE[] SEC("license") = "GPL";
