# D3 分配器设计思路
参考资料：csapp_lab/malloclab/README.md（60–95 行）
g++ 本地 bits/new_allocator.h（115–175 行）

## 1. 不用 new / delete，自己设计内存池
new / delete 是通用分配器，要应付任意大小、任意生命周期的请求，
需要搜索合适的空闲块、分割、合并、加锁。我们的分配器做了简化：
只处理固定大小、高频申请释放的块，省掉上述开销。
做法：FixedBlockPool 固定 block_size_，free list 头取头插，借还都是 O(1)，
外加 64 字节对齐和重复释放检测。

## 2. 隐式空闲链表 vs 显式空闲链表
隐式空闲链表：块物理上首尾相接，没有额外指针；每个块头存 size 和分配标志，
靠「当前地址 + size」顺序跳到下一块，找空闲块要扫过已分配块，O(总块数)。
显式空闲链表：只对空闲块单独串链，分配时只走空闲链。
代价是每个空闲块多存一个 next 指针；由于空闲块内部本来没在用，
可以把 next 直接写进块自身（侵入式），不额外占空间。
定长池是显式链表最简单的形态：块大小固定，不需要分割与合并，头取即 O(1)。
做法：free_list_ 单链表；串块时 *reinterpret_cast<void**>(p) = free_list_;

## 3. 为什么 64 字节对齐
CPU 以缓存行为单位从内存加载数据，主流 x86-64 上缓存行通常为 64 字节。
块按 64 字节对齐有两个好处：
一是避免一个块横跨两行、一次访问变成两次加载；
二是避免两个线程各自用一块却挤在同一行，一个核写就令另一个核的整行失效
（伪共享 false sharing，由 MESI 缓存一致性协议引起）。
代价：空间换时间，实际要 40 Byte 就得给 64 Byte，产生 24 Byte 内部碎片。
做法：grow() 用 ::operator new(bytes, std::align_val_t{64})，
block_size_ 向上取整到 64 的倍数。

## 4. 块头要不要存 size
通用分配器必须存 size，用来跳转、分割和合并；
定长池的 block_size_ 是构造时已知的常量，每块大小一样，不需要存。
为了抓重复释放 / 释放非本池指针，用 std::unordered_set<void*> allocated_
记录「当前借出中」的块（归还时 erase，不是记录所有块）：
deallocate 时 if (allocated_.erase(p) == 0) throw std::runtime_error("invalid deallocate");
erase 返回 0 表示这地址不在借出账上，属于非法释放，直接抛异常，
避免把坏指针挂回 free_list_。

## 5. 分配与构造分离、RAII 边界
::operator new 只申请裸内存、返回 void*，不调用构造函数，
所以池子不必知道上面放什么类型；对象的构造由调用方 placement new 负责，
析构也由调用方在 deallocate 前完成。
资源归属分两层：
- 大块（chunk）：池子持有，用 unique_ptr<char[], ChunkDeleter> 托管。
  ChunkDeleter 调用 ::operator delete(p, std::align_val_t{64})，
  与对齐版 ::operator new 配对（不能用默认 delete[]），
  池子析构时自动释放，不会泄漏。
- 小块：由 free_list_ 头取头插复用，allocate() / deallocate() 显式配对，
  allocated_ 同步 insert / erase 做合法性校验；
  想自动归还就给 unique_ptr 配自定义删除器调 deallocate。
::operator new 管「怎么借」，RAII 管「谁来还、何时还」。
由此，内部小块的存活时间必须严格落在外侧大块内存池的存活周期内，
否则 deallocate 会访问已析构的池子（use-after-free）。

