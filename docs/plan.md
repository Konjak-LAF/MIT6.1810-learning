# MIT 6.1810 (2024 Fall) 学习任务与阅读映射

> 课程主页：2024 Fall 6.1810  
> 视频材料：沿用 2023 版（与 2024 Schedule 对应）  
> 主线策略：OSTEP 建概念框架 + xv6-book/源码配合 Lab + 视频按需查源码 + NJU OS 2026 讲义作扩展  
> 推荐顺序：`util` → `syscall` → `pgtbl` → `traps` → `cow` → `net` → `lock` → `fs` → `mmap`

---

## 总览表

| Lab | 分配-截止 (2024) | 核心主题 | 对应 LEC | xv6-book 章节 | OSTEP 章节 |
| :--- | :--- | :--- | :--- | :--- | :--- |
| **Lab util** | 9/4 – 9/12 | Unix 工具、系统调用 API | LEC 1, 2 | Ch.1 OS interfaces | Ch.4–5 |
| **Lab syscall** | 9/11 – 9/19 | 系统调用 plumbing、trace/sysinfo | LEC 3, 5, 6 | Ch.2 OS org, Ch.4 Traps | Ch.5–6 |
| **Lab pgtbl** | 9/18 – 9/26 | 页表遍历、USYSCALL、Accessed bit | LEC 4 | Ch.3 Page tables | Ch.13, 15, 18–20 |
| **Lab traps** | 9/25 – 10/3 | Backtrace、Alarm/trapframe | LEC 5, 6, 7 | Ch.4 Traps & syscalls | Ch.6, 21 |
| **Lab cow** | 10/2 – 10/17 | Copy-on-write fork | LEC 7 | Ch.3.6, Ch.4.6 | Ch.21–22 |
| **Lab net** | 10/23 – 11/5 | E1000 驱动、收发环形队列 | LEC 9, 20 | Ch.5 Interrupts & drivers | Ch.36 |
| **Lab lock** | 11/4 – 11/14 | 减少锁竞争、kalloc/bcache 分桶 | LEC 10–12 | Ch.6 Locking, Ch.7.4 | Ch.26, 28–30, 32 |
| **Lab fs** | 11/13 – 11/21 | 大文件、符号链接 | LEC 13 | Ch.8 File system | Ch.39–40, 42 |
| **Lab mmap** | 11/20 – 12/6 | `mmap`/`munmap` 系统调用 | LEC 16 | Ch.3, 4, 8 综合 | Ch.14, 39–40 |

---

## 1. Lab util：Unix Utilities

**目标**：熟悉 xv6 用户态编程、系统调用接口、管道与进程控制。

- **对应视频**：LEC 1（Intro / xv6 book）、LEC 2（C in xv6）
- **xv6-book**：
  - **Chapter 1: Operating system interfaces**
    - 重点：`fork`、`exec`、`wait`、`pipe`、文件描述符、`read/write/close`
- **xv6 源码阅读**：
  - `user/user.h`：用户态系统调用声明
  - `user/usys.pl`：用户态 syscall stub 生成
  - `user/init.c`、`user/sh.c`、`user/cat.c`、`user/wc.c`：用户程序写法参考
  - `kernel/syscall.c`：syscall 分发入口（先建立全景印象）
  - `kernel/sysfile.c`：`sys_read` / `sys_write` / `sys_open` 等实现
  - `kernel/exec.c`：`exec` 如何加载并运行程序
- **OSTEP**：
  - 第4章 抽象：进程
  - 第5章 插叙：进程 API（`fork`、`wait`、`exec`）
- **关键点**：
  - 管道、重定向、`fork` + `exec` 组合
  - xv6 用户程序不能链接完整 libc，需只用 `user/user.h` 中的接口

---

## 2. Lab syscall：System Calls

**目标**：从用户态 stubs 到内核分发，完整添加系统调用（如 `trace` / `sysinfo`）。

- **对应视频**：LEC 3（OS organization & system calls）、LEC 5（System call entry/exit）、LEC 6（GDB calling conventions）
- **xv6-book**：
  - **Chapter 2: Operating system organization**
    - 重点：kernel/user mode、syscall 路径、`proc` 结构
  - **Chapter 4: Traps and system calls**
    - 重点：4.2–4.5 `ecall`、`usertrap`、`syscall()` 分发
