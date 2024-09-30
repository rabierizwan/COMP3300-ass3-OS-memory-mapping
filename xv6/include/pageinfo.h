#ifndef _PAGEINFO_H
#define _PAGEINFO_H

typedef struct {
    unsigned int va; // virtual address
    int mapped;
    unsigned int pa; // physical address
    int flags;  // permission bits
} pageinfo_t; 

#endif
