TODO:

- lab :           syscall
- read OSTEP:     chapt6
- read xv6-book:  chapt2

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