- **xv6 源码阅读**：
  - `user/user.h`：添加用户态函数声明
  - `user/usys.pl`：生成 `ecall` stub
  - `kernel/syscall.h`：系统调用号定义
  - `kernel/syscall.c`：`syscall()` 分发、`syscalls[]` 表、参数获取 `argint/argaddr/argstr`
  - `kernel/sysproc.c`：系统调用内核实现（如 `sys_trace`/`sys_sysinfo`）
  - `kernel/proc.h`：`struct proc`（添加字段保存 trace mask / sysinfo）
  - `kernel/proc.c`：`allocproc`、`freeproc`、`fork` 中状态初始化/复制
  - `kernel/defs.h`：内核函数声明
  - `kernel/trap.c`：`usertrap` 中 syscall 前后处理点
- **OSTEP**：
  - 第5章 进程 API
  - 第6章 机制：受限直接执行
- **关键点**：
  - 用户态 stub → `a7` 放 syscall 号 → `ecall` → `usertrap` → `syscall()` → `sys_xxx()`
  - 注意 `fork` 时哪些进程字段需要子进程复制/清零

---

## 3. Lab pgtbl：Page Tables

**目标**：理解 RISC-V Sv39 三级页表、用户页表创建、USYSCALL 映射、PTE Accessed bit。

- **对应视频**：LEC 4（Page tables）
- **xv6-book**：
  - **Chapter 3: Page tables**
    - 重点：3.1–3.2 分页硬件与内核地址空间、3.3 代码 `kvminit/kvmmap`、3.4 物理内存分配、3.5 用户页表创建与 `uvmcopy`、3.6 `vmprint` 类似遍历
- **xv6 源码阅读**：
  - `kernel/memlayout.h`：虚拟地址布局、`TRAMPOLINE`、`KSTACK`
  - `kernel/riscv.h`：`PGSIZE`、`PX/PGWALK` 宏、PTE 权限位（`PTE_V/R/W/X/U/A/D`）
  - `kernel/vm.c`：
    - `walk()`：三级页表遍历核心
    - `mappages()`：建立映射
    - `uvmcreate()`、`uvmfirst()`、`uvminsert()`（不同 xv6 版本函数名略有差异）
    - `uvmcopy()`、`uvmunmap()`、`uvmfree()`
  - `kernel/kalloc.c`：物理页分配与 `freelist`
  - `kernel/proc.c`：`proc_pagetable()`、`allocproc()`、`proc_freepagetable()`
  - `kernel/exec.c`：用户页表如何装入 ELF
- **OSTEP**：
  - 第13章 地址空间
  - 第15章 地址转换
  - 第18章 分页：介绍
  - 第19章 分页：快速地址转换（TLB）
  - 第20章 分页：较小的表（多级页表）
- **关键点**：
  - Sv39 每级 9 位索引，页内偏移 12 位
  - 用户页表除用户映射外，还需 trapframe、trampoline 映射
  - USYSCALL 页通常映射为只读、用户可访问

---

## 4. Lab traps：Traps

**目标**：理解 trap 入口/出口、trapframe、内核栈；实现 `backtrace` 与 `sigalarm/sigreturn`。

- **对应视频**：LEC 5（System call entry/exit）、LEC 6（GDB calling conventions）、LEC 7（Page faults）
- **xv6-book**：
  - **Chapter 4: Traps and system calls**
    - 重点：4.2 trap 机制、4.3 `trampoline.S`、4.4 `usertrap`/`usertrapret`、4.5 内核态陷阱、4.6 页错误
- **xv6 源码阅读**：
  - `kernel/trampoline.S`：用户态↔内核态切换、保存/恢复用户寄存器
  - `kernel/trap.c`：
    - `usertrap()`：判断 `scause`，处理 syscall/device interrupt/page fault
    - `usertrapret()`：准备返回用户态
    - `kerneltrap()`
  - `kernel/proc.h`：`struct trapframe`、`struct context`
  - `kernel/kernel.ld`：内核链接脚本，对 backtrace 栈帧布局有帮助
  - `kernel/riscv.h`：`r_sp()`、`r_ra()`、`r_fp()` 等寄存器读取
  - `kernel/sysproc.c`、`kernel/syscall.h/.c`：添加 `sigalarm`/`sigreturn`
  - `kernel/sysfile.c`：`sys_sigalarm` 若放在该文件或 `sysproc.c`
- **OSTEP**：
  - 第6章 机制：受限直接执行
  - 第21章 超越物理内存：机制（page fault 基础）
- **关键点**：
  - `usertrap` 中处理 `scause` 并分发
  - `backtrace` 需要沿 `fp`（s0）链遍历，打印返回地址
  - `sigalarm` 需要在 trapframe 保存用户现场，`sigreturn` 恢复

---

## 5. Lab cow：Copy-on-Write Fork

**目标**：实现写时复制 `fork`，理解页错误、PTE 权限、引用计数。

