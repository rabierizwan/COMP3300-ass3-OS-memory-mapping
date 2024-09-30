# COMP3300/COMP6330 Assignment 2

## Deadline and submission instructions

**Deadline: Thursday, 10 October 2024, 5pm Canberra time**

**Late submission penalty: 100% of total mark** 


- Fork this repository to your own namespace. 
    * **Make sure** that the 'visibility' of your fork is set to **private**.
    * **Make sure** that you select _your_ namespace. (this is only applicable to students who have greater than normal Gitlab access - others will only be able to select their own namespace.)
    * **DO NOT RENAME THE PROJECT - LEAVE THE NAME AND URL SLUG EXACTLY AS IS**
    * You may notice an additional member in your project - `comp3300-2024-s2-marker`. **Do not remove this member from your project**.

- Clone the repository to your machine. You most likely will have to use HTTPS for this as SSH is unavailable to most connections.

- Make sure to commit and push to the Gitlab regularly to save your work.
 
- Make sure your work is **committed and pushed** to this repository **before** the deadline (accounting for extensions/EAPs). 
  - As per the usual, a 100% late submission deduction applies.

- Make sure you complete the [Statement of Originaility](./statement-of-originality.md) for this assignment. An incomplete Statement of Originality may result in your submission to be considered invalid. 

- Once your work has been pushed to your Gitlab, you do not need to do anything further! We are able to fork your submissions for marking.
  - You can double check your submission status by going to your fork of the assignment and checking for your most recent commit.
  - Don't be afraid to ask questions about the process in the labs or on EdStem!


# Problem description

In this assignment you will implement the `mmap` and `munmap` system calls in xv6 to allocate/deallocate memory given a range of virtual addresses. The `mmap` syscall is a (very much) simplified version of its counterpart in Linux -- it essentially corresponds to a what is called an anonymous mapping in Linux (that is not backed by the file system) that is private to the process that invokes it. 

The signatures of `mmap` and `munmap` for this assignment and their specifications (adapted from the `man` page of these calls in linux) are as follows:

- `void* mmap(void *addr, int length, int prot)` 
- `int munmap(void *addr, int length)` 

A failed call to mmap and munmap should always return -1. Note that -1 when interpreted as a (void *) pointer results in an invalid pointer so there is no confusion between valid pointers and the value of a failed allocation. 

## mmap

In `mmap(addr, length, prot)`, the `addr` argument is taken as a _hint_ of where to allocate the memory. If `addr` is NULL, then the kernel chooses the (page-aligned) address at which to create the mapping. If addr is not null, then the kernel find **the next available address after `addr`.** Length must be greater than 0. The `prot` argument here is simply 0 or 1. When `prot=0` this tells the kernel to map the memory as read-only, and when `prot=1`, to map it for read and write. 

Note that for this assignment, we require that mmap works in a deterministic way when finding the address to allocate. It must always return the next available address available (if any). For example, let's say that we have the following memory map (shown at the page granularity,so each cell represents a page): 

```
Page #:  0  1  2  3  4  5  6  7  8
        [x][ ][ ][ ][x][ ][ ][ ][ ]
```

where page number shows the page number relative to MMAPBASE, so page #0 is at address MMAPBASE, page #1 at MMAPBASE+PAGESIZE, and so on, and where a `[x]` indicates that page is already mapped and `[ ]` indicates it is still available. 
If a request is made to, say, `mmap(MMAPBASE, 2 * PAGESIZE, 0)` then your implementation must return `MMAPBASE+PAGESIZE` (i.e., page 1), as the requested two pages will fit in the free space between page 0 and 4.  

The mmap-ed pages must be located above a MMAPBASE, which is defined to be 0x60000000, and below the kernel base (KERNBASE=0x80000000) of xv6. A request to mmap addresses below MMAPBASE or at or above KERNBASE must be rejected. 

While allocating memory pages for `mmap(addr, length)`, if any of the pages within the range fail to be allocated, mmap should fail (return -1), and all the pages allocated for this request so far must be freed. For example, suppose a process makes a request to `mmap(addr, 20 * PGSIZE)`, and in the process of allocating these pages (using `kalloc()`), the 5th allocation fails (e.g., kernel runs out of free physical pages to allocate), then all the previous four pages allocated already must be unmapped and freed (using `kfree()`). 

## munmap

The `munmap(addr, len)` system call deletes the mappings for the specified address range (from `addr` to `addr+len-1`), and causes further references to addresses within the range  to generate  invalid  memory references.  The region must also be automatically unmapped when the process is terminated.  The  address `addr` must be a multiple of the page size (but length need not be).  All pages containing a part of the indicated  range  are  unmapped, and subsequent references to these pages will generate trap 14 error. It is not an error if the indicated range does not contain  any  mapped pages.

Note that `munmap` is allowed to unmap any address range outside the kernel. In particular, it should be allowed to unmapp addresses below MMAPBASE, such as code or data segment (with an obvious consequence that it will crash the program)! 

# Submission requirements

For this assignment, you are allowed to modify only the following files:

- `kernel/sysproc.c`
- `kernel/proc.c`
- `kernel/vm.c`

although you will likely need only to modify `kernel/vm.c`. 

Note that in particular, you are not allowed to add any data structures to `struct proc`. 
You must use the existing `pgdir` (page directory entry) of a process to get the necessary information to check available pages and the ranges of virtual addresses that have or have not been mapped. 

The necessary constants and definitions to patch the syscall from the user space to the kernel have already been done for you; all you have to do is to implement the actual functions that perform the mapping/unmapping.  

**IMPORTANT: DO NOT modify any other files than those listed above -- your assignment may not compile or may fail, and you may be given 0 mark.**


# Testing your implementation

We have provided a test program `user/testmmap.c` to test your implementation of mmap/munmap. 
There are a total of 20 test cases -- see the file [tests.md](./tests.md) for the description of each test, and the source code of `tesetmmap.c` for further details.  


# Marking guidelines

- In the marking process, we will copy only the files listed in the "Submisison Requirements" section to our internal xv6 repository for testing. If the resulting repository compiles, we will proceed to the next stage. If not, you will get 0 mark, so **make sure that your implementation changes only a subset of the above files**, otherwise you risk your assignment to be considered invalid.

- Your implementation will be tested against the 20 scenarios as described in [tests.md](./tests.md). Each scenario is worth 5% of the total mark for this assignment. The tests will be done semi-automatically, using a variant of the provided test program (`user/testmmap`).  

- Your mark is based on the number of tests you pass. However, we will also perform manual inspection of source code, for compliance checks and for plagiarim checks. 
