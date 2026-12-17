TODO:

- lab :           util
- read OSTEP:     chapt5
- read xv6-book:  chapt2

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