- **对应视频**：LEC 7（Page faults）
- **xv6-book**：
  - **Chapter 3: Page tables**（3.6 物理内存分配思路）
  - **Chapter 4: Traps and system calls**（4.6 Page-fault exceptions）
- **xv6 源码阅读**：
  - `kernel/vm.c`：
    - `uvmcopy()`：修改为不复制物理页，而是父子共享 + 清除 `PTE_W`
    - `uvmunmap()`、`uvmfree()`、`copyout()`、`copyin()`：理解 COW 页在未写前只读
  - `kernel/trap.c`：`usertrap()` 中 `scause == 15`（store page fault）处理
  - `kernel/kalloc.c`：`kalloc()`、`kfree()`；需增加物理页引用计数数组
  - `kernel/riscv.h`：PTE 位操作，如 `PTE_W`、`PTE_V`、`PTE_COW` 自定义位
  - `kernel/proc.c`：`fork()` 调用 `uvmcopy`
- **OSTEP**：
  - 第21章 超越物理内存：机制
  - 第22章 超越物理内存：策略
- **关键点**：
  - 父子页表均映射同一物理页，清除写位并标记 COW
  - 写页错误时：若引用计数为 1，直接恢复可写；否则分配新页、复制内容、更新映射、减引用
  - `kfree` 必须在引用计数归零时真正释放

---

## 6. Lab net：Network Driver

**目标**：实现 E1000 网卡驱动与收发环形队列，理解 MMIO、DMA、中断。

- **对应视频**：LEC 9（Device drivers，16550.pdf）、LEC 20（Networking 背景）
- **xv6-book**：
  - **Chapter 5: Interrupts and device drivers**
    - 重点：5.1–5.7 驱动模式、UART 驱动、中断、DMA、设备寄存器 MMIO
- **xv6 源码阅读**：
  - `kernel/e1000.c`：E1000 驱动框架、寄存器读写、收发环初始化/发送/接收
  - `kernel/e1000_dev.h`：E1000 寄存器/描述符定义
  - `kernel/net.c`、`kernel/net.h`：网络子系统接口、`net_rx`、`net_tx`
  - `kernel/plic.c`：PLIC 中断路由
  - `kernel/trap.c`：外部中断分发到设备驱动
  - `kernel/uart.c`、`kernel/console.c`：作为简单设备驱动对照
- **OSTEP**：
  - 第36章 I/O 设备
    - 重点 36.3 设备交互、36.4 中断、36.5 DMA、36.6 设备驱动程序
- **关键点**：
  - TX/RX ring：描述符数组 + head/tail 索引
  - 初始化 MAC、设置 RX/TX 环基址与长度
  - 发送时填充 buffer、更新 tail、触发发送；接收时读取描述符、调用 `net_rx`

---

## 7. Lab lock：Parallelism / Locking

**目标**：减少锁竞争，理解自旋锁、睡眠锁、哈希桶锁、锁粒度与并发性能。

- **对应视频**：LEC 10（Locking）、LEC 11（Scheduling 1）、LEC 12（Coordination）
- **xv6-book**：
  - **Chapter 6: Locking**
    - 重点：自旋锁、sleep/wakeup、锁与中断、死锁、锁粒度
  - **Chapter 7: Scheduling**
    - 重点 7.4 sleep/wakeup 与锁的交互
- **xv6 源码阅读**：
  - `kernel/spinlock.c`、`kernel/spinlock.h`：`acquire`/`release`、中断关闭
  - `kernel/sleeplock.c`：睡眠锁实现
  - `kernel/kalloc.c`：`kmem` freelist、`kalloc`/`kfree`；需改为每桶一锁或类似分桶
  - `kernel/bio.c`：`bcache`、`bget`、`brelse`、`bpin`、`bunpin`；需减少全局锁竞争
  - `kernel/param.h`：可调参数，如 `NBUCKET`
  - `kernel/proc.c`：`sleep`/`wakeup` 的锁与调度交互
- **OSTEP**：
  - 第26章 并发：介绍
  - 第28章 锁
  - 第29章 基于锁的并发数据结构
  - 第30章 条件变量
  - 第32章 常见并发问题（死锁等）
- **关键点**：
  - 锁竞争导致多核扩展性差
  - 分桶/哈希减少共享锁范围
  - 注意内存分配、buffer cache 的并发正确性，避免数据竞争与死锁

---

## 8. Lab fs：File System

**目标**：理解 inode、直接/间接块、目录项、文件读写路径；实现大文件与符号链接。

