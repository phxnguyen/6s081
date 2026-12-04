# MIT 6.S081 – Operating System Engineering

## Link gốc

- Schedule (2023): <https://pdos.csail.mit.edu/6.828/2023/schedule.html>
- xv6 book (RISC-V rev3): <https://pdos.csail.mit.edu/6.S081/2023/xv6/book-riscv-rev3.pdf>
- Labs: <https://pdos.csail.mit.edu/6.828/2023/labs/util.html> (đổi `util` → `syscall`, `pgtbl`, `traps`, `cow`, `lock`, `fs`...)
- Code: `git clone git://g.csail.mit.edu/xv6-labs-2023`

## Checklist 

### Lab util (`util` — 4/5)

- [x] `sleep`
- [x] `pingpong`
- [x] `primes`
- [x] `find`
- [ ] `xargs`

### Lab pgtbl (branch `pgtbl` — 2/3) 

- [x] Speed up system calls (USYSCALL page / `ugetpid`)
- [x] Print a page table (`vmprint`)
- [ ] Detect accessed pages (`pgaccess`)

### Lab syscall (0/2)

- [ ] `trace`
- [ ] `sysinfo`

### Lab traps (0/3)

- [ ] RISC-V assembly (gọi hàm bằng asm)
- [ ] `backtrace`
- [ ] `alarm` (`sigalarm` / `sigreturn`)

### Lab cow (0/1)

- [ ] Copy-on-write fork (refcount, `PTE_COW`, copy ở page fault)

### Lab thread (0/3)

- [ ] `uthread` switching
- [ ] Using threads (`ph`)
- [ ] `barrier`

### Lab lock (0/2)

- [ ] Parallel `kalloc` (memory allocator)
- [ ] Parallel `bcache` (buffer cache)

### Lab fs (0/2)

- [ ] Large files
- [ ] Symbolic links

### Lab mmap / net

- [ ] `mmap`
- [ ] e1000 driver (tx/rx)


## Cấu trúc repo

```text
6s081/
├── README.md            – checklist public (file này)
├── notes/               – ghi chép từng ngày (gitignored)
├── labs/                – code xv6 labs (mỗi lab 1 folder)
│   ├── lab-util/        – sleep, pingpong, primes, find, xargs
│   └── lab-pgtbl/       – USYSCALL, vmprint, pgaccess
└── labs/xv6-labs-2023/  – checkout xv6 gốc (gitignored)
```
