# 评分标准

## 总则

1. 采用扣分制
2. 8:50 考试，10:50 要求停止答题

## T1

1. 程序结构
   + 0 分,
     - 正确创建 2 个子进程
     - main 进程是 2 个子进程的父进程
     - 2 个子进程是平级关系
   + -3 分
     - 连续两次 fork，没有 if 判断
     - 创建了 4 个子进程
   + -6 分
     - 没有正确创建 2 个子进程

```c
int main()
{
    int a[2];
    pipe(a);

    pid = fork()
    if (pid == 0) {
        dup2(a[1], 1);
        produce();
    }

    int b[2];
    pipe(b);

    pid = fork()
    if (pid == 0) {
        dup2(b[0], 0);
        consume();
    }

    dup2(a[0], 0);
    dup2(b[1], 1);
    for (i = 0; i < 4; i++) {
        read(0);
        write(1);
    }
}
```

2. 重定向
   + 共 4 个 dup2
     - produce 1 个
     - conume 1 个
     - main 2 个
     - 错 1 个，扣 1 分
   + 不看 close 是否正确，只看 dup2 是否正确

3. 输出
   + 0 分，正确输出结果: b c d e
   + -3 分，基本正确，有乱码
   + -6 分，程序运行超时，没有输出

## T2

1. 数据结构和 init
   + -3 分，数据结构 少 1 个扣 1 分
   + -3 分, init 少 1 个扣 1 分
   + 此项明确要求使用信号量，不能使用条件变量

```
struct buff {
    int data[CAPACITY];
    int in;
    int out;

    sema_t mutex;
    sema_t empty;
    sema_t full;
};
```

2. get 和 put
   + get
     - -3 分，完全错误
   + put
     - -3 分，完全错误

3. T0_entry/T1_entry/T2_entry 输出
   + 0 分
     * 正确输出 item = c
   + -3 分
     * 没有正确输出
     * T0/T1/T2 对 buf 的操作基本正确
   + -6 分
     * T0/T1/T2 对 buf 的操作很多错误

## T3

1. 调用 namei
   - -4 分，没有调用

2. 虚拟块号到物理块号的转换
   - 可以通过 inode_map 或者 inode->address
   - -3 分
     * 只转换了 1 次 
     * 应该转换 2 次
   - -6 分，完全错误
   - -6 分，直接使用 inode_read 实现 

3. 输出
   - 0 分，正确输出 helloworld
   - -3 分，部分输出正确
   - -5 分，没有输出