- **对应视频**：LEC 13（File systems）
- **xv6-book**：
  - **Chapter 8: File system**
    - 重点：8.1–8.4 Buffer cache、Logging、Block allocator、Inode
    - 8.5–8.6 Directory、Path names
    - 8.7–8.9 File descriptors、Read/write、`sys_open`
- **xv6 源码阅读**：
  - `kernel/fs.h`：`NDIRECT`、`NINDIRECT`、`dinode`、`addrs[]`、`struct dirent`
  - `kernel/fs.c`：
    - `bmap()`：逻辑块→物理块映射（大文件改这里）
    - `balloc()`、`bfree()`、`ialloc()`、`ilock()`、`iunlock()`
    - `readi()`、`writei()`
    - `dirlookup()`、`dirlink()`、`namei()`
  - `kernel/sysfile.c`：`sys_open`、`sys_link`、`sys_unlink`、`sys_symlink` 等
  - `kernel/file.c`：`fileread`、`filewrite`、`filedup`
  - `kernel/log.c`：日志事务
  - `kernel/bio.c`：buffer cache
  - `Makefile`：`FSSIZE` 调整
- **OSTEP**：
  - 第39章 插叙：文件和目录
  - 第40章 文件系统实现
  - 第42章 崩溃一致性：FSCK 和日志
- **关键点**：
  - 大文件：增加双重间接块 `NDINDIRECT`，修改 `bmap`
  - 符号链接：新增 inode 类型 `T_SYMLINK`，`sys_symlink`、`sys_open` 跟随链接（注意递归深度）
  - 修改文件系统结构后可能需要增大 `FSSIZE`

---

## 9. Lab mmap：Mmap

**目标**：综合虚拟内存、页错误、文件系统、进程管理，实现 `mmap`/`munmap`。

- **对应视频**：LEC 16（Virtual memory for applications）
- **xv6-book**：
  - **Chapter 3: Page tables**（页表映射、权限）
  - **Chapter 4: Traps and system calls**（page fault 处理）
  - **Chapter 8: File system**（inode、文件读、`fileread`）
- **xv6 源码阅读**：
  - `kernel/sysfile.c`：添加 `sys_mmap`、`sys_munmap`
  - `kernel/syscall.h/.c`：注册系统调用
  - `kernel/proc.h`：`struct proc` 中添加 VMA 数组/结构
  - `kernel/proc.c`：`fork` 时处理 VMA 继承/复制，`exit` 清理
  - `kernel/trap.c`：`usertrap` 中处理 mmap page fault（读文件页并映射）
  - `kernel/vm.c`：`walk()`、`mappages()`、`uvmunmap()`；映射/解除映射辅助
  - `kernel/file.c`：`fileread()`、`filedup()`、`fileclose()`
  - `kernel/fs.c`：`readi()`、`ilock()` 等文件读路径
  - `kernel/defs.h`：声明新辅助函数
- **OSTEP**：
  - 第14章 内存操作 API（`malloc/free`、映射思想）
  - 第39–40章 文件与目录、文件系统实现（复习）
- **关键点**：
  - `mmap` 参数：addr、length、prot、flags、fd、offset
  - 惰性映射：先记录 VMA，页错误时再读文件并建立 PTE
  - `munmap`：解除映射、释放相关页、更新 VMA
  - `fork`/`exit` 时 VMA 的复制与清理

---

## 推荐并行阅读顺序（按 Lab）

1. `util`：xv6-book Ch.1 + OSTEP Ch.4–5
2. `syscall`：xv6-book Ch.2/4 + OSTEP Ch.5–6
3. `pgtbl`：xv6-book Ch.3 + OSTEP Ch.13/15/18–20
4. `traps`：xv6-book Ch.4 + OSTEP Ch.6/21
5. `cow`：xv6-book Ch.3.6/4.6 + OSTEP Ch.21–22
6. `net`：xv6-book Ch.5 + OSTEP Ch.36
7. `lock`：xv6-book Ch.6/7.4 + OSTEP Ch.26/28–30/32
8. `fs`：xv6-book Ch.8 + OSTEP Ch.39–40/42
9. `mmap`：xv6-book Ch.3/4/8 + OSTEP Ch.14/39–40

## NJU OS 2026 讲义融入建议

- 完成 `syscall` 后：看“程序和进程”“终端和 UNIX Shell”
- 完成 `cow`/`traps` 后：看地址空间、`mmap/mprotect`、加载与链接
- 完成 `lock` 后：看并发状态机、协程/异步
- 完成 `fs` 后：看持久化 1-bit 存储到崩溃一致性
- 完成 `mmap` 后：看虚拟机与容器、系统安全等扩展