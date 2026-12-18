# OSTEP Concurrency – Grab lý thuyết tối nay

> Nguồn: `Operating Systems - Three Easy Pieces.pdf`, Part II (Concurrency).
> Số trang ghi theo **PDF page** (hiển thị trong viewer).

## Lộ trình (~3h)

- [ ] **Block 1 (45')** – Ch.26 Concurrency: An Introduction (PDF 284–298) + Ch.27 Thread API (PDF 299–309)
- [ ] **Block 2 (75')** – Ch.28 Locks (PDF 310–332) + Ch.29 Lock-based Data Structures (PDF 333–345)
- [ ] **Block 3 (60')** – Ch.30 Condition Variables (PDF 346–360) + Ch.31 Semaphores (PDF 361–378)
- [ ] **Block 4 (40')** – Ch.32 Common Concurrency Problems (PDF 379–393) + Ch.33 Event-based Concurrency (PDF 394–403)
- [ ] **Wrap (15')** – Ch.34 Dialogue (PDF 404–406) + tự check

> Ưu tiên cho 6.S081: Ch.26–31 chắc, Ch.32 đọc kỹ deadlock, Ch.33 đọc ý chính.

---

## Ch.26 – Concurrency: An Introduction

### Crux
> Làm sao xây dựng các abstraction xử lý đồng thời, và làm sao kiểm soát được tính đồng thời?

### Ý chính
- **Thread** = đơn vị thực thi (execution context) bên trong process; chia sẻ address space (code, data, heap, FD), có **PC + register + stack riêng**.
- **Process** = 1 private address space + ≥1 thread.
- **Context switch**: process đổi page table (`satp`/`CR3`) → TLB flush (trừ khi có ASID/PCID) → đắt hơn; thread trong cùng process giữ nguyên page table → rẻ hơn.
- **2 lý do dùng thread**: parallelism (multi-core) + che slow I/O (không block cả chương trình).
- **Race condition**: kết quả phụ thuộc interleaving → indeterminate. **Data race** là một loại race: ≥2 thread truy cập cùng vị trí nhớ, ≥1 bên ghi, không sync.
- **Critical section**: đoạn code truy cập shared resource (≥1 bên ghi).
- **Mutual exclusion**: tại một thời điểm chỉ 1 thread/process vào critical section.
- **Atomicity**: all-or-nothing, không bị xen ngang (hardware hỗ trợ: test-and-set, atomic exchange…).
- **2 vấn đề chính**: (1) shared data/race condition + uncontrolled scheduling; (2) **waiting for another** (thread này chờ thread kia → condition variables/semaphores; deadlock là biến thể nặng về sau).

### Câu hỏi tự check
- `counter++` = load → add → store; 2 thread mỗi thread 1 lần → kết quả có thể 1 hoặc 2.
- Vì sao thread context switch rẻ hơn process? → cùng page table, không phải flush TLB.

---

## Ch.27 – Interlude: Thread API

### Ý chính
- `pthread_create(&t, attr, fn, arg)` – tạo thread, chạy `fn(arg)`.
- `pthread_join(t, &ret)` – chờ thread xong + lấy return value; không join/detach → leak tài nguyên thread.
- **Pitfall**: không return con trỏ tới biến local trên stack của thread; không truyền biến local sẽ chết trước thread.
- `pthread_mutex_t`: `PTHREAD_MUTEX_INITIALIZER`, `pthread_mutex_lock/unlock`; lock 2 lần (cùng thread) → deadlock/block; unlock khi chưa lock → undefined behavior.
- `pthread_cond_t`: `PTHREAD_COND_INITIALIZER`; `pthread_cond_wait(&cv, &mutex)` = **nhả mutex + ngủ**, tỉnh dậy **giữ mutex lại**; `pthread_cond_signal` (đánh thức 1) / `pthread_cond_broadcast` (đánh thức hết).
- Compile: `gcc -Wall -pthread main.c -o main`.

---

## Ch.28 – Locks

---

## Ch.29 – Lock-based Concurrent Data Structures

---

## Ch.30 – Condition Variables

---

## Ch.31 – Semaphores

---

## Ch.32 – Common Concurrency Problems

---

## Ch.33 – Event-based Concurrency

---

## Wrap – Big picture
