## Memory Management Notes

Principles of memory management 

1.) Reduce disc access as much as possible

why ? - no brainer, the time to read and write to disc takes time (no need quantification), so all algorithms prevades this concept . Hence we need a caching mechanism to cache the data, it is implemented by memory pages

2.) do not rely on OS virtual memory 

Virtual memory is an abstraction that gives each process its own address space. The OS maps virtual addresses to physical RAM. Some pages may be backed by disk, and when a needed page is not in RAM, a page fault can occur. If it is backed by disk, the OS may need to fetch it.

Brute force way to implement - for each block - have a virtual page and implement our caching, but its not optimal as OS decides when to flush data, and how page swap occurs, DB engine has the intelligence of which page is better, and also we might need to flush log files first before data (for recovery purpose)

That's why we introduce this concept called buffer pool - a small memory allocated for DB, for caching pages. 

### Implementation Notes

Log manager impl 

what does it do?

1. append log entries
2. flush 
3. iterator -> return an iterator for recovery manager to recover the files

member variables

1. log file - to write the record - one log file per DB
2. page - per logMgr instance (this page will hold the data)
3. 



append -> return lsn - log sequence number (but why is it needed?), only one thread can access it. 

above should be threadsafe

```
append(vector<byte> bytes) {
    // check if page has space
    // and if yes
    if (page.size() + needed <= bytes.size()) {
        
    }
}
```

