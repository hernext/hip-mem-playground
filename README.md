# hip-mem-playground

Trying to understand different memory types in HIP. Most of this is just me experimenting so don't expect anything production-ready lol

## stuff in here
- global memory basics
- shared memory demo
- constant memory (not sure if I'm doing this right)
- texture memory - WIP haven't started yet

## running
```
make
./bin/global_mem
./bin/shared_mem
./bin/const_mem
```

## what i've learned so far
- shared memory is fast but limited per block
- constant memory is good for read-only data accessed by all threads
- still confused about when to use texture memory

## todo
- [ ] pitched memory example
- [ ] host pinned memory benchmark
- [ ] memory coalescing demo
