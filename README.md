# Chapter 1: Hello, eBPF World!

This is the first "Hello, World!" program for learning eBPF. <br />
This application demonstrates the fundamental two-part structure of an eBPF program:Kernel-Space Program (01-hello_kern.c): A small C program that is loaded directly into the Linux kernel. <br /> 
It attaches to a kernel function (kprobe) and prints a message to the kernel's trace log every time that function is called. <br />
User-Space Program (01-hello_user.c): A regular C program that acts as the "loader." It uses the libbpf library to open, load, and attach the kernel-space program. <br /> 
It then stays running to keep the eBPF program alive.Workflow DiagramThis diagram shows how the user-space and kernel-space programs interact with each other and the operating system. <br />

```mermaid
flowchart TD
    subgraph s0["User Space"]
        U1("User") -- 1. Compiles --> K_C("01-hello_kern.c")
        U1 -- 1. Compiles --> U_C("01-hello_user.c")

        K_C -- clang --> K_O("01-hello_kern.o")
        U_C -- gcc --> U_E("01-hello_user")
        U1 -- 2. Runs --> U_E

        U_E -- 3. Loads --> K_O
        U_E -- 4. Attaches prog to event --> K(Linux Kernel)

        U2(User in Terminal 2) -- 7. Listens --> TP(trace_pipe)
    end

    subgraph Kernel Space
        K -- 5. Event triggers --> P(e.g., 'ls' command)
        P -- 6. Calls syscall --> E(syscall: __x64_sys_execve)
        E -- kprobe fires! --> BPF(Our eBPF Program)
        BPF -- 6a. Runs --> L("bpf_printk(Hello...)")
        L -- 6b. Writes to --> TP(/sys/kernel/debug/tracing/trace_pipe)
    end

    style K_O fill:#f9f,stroke:#333,stroke-width:2px
    style U_E fill:#f9f,stroke:#333,stroke-width:2px
```
## Key Concepts

**eBPF Program:** The bytecode that runs in the kernel (from 01-hello_kern.c).

**User-space Loader:** The program that manages the eBPF code (from 01-hello_user.c).

**kprobe:** A dynamic attachment point that lets us run our code when a specific kernel function starts. BR />We used kprobe/__x64_sys_execve.

**libbpf:** The C library that helps us load and manage eBPF programs from user-space.

**bpf_printk:** The eBPF helper function for printing debug messages to the trace_pipe.

## How to Build

1. Compile the kernel-space eBPF code ```clang -O2 -g -target bpf -c 01-hello_kern.c -o 01-hello_kern.o -I/usr/include/x86_64-linux-gnu```
1. Compile the user-space loader ```gcc -g 01-hello_user.c -o 01-hello_user -lbpf -lelf```

## How to Run

Running requires two terminals and root privileges.

In Terminal 1:Run the user-space loader. It will load the eBPF program into the kernel and wait.sudo 
```./01-hello_user```

Output:
```
Successfully opened BPF object file!
Successfully loaded BPF object into kernel!
Successfully attached BPF program! Press Ctrl-C to stop.
```


In Terminal 2:Listen to the kernel's trace pipe to see the output from bpf_printk.
```sudo cat /sys/kernel/debug/tracing/trace_pipe```

Now, in Terminal 2, type any command (like ls or pwd). You will see your "Hello, World!" message appear for every new program that is executed.
